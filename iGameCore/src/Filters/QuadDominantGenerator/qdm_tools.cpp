#include "qdm_tools.h"
#include <tbb/tbb.h>
#include <math.h>
#include <Eigen/Sparse>

QDT::QDT()
{
	this->surfaceMesh = nullptr;
	this->quadMesh = nullptr;
	this->dataSet = nullptr;
}

QDT::~QDT()
{
	for (int i = 0; i < tMesh.faces.size(); i++)
	{
		if (tMesh.faces[i].mesh != nullptr)
			delete tMesh.faces[i].mesh;
	}
}

void QDT::loadMesh(iGame::iGameTriMesh* mesh)
{
	this->surfaceMesh = mesh;
	this->surfaceMesh->InitMeshBoundarySet();
}

//获取分区结构信息
iGame::TMesh QDT::getTMesh()
{
	return this->tMesh;
}

//获取网格
iGame::iGamePolyMesh* QDT::getMesh()
{
	return this->quadMesh;
}

//获取网格data
iGame::iGameDataSet* QDT::getDataSet()
{
	if (this->dataSet != nullptr)
		return this->dataSet;

	this->dataSet = iGame::iGameDataSet::New();

	iGame::iGamePoints* Points = iGame::iGamePoints::New();
	iGame::iGameCellArray<iGame::iGamePolygon>* Polygons = iGame::iGameCellArray<iGame::iGamePolygon>::New();
	std::unordered_map<size_t, size_t> faceDomains;
	size_t domainSize = quadMesh->DomainSize();

	std::unordered_map<igIndex, size_t> vh2idx;
	size_t idx = 0;
	for (igIndex vid = 0; vid < quadMesh->GetNumberOfPoints(); vid++)
	{
		if (!quadMesh->IsValidVert(vid))
			continue;
		auto _v = quadMesh->GetPoint(vid);
		Points->AddPoint(_v[0], _v[1], _v[2]);
		vh2idx[vid] = idx++;
	}
	idx = 0;
	for (igIndex fid = 0; fid < quadMesh->GetNumberOfFaces(); fid++)
	{
		if (!quadMesh->IsValidFace(fid))
			continue;
		std::vector<igIndex> vhs(quadMesh->GetFace(fid).GetVertNum());
		quadMesh->GetFaceVertIds(fid, vhs.data());
		std::vector<igIndex> vids(vhs.size());
		for (int i = 0; i < vhs.size(); i++)
			vids[i] = vh2idx[vhs[i]];
		Polygons->AddCell(vids.data(), vids.size());
		faceDomains[idx++] = quadMesh->faceD(fid);
	}
	dataSet->SetPoints(Points);
	dataSet->SetPolygons(Polygons);
	dataSet->SetFaceDomains(faceDomains);
	dataSet->SetDomainSize(domainSize);

	return this->dataSet;
}

//获取顶点二分图标记类型
std::unordered_map<igIndex, int> QDT::getVerticeBipTypes()
{
	return this->verticeBipTypes;
}

// 构造分区数据结构
void QDT::buildTMesh()
{
	std::cout << "generating T - Mesh......\n";

	//分区个数
	int num_p = surfaceMesh->DomainSize();
	tMesh.faces.resize(num_p);
	//更新分区的面id
	for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
	{
		if (!surfaceMesh->IsValidFace(fid))
			continue;
		int pid = surfaceMesh->faceD(fid);
		if (pid >= 0)
			tMesh.faces[pid].fids.insert(fid);
	}
	//每个分区设置背景网格与标架场
	for (auto& tf : tMesh.faces)
	{
		if (tf.fids.empty())
		{
			std::cout << "\nWarn: domain is empty!\n";
			continue;
		}
		tf.mesh = iGame::iGamePolyMesh::New();
		tf.mesh->initialEmptyMesh();
		std::unordered_map<igIndex, igIndex> added_vhs;
		std::vector<std::pair<igIndex, igIndex>> bevids;
		for (auto& fh : tf.fids)
		{
			std::vector<igIndex> vhs(3), tvhs;
			surfaceMesh->GetFaceVertIds(fh, vhs.data());
			for (auto& vh : vhs)
			{
				igIndex tvh;
				if (added_vhs.count(vh))
					tvh = added_vhs[vh];
				else
				{
					tvh = tf.mesh->AddVertex(surfaceMesh->GetPoint(vh));
					if (surfaceMesh->meshBvids.count(vh))
						tf.mesh->meshBvids.insert(tvh);
					tf.vidmaps[tvh] = vh;
					tf.fields[tvh] = v_crossfields[vh];
					added_vhs[vh] = tvh;
				}
				tvhs.push_back(tvh);
			}
			igIndex tfh = tf.mesh->AddFace(tvhs.data(), tvhs.size());
			for (int j = 0; j < vhs.size(); j++)
			{
				igIndex eh = surfaceMesh->GetEdgeId(vhs[j], vhs[(j + 1) % vhs.size()]);
				if (eh >= 0 && surfaceMesh->meshBeids.count(eh))
					bevids.push_back({ tvhs[j], tvhs[(j + 1) % tvhs.size()] });
			}
		}
		tf.mesh->RequestCellStatus();
		for (auto& p : bevids)
		{
			igIndex eh = tf.mesh->GetEdgeId(p.first, p.second);
			if (eh >= 0)
				tf.mesh->meshBeids.insert(eh);
		}
		tf.mesh->InitMeshBoundarySet();
		//设置标架和法向
		for (igIndex vid = 0; vid < tf.mesh->GetNumberOfPoints(); vid++)
		{
			if (!tf.mesh->IsValidVert(vid))
				continue;
			iGame::Vector3d vn(0, 0, 0);
			//设置边界处的标架垂直于边界
			if (tf.mesh->IsOnBoundaryVert(vid))
			{
				//计算边界法向
				auto nfhs = tf.mesh->GetVertNeighborFaces(vid);
				for (int i = 0; i < nfhs.Size; i++)
				{
					igIndex vids[3];
					tf.mesh->GetFaceVertIds(nfhs[i], vids);
					iGame::Vector3d _vn = (tf.mesh->GetPoint(vids[1]) - tf.mesh->GetPoint(vids[0])).Cross(tf.mesh->GetPoint(vids[2]) - tf.mesh->GetPoint(vids[0]));
					_vn.Normalize();
					if (vn.Norm() < 0.1)
						vn = _vn;
					else if (vn.Dot(_vn) < 0)
						vn -= _vn;
					else
						vn += _vn;
				}
				vn.Normalize();
				tf.mesh->SetVertexNormal(vid, vn);
				//计算边界标架
				iGame::Point pv = tf.mesh->GetPoint(vid);
				std::vector<iGame::Vector3d> vs;
				auto nehs = tf.mesh->GetVertNeighborEdges(vid);
				for (int i = 0; i < nehs.Size; i++)
					if (tf.mesh->IsOnBoundaryEdge(nehs[i]))
						vs.push_back(tf.mesh->GetPoint(tf.mesh->GetVertFromEdge(vid, nehs[i])));
				if (vs.size() != 2)
					continue;
				iGame::Vector3d v1 = vs[0] - pv, v2 = vs[1] - pv;
				double deta = angle_vectors(v1, v2) - 0.5 * PI;
				if (abs(deta) < 0.167 * PI)
				{
					deta /= 2;
					vs[0] = cos(deta) * v1 + sin(deta) * vn.Cross(v1);
				}
				else
				{
					vs[0] = v1.Normalized() - v2.Normalized();
					if (vs[0].Norm() < 0.02)
						vs[0] = v1;
				}
				vs[0].Normalize();
				vs[0] = vs[0].Cross(vn).Normalized();
				vs.resize(4);
				for (int i = 1; i < 4; i++)
					vs[i] = (vs[i - 1].Cross(vn)).Normalized();
				tf.fields[vid] = vs;
			}
			else
			{
				vn = surfaceMesh->GetVertexNormal(tf.vidmaps[vid]);
				tf.mesh->SetVertexNormal(vid, vn);
			}
		}
	}
}

//向量夹角
inline double QDT::angle_vectors(iGame::Vector3d v1, iGame::Vector3d v2)
{
	double a = v1 * v2 / (v1.Norm() * v2.Norm());
	if (a < -0.999999)a = -1.0;
	if (a > 0.999999)a = 1.0;
	return acos(a);
}

//获取下一个边界点
template <class T>
inline std::pair<igIndex, igIndex> QDT::getNexBvh(T* mesh, igIndex vh, igIndex eh)
{
	igIndex pvh = vh;
	igIndex peh = eh;
	while (true)
	{
		pvh = mesh->GetVertFromEdge(pvh, peh);
		auto nehs = mesh->GetVertNeighborEdges(pvh);
		for (int i = 0; i < nehs.Size; i++)
		{
			if (mesh->meshBeids.count(nehs[i]) && nehs[i] != peh)
			{
				peh = nehs[i];
				break;
			}
		}
		if (mesh->meshBvids.count(pvh) || pvh == vh)
			return std::make_pair(pvh, peh);
	}
	return std::make_pair(igIndex(-1), igIndex(-1));
}

//计算边界尺寸（平行于边界的方向）
template <class T>
inline double QDT::calcuBoundarySize(T* mesh, igIndex vh)
{
	std::vector<igIndex> ehs;
	auto nehs = mesh->GetVertNeighborEdges(vh);
	for (int i = 0; i < nehs.Size; i++)
		if (mesh->meshBeids.count(nehs[i]))
			ehs.push_back(nehs[i]);
	if (ehs.size() == 0)
		return -1;
	double sumL = 0;
	for (auto eh : ehs)
		sumL += (mesh->GetPoint(vh) - mesh->GetPoint(getNexBvh(mesh, vh, eh).first)).Norm();
	sumL /= ehs.size();
	return sumL;
}

//计算各向异性程度
template <class T>
inline double QDT::calcuAniValue(T* mesh, igIndex pvh, double inner_cons_th)
{
	if (inner_cons_th < 0)
		return 1.0;
	double ret = 0;
	int count = 0;
	auto nfhs = mesh->GetVertNeighborFaces(pvh);
	for (int i = 0; i < nfhs.Size; i++)
	{
		std::vector<iGame::Point> vs;
		std::vector<igIndex> vids(3);
		mesh->GetFaceVertIds(nfhs[i], vids.data());
		for (auto vh : vids)
			vs.push_back(mesh->GetPoint(vh));
		for (int j = 0; j < 3; j++)
			ret += abs(angle_vectors(vs[(j + 1) % 3] - vs[j], vs[(j + 2) % 3] - vs[j]) - PI / 3);
		count += 3;
	}
	ret /= 3;
	return min(1.0, ret / (4.0 * PI / 9)); //大概0.7为阈值
}

//生成尺寸场（各向同性）
void QDT::computeSizingFields(double inner_cons_th, double avl_size)
{
	std::cout << "sizing-Iso...\n";

	Eigen::VectorXd x_;
	Eigen::VectorXd b_;
	Eigen::SparseMatrix<double> a_;
	Eigen::SparseLU<Eigen::SparseMatrix<double> > solver_lu;
	//get constraint vertices
	std::unordered_set<igIndex> pbvhs;
	for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
	{
		if (!surfaceMesh->IsValidVert(vid) || !surfaceMesh->IsOnBoundaryVert(vid))
			continue;
		pbvhs.insert(vid);
	}
	//内部尺寸约束
	std::unordered_set<igIndex> pivhs;
	if (inner_cons_th >= 0)
	{
		for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
		{
			if (!surfaceMesh->IsValidVert(vid) || pbvhs.count(vid))
				continue;
			double var_ani = calcuAniValue(surfaceMesh, vid, inner_cons_th);
			if (var_ani < inner_cons_th)
				pivhs.insert(vid);
		}
	}
	// build linearSystem
	int n = 0;
	std::unordered_map<igIndex, int> vh2idx;
	for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
	{
		if (surfaceMesh->IsValidVert(vid))
			vh2idx[vid] = n++;
	}
	a_.resize(n, n);
	x_.resize(n);
	x_.fill(0.);
	b_.resize(n);
	b_.fill(0.);
	std::vector<Eigen::Triplet<double, size_t> > triplets;
	for (igIndex vid = 0; vid < n; vid++)
	{
		if (!surfaceMesh->IsValidVert(vid))
			continue;
		iGame::Point pv = surfaceMesh->GetPoint(vid);
		size_t rid = vh2idx[vid], cid = 0;
		double a = 0, b = 0;
		if (pbvhs.count(vid))
		{
			double r = calcuBoundarySize(surfaceMesh, vid);
			if (isnan(r) || r <= 0)
			{
				std::cout << "warn: boundary size is nan, replaced by average value.\n";
			}
			else
			{
				triplets.push_back({ rid,rid,1 });
				b_[rid] = r;
				continue;
			}
		}
		if (pivhs.count(vid))
		{
			a = 0;
			auto nvhs = surfaceMesh->GetVertNeighborVerts(vid);
			for (int i = 0; i < nvhs.Size; i++)
				a += (surfaceMesh->GetPoint(nvhs[i]) - pv).Norm();
			if (nvhs.Size != 0)
				a /= nvhs.Size;
			triplets.push_back({ rid,rid,1 });
			b_[rid] = a;
		}
		else
		{
			auto nvhs = surfaceMesh->GetVertNeighborVerts(vid);
			for (int i = 0; i < nvhs.Size; i++)
			{
				b = std::pow(1.0 / (surfaceMesh->GetPoint(nvhs[i]) - pv).Norm(), 2);
				cid = vh2idx[nvhs[i]];
				triplets.push_back({ rid,cid,-b });
				a += b;
			}
			triplets.push_back({ rid,rid,a });
		}
	}
	a_.setFromTriplets(triplets.begin(), triplets.end());
	//solve Ax=b
	solver_lu.analyzePattern(a_);
	solver_lu.factorize(a_);
	// 检查是否有解
	bool isok = false;
	if (solver_lu.info() == Eigen::Success)
	{
		// 有解，求解方程Ax=b
		x_ = solver_lu.solve(b_);
		// 检查解的有效性
		if (solver_lu.info() == Eigen::Success)
			isok = true;
		else
			isok = false;
	}
	// set sizing fields
	for (igIndex vid = 0; vid < n; vid++)
	{
		if (!surfaceMesh->IsValidVert(vid))
			continue;
		double r = x_[vh2idx[vid]];
		if (!isok || isnan(r))
			r = avl_size;
		sizingfields[vid] = { r,r,r,r };
	}
	for (auto& tf : tMesh.faces)
	{
		for (igIndex vid = 0; vid < tf.mesh->GetNumberOfPoints(); vid++)
		{
			if (tf.mesh->IsValidVert(vid))
				tf.sizings[vid] = sizingfields[tf.vidmaps[vid]];
		}
	}

	std::cout << "sizing-done...\n";
}

//生成尺寸场（各向异性）
void QDT::computeSizingFieldsAni(double inner_cons_th, double avl_size)
{
	std::cout << "sizing-Ani...\n";

	//计算边界尺寸（垂直于边界的方向的尺寸）
	std::function<double(iGame::iGamePolyMesh*, igIndex)> calcuBR =
		[&](iGame::iGamePolyMesh* mesh, igIndex vh)
		{
			//计算边界角度
			std::unordered_map<igIndex, double> bound_angs;
			for (igIndex vid = 0; vid < mesh->GetNumberOfPoints(); vid++)
			{
				if (!mesh->IsValidVert(vid) || !mesh->IsOnBoundaryVert(vid))
					continue;
				iGame::Point pv = mesh->GetPoint(vid), a, b;
				double sum_A = 0.0;
				auto nfhs = mesh->GetVertNeighborFaces(vid);
				for (int i = 0; i < nfhs.Size; i++)
				{
					std::vector<igIndex> vhs(3);
					mesh->GetFaceVertIds(nfhs[i], vhs.data());
					for (int j = 0; j < vhs.size(); j++)
					{
						if (vhs[j] == vid)
						{
							std::swap(vhs[0], vhs[j]);
							break;
						}
					}
					a = mesh->GetPoint(vhs[1]) - pv;
					b = mesh->GetPoint(vhs[2]) - pv;
					sum_A += angle_vectors(a, b);
				}
				bound_angs[vid] = sum_A;
			}

			//计算边界尺寸
			std::vector<igIndex> behs;
			auto nehs = mesh->GetVertNeighborEdges(vh);
			for (int i = 0; i < nehs.Size; i++)
				if (mesh->meshBeids.count(nehs[i]))
					behs.push_back(nehs[i]);
			if (behs.size() != 2)
				return 0.0;
			double r1 = 0, r2 = 0, theta1 = 0, theta2 = 0, ang = 0, d1 = 0, d2 = 0;
			//找上游终止结点
			igIndex pvh = vh;
			std::pair<igIndex, igIndex> ve1 = getNexBvh(mesh, vh, behs[0]), ve2;
			d1 = (mesh->GetPoint(pvh) - mesh->GetPoint(ve1.first)).Norm();
			while (true)
			{
				ve2 = getNexBvh(mesh, ve1.first, ve1.second);
				if (ve2.first == vh || ve2.first == -1) //边界是光滑的圆
					return -1.0;
				ang = bound_angs[ve1.first];
				if (ang <= 3.0 * PI / 4 || ang >= 4.0 * PI / 3)
				{
					if (ang <= PI / 4)
					{
						r1 = (mesh->GetPoint(pvh) - mesh->GetPoint(ve2.first)).Norm();
						theta1 = bound_angs[pvh] - angle_vectors(mesh->GetPoint(ve1.first) - mesh->GetPoint(pvh), mesh->GetPoint(ve2.first) - mesh->GetPoint(pvh));
					}
					if (ang >= 4.0 * PI / 3)
					{
						r1 = (mesh->GetPoint(ve1.first) - mesh->GetPoint(ve2.first)).Norm();
						theta1 = PI * 0.5;
					}
					else
					{
						r1 = (mesh->GetPoint(ve1.first) - mesh->GetPoint(ve2.first)).Norm();
						theta1 = ang;
					}
					break;
				}
				d1 += (mesh->GetPoint(ve1.first) - mesh->GetPoint(ve2.first)).Norm();
				pvh = ve1.first;
				ve1 = ve2;
			}
			//找下游终止结点
			pvh = vh;
			ve1 = getNexBvh(mesh, vh, behs[1]);
			d2 = (mesh->GetPoint(pvh) - mesh->GetPoint(ve1.first)).Norm();
			while (true)
			{
				ve2 = getNexBvh(mesh, ve1.first, ve1.second);
				if (ve2.first == vh || ve2.first == -1) //边界是光滑的圆
					return -1.0;
				ang = bound_angs[ve1.first];
				if (ang <= 3.0 * PI / 4 || ang >= 4.0 * PI / 3)
				{
					if (ang <= PI / 4)
					{
						r2 = (mesh->GetPoint(pvh) - mesh->GetPoint(ve2.first)).Norm();
						theta2 = bound_angs[pvh] - angle_vectors(mesh->GetPoint(ve1.first) - mesh->GetPoint(pvh), mesh->GetPoint(ve2.first) - mesh->GetPoint(pvh));
					}
					if (ang >= 4.0 * PI / 3)
					{
						r2 = (mesh->GetPoint(ve1.first) - mesh->GetPoint(ve2.first)).Norm();
						theta2 = PI * 0.5;
					}
					else
					{
						r2 = (mesh->GetPoint(ve1.first) - mesh->GetPoint(ve2.first)).Norm();
						theta2 = ang;
					}
					break;
				}
				d2 += (mesh->GetPoint(ve1.first) - mesh->GetPoint(ve2.first)).Norm();
				pvh = ve1.first;
				ve1 = ve2;
			}
			//根据距离加权
			theta1 = PI - theta1;
			Eigen::Vector3d dv1(r1 * cos(theta1), r1 * sin(theta1), 0), dv2(r2 * cos(theta2), r2 * sin(theta2), 0), dv;
			dv = (dv1 + (dv2 - dv1) * d1 / (d1 + d2));
			//return dv.norm();
			return (d2 * r1 + d1 * r2) / (d1 + d2);
		};

	//计算各向异性相关度向量
	std::function<std::array<double, 4>(iGame::TFace&, igIndex, igIndex)> calcuAF =
		[&](iGame::TFace& tface, igIndex vh1, igIndex vh2)
		{
			std::array<double, 4> af = { 0,0,0,0 };
			if ((tface.fields[vh1][0].Cross(tface.fields[vh2][0])).Norm() <= (tface.fields[vh1][0].Cross(tface.fields[vh2][1])).Norm())
			{
				//同向完全相关
				af[0] = 1;
				af[3] = 1;
				//正交方向的相关度根据背景网格的各向异性设置
				double a = 1 - (calcuAniValue(tface.mesh, vh1, inner_cons_th) + calcuAniValue(tface.mesh, vh2, inner_cons_th)) / 2;
				af[1] = a;
				af[2] = a;
			}
			else
			{
				//同向完全相关
				af[1] = 1;
				af[2] = 1;
				//正交方向的相关度根据背景网格的各向异性设置
				double a = 1 - (calcuAniValue(tface.mesh, vh1, inner_cons_th) + calcuAniValue(tface.mesh, vh2, inner_cons_th)) / 2;
				af[0] = a;
				af[3] = a;
			}
			return af;
		};

	//计算各向异性距离权
	std::function<std::array<double, 2>(iGame::TFace&, igIndex, igIndex)> calcuCF =
		[&](iGame::TFace& tface, igIndex vh1, igIndex vh2)
		{
			std::array<double, 2> ac = { 1,1 };
			//计算距离权
			iGame::Vector3d v1 = tface.fields[vh1][0];
			iGame::Vector3d v2 = tface.mesh->GetPoint(vh2) - tface.mesh->GetPoint(vh1);
			double ang = angle_vectors(v1, v2);
			ac[0] = max(abs(cos(ang)), abs(sin(ang)));
			v1 = tface.fields[vh1][1];
			ang = angle_vectors(v1, v2);
			ac[1] = max(abs(cos(ang)), abs(sin(ang)));
			return ac;
		};

	//计算各向异性尺寸场
	std::function<bool(iGame::TFace&)> calcuAniSizingFields =
		[&](iGame::TFace& tface)
		{
			//边界约束
			std::unordered_map<igIndex, std::vector<double>> boundaryR;
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
			{
				if (!tface.mesh->IsValidVert(vid) || !tface.mesh->IsOnBoundaryVert(vid))
					continue;
				iGame::Point pv = tface.mesh->GetPoint(vid);
				std::vector<igIndex> behs;
				auto nehs = tface.mesh->GetVertNeighborEdges(vid);
				for (int i = 0; i < nehs.Size; i++)
					if (tface.mesh->IsOnBoundaryEdge(nehs[i]))
						behs.push_back(nehs[i]);
				if (behs.size() != 2)
					continue;
				iGame::Point v1 = tface.mesh->GetPoint(tface.mesh->GetVertFromEdge(vid, behs[0]));
				iGame::Point v2 = tface.mesh->GetPoint(tface.mesh->GetVertFromEdge(vid, behs[1]));
				double ang = angle_vectors(v1 - pv, v2 - pv);
				if (ang <= 3.0 * PI / 4 || ang >= 4.0 * PI / 3) //跳过角点
					continue;
				double r = calcuBoundarySize(tface.mesh, vid);
				if (isnan(r) || r <= 0)
				{
					std::cout << "warn: boundary size is nan, replaced by average value.\n";
					continue;
				}
				v1 = v1 - pv;
				std::vector<double> br(2);
				if (angle_vectors(v1, tface.fields[vid][0]) < angle_vectors(v1, tface.fields[vid][1]))
				{
					br[0] = r;
					br[1] = calcuBR(tface.mesh, vid);
					if (br[1] < 0)
						continue;
				}
				else
				{
					br[0] = calcuBR(tface.mesh, vid);
					br[1] = r;
					if (br[0] < 0)
						continue;
				}
				boundaryR[vid] = br;
			}
			//若边界约束为空，则在边界处设置各向同性尺寸约束
			if (boundaryR.empty())
			{
				for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
				{
					if (!tface.mesh->IsValidVert(vid) || !tface.mesh->IsOnBoundaryVert(vid))
						continue;
					double r = calcuBoundarySize(tface.mesh, vid);
					if (isnan(r) || r <= 0)
						std::cout << "warn: boundary size is nan, replaced by average value.\n";
					else
						boundaryR[vid] = { r,r };
				}
			}
			//内部尺寸约束
			std::unordered_map<igIndex, std::vector<double>> innerCons;
			double max_r = 0, min_r = DBL_MAX;
			if (inner_cons_th >= 0)
			{
				for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
				{
					if (!tface.mesh->IsValidVert(vid) || tface.mesh->IsOnBoundaryVert(vid))
						continue;
					iGame::Point pv = tface.mesh->GetPoint(vid);
					double var_ani = calcuAniValue(tface.mesh, vid, inner_cons_th);
					if (var_ani > inner_cons_th)
						continue;
					var_ani = 0;
					auto nvhs = tface.mesh->GetVertNeighborVerts(vid);
					for (int i = 0; i < nvhs.Size; i++)
						var_ani += (tface.mesh->GetPoint(nvhs[i]) - pv).Norm();
					var_ani /= nvhs.Size;
					max_r = max(max_r, var_ani);
					min_r = min(min_r, var_ani);
					innerCons[vid] = { var_ani,var_ani };
				}
			}
			min_r = min_r + (max_r - min_r) * 0.7;
			for (auto& p : innerCons)
			{
				if (p.first >= min_r)
					boundaryR.insert(p);
			}

			int numV = 0;
			std::unordered_map<igIndex, int> vh2idx;
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
				if (tface.mesh->IsValidVert(vid))
					vh2idx[vid] = numV++;

			//求解尺寸场
			Eigen::VectorXd x_;
			Eigen::VectorXd b_;
			Eigen::SparseMatrix<double> a_;
			Eigen::SparseLU<Eigen::SparseMatrix<double> > solver_lu;
			//build A,b
			a_.resize(2 * numV, 2 * numV);
			x_.resize(2 * numV);
			x_.fill(0.);
			b_.resize(2 * numV);
			b_.fill(0.);
			std::vector<Eigen::Triplet<double, size_t> > triplets;
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
			{
				if (!tface.mesh->IsValidVert(vid))
					continue;
				size_t id1 = vh2idx[vid];
				if (boundaryR.count(vid))
				{
					triplets.push_back({ 2 * id1, 2 * id1, 1 });
					triplets.push_back({ 2 * id1 + 1, 2 * id1 + 1, 1 });
					b_[2 * id1] = boundaryR[vid][0];
					b_[2 * id1 + 1] = boundaryR[vid][1];
					continue;
				}
				iGame::Point pv = tface.mesh->GetPoint(vid);
				double sk1 = 0, sk2 = 0;
				auto nvhs = tface.mesh->GetVertNeighborVerts(vid);
				for (int i = 0; i < nvhs.Size; i++)
				{
					size_t id2 = vh2idx[nvhs[i]];
					std::array<double, 4> a = calcuAF(tface, vid, nvhs[i]);
					std::array<double, 2> c = calcuCF(tface, vid, nvhs[i]);
					double d = (pv - tface.mesh->GetPoint(nvhs[i])).Norm();
					double d1 = std::pow(d * c[0], 2), d2 = std::pow(d * c[1], 2);
					sk1 += (a[0] + a[1]) / d1;
					triplets.push_back({ 2 * id1, 2 * id2,  -a[0] / d1 });
					triplets.push_back({ 2 * id1, 2 * id2 + 1,  -a[1] / d1 });
					sk2 += (a[2] + a[3]) / d2;
					triplets.push_back({ 2 * id1 + 1, 2 * id2,  -a[2] / d2 });
					triplets.push_back({ 2 * id1 + 1, 2 * id2 + 1,  -a[3] / d2 });
				}
				triplets.push_back({ 2 * id1, 2 * id1, sk1 });
				triplets.push_back({ 2 * id1 + 1, 2 * id1 + 1, sk2 });
			}
			a_.setFromTriplets(triplets.begin(), triplets.end());
			//solve Ax=b
			solver_lu.analyzePattern(a_);
			solver_lu.factorize(a_);
			// 检查是否有解
			if (solver_lu.info() == Eigen::Success)
			{
				// 有解，求解方程Ax=b
				x_ = solver_lu.solve(b_);
				// 检查解的有效性
				if (solver_lu.info() != Eigen::Success)
					return false;
			}
			else {
				return false;
			}

			// set sizing fields
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
			{
				if (!tface.mesh->IsValidVert(vid))
					continue;
				size_t id = vh2idx[vid];
				double r1 = x_[2 * id + 1], r2 = x_[2 * id];
				if (isnan(r1))
					r1 = avl_size;
				if (isnan(r2))
					r2 = avl_size;;
				tface.sizings[vid] = { r1,r2,r1,r2 };
			}

			return true;
		};

	//各向同性尺寸场（备用）
	std::function<void(iGame::TFace&)> calcuIsoSizingFields =
		[&](iGame::TFace& tface)
		{
			std::cout << "sizing-Iso...\n";

			Eigen::VectorXd x_;
			Eigen::VectorXd b_;
			Eigen::SparseMatrix<double> a_;
			Eigen::SparseLU<Eigen::SparseMatrix<double> > solver_lu;
			//get constraint vertices
			std::unordered_set<igIndex> pbvhs;
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
			{
				if (!tface.mesh->IsValidVert(vid) || !tface.mesh->IsOnBoundaryVert(vid))
					continue;
				pbvhs.insert(vid);
			}
			//内部尺寸约束
			std::unordered_set<igIndex> pivhs;
			if (inner_cons_th >= 0)
			{
				for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
				{
					if (!tface.mesh->IsValidVert(vid) || pbvhs.count(vid))
						continue;
					double var_ani = calcuAniValue(tface.mesh, vid, inner_cons_th);
					if (var_ani < inner_cons_th)
						pivhs.insert(vid);
				}
			}

			// build linearSystem
			int n = 0;
			std::unordered_map<igIndex, int> vh2idx;
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
				if (tface.mesh->IsValidVert(vid))
					vh2idx[vid] = n++;
			a_.resize(n, n);
			x_.resize(n);
			x_.fill(0.);
			b_.resize(n);
			b_.fill(0.);
			std::vector<Eigen::Triplet<double, size_t> > triplets;
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
			{
				if (!tface.mesh->IsValidVert(vid))
					continue;
				iGame::Point pv = tface.mesh->GetPoint(vid);
				size_t rid = vh2idx[vid], cid = 0;
				double a = 0, b = 0;
				if (pbvhs.count(vid))
				{
					double r = calcuBoundarySize(tface.mesh, vid);
					if (isnan(r) || r <= 0)
					{
						std::cout << "warn: boundary size is nan, replaced by average value.\n";
					}
					else
					{
						triplets.push_back({ rid,rid,1 });
						b_[rid] = r;
						continue;
					}
				}
				if (pivhs.count(vid))
				{
					a = 0;
					auto nvhs = tface.mesh->GetVertNeighborVerts(vid);
					for (int i = 0; i < nvhs.Size; i++)
						a += (tface.mesh->GetPoint(nvhs[i]) - pv).Norm();
					if (nvhs.Size != 0)
						a /= nvhs.Size;
					triplets.push_back({ rid,rid,1 });
					b_[rid] = a;
				}
				else
				{
					auto nvhs = tface.mesh->GetVertNeighborVerts(vid);
					for (int i = 0; i < nvhs.Size; i++)
					{
						b = std::pow(1.0 / (tface.mesh->GetPoint(nvhs[i]) - pv).Norm(), 2);
						cid = vh2idx[nvhs[i]];
						triplets.push_back({ rid,cid,-b });
						a += b;
					}
					triplets.push_back({ rid,rid,a });
				}
			}
			a_.setFromTriplets(triplets.begin(), triplets.end());
			//solve Ax=b
			solver_lu.analyzePattern(a_);
			solver_lu.factorize(a_);

			// 检查是否有解
			bool isok = false;
			if (solver_lu.info() == Eigen::Success)
			{
				// 有解，求解方程Ax=b
				x_ = solver_lu.solve(b_);
				// 检查解的有效性
				if (solver_lu.info() == Eigen::Success)
					isok = true;
				else
					isok = false;
			}
			// set sizing fields
			for (igIndex vid = 0; vid < tface.mesh->GetNumberOfPoints(); vid++)
			{
				if (!tface.mesh->IsValidVert(vid))
					continue;
				double r = x_[vh2idx[vid]];
				if (!isok || isnan(r))
					r = avl_size;
				tface.sizings[vid] = { r,r,r,r };
			}
		};

	//分区并行求解尺寸场
	int _numf = tMesh.faces.size();
	auto _map = [&](const tbb::blocked_range<uint32_t>& range) {
		for (uint32_t i = range.begin(); i < range.end(); ++i) {
			//for (uint32_t i = 0; i < _numf; ++i) {
			std::cout << "proccessing face: " << i + 1 << "/" << _numf << "\n";
			if (!calcuAniSizingFields(tMesh.faces[i]))
			{
				std::cout << "failed to sizingAni, re-sizing-iso: " << i + 1 << "/" << _numf << "\n";
				calcuIsoSizingFields(tMesh.faces[i]);
			}
			std::cout << "done, face: " << i + 1 << "/" << _numf << "\n";
		}
		};
	tbb::parallel_for(tbb::blocked_range<uint32_t>(0, _numf), _map);

	/*int id = 13;
	std::cout << "proccessing face: " << id + 1 << "/" << _numf << "\n";
	calcuAniSizingFields(tMesh.faces[id]);
	std::cout << "done, face: " << id + 1 << "/" << _numf << "\n";*/

	// set sizing fields
	for (auto& tf : tMesh.faces)
	{
		for (igIndex vid = 0; vid < tf.mesh->GetNumberOfPoints(); vid++)
		{
			if (tf.mesh->IsValidVert(vid))
				sizingfields[tf.vidmaps[vid]] = tf.sizings[vid];
		}
	}

	std::cout << "sizing-done...\n";

}

//生成尺寸场（固定值）
void QDT::computeSizingFieldsConstant(double avl_size)
{
	std::cout << "sizing-Constant...\n";

	// set sizing fields
	for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
	{
		if (surfaceMesh->IsValidVert(vid))
			sizingfields[vid] = { avl_size,avl_size,avl_size,avl_size };
	}
	for (auto& tf : tMesh.faces)
		for (igIndex vid = 0; vid < tf.mesh->GetNumberOfPoints(); vid++)
			if (tf.mesh->IsValidVert(vid))
				tf.sizings[vid] = sizingfields[tf.vidmaps[vid]];

	std::cout << "sizing-done...\n";
}

//生成四边形占优网格（二分图法）
void QDT::genStructuralDominanceMeshBIP(bool asy_ani, int smooth_iter, double smooth_step, double max_angle, double min_angle, double para_collision, double para_axis, double para_point, double para_edge, double para_innerTri)
{
	std::cout << "BIP - generating structural dominance mesh......\n";
	clock_t time1 = clock();

	//生成四边形占优网格
	std::function<void(iGame::TFace&, std::unordered_map<igIndex, int>&, int)> gen_quad_domain_via_patch =
		[&](iGame::TFace& face, std::unordered_map<igIndex, int>& bipartites, int pid)
		{
			std::cout << "pid|" << pid << " faces size: " << face.mesh->GetNumberOfFaces() << "\n";
			QuadDomainGeneratorBipartite* qdg = new QuadDomainGeneratorBipartite();
			qdg->initial(pid, face.mesh, face.fields, face.sizings, asy_ani, smooth_iter, smooth_step, max_angle, min_angle, para_collision, para_axis, para_point, para_edge, para_innerTri);
			qdg->run();
			face.mesh = qdg->getMesh();
			face.mesh->TagOrientAllFace();
			bipartites = qdg->getBipartites();
			delete qdg;
		};

	//分区并行生成网格
	std::vector<std::unordered_map<igIndex, int>> bips(tMesh.faces.size());
	int _numf = tMesh.faces.size();
	//int sl = 2, sr = 3;
	auto _map = [&](const tbb::blocked_range<uint32_t>& range) {
		for (uint32_t i = range.begin(); i < range.end(); ++i) {
			//for (uint32_t i = sl; i < sr; ++i) {
			std::cout << "proccessing face: " << i + 1 << "/" << _numf << "\n";
			gen_quad_domain_via_patch(tMesh.faces[i], bips[i], i);
			std::cout << "done, face: " << i + 1 << "/" << _numf << "\n";
		}
		};
	tbb::parallel_for(tbb::blocked_range<uint32_t>(0, _numf), _map);

	/*int tid = 13;
	gen_quad_domain_via_patch(tMesh.faces[tid], bips[tid], tid);
	tms[tid] = tMesh.faces[tid].mesh;*/

	//最终的网格
	quadMesh = iGame::iGamePolyMesh::New();
	quadMesh->initialEmptyMesh();
	std::unordered_map<iGame::Point, igIndex> added_vhs;
	for (int i = 0; i < tMesh.faces.size(); i++)
		//for (uint32_t i = sl; i < sr; ++i)
	{
		for (igIndex fid = 0; fid < tMesh.faces[i].mesh->GetNumberOfFaces(); fid++)
		{
			if (!tMesh.faces[i].mesh->IsValidFace(fid))
				continue;
			auto mesh = tMesh.faces[i].mesh;
			std::vector<igIndex> tvhs(mesh->GetFace(fid).GetVertNum());
			mesh->GetFaceVertIds(fid, tvhs.data());
			if (mesh->FvidIsReverse[fid]) {
				std::reverse(tvhs.begin(), tvhs.end());
				std::cout << "666666666" << std::endl;
			}
			std::vector<igIndex> qvhs;
			for (auto p : tvhs)
			{
				iGame::Point pv = mesh->GetPoint(p);
				igIndex new_vh;
				if (added_vhs.count(pv))
					new_vh = added_vhs[pv];
				else
				{
					new_vh = quadMesh->AddVertex(pv);
					if (bips[i].find(p) != bips[i].end())
						verticeBipTypes[new_vh] = bips[i][p];
					added_vhs[pv] = new_vh;
				}
				qvhs.push_back(new_vh);
			}
			if (qvhs.size() >= 3)
			{
				igIndex _fh = quadMesh->AddFace(qvhs.data(), qvhs.size());
				quadMesh->setFaceD(_fh, i);
			}
		}
	}
	quadMesh->RequestCellStatus();
	quadMesh->InitMeshBoundarySet();

	clock_t time2 = clock();

	//统计四边形网格数量
	int nq = 0, nt = 0;
	for (igIndex i = 0; i < quadMesh->GetNumberOfFaces(); i++)
	{
		if (!quadMesh->IsValidFace(i))
			continue;
		if (quadMesh->GetFace(i).GetVertNum() == 3)
			nt++;
		else
			nq++;
	}
	std::cout << "num_quad_face: " << nq << "\n";
	std::cout << "num_tri_face: " << nt << "\n";
	std::cout << "The proportion of the quadrilateral grid is " << nq * 1.0 / (nq + nt) << "\n";
	std::cout << "succeed. totally cost time: " << time2 - time1 << " ms" << std::endl;
	std::cout << "Speed(faces/s): " << 1000.0 * (nq + nt) / (time2 - time1) << " f/s" << std::endl;

	//计算雅可比
	std::function<double(igIndex)> getfaceJacobian = [&](igIndex fh) {
		std::vector<igIndex> vex(4);
		quadMesh->GetFaceVertIds(fh, vex.data());
		std::vector<iGame::Vector3d> v(4);
		for (int i = 0; i < 4; i++) {
			v[i] = quadMesh->GetPoint(vex[i]);
		}
		iGame::Vector3d x_1 = (v[1] - v[0]) + (v[2] - v[3]);
		iGame::Vector3d x_2 = (v[2] - v[1]) + (v[3] - v[0]);
		iGame::Vector3d n_c = CrossProduct(x_1, x_2).Normalized();
		std::vector<double> alpha(4);
		alpha[0] = DotProduct(n_c, CrossProduct(v[0] - v[3], v[1] - v[0]).Normalized());
		alpha[1] = DotProduct(n_c, CrossProduct(v[1] - v[0], v[2] - v[1]).Normalized());
		alpha[2] = DotProduct(n_c, CrossProduct(v[2] - v[1], v[3] - v[2]).Normalized());
		alpha[3] = DotProduct(n_c, CrossProduct(v[3] - v[2], v[0] - v[3]).Normalized());
		return *std::min_element(alpha.begin(), alpha.end());
	};
	//计算角度偏差
	std::function<double(igIndex)> getAD = [&](igIndex fh) {
		std::vector<igIndex> vex(4);
		quadMesh->GetFaceVertIds(fh, vex.data());
		std::vector<iGame::Vector3d> v(4);
		for (int i = 0; i < 4; i++) {
			v[i] = quadMesh->GetPoint(vex[i]);
		}
		double angle = 0.0;
		for (auto i = 0; i < 4; i++) {
			double ag = angle_vectors(v[(i+1)%4]-v[i], v[(i + 3) % 4] - v[i]);
			double cha = abs(ag - 0.5 * PI);
			cha = cha * 180.0 / PI;
			angle =angle+cha*cha;
		}
		return angle;
	};

	////计算平均边长
	//double avgedge = 0.0;
	//int egdenum=0;
	//for (igIndex i = 0; i < quadMesh->GetNumberOfEdges(); i++) {
	//	if (!quadMesh->IsValidEdge(i))
	//		continue;
	//	egdenum++;
	//	std::vector<igIndex> evhs(2);
	//	surfaceMesh->GetEdgeVertIds(i, evhs.data());
	//	igIndex v1 = evhs[0];
	//	igIndex v2 = evhs[1];
	//	double len = (surfaceMesh->GetPoint(v1) - surfaceMesh->GetPoint(v2)).Norm();
	//	avgedge = avgedge + len;
	//}
	//avgedge = avgedge / egdenum;
	////计算边长偏差
	//std::function<double(igIndex)> getED = [&](igIndex eh) {
	//	std::vector<igIndex> evhs(2);
	//	surfaceMesh->GetEdgeVertIds(eh, evhs.data());
	//	igIndex v1 = evhs[0];
	//	igIndex v2 = evhs[1];
	//	double len = (surfaceMesh->GetPoint(v1) - surfaceMesh->GetPoint(v2)).Norm();
	//	double cha_2 = (len - avgedge)* (len - avgedge);
	//	return cha_2;
	//};
	
	//每个四边形的面积
	std::function<double(igIndex)> getAREA = [&](igIndex fh) {
		std::vector<igIndex> vex(4);
		quadMesh->GetFaceVertIds(fh, vex.data());
		std::vector<iGame::Vector3d> v(4);
		for (int i = 0; i < 4; i++) {
			v[i] = quadMesh->GetPoint(vex[i]);
		}
		double area = CrossProduct(v[0] - v[1], v[2] - v[1]).Norm() / 2.0 + CrossProduct(v[0] - v[3], v[2] - v[3]).Norm() / 2.0;
		return area;
	};
	//计算每个四边形的面积，以及平均面积
	double avgarea = 0;
	int quadnum = 0;
	std::unordered_map<igIndex, double> qarea;
	for (igIndex fid = 0; fid < quadMesh->GetNumberOfFaces(); fid++) {
		if (!quadMesh->IsValidFace(fid) || quadMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		double a = getAREA(fid);
		qarea.insert({ fid,a });
		avgarea += a;
		quadnum++;
	}
	avgarea = avgarea / quadnum;
	//计算面积偏差
	std::function<double(igIndex)> getAREAD = [&](igIndex fh) {
		return (qarea[fh] - avgarea) * (qarea[fh] - avgarea);
	};

	//计算四边形平均雅可比，角度偏差,面积偏差
	int fnum1 = quadMesh->GetNumberOfFaces();
	int qnum = 0;
	double Jacobian = 0.0;
	double sumangle = 0.0;
	double sumaread = 0.0;
	for (igIndex fid = 0; fid < fnum1; fid++) {
		if (!quadMesh->IsValidFace(fid) || quadMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		qnum++;
		double j = getfaceJacobian(fid);
		double a = getAD(fid);
		double aread = getAREAD(fid);
		if (j > 1) j = 1;
		Jacobian += j;
		sumangle += a;
		sumaread += aread;
	}
	std::cout << "ASJ:" <<Jacobian / qnum << std::endl;
	std::cout << "AD:" << std::sqrt(sumangle / (qnum*4)) << std::endl;
	std::cout << "AREAD:" << std::sqrt(sumaread / qnum)/ avgarea << std::endl;

	////计算四边形的边长偏差
	//double sumedgedis = 0.0;
	//for (igIndex i = 0; i < quadMesh->GetNumberOfEdges(); i++) {
	//	if (!quadMesh->IsValidEdge(i))
	//		continue;
	//	sumedgedis += getED(i);
	//}
	//std::cout << "ED:" << std::sqrt(sumedgedis / egdenum)/ avgedge << std::endl;
	
	//计算网格的顶点数，奇异点
	int sumVer = 0;
	int singularPoint = 0;
	for (igIndex i = 0; i < quadMesh->GetNumberOfPoints(); i++) {
		if (!quadMesh->IsValidVert(i))
			continue;
		sumVer++;
		int num =quadMesh->GetVertNeighborEdges(i).Size;
		if (quadMesh->IsOnBoundaryVert(i) == true) {
			if (num != 3) singularPoint++;
		}
		else {
			if (num != 4) singularPoint++;
		}
	}
	std::cout << "num_point:" << sumVer << std::endl;
	std::cout << "Singular_Point:" << singularPoint << std::endl;
}

//生成四边形占优网格（前沿推进法）
void QDT::genStructuralDominanceMeshADF(int tri_layer, int smooth_iter, double smooth_step, double max_angle, double min_angle, double para_axis, double para_point, double para_edge, double para_innerTri)
{
	std::cout << "ADF - generating structural dominance mesh......\n";
	clock_t time1 = clock();

	//生成四边形占优网格
	std::function<void(iGame::TFace&, int)> gen_quad_domain_via_patch =
		[&](iGame::TFace& face, int pid)
		{
			std::cout << "pid|" << pid << " faces size: " << face.mesh->GetNumberOfFaces() << "\n";
			QuadDomainGeneratorAdFront* qdg = new QuadDomainGeneratorAdFront();
			qdg->initial(pid, face.mesh, face.fields, face.sizings, tri_layer, smooth_iter, smooth_step, max_angle, min_angle, para_axis, para_point, para_edge, para_innerTri);
			qdg->run();
			face.mesh = qdg->getMesh();
			delete qdg;
		};

	//分区并行生成网格
	int _numf = tMesh.faces.size();
	//int sl = 2, sr = 3;
	auto _map = [&](const tbb::blocked_range<uint32_t>& range) {
		for (uint32_t i = range.begin(); i < range.end(); ++i) {
			//for (uint32_t i = sl; i < sr; ++i) {
			std::cout << "proccessing face: " << i + 1 << "/" << _numf << "\n";
			gen_quad_domain_via_patch(tMesh.faces[i], i);
			std::cout << "done, face: " << i + 1 << "/" << _numf << "\n";
		}
		};
	tbb::parallel_for(tbb::blocked_range<uint32_t>(0, _numf), _map);

	//最终的网格
	quadMesh = iGame::iGamePolyMesh::New();
	quadMesh->initialEmptyMesh();
	for (int i = 0; i < tMesh.faces.size(); i++)
		//for (uint32_t i = sl; i < sr; ++i)
	{
		std::unordered_map<iGame::Point, igIndex> added_vhs;
		for (igIndex fid = 0; fid < tMesh.faces[i].mesh->GetNumberOfFaces(); fid++)
		{
			if (!tMesh.faces[i].mesh->IsValidFace(fid))
				continue;
			std::vector<igIndex> tvhs(tMesh.faces[i].mesh->GetFace(fid).GetVertNum());
			tMesh.faces[i].mesh->GetFaceVertIds(fid, tvhs.data());
			std::vector<igIndex> qvhs;
			for (auto p : tvhs)
			{
				iGame::Point pv = tMesh.faces[i].mesh->GetPoint(p);
				igIndex new_vh;
				if (added_vhs.count(pv))
					new_vh = added_vhs[pv];
				else
				{
					new_vh = quadMesh->AddVertex(pv);
					added_vhs[pv] = new_vh;
				}
				qvhs.push_back(new_vh);
			}
			if (qvhs.size() >= 3)
			{
				igIndex _fh = quadMesh->AddFace(qvhs.data(), qvhs.size());
				quadMesh->setFaceD(_fh, i);
			}
		}
	}
	quadMesh->RequestCellStatus();
	quadMesh->InitMeshBoundarySet();

	clock_t time2 = clock();

	//统计四边形网格数量
	int nq = 0, nt = 0;
	for (igIndex i = 0; i < quadMesh->GetNumberOfFaces(); i++)
	{
		if (!quadMesh->IsValidFace(i))
			continue;
		if (quadMesh->GetFace(i).GetVertNum() == 3)
			nt++;
		else
			nq++;
	}
	std::cout << "num_quad_face: " << nq << "\n";
	std::cout << "num_tri_face: " << nt << "\n";
	std::cout << "The proportion of the quadrilateral grid is " << nq * 1.0 / (nq + nt) << "\n";
	std::cout << "succeed. totally cost time: " << time2 - time1 << " ms" << std::endl;
	std::cout << "Speed(faces/s): " << 1000.0 * (nq + nt) / (time2 - time1) << " f/s" << std::endl;
}

void QDT::saveQuadMesh()
{
	//write Obj

	std::string _OutputFile = "C:\\igame\\sbx\\model3\\mesh_qd.obj";
	std::cout << "saving quad-domain mesh to " << _OutputFile << "...\n";

	std::ofstream outputfile(_OutputFile, std::ios::out);
	std::vector<std::vector<int>> faces;
	std::vector<Eigen::Vector3d> vertexs;
	std::unordered_map<igIndex, int> vh2idx;
	for (igIndex fid = 0; fid < quadMesh->GetNumberOfFaces(); fid++)
	{
		if (!quadMesh->IsValidFace(fid))
			continue;
		std::vector<int> vex;
		std::vector<igIndex> vids(quadMesh->GetFace(fid).GetVertNum());
		quadMesh->GetFaceVertIds(fid, vids.data());
		for (int i = 0; i < vids.size(); i++)
		{
			if (!vh2idx.count(vids[i]))
			{
				vh2idx[vids[i]] = vertexs.size();
				iGame::Point v = quadMesh->GetPoint(vids[i]);
				vertexs.push_back({ v[0],v[1],v[2] });
			}
			vex.push_back(vh2idx[vids[i]]);
		}
		faces.push_back(vex);
	}
	for (auto& v : vertexs)
		outputfile << "v " << v[0] << " " << v[1] << " " << v[2] << std::endl;
	for (auto& f : faces)
	{
		outputfile << "f";
		for (int i = 0; i < f.size(); i++)
			outputfile << " " << f[i] + 1;
		outputfile << std::endl;
	}

	outputfile.close();

	std::cout << "done.\n";
}
void QDT::savetrimeshandfieldandfeature() {
	//write Obj
	std::vector<std::vector<iGame::Vector3d>> fields;//点标架
	std::vector<int> featurev;//初始队列点
	std::vector<std::pair<int, int>> featureedge;//约束边

	std::string _OutputFile = "C:\\igame\\sbx\\model3\\mesh_tri.obj";
	std::cout << "saving tri mesh to " << _OutputFile << "...\n";

	std::ofstream outputfile(_OutputFile, std::ios::out);
	std::vector<std::vector<int>> faces;
	std::vector<Eigen::Vector3d> vertexs;
	std::unordered_map<igIndex, int> vh2idx;
	for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
	{
		if (!surfaceMesh->IsValidFace(fid))
			continue;
		std::vector<int> vex;
		std::vector<igIndex> vids(surfaceMesh->GetFace(fid).GetVertNum());
		surfaceMesh->GetFaceVertIds(fid, vids.data());
		for (int i = 0; i < vids.size(); i++)
		{
			if (!vh2idx.count(vids[i]))
			{
				vh2idx[vids[i]] = vertexs.size();
				fields.push_back(v_crossfields[vids[i]]);//新点的点标架
				if (surfaceMesh->meshBvids.count(vids[i])) featurev.push_back(vh2idx[vids[i]]);
				iGame::Point v = surfaceMesh->GetPoint(vids[i]);
				vertexs.push_back({ v[0],v[1],v[2] });
			}
			vex.push_back(vh2idx[vids[i]]);
		}
		faces.push_back(vex);
		for (int j = 0; j < vids.size(); j++)
		{
			igIndex eh = surfaceMesh->GetEdgeId(vids[j], vids[(j + 1) % vids.size()]);
			if (eh >= 0 && surfaceMesh->meshBeids.count(eh)) {
				std::pair<int, int> new_pair = { vh2idx[vids[j]], vh2idx[vids[(j + 1) % vids.size()]] };
				if(std::find_if(featureedge.begin(), featureedge.end(),
					[&](const std::pair<int, int>& p) { return p == new_pair || (p.first == new_pair.second && p.second == new_pair.first); })
					== featureedge.end())
					featureedge.push_back(new_pair);
			}
		}
	}
	for (auto& v : vertexs)
		outputfile << "v " << v[0] << " " << v[1] << " " << v[2] << std::endl;
	for (auto& f : faces)
	{
		outputfile << "f";
		for (int i = 0; i < f.size(); i++)
			outputfile << " " << f[i] + 1;
		outputfile << std::endl;
	}

	outputfile.close();

	std::cout << "done.\n";

	std::string file_name = "C:\\igame\\sbx\\model3\\mesh_tri_rosy.txt";
	FILE* fp = fopen(file_name.c_str(), "w");
	fprintf(fp, "%zu\n", fields.size());
	for (auto x : fields) {
		for (const auto& vec : x) {
			fprintf(fp, "%lf %lf %lf\n", vec[0], vec[1], vec[2]);
		}
	}
	fclose(fp);

	std::string file_name2 = "C:\\igame\\sbx\\model3\\mesh_tri_feature.txt";
	FILE* fp2 = fopen(file_name2.c_str(), "w");
	fprintf(fp2, "%zu\n", featurev.size());
	for (auto x : featurev) {
		fprintf(fp2, "%d\n",x);
	}
	fprintf(fp2, "%zu\n", featureedge.size());
	for (auto [x,y] : featureedge) {
		fprintf(fp2, "%d %d\n", x,y);
	}
	fclose(fp2);
}

void QDT::savetri2meshandBipTypes() {

	std::unordered_map<igIndex, int> vBT;//二分标记类型

	std::string _OutputFile = "C:\\igame\\sbx\\model3\\mesh_tri2.obj";
	std::cout << "saving tri2 mesh to " << _OutputFile << "...\n";

	std::ofstream outputfile(_OutputFile, std::ios::out);
	std::vector<std::vector<int>> faces;
	std::vector<Eigen::Vector3d> vertexs;
	std::unordered_map<igIndex, int> vh2idx;
	for (igIndex fid = 0; fid < quadMesh->GetNumberOfFaces(); fid++)
	{
		if (!quadMesh->IsValidFace(fid))
			continue;
		std::vector<int> vex;
		std::vector<igIndex> vids(quadMesh->GetFace(fid).GetVertNum());
		quadMesh->GetFaceVertIds(fid, vids.data());
		for (int i = 0; i < vids.size(); i++)
		{
			if (!vh2idx.count(vids[i]))
			{
				vh2idx[vids[i]] = vertexs.size();
				if (verticeBipTypes.count(vids[i])) {
					vBT[vh2idx[vids[i]]] = verticeBipTypes[vids[i]];
				}
				iGame::Point v = quadMesh->GetPoint(vids[i]);
				vertexs.push_back({ v[0],v[1],v[2] });
			}
			vex.push_back(vh2idx[vids[i]]);
		}
		faces.push_back(vex);
	}
	for (auto& v : vertexs)
		outputfile << "v " << v[0] << " " << v[1] << " " << v[2] << std::endl;
	for (auto& f : faces)
	{
		outputfile << "f";
		for (int i = 0; i < f.size(); i++)
			outputfile << " " << f[i] + 1;
		outputfile << std::endl;
	}

	outputfile.close();

	std::cout << "done.\n";

	std::string file_name = "C:\\igame\\sbx\\model3\\mesh_tri2_type.txt";
	FILE* fp = fopen(file_name.c_str(), "w");
	fprintf(fp, "%zu\n", vBT.size());
	for (auto x : vBT) {
		fprintf(fp, "%d %d\n", x.first,x.second);
	}
	fclose(fp);
}

void QDT::savetri3meshandBipTypes() {
	std::unordered_map<igIndex, int> vBT;//二分标记类型

	std::string _OutputFile = "C:\\igame\\sbx\\model3\\mesh_tri3.obj";
	std::cout << "saving tri3 mesh to " << _OutputFile << "...\n";

	std::ofstream outputfile(_OutputFile, std::ios::out);
	std::vector<std::vector<int>> faces;
	std::vector<Eigen::Vector3d> vertexs;
	std::unordered_map<igIndex, int> vh2idx;
	for (igIndex fid = 0; fid < quadMesh->GetNumberOfFaces(); fid++)
	{
		if (!quadMesh->IsValidFace(fid))
			continue;
		std::vector<int> vex;
		std::vector<igIndex> vids(quadMesh->GetFace(fid).GetVertNum());
		quadMesh->GetFaceVertIds(fid, vids.data());
		for (int i = 0; i < vids.size(); i++)
		{
			if (!vh2idx.count(vids[i]))
			{
				vh2idx[vids[i]] = vertexs.size();
				if (verticeBipTypes.count(vids[i])) {
					vBT[vh2idx[vids[i]]] = verticeBipTypes[vids[i]];
				}
				iGame::Point v = quadMesh->GetPoint(vids[i]);
				vertexs.push_back({ v[0],v[1],v[2] });
			}
			vex.push_back(vh2idx[vids[i]]);
		}
		faces.push_back(vex);
	}
	for (auto& v : vertexs)
		outputfile << "v " << v[0] << " " << v[1] << " " << v[2] << std::endl;
	for (auto& f : faces)
	{
		outputfile << "f";
		for (int i = 0; i < f.size(); i++)
			outputfile << " " << f[i] + 1;
		outputfile << std::endl;
	}

	outputfile.close();

	std::cout << "done.\n";

	std::string file_name = "C:\\igame\\sbx\\model3\\mesh_tri3_type.txt";
	FILE* fp = fopen(file_name.c_str(), "w");
	fprintf(fp, "%zu\n", vBT.size());
	for (auto x : vBT) {
		fprintf(fp, "%d %d\n", x.first, x.second);
	}
	fclose(fp);
}

void QDT::savequadmeshandBipTypes() {
	std::unordered_map<igIndex, int> vBT;//二分标记类型

	std::string _OutputFile = "C:\\igame\\sbx\\model3\\mesh_quad.obj";
	std::cout << "saving quad mesh to " << _OutputFile << "...\n";

	std::ofstream outputfile(_OutputFile, std::ios::out);
	std::vector<std::vector<int>> faces;
	std::vector<Eigen::Vector3d> vertexs;
	std::unordered_map<igIndex, int> vh2idx;
	for (igIndex fid = 0; fid < quadMesh->GetNumberOfFaces(); fid++)
	{
		if (!quadMesh->IsValidFace(fid))
			continue;
		std::vector<int> vex;
		std::vector<igIndex> vids(quadMesh->GetFace(fid).GetVertNum());
		quadMesh->GetFaceVertIds(fid, vids.data());
		for (int i = 0; i < vids.size(); i++)
		{
			if (!vh2idx.count(vids[i]))
			{
				vh2idx[vids[i]] = vertexs.size();
				if (verticeBipTypes.count(vids[i])) {
					vBT[vh2idx[vids[i]]] = verticeBipTypes[vids[i]];
				}
				iGame::Point v = quadMesh->GetPoint(vids[i]);
				vertexs.push_back({ v[0],v[1],v[2] });
			}
			vex.push_back(vh2idx[vids[i]]);
		}
		faces.push_back(vex);
	}
	for (auto& v : vertexs)
		outputfile << "v " << v[0] << " " << v[1] << " " << v[2] << std::endl;
	for (auto& f : faces)
	{
		outputfile << "f";
		for (int i = 0; i < f.size(); i++)
			outputfile << " " << f[i] + 1;
		outputfile << std::endl;
	}

	outputfile.close();

	std::cout << "done.\n";

	std::string file_name = "C:\\igame\\sbx\\model3\\mesh_quad_type.txt";
	FILE* fp = fopen(file_name.c_str(), "w");
	fprintf(fp, "%zu\n", vBT.size());
	for (auto x : vBT) {
		fprintf(fp, "%d %d\n", x.first, x.second);
	}
	fclose(fp);
}

void QDT::savevfield() {
	std::string file_name = "C:\\igame\\sbx\\model3\\mesh_tri_vfield.txt";
	FILE* fp = fopen(file_name.c_str(), "w");
	fprintf(fp, "%zu\n", v_crossfields.size());
	for (auto x : v_crossfields) {
		for (const auto& vec : x.second) {
			fprintf(fp, "%d %lf %lf %lf\n", x.first,vec[0], vec[1], vec[2]);
		}
	}
	fclose(fp);
}
void QDT::loadvfield(){
	//read field
	std::unordered_map<igIndex, std::vector<iGame::Vector3d>> vfields;//点标架
	std::string file_name = "C:\\igame\\sbx\\model3\\mesh_tri_vfield.txt";
	FILE* f = fopen(file_name.c_str(), "rt");
	if (!f) return;
	int num;
	fscanf(f, "%d\n", &num);
	for (int i = 0; i < num * 4; i++)
	{
		int id;
		double dirX, dirY, dirZ;
		fscanf(f, "%d %lf %lf %lf\n", &id,&dirX, &dirY, &dirZ);
		igIndex x = id;
		vfields[x].push_back({ dirX, dirY, dirZ }); //每个标架读入4个方向
	}
	v_crossfields.clear();
	v_crossfields = vfields;
	fclose(f);
}