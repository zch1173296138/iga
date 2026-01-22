#include "qdgenerator_adf.h"
#include <gmsh/include/gmsh.h>
#include <tbb/tbb.h>
#include <Eigen/Dense>

QuadDomainGeneratorAdFront::QuadDomainGeneratorAdFront()
{
	tmesh = nullptr;
	qmesh = nullptr;
	smooth_iter = 10;
	smooth_step = 0.1;
	max_angle = 0.833 * PI;
	min_angle = 1.0 * PI / 6;
	tri_layer = 1;
	para_axis = 1e-8;
	para_point = 0.05;
	para_edge = 0.05;
	para_innerTri = 1e-4;
	pid = 0;
	num_kl = 0;
	abtree = nullptr;
}

QuadDomainGeneratorAdFront::~QuadDomainGeneratorAdFront()
{
	if (abtree != nullptr)
		delete abtree;
}

//初始化
void QuadDomainGeneratorAdFront::initial(int _pid, iGame::iGamePolyMesh* _tmesh,
	std::unordered_map<igIndex, std::vector<iGame::Vector3d>>& _fields,
	std::unordered_map<igIndex, std::vector<double>>& _sizings,
	int _tri_layer,
	int _smooth_iter, double _smooth_step,
	double _max_angle, double _min_angle,
	double _para_axis,
	double _para_point,
	double _para_edge,
	double _para_innerTri)
{
	pid = _pid;
	tmesh = _tmesh;
	fields = _fields;
	sizings = _sizings;
	tri_layer = _tri_layer;
	smooth_iter = _smooth_iter;
	smooth_step = _smooth_step;
	max_angle = _max_angle;
	min_angle = _min_angle;
	para_axis = _para_axis;
	para_point = _para_point;
	para_edge = _para_edge;
	para_innerTri = _para_innerTri;

	//初始化空的结果网格
	qmesh = iGame::iGamePolyMesh::New();
	qmesh->initialEmptyMesh();
	qmesh->RequestCellStatus();
	qmesh->InitMeshBoundarySet();

	//初始化边界表
	bound_ehs.resize(0);
	for (int eid = 0; eid < tmesh->GetNumberOfEdges(); eid++)
	{
		if (tmesh->IsValidEdge(eid) && tmesh->IsOnBoundaryEdge(eid))
		{
			bound_ehs.push_back({ eid,0 });
			igIndex id[2];
			tmesh->GetEdgeVertIds(eid, id);
			bound_evids.push_back({ id[0],id[1] });
		}
	}

	//初始化RTree
	for (igIndex fid = 0; fid < tmesh->GetNumberOfFaces(); fid++)
	{
		if (tmesh->IsValidFace(fid))
			tree_insert(fid);
	}

	//初始化AABB-Tree
	std::vector<Vector3f> point_set;
	point_set.clear();
	for (igIndex fid = 0; fid < tmesh->GetNumberOfFaces(); fid++)
	{
		if (!tmesh->IsValidFace(fid))
			continue;
		std::vector<igIndex> vhs(3);
		tmesh->GetFaceVertIds(fid, vhs.data());
		for (auto vh : vhs)
		{
			iGame::Point v = tmesh->GetPoint(vh);
			Vector3f p;
			p[0] = float(v[0]);
			p[1] = float(v[1]);
			p[2] = float(v[2]);
			point_set.push_back(p);
		}
	}
	abtree = new AABB_Tree(point_set);
}

//执行结构占优网格生成
void QuadDomainGeneratorAdFront::run()
{
	while (generateOneQFace());
	EliminateVerts();//剔除内三角形顶点
	mergeQuadWithRestTri();//将生成的网格与剩余背景网格合并
	repairGaps();//缝处理
	if (smooth_iter > 0 && smooth_step > 0)
	{
		int num_iter = 2;
		bool iscontinue = true, is_first = true;
		while (iscontinue && num_iter--)
		{
			iscontinue = optTopology();//拓扑优化
			if (is_first || iscontinue)
				SurfaceSmoothing();//光顺 
			is_first = false;
		}
	}
	else
		optTopology();//拓扑优化
	ProjectionSurface();//投影回原表面
}

//更新边界表优先级
void QuadDomainGeneratorAdFront::updateBL()
{
	double ang;
	igIndex evh[2];
	BELIST.resize(bound_ehs.size());
	for (size_t i = 0; i < bound_ehs.size(); i++)
	{
		if (BEPS.find(bound_ehs[i].first) == BEPS.end())
			BEPS[bound_ehs[i].first] = 0;
		BELIST[i].first = bound_ehs[i].first;
		BELIST[i].second.first = 0;
		BELIST[i].second.second = bound_ehs[i].second;
		tmesh->GetEdgeVertIds(bound_ehs[i].first, evh);
		if (bound_angs.find(evh[0]) != bound_angs.end())
			ang = bound_angs[evh[0]];
		else
			ang = -1;
		if (ang < 0.0)
		{
			ang = angle_boundary(evh[0]);
			bound_angs[evh[0]] = ang;
		}
		if (ang > 4.0 * PI / 3)
			BELIST[i].second.first += 3;
		else if (ang > 3.0 * PI / 4)
			BELIST[i].second.first++;
		if (bound_angs.find(evh[1]) != bound_angs.end())
			ang = bound_angs[evh[1]];
		else
			ang = -1;
		if (ang < 0.0)
		{
			ang = angle_boundary(evh[1]);
			bound_angs[evh[1]] = ang;
		}
		if (ang > 4.0 * PI / 3)
			BELIST[i].second.first += 3;
		else if (ang > 3.0 * PI / 4)
			BELIST[i].second.first++;
	}
}

//向量夹角
inline double QuadDomainGeneratorAdFront::angle_vectors(iGame::Vector3d v1, iGame::Vector3d v2)
{
	double a = v1 * v2 / (v1.Norm() * v2.Norm());
	if (a < -0.999999)a = -1.0;
	if (a > 0.999999)a = 1.0;
	//if (isnan(a))
	//	//std::cout << "-------------------------------------nan: " << a << "\n";
	return acos(a);
};
inline double QuadDomainGeneratorAdFront::angle_boundary(igIndex vh)
{
	//计算角度
	std::vector<iGame::Vector3d> vs;
	auto nehs = tmesh->GetVertNeighborEdges(vh);
	for (int i = 0; i < nehs.Size; i++)
	{
		if (tmesh->meshBeids.count(nehs[i]))
			vs.push_back(tmesh->GetPoint(tmesh->GetVertFromEdge(vh, nehs[i])));
	}
	if (vs.size() < 2)
		return 2 * PI;
	if (vs.size() > 2)
		return 0;
	iGame::Vector3d v = tmesh->GetPoint(vh);
	return angle_vectors(vs[0] - v, vs[1] - v);
}

//bound_ehs相关操作
inline bool QuadDomainGeneratorAdFront::isInBoundEhs(igIndex eh)
{
	for (auto p : bound_ehs)
		if (p.first == eh)
			return true;
	return false;
};
inline void QuadDomainGeneratorAdFront::delInBoundEhs(igIndex eh)
{
	for (size_t i = 0; i < bound_ehs.size();)
	{
		if (bound_ehs[i].first == eh)
		{
			bound_ehs.erase(bound_ehs.begin() + i);
			bound_evids.erase(bound_evids.begin() + i);
		}
		else
			i++;
	}
};

//判断点是否在多边形（凸）内部，angle_diff>=0：有共面要求，一周角之和与2*PI的差小于等于angle_diff
inline bool QuadDomainGeneratorAdFront::isInPoly(std::vector<iGame::Point>& vs, iGame::Point p, double angle_diff)
{
	if (vs.size() != 3 || isnan(p[0]) || isnan(p[1]) || isnan(p[2]))
		return false;
	std::vector<iGame::Vector3d> ns(3);
	for (int i = 0; i < 3; i++)
		ns[i] = (vs[(i + 1) % 3] - vs[i]).Cross(p - vs[i]);
	for (int i = 0; i < 3; i++)
		if (ns[i] * ns[(i + 1) % 3] < 0)
			return false;
	if (angle_diff >= 0)
	{
		double d = 0.0;
		for (int i = 0; i < 3; i++)
			d += angle_vectors(vs[(i + 1) % 3] - p, vs[i] - p);
		if (abs(d - 2.0 * PI) > angle_diff)
			return false;
	}
	return true;
};

//找邻接边界边
igIndex QuadDomainGeneratorAdFront::getNBV(igIndex vh, igIndex eh)
{
	igIndex evh[2];
	for (auto p : bound_ehs)
	{
		if (p.first == eh)
			continue;
		tmesh->GetEdgeVertIds(p.first, evh);
		if (evh[0] == vh)
			return evh[1];
		if (evh[1] == vh)
			return evh[0];
	}
	return igIndex(-1);
};

//flip
igIndex QuadDomainGeneratorAdFront::flip(igIndex eh)
{
	igIndex res = -1;
	if (tmesh->IsOnBoundaryEdge(eh))
		return res;
	auto nfhs = tmesh->GetEdgeNeighborFaces(eh);
	if (nfhs.Size != 2)
		return res;
	std::vector<igIndex> evhs(2);
	tmesh->GetEdgeVertIds(eh, evhs.data());
	for (int i = 0; i < nfhs.Size; i++)
	{
		std::vector<igIndex> vhs(3);
		tmesh->GetFaceVertIds(nfhs[i], vhs.data());
		for (int j = 0; j < vhs.size(); j++)
		{
			if (vhs[j] != evhs[0] && vhs[j] != evhs[1])
			{
				evhs.emplace_back(vhs[j]);
				break;
			}
		}
	}

	//避免翻转后出现非流形
	if (tmesh->GetEdgeId(evhs[2], evhs[3]) >= 0)
		return res;

	//凹四边形不做翻转
	iGame::Vector3d va, vb;
	double alpha;
	va = tmesh->GetPoint(evhs[1]) - tmesh->GetPoint(evhs[0]);
	vb = tmesh->GetPoint(evhs[2]) - tmesh->GetPoint(evhs[0]);
	alpha = angle_vectors(va, vb);
	vb = tmesh->GetPoint(evhs[3]) - tmesh->GetPoint(evhs[0]);
	alpha += angle_vectors(va, vb);
	if (alpha >= PI)
		return res;
	va = tmesh->GetPoint(evhs[0]) - tmesh->GetPoint(evhs[1]);
	vb = tmesh->GetPoint(evhs[2]) - tmesh->GetPoint(evhs[1]);
	alpha = angle_vectors(va, vb);
	vb = tmesh->GetPoint(evhs[3]) - tmesh->GetPoint(evhs[1]);
	alpha += angle_vectors(va, vb);
	if (alpha >= PI)
		return res;

	//flip
	tmesh->DeleteEdge(eh, false);
	std::vector<igIndex> vhs = { evhs[0], evhs[2], evhs[3] };
	tmesh->AddFace(vhs.data(), 3);
	vhs = { evhs[1], evhs[2], evhs[3] };
	tmesh->AddFace(vhs.data(), 3);
	res = tmesh->GetEdgeId(evhs[2], evhs[3]);
	return res;
}

//通过flip连接两个顶点
bool QuadDomainGeneratorAdFront::connect_by_flip(igIndex vh1, igIndex vh2)
{
	if (tmesh->GetEdgeId(vh1, vh2) >= 0)
		return true;
	iGame::Vector3d v1 = tmesh->GetPoint(vh1), v2 = tmesh->GetPoint(vh2);
	//用RTree获得遍历区
	std::vector<double> rt_min = { min(v1[0],v2[0]),min(v1[1],v2[1]),min(v1[2],v2[2]) };
	std::vector<double> rt_max = { max(v1[0],v2[0]),max(v1[1],v2[1]),max(v1[2],v2[2]) };
	tree_search(rt_min, rt_max);
	std::unordered_set<igIndex> LEHS;
	for (auto& fh : tree_fhs)
	{
		igIndex ehs[3];
		tmesh->GetFaceEdgeIds(fh, ehs);
		for (auto& eh : ehs)
		{
			LEHS.insert(eh);
		}
	}
	//正交投影到局部坐标系，找vh1-vh2穿过的边
	iGame::Vector3d ov = v1;
	iGame::Vector3d x = (v2 - v1).Normalized();
	iGame::Vector3d y = tmesh->GetVertexNormal(vh1).Cross(x).Normalized();
	double d = (v2 - v1).Norm(), t;
	igIndex reh = -1;
	std::queue<igIndex> EHS;
	for (auto& p : LEHS)
	{
		igIndex evh[2];
		tmesh->GetEdgeVertIds(p, evh);
		if (evh[0] == vh1 || evh[0] == vh2 || evh[1] == vh1 || evh[1] == vh2)
			continue;
		v1 = tmesh->GetPoint(evh[0]) - ov;
		v2 = tmesh->GetPoint(evh[1]) - ov;
		v1 = { v1 * x,v1 * y,0 };
		v2 = { v2 * x,v2 * y,0 };
		if (v1[1] * v2[1] > 0)
			continue;
		t = v1[0] + (v2[0] - v1[0]) * abs(v1[1] / (v1[1] - v2[1]));
		if (t < 0 || t > d)
			continue;
		if (tmesh->IsOnBoundaryEdge(p)) //不能穿过边界
			return false;
		EHS.push(p);
	}
	//flip穿过的边
	int ct = 0, nt = EHS.size() * 10;
	while (!EHS.empty() && nt--)
	{
		igIndex eh = EHS.front();
		EHS.pop();
		reh = flip(eh);
		if (reh < 0)
		{
			if (EHS.empty())
				return false;
			EHS.push(eh);
			ct++;
			if (ct >= EHS.size())
				return false;
			continue;
		}
		ct = 0;
		if (tmesh->GetEdgeId(vh1, vh2) >= 0)
			return true;
		igIndex evh[2];
		tmesh->GetEdgeVertIds(reh, evh);
		if (evh[0] == vh1 || evh[0] == vh2 || evh[1] == vh1 || evh[1] == vh2)
			continue;
		v1 = tmesh->GetPoint(evh[0]) - ov;
		v2 = tmesh->GetPoint(evh[1]) - ov;
		v1 = { v1 * x,v1 * y,0 };
		v2 = { v2 * x,v2 * y,0 };
		if (v1[1] * v2[1] > 0)
			continue;
		t = v1[0] + (v2[0] - v1[0]) * abs(v1[1] / (v1[1] - v2[1]));
		if (t >= 0 && t <= d)
			EHS.push(reh);
	}
	return tmesh->GetEdgeId(vh1, vh2) >= 0;
}

//在背景网格上找一个投影点作为侧边点
bool QuadDomainGeneratorAdFront::getPos(igIndex ovh,
	iGame::Vector3d rv,
	iGame::Vector3d dv,
	double r,
	igIndex& pvh)
{
	pvh = -1;
	//求三角形面积
	std::function<double(iGame::Vector3d, iGame::Vector3d, iGame::Vector3d)> Area =
		[](iGame::Vector3d v1, iGame::Vector3d v2, iGame::Vector3d v3)
		{
			double a = (v1 - v2).Norm();
			double b = (v2 - v3).Norm();
			double c = (v1 - v3).Norm();
			double p = (a + b + c) / 2;
			return sqrt(p * (p - a) * (p - b) * (p - c));
		};
	//从全局坐标系到标架局部坐标系的变换矩阵和逆变换矩阵
	iGame::Vector3d zv = (rv.Cross(dv)).Normalized();
	Eigen::Matrix3d g2lM, l2gM, fX, _fX;
	fX << rv[0], dv[0], zv[0],
		rv[1], dv[1], zv[1],
		rv[2], dv[2], zv[2];
	_fX << 1, 0, 0,
		0, 1, 0,
		0, 0, 1;
	g2lM = _fX * fX.inverse();
	l2gM = g2lM.inverse();
	//从背景三角网格中找投影点
	double t, a, b, c, delta;
	iGame::Vector3d ov = tmesh->GetPoint(ovh), pos, nv, av;
	std::vector<igIndex> vhs, tvhs;
	std::vector<iGame::Vector3d> vs;
	std::vector<double> xs;
	int xs_state = 0;
	//Rtree---空间圆包围盒
	std::vector<double> rt_min = { ov[0] - r,ov[1] - r,ov[2] - r };
	std::vector<double> rt_max = { ov[0] + r,ov[1] + r,ov[2] + r };
	tree_search(rt_min, rt_max);
	//tree_search(ovh, 3);
	//计算是否有投影点
	for (auto fh : tree_fhs)
	{
		if (tmesh->GetFace(fh).GetVertNum() != 3)
			continue;
		av *= 0;
		vs.resize(0);
		vhs.resize(3);
		tmesh->GetFaceVertIds(fh, vhs.data());
		for (auto p : vhs)
		{
			pos = tmesh->GetPoint(p) - ov;
			//如果目标点很靠近该三角形顶点则返回该三角形顶点
			if (p != ovh && abs(pos.Norm() - r) / r + abs(angle_vectors(pos, rv) - PI * 0.5) / (PI * 0.5) < para_point)
			{
				pvh = p;
				return true;
			}
			Eigen::Vector3d _v(pos[0], pos[1], pos[2]);
			_v = g2lM * _v;
			vs.push_back({ _v[0],_v[1],_v[2] });
			if (av.Norm() == 0)
				av = vs.back();
		}
		nv = ((vs[1] - vs[0]).Cross(vs[2] - vs[0])).Normalized();
		if (isnan(nv.Norm()))
			continue;
		if (abs(nv[1]) <= para_axis && abs(nv[2]) <= para_axis)
			continue;
		if (abs(nv[2]) <= para_axis)
		{
			xs_state = 0;
			nv[2] = 0;
			nv.Normalize();
			t = nv * av;
			a = std::pow(nv[1], 2) + std::pow(nv[2], 2);
			b = -2 * t * nv[2];
			c = std::pow(t, 2) - std::pow(nv[1] * r, 2);
		}
		else
		{
			xs_state = 1;
			if (abs(nv[1]) <= para_axis)
			{
				nv[1] = 0;
				nv.Normalize();
			}
			t = nv * av;
			a = std::pow(nv[1], 2) + std::pow(nv[2], 2);
			b = -2 * t * nv[1];
			c = std::pow(t, 2) - std::pow(nv[2] * r, 2);
		}
		delta = b * b - 4 * a * c;
		if (delta < 0)
			continue;
		delta = sqrt(delta);
		xs.resize(0);
		xs.push_back((-b + delta) / (2 * a));
		if (delta > 0)
			xs.push_back((-b - delta) / (2 * a));
		double pr = 0;
		for (int i = 0; i < vhs.size(); i++)
		{
			vs[i] = tmesh->GetPoint(vhs[i]);
			pr += sizings[vhs[i]][0];
		}
		pr = pr / vhs.size() * 0.1;
		for (auto xi : xs)
		{
			pos[0] = 0;
			if (xs_state == 0)
			{
				pos[1] = (t - nv[2] * xi) / nv[1];
				pos[2] = xi;
			}
			else
			{
				pos[1] = xi;
				pos[2] = (t - nv[1] * xi) / nv[2];
			}
			Eigen::Vector3d _v(pos[0], pos[1], pos[2]);
			_v = l2gM * _v;
			pos = { _v[0],_v[1],_v[2] };
			pos += ov;
			//判断是否在三角形内部
			if (!isInPoly(vs, pos, para_innerTri))
				continue;
			//判断是否在三角形边上
			int deid = -1;
			double _md = DBL_MAX;
			igIndex deh = -1;
			for (int i = 0; i < 3; i++)
			{
				igIndex _eh = tmesh->GetEdgeId(vhs[i], vhs[(i + 1) % 3]);
				if (tmesh->meshBeids.count(_eh))
					continue;
				double _d = ((pos - vs[i]).Cross((vs[(i + 1) % 3] - vs[i]).Normalized())).Norm() / (vs[i] - vs[(i + 1) % 3]).Norm();
				if (_d < _md && _d < para_edge)
				{
					_md = _d;
					deid = i;
					deh = _eh;
				}
			}
			if (deh > 0)//剖分边
			{
				tvhs = { vhs[deid],vhs[(deid + 1) % 3] };
				auto nfhs = tmesh->GetEdgeNeighborFaces(deh);
				for (int i = 0; i < nfhs.Size; i++)
				{
					std::vector<igIndex> fvhs(3);
					tmesh->GetFaceVertIds(nfhs[i], fvhs.data());
					for (auto p : fvhs)
					{
						if (p != tvhs[0] && p != tvhs[1])
							tvhs.push_back(p);
					}
					tree_erase(nfhs[i]);
				}
				tmesh->DeleteEdge(deh, false);
				pvh = tmesh->AddVertex(pos);
				std::swap(tvhs[1], tvhs[2]);
				for (int i = 0; i < tvhs.size(); i++)
				{
					std::vector<igIndex> fvhs = { pvh,tvhs[i],tvhs[(i + 1) % tvhs.size()] };
					igIndex _fh = tmesh->AddFace(fvhs.data(), 3);
					tree_insert(_fh);
				}
				if (tmesh->meshBeids.count(deh))
				{
					tmesh->meshBeids.erase(deh);
					tmesh->meshBeids.insert(tmesh->GetEdgeId(pvh, tvhs[0]));
					tmesh->meshBeids.insert(tmesh->GetEdgeId(pvh, tvhs[2]));
				}
				//计算新点的法向、标架和尺寸
				double d1 = (pos - vs[deid]).Norm();
				double d2 = (pos - vs[(deid + 1) % 3]).Norm();
				for (size_t k = 0; k < 2; k++)
				{
					iGame::Vector3d tfd1, tfd2;
					tfd1 = fields[vhs[deid]][k] * sizings[vhs[deid]][k];
					int fdi = 0;
					double t_mind = DBL_MAX, td;
					auto fds = fields[vhs[(deid + 1) % 3]];
					for (int j = 0; j < 4; j++)
					{
						td = angle_vectors(tfd1, fds[j]);
						if (td < t_mind)
						{
							t_mind = td;
							fdi = j;
						}
					}
					tfd2 = fds[fdi].Normalized() * sizings[vhs[(deid + 1) % 3]][fdi];
					if (k == 0)
					{
						iGame::Vector3d vn = tmesh->GetVertexNormal(vhs[deid]) * d2 + tmesh->GetVertexNormal(vhs[(deid + 1) % 3]) * d1;
						vn.Normalize();
						tmesh->SetVertexNormal(pvh, vn);
						std::vector<iGame::Vector3d>fds(4);
						fds[0] = (tfd1.Normalized() * d2 + tfd2.Normalized() * d1).Normalized();
						fds[0] = ((vn.Cross(fds[0])).Normalized().Cross(vn)).Normalized();
						for (int i = 1; i < 4; i++)
							fds[i] = (fds[i - 1].Cross(vn)).Normalized();
						fields[pvh] = fds;
					}
					if (sizings[pvh].size() != 4)
						sizings[pvh].resize(4);
					double sr = (tfd1.Norm() * d2 + tfd2.Norm() * d1) / (d1 + d2);
					if (isnan(sr))
					{
						//std::cout << "warn: there is some nan size.\n";
						sr = sizings[vhs[deid]][k];
					}
					sizings[pvh][k] = sr;
					sizings[pvh][(k + 2) % 4] = sr;
				}
			}
			else //剖分三角形 
			{
				tree_erase(fh);
				tmesh->DeleteFace(fh, false);
				pvh = tmesh->AddVertex(pos);
				tvhs.resize(3);
				tvhs[0] = pvh;
				for (int i = 0; i < 3; i++)
				{
					tvhs[1] = vhs[i];
					tvhs[2] = vhs[(i + 1) % 3];
					igIndex _fh = tmesh->AddFace(tvhs.data(), tvhs.size());
					tree_insert(_fh);
				}
				//计算新点的法向、标架和尺寸（重心插值）
				iGame::Vector3d A = vs[0], B = vs[1], C = vs[2];
				double alpha = Area(pos, B, C);
				double beta = Area(pos, A, C);
				double gama = Area(pos, A, B);
				double sa = alpha + beta + gama;
				alpha /= sa;
				beta /= sa;
				gama /= sa;
				for (size_t k = 0; k < 2; k++)
				{
					std::vector<iGame::Vector3d> tfds(3);
					tfds[0] = fields[vhs[0]][k] * sizings[vhs[0]][k];
					for (int i = 1; i < 3; i++)
					{
						int fdi = 0;
						double t_mind = DBL_MAX, td;
						auto fds = fields[vhs[i]];
						for (int j = 0; j < 4; j++)
						{
							td = angle_vectors(tfds[0], fds[j]);
							if (td < t_mind)
							{
								t_mind = td;
								fdi = j;
							}
						}
						tfds[i] = fds[fdi].Normalized() * sizings[vhs[i]][fdi];
					}
					if (k == 0)
					{
						iGame::Vector3d vn = tmesh->GetVertexNormal(vhs[0]) * alpha + tmesh->GetVertexNormal(vhs[1]) * beta + tmesh->GetVertexNormal(vhs[2]) * gama;
						vn.Normalize();
						tmesh->SetVertexNormal(pvh, vn);
						std::vector<iGame::Vector3d>fds(4);
						fds[0] = (tfds[0].Normalized() * alpha + tfds[1].Normalized() * beta + tfds[2].Normalized() * gama).Normalized();
						fds[0] = ((vn.Cross(fds[0])).Normalized().Cross(vn)).Normalized();
						for (int i = 1; i < 4; i++)
							fds[i] = (fds[i - 1].Cross(vn)).Normalized();
						fields[pvh] = fds;
					}
					if (sizings[pvh].size() != 4)
						sizings[pvh].resize(4);
					double sr = tfds[0].Norm() * alpha + tfds[1].Norm() * beta + tfds[2].Norm() * gama;
					if (isnan(sr))
					{
						//std::cout << "warn: there is some nan size.\n";
						sr = sizings[vhs[0]][k];
					}
					sizings[pvh][k] = sr;
					sizings[pvh][(k + 2) % 4] = sr;
				}
			}
			return true;
		}
	}

	//若没有，则看有没有合适的背景网格顶点
	double diff1 = DBL_MAX, diff2 = DBL_MAX, mindiff = DBL_MAX, diff;
	std::unordered_set<igIndex> fvhs;
	for (auto fh : tree_fhs)
	{
		igIndex vhs[3];
		tmesh->GetFaceVertIds(fh, vhs);
		for (auto vh : vhs)
			fvhs.insert(vh);
	}
	for (auto vh : fvhs)
	{
		if (vh == ovh)
			continue;
		av = tmesh->GetPoint(vh) - ov;
		diff1 = abs(angle_vectors(av, rv) - PI * 0.5);
		if (diff1 > PI / 8)
			continue;
		diff2 = abs(av.Norm() - r);
		if (diff2 > r / 8)
			continue;
		diff = diff1 / (PI * 0.5) + diff2 / r;
		if (diff < mindiff)
		{
			mindiff = diff;
			pvh = vh;
		}
	}
	return pvh != -1;
};

//删除新生成的网格单元的内部三角形
void QuadDomainGeneratorAdFront::delInnerTriOfQuad(igIndex eh0, std::unordered_set<igIndex>& qehs)
{
	std::queue<igIndex> bq;
	bq.push(eh0);
	while (!bq.empty())
	{
		igIndex eh = bq.front();
		bq.pop();
		auto nfhs = tmesh->GetEdgeNeighborFaces(eh);
		if (nfhs.Size == 0)
			continue;
		for (int i = 0; i < nfhs.Size; i++)
		{
			igIndex ehs[3];
			tmesh->GetFaceEdgeIds(nfhs[i], ehs);
			for (auto p : ehs)
			{
				if (p != eh && !qehs.count(p))
					bq.push(p);
			}
			tree_erase(nfhs[i]);
		}
		tmesh->DeleteEdge(eh);
	}
}

//生成一个前缘对应的四边形网格
bool QuadDomainGeneratorAdFront::generateOneQFace()
{
	if (num_kl > 500)return false;

	if (tmesh->GetNumberOfFaces() == 0)
	{
		std::cout << "completed. num of quad: " << num_kl << "\n";
		return false;
	}
	updateBL();//更新边界表优先级
	std::vector<iGame::Point> pts;//暂存四边形的点坐标
	std::vector<igIndex> vhs, qehs;
	std::unordered_set<igIndex> tm_qehs;//当前面元除前沿边的另外的边对应的背景网格的handle
	iGame::Vector3d rv, dv, v1, v2;//temp value
	double ang, size_r, mr;
	int layer = 0;
	std::vector<bool> b_seleted(BELIST.size(), false);
	bool isFound = false;
	while (!isFound)
	{
		//找优先级最高的边界边
		int bid = -1;
		std::pair<igIndex, std::pair<int, double>> be;
		for (size_t i = 0; i < BELIST.size(); i++)
		{
			if (!b_seleted[i])
			{
				bid = i;
				be = BELIST[i];
				break;
			}
		}
		if (bid < 0)break;
		for (size_t i = 0; i < BELIST.size(); i++)
		{
			if (b_seleted[i])
				continue;
			if (BELIST[i].second.first < be.second.first ||
				(BELIST[i].second.first == be.second.first && BEPS[BELIST[i].first] > BEPS[be.first]))
			{
				bid = i;
				be = BELIST[i];
			}
		}
		b_seleted[bid] = true;
		layer = be.second.second;
		pts.resize(4);
		vhs.resize(4);
		tmesh->GetEdgeVertIds(be.first, vhs.data());
		//获取两个邻接点
		vhs[3] = getNBV(vhs[0], be.first);
		vhs[2] = getNBV(vhs[1], be.first);
		for (size_t i = 0; i < vhs.size(); i++)
			pts[i] = tmesh->GetPoint(vhs[i]);
		//计算固定尺寸
		size_r = 0;
		for (auto p : bound_ehs)
		{
			igIndex evh[2];
			tmesh->GetEdgeVertIds(p.first, evh);
			size_r += (tmesh->GetPoint(evh[0]) - tmesh->GetPoint(evh[1])).Norm();
		}
		size_r /= bound_ehs.size();
		mr = size_r;
		int kps = 0;//0:没有计算侧边; 1:只计算了侧边1; 2:只计算了侧边2; 3:两个侧边都计算了
		//侧边1
		v1 = (pts[1] - pts[0]).Normalized();
		v2 = (pts[3] - pts[0]).Normalized();
		ang = bound_angs[vhs[0]];
		if (ang > 3.0 * PI / 5)//大角需要找内部点; 小角直接连接邻边
		{
			kps = 1;
			if (ang > 4.0 * PI / 3)//大于240度就直接让侧边垂直于前缘边
				rv = v1;
			else //否则沿角平分线方向
				rv = (v1 - v2).Normalized();
			iGame::Vector3d vn = tmesh->GetVertexNormal(vhs[0]);
			rv = vn.Cross(rv).Cross(vn).Normalized();
			int fdi = 0;
			double t_mind = DBL_MAX, td;
			auto fds = fields[vhs[0]];
			for (int i = 0; i < 4; i++)
			{
				td = angle_vectors(rv, fds[i]);
				if (td < t_mind)
				{
					t_mind = td;
					fdi = i;
				}
			}
			rv = fds[fdi];
			size_r = sizings[vhs[0]][(fdi + 1) % 4];
			mr = sizings[vhs[0]][fdi];
			//如果靠近前沿边方向就跳过
			if (abs(angle_vectors(rv, v1) - PI * 0.5) <= 0.085 * PI)
				continue;
			//计算侧边点
			dv = fds[(fdi + 1) % 4];
			if (!getPos(vhs[0], rv, dv, size_r, vhs[3]))
				continue;
		}
		//侧边2
		v1 = (pts[0] - pts[1]).Normalized();
		v2 = (pts[2] - pts[1]).Normalized();
		ang = bound_angs[vhs[1]];
		if (ang > 3.0 * PI / 5)//大角需要找内部点; 小角直接连接邻边
		{
			kps += 2;
			if (ang > 4.0 * PI / 3)//大于240度就直接让侧边垂直于前缘边
				rv = v1;
			else //否则沿角平分线方向
				rv = (v1 - v2).Normalized();
			iGame::Vector3d vn = tmesh->GetVertexNormal(vhs[1]);
			rv = vn.Cross(rv).Cross(vn).Normalized();
			int fdi = 0;
			double t_mind = DBL_MAX, td;
			auto fds = fields[vhs[1]];
			for (int i = 0; i < 4; i++)
			{
				td = angle_vectors(rv, fds[i]);
				if (td < t_mind)
				{
					t_mind = td;
					fdi = i;
				}
			}
			rv = fds[fdi];
			size_r = sizings[vhs[1]][(fdi + 1) % 4];
			if (kps == 3)
				mr = (mr + sizings[vhs[1]][fdi]) / 2;
			else
				mr = sizings[vhs[1]][fdi];
			//如果靠近前沿边方向就跳过
			if (abs(angle_vectors(rv, v1) - PI * 0.5) <= 0.085 * PI)
				continue;
			//计算侧边点
			dv = fds[(fdi + 1) % 4];
			if (!getPos(vhs[1], rv, dv, size_r, vhs[2]))
				continue;
		}
		//判断当前预构造单元顶点是否重复
		for (size_t i = 2; i < vhs.size();)
		{
			if (vhs[i] == vhs[0] || vhs[i] == vhs[1])
				vhs.erase(vhs.begin() + i);
			else
				i++;
		}
		if (vhs.size() < 3)
			continue;
		if (vhs.size() == 4 && layer >= tri_layer) //顶边过短就连接成三角形（前tri_layer层除外）
		{
			double len1 = (tmesh->GetPoint(vhs[0]) - tmesh->GetPoint(vhs[3])).Norm();
			double len2 = (tmesh->GetPoint(vhs[1]) - tmesh->GetPoint(vhs[2])).Norm();
			double len3 = 1.5 * (tmesh->GetPoint(vhs[2]) - tmesh->GetPoint(vhs[3])).Norm();
			if (len3 < mr && len3 < len1 && len3 < len2)
			{
				if (tmesh->IsOnBoundaryVert(vhs[3]) && !tmesh->IsOnBoundaryVert(vhs[2]))
					std::swap(vhs[2], vhs[3]);
				if (!tmesh->IsOnBoundaryVert(vhs[3]))
					vhs.resize(3);
			}
		}
		if (vhs.size() == 3 && (vhs[0] == vhs[2] || vhs[1] == vhs[2]))
			continue;
		//更新pts
		pts.resize(vhs.size());
		for (size_t i = 0; i < vhs.size(); i++)
			pts[i] = tmesh->GetPoint(vhs[i]);
		//判断连接是否合法
		bool skip = false;
		if (vhs.size() == 4)
		{
			//跳过凹四边形
			v1 = (pts[3] - pts[0]).Cross(pts[1] - pts[0]);
			for (size_t i = 1; i < 4 && !skip; i++)
			{
				v2 = (pts[(i + 3) % 4] - pts[i]).Cross(pts[(i + 1) % 4] - pts[i]);
				if (v1.Normalized() * v2.Normalized() < 0)
					skip = true;
				else
					v1 = v2;
			}
			if (skip) continue;
			//跳过角度过大的四边形
			for (size_t i = 0; i < 4 && !skip; i++)
			{
				if (angle_vectors(pts[(i + 3) % 4] - pts[i], pts[(i + 1) % 4] - pts[i]) > max_angle)
					skip = true;
			}
			if (skip) continue;
		}
		//flip连接边
		for (int i = 0; i < vhs.size() && !skip; i++)
			skip = !connect_by_flip(vhs[i], vhs[(i + 1) % vhs.size()]);
		if (skip) continue;
		//构造单元在背景网格上的边id
		qehs.resize(vhs.size());
		for (int i = 0; i < vhs.size(); i++)
			qehs[i] = tmesh->GetEdgeId(vhs[i], vhs[(i + 1) % vhs.size()]);
		//检测是否会生成非流形点
		if (vhs.size() == 4)
		{
			if (tmesh->IsOnBoundaryVert(vhs[2]) &&
				!tmesh->IsOnBoundaryEdge(qehs[1]) &&
				!tmesh->IsOnBoundaryEdge(qehs[2]))
				continue;
			if (tmesh->IsOnBoundaryVert(vhs[3]) &&
				!tmesh->IsOnBoundaryEdge(qehs[0]) &&
				!tmesh->IsOnBoundaryEdge(qehs[2]))
				continue;
		}
		//保存除前沿边外的另外的边
		tm_qehs.clear();
		for (int i = 1; i < qehs.size(); i++)
		{
			igIndex tm_eh = qehs[i];
			if (tm_eh < 0 || tm_eh == qehs[0])
			{
				tm_qehs.clear();
				break;
			}
			tm_qehs.insert(tm_eh);
		}
		if (tm_qehs.empty())
			continue;
		isFound = true;
	}
	if (!isFound)
	{
		std::cout << "\ncompleted. num of quad: " << num_kl << "\n";
		return false;
	}
	//更新边界表
	for (size_t i = 0; i < bound_ehs.size(); i++)
	{
		igIndex _eh = tmesh->GetEdgeId(bound_evids[i][0], bound_evids[i][1]);
		if (bound_ehs[i].first != _eh)
		{
			BEPS[_eh] = BEPS[bound_ehs[i].first];
			BEPS.erase(bound_ehs[i].first);
			bound_ehs[i].first = _eh;
		}
	}
	for (auto& p : BEPS)
		p.second++;
	for (int i = 0; i < qehs.size(); i++)
	{
		if (isInBoundEhs(qehs[i]))
		{
			delInBoundEhs(qehs[i]);
			BEPS.erase(qehs[i]);
		}
		else
		{
			igIndex teh = qehs[i];
			bound_ehs.push_back({ teh, layer + 1 });
			bound_evids.push_back({ vhs[i],vhs[(i + 1) % vhs.size()] });
			BEPS[teh] = 0;
			bound_angs[vhs[i]] = -1;
		}
	}
	//连接成四边形/三角形
	for (size_t i = 0; i < pts.size(); i++)
		vhs[i] = qmesh->AddVertex(pts[i]);
	qmesh->AddFace(vhs.data(), vhs.size());
	//删除新生成的网格单元的内部三角形
	delInnerTriOfQuad(qehs[0], tm_qehs);

	std::cout << "\rpid " << pid << " | num_quad = " << ++num_kl;
	return true;
};

//判断是否可塌缩(vh2->vh1->mv)
bool QuadDomainGeneratorAdFront::IsCollapseOk(igIndex eh, igIndex vh1, igIndex vh2, iGame::Point mv)
{
	if (qmesh->IsOnBoundaryVert(vh2) && !qmesh->IsOnBoundaryEdge(eh))
		return false;
	//检测塌缩后是否会出现非流型面
	auto nfhs = qmesh->GetEdgeNeighborFaces(eh);
	std::unordered_set<igIndex> _shvhs;
	for (int i = 0; i < nfhs.Size; i++)
	{
		std::vector<igIndex> _vhs(qmesh->GetFace(nfhs[i]).GetVertNum());
		qmesh->GetFaceVertIds(nfhs[i], _vhs.data());
		for (auto& p : _vhs)
			if (p != vh1 && p != vh2)
				_shvhs.insert(p);
	}
	auto nvhs = qmesh->GetVertNeighborVerts(vh2);
	for (int i = 0; i < nvhs.Size; i++)
		if (nvhs[i] != vh1 && !_shvhs.count(nvhs[i]) && qmesh->GetEdgeId(nvhs[i], vh1) >= 0)
			return false;
	//检测collapse后是否会发生翻转
	nfhs = qmesh->GetVertNeighborFaces(vh2);
	for (int i = 0; i < nfhs.Size; i++)
	{
		std::vector<igIndex> vhs(qmesh->GetFace(nfhs[i]).GetVertNum());
		qmesh->GetFaceVertIds(nfhs[i], vhs.data());
		std::vector<iGame::Vector3d> pts1(vhs.size()), pts2(vhs.size());
		bool fg = false;
		for (int j = 0; j < vhs.size(); j++)
		{
			if (vhs[j] == vh1)
			{
				fg = true;
				break;
			}
			pts1[j] = qmesh->GetPoint(vhs[j]);
			if (vhs[j] == vh2)
				pts2[j] = mv;
			else
				pts2[j] = pts1[j];
		}
		if (fg)
			continue;
		for (int j = 0; j < vhs.size(); j++)
		{
			int j1 = (j + 1) % vhs.size(), j2 = (j + vhs.size() - 1) % vhs.size();
			double ang = angle_vectors(pts2[j1] - pts2[j], pts2[j2] - pts2[j]);
			if (isnan(ang) || abs(ang - PI) < 0.01)
				return false;
			double d = ((pts1[j1] - pts1[j]).Cross(pts1[j2] - pts1[j])).Normalized() *
				((pts2[j1] - pts2[j]).Cross(pts2[j2] - pts2[j])).Normalized();
			if (isnan(d) || d < 1e-6)
				return false;
		}
	}
	return true;
}

//剔除1-邻域为三个三角形的内部顶点
bool QuadDomainGeneratorAdFront::EliminateVerts()
{
	std::cout << "Eliminate the inner vertices....";
	bool iscontinue = true, res = false;
	while (iscontinue)
	{
		iscontinue = false;
		for (igIndex vid = 0; vid < tmesh->GetNumberOfPoints(); vid++)
		{
			if (!tmesh->IsValidVert(vid) || tmesh->IsOnBoundaryVert(vid))continue;
			bool isok = true;
			auto nfhs = tmesh->GetVertNeighborFaces(vid);
			if (nfhs.Size != 3)continue;
			for (int i = 0; i < nfhs.Size; i++)
			{
				std::vector<igIndex> _vhs(tmesh->GetFace(nfhs[i]).GetVertNum());
				if (_vhs.size() != 3)
				{
					isok = false;
					break;
				}
			}
			if (!isok)continue;
			//delete v
			std::vector<igIndex> vhs;
			auto nehs = tmesh->GetVertNeighborEdges(vid);
			for (int i = 0; i < nehs.Size; i++)
				vhs.push_back(tmesh->GetVertFromEdge(vid, nehs[i]));
			tmesh->DeleteVertex(vid, false);
			tmesh->AddFace(vhs.data(), vhs.size());
			iscontinue = true;
			res = true;
			break;
		}
	}
	std::cout << " done\n";
	return res;
}

//将生成的网格与剩余背景网格合并
void QuadDomainGeneratorAdFront::mergeQuadWithRestTri()
{
	std::cout << " Merging-quad-with-rest-tri....";
	for (int fid = 0; fid < tmesh->GetNumberOfFaces(); fid++)
	{
		if (!tmesh->IsValidFace(fid))
			continue;
		std::vector<igIndex> _vhs(tmesh->GetFace(fid).GetVertNum()), vhs;
		tmesh->GetFaceVertIds(fid, _vhs.data());
		for (auto vh : _vhs)
			vhs.push_back(qmesh->AddVertex(tmesh->GetPoint(vh)));
		qmesh->AddFace(vhs.data(), vhs.size());
	}
	std::cout << " done\n";
}

//缝处理
bool QuadDomainGeneratorAdFront::repairGaps()
{
	std::cout << "Repairing gaps....";
	clock_t t1 = clock();

	igIndex vh0, vh1, vh2;
	iGame::Vector3d mv;
	std::vector<igIndex> vhs(3);
	std::vector<igIndex> ehs(3), evhs(2);
	double mind, d;
	bool iscontinue = true, res = false;
	while (iscontinue)
	{
		iscontinue = false;
		for (igIndex fid = 0; fid < qmesh->GetNumberOfFaces(); fid++)
		{
			if (!qmesh->IsValidFace(fid) || qmesh->GetFace(fid).GetVertNum() != 3)
				continue;
			vhs.resize(3);
			qmesh->GetFaceVertIds(fid, vhs.data());
			//若三个角均大于min_angle，则跳过
			mind = -1;
			for (size_t i = 0; i < 3 && mind < 0; i++)
				if (angle_vectors(qmesh->GetPoint(vhs[(i + 1) % 3]) - qmesh->GetPoint(vhs[i]), qmesh->GetPoint(vhs[(i + 2) % 3]) - qmesh->GetPoint(vhs[i])) < min_angle)
					mind = DBL_MAX;
			if (mind < 0)
				continue;
			//找最短边
			qmesh->GetFaceEdgeIds(fid, ehs.data());
			int eidx = -1;
			for (int i = 0; i < 3; i++)
			{
				qmesh->GetEdgeVertIds(ehs[i], evhs.data());
				d = (qmesh->GetPoint(evhs[0]) - qmesh->GetPoint(evhs[1])).Norm();
				if (d < mind)
				{
					eidx = i;
					mind = d;
					vh1 = evhs[0];
					vh2 = evhs[1];
				}
			}
			if (eidx < 0)
				continue;
			//由于要将vh2移动到vh1，所以要保证vh2不能为边界上的点
			if (qmesh->IsOnBoundaryVert(vh1) && qmesh->IsOnBoundaryVert(vh2))
				continue;
			if (qmesh->IsOnBoundaryVert(vh2))
				std::swap(vh1, vh2);
			//collapse 如果vh1不在边界，则将vh2和vh1移到中点位置
			if (!qmesh->IsOnBoundaryVert(vh1))
				mv = (qmesh->GetPoint(vh1) + qmesh->GetPoint(vh2)) / 2;
			else
				mv = qmesh->GetPoint(vh1);
			if (!IsCollapseOk(eidx, vh1, vh2, mv))continue;
			auto nfhs = qmesh->GetVertNeighborFaces(vh2);
			std::vector<std::vector<igIndex>> nf_vhs;
			for (int i = 0; i < nfhs.Size; i++)
			{
				vhs.resize(qmesh->GetFace(nfhs[i]).GetVertNum());
				qmesh->GetFaceVertIds(nfhs[i], vhs.data());
				for (int j = 0; j < vhs.size(); j++)
				{
					if (vhs[j] == vh1)
						vhs[j] = -1;
					else if (vhs[j] == vh2)
						vhs[j] = vh1;
				}
				for (int j = 0; j < vhs.size();)
					if (vhs[j] == -1)
						vhs.erase(vhs.begin() + j);
					else
						j++;
				if (vhs.size() > 2)
					nf_vhs.push_back(vhs);
			}
			qmesh->DeleteVertex(vh2, false);
			for (auto& p : nf_vhs)
				qmesh->AddFace(p.data(), p.size());
			if (!qmesh->IsOnBoundaryVert(vh1))
			{
				iGame::Point& _v = qmesh->GetPoint(vh1);
				_v[0] = mv[0];
				_v[1] = mv[1];
				_v[2] = mv[2];
			}
			iscontinue = true;
			res = true;
			break;
		}
	}

	clock_t t2 = clock();
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
	return res;
}

//拓扑优化
bool QuadDomainGeneratorAdFront::optTopology()
{
	std::cout << "Optimizing topology....";
	clock_t t1 = clock();

	std::vector<igIndex> vhs, ehs;
	igIndex pvh, vh1, vh2;
	iGame::Point mv;
	bool res = false;
	//剖分有>=3个邻接三角形的四边形
	for (igIndex fid = 0; fid < qmesh->GetNumberOfFaces(); fid++)
	{
		if (!qmesh->IsValidFace(fid) || qmesh->GetFace(fid).GetVertNum() != 4)
			continue;
		vhs.resize(4);
		qmesh->GetFaceVertIds(fid, vhs.data());
		int count = 0;
		ehs.resize(4);
		qmesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++)
		{
			auto nfhs = qmesh->GetEdgeNeighborFaces(ehs[i]);
			if (nfhs.Size != 2)
				continue;
			for (int j = 0; j < 2; j++)
				if (nfhs[j] != fid && qmesh->GetFace(nfhs[j]).GetVertNum() == 3)
					count++;
		}
		if (count < 3)
			continue;
		mv = { 0,0,0 };
		for (int i = 0; i < vhs.size(); i++)
			mv += qmesh->GetPoint(vhs[i]);
		mv /= vhs.size();
		qmesh->DeleteFace(fid, false);
		pvh = qmesh->AddVertex(mv);
		for (int i = 0; i < vhs.size(); i++)
		{
			std::vector<igIndex> _vhs = { vhs[i],vhs[(i + 1) % 4],pvh };
			qmesh->AddFace(_vhs.data(), 3);
		}
		res = true;
	}
	//合并三角形
	std::vector<std::pair<igIndex, double>> slt_ehs;
	for (igIndex eid = 0; eid < qmesh->GetNumberOfEdges(); eid++)
	{
		if (!qmesh->IsValidEdge(eid))
			continue;
		auto nfhs = qmesh->GetEdgeNeighborFaces(eid);
		if (nfhs.Size != 2 ||
			qmesh->GetFace(nfhs[0]).GetVertNum() != 3 ||
			qmesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		std::vector<igIndex> vhs(2);
		qmesh->GetEdgeVertIds(eid, vhs.data());
		for (int i = 0; i < 2; i++)
		{
			std::vector<igIndex> _vhs(qmesh->GetFace(nfhs[i]).GetVertNum());
			qmesh->GetFaceVertIds(nfhs[i], _vhs.data());
			for (auto vh : _vhs)
			{
				if (vh != vhs[0] && vh != vhs[1])
				{
					vhs.emplace_back(vh);
					break;
				}
			}
		}
		double adf = 0;
		iGame::Vector3d va, vb;
		va = qmesh->GetPoint(vhs[1]) - qmesh->GetPoint(vhs[0]);
		vb = qmesh->GetPoint(vhs[2]) - qmesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = qmesh->GetPoint(vhs[3]) - qmesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle) //大角不合并
			continue;
		adf += abs(alpha - 0.5 * PI);
		va = qmesh->GetPoint(vhs[0]) - qmesh->GetPoint(vhs[1]);
		vb = qmesh->GetPoint(vhs[2]) - qmesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = qmesh->GetPoint(vhs[3]) - qmesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle) //大角不合并
			continue;
		adf += abs(alpha - 0.5 * PI);
		slt_ehs.push_back({ eid,adf });
	}
	std::sort(slt_ehs.begin(), slt_ehs.end(), [](std::pair<igIndex, double>a, std::pair<igIndex, double>b) {return a.second < b.second; });
	for (auto& e : slt_ehs)
	{
		auto nfhs = qmesh->GetEdgeNeighborFaces(e.first);
		if (nfhs.Size != 2 ||
			qmesh->GetFace(nfhs[0]).GetVertNum() != 3 ||
			qmesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		std::vector<igIndex> vhs(2);
		qmesh->GetEdgeVertIds(e.first, vhs.data());
		for (int i = 0; i < 2; i++)
		{
			std::vector<igIndex> _vhs(qmesh->GetFace(nfhs[i]).GetVertNum());
			qmesh->GetFaceVertIds(nfhs[i], _vhs.data());
			for (auto vh : _vhs)
			{
				if (vh != vhs[0] && vh != vhs[1])
				{
					vhs.emplace_back(vh);
					break;
				}
			}
		}
		std::swap(vhs[1], vhs[2]);
		qmesh->DeleteEdge(e.first, false);
		qmesh->AddFace(vhs.data(), vhs.size());
		res = true;
	}
	//剖分大角四边形
	for (igIndex fid = 0; fid < qmesh->GetNumberOfFaces(); fid++)
	{
		if (!qmesh->IsValidFace(fid) || qmesh->GetFace(fid).GetVertNum() != 4)
			continue;
		vhs.resize(4);
		qmesh->GetFaceVertIds(fid, vhs.data());
		//若所有角都小于max_angle则不剖分
		int vid = -1;
		for (size_t i = 0; i < 4; i++)
		{
			if (angle_vectors(qmesh->GetPoint(vhs[(i + 1) % 4]) - qmesh->GetPoint(vhs[i]), qmesh->GetPoint(vhs[(i + 2) % 4]) - qmesh->GetPoint(vhs[i])) +
				angle_vectors(qmesh->GetPoint(vhs[(i + 3) % 4]) - qmesh->GetPoint(vhs[i]), qmesh->GetPoint(vhs[(i + 2) % 4]) - qmesh->GetPoint(vhs[i])) > 1.1 * max_angle &&
				qmesh->GetEdgeId(vhs[i], vhs[(i + 2) % 4]) < 0)//防止出现非流形
			{
				vid = i;
				break;
			}
		}
		if (vid < 0)
			continue;
		qmesh->DeleteFace(fid, false);
		std::vector<igIndex> _vhs = { vhs[vid], vhs[(vid + 1) % 4],vhs[(vid + 2) % 4] };
		qmesh->AddFace(_vhs.data(), _vhs.size());
		_vhs = { vhs[vid], vhs[(vid + 2) % 4],vhs[(vid + 3) % 4] };
		qmesh->AddFace(_vhs.data(), _vhs.size());
		res = true;
	}
	//去除邻接面为两个三角形+一个四边形的内结点
	for (igIndex vid = 0; vid < qmesh->GetNumberOfPoints(); vid++)
	{
		if (!qmesh->IsValidVert(vid))
			continue;
		auto nfhs = qmesh->GetVertNeighborFaces(vid);
		if (nfhs.Size != 3 || qmesh->IsOnBoundaryVert(vid))
			continue;
		int t = 0;
		vhs.resize(4);
		for (int i = 0; i < nfhs.Size; i++)
		{
			if (qmesh->GetFace(nfhs[i]).GetVertNum() == 3)
				t++;
			else
				qmesh->GetFaceVertIds(nfhs[i], vhs.data());
		}
		if (t != 2)
			continue;
		auto nehs = qmesh->GetVertNeighborEdges(vid);
		for (int i = 0; i < nehs.Size; i++)
		{
			t = 0;
			nfhs = qmesh->GetEdgeNeighborFaces(nehs[i]);
			for (int j = 0; j < nfhs.Size; j++)
				if (qmesh->GetFace(nfhs[j]).GetVertNum() == 3)
					t++;
			if (t == 2)
			{
				pvh = qmesh->GetVertFromEdge(vid, nehs[i]);
				break;
			}
		}
		for (int i = 0; i < vhs.size(); i++)
			if (vhs[i] == vid)
			{
				vhs[i] = pvh;
				break;
			}
		qmesh->DeleteVertex(vid, false);
		qmesh->AddFace(vhs.data(), vhs.size());
		res = true;
	}
	//去除有3个或4个邻接面且均为三角形的点
	for (igIndex vid = 0; vid < qmesh->GetNumberOfPoints(); vid++)
	{
		if (!qmesh->IsValidVert(vid))
			continue;
		auto nfhs = qmesh->GetVertNeighborFaces(vid);
		if (nfhs.Size < 3 || nfhs.Size > 4 || qmesh->IsOnBoundaryVert(vid))
			continue;
		int t = 0;
		for (int i = 0; i < nfhs.Size; i++)
			if (qmesh->GetFace(nfhs[i]).GetVertNum() == 3)
				t++;
		if (t != nfhs.Size)
			continue;
		vhs.resize(0);
		auto nvhs = qmesh->GetVertNeighborVerts(vid);
		if (nvhs.Size < 2)
			continue;
		for (int i = 0; i < nvhs.Size; i++)
			vhs.push_back(nvhs[i]);
		for (int i = 0; i < vhs.size() - 1; i++)
			for (int j = i + 1; j < vhs.size(); j++)
				if (qmesh->GetEdgeId(vhs[i], vhs[j]) != -1)
				{
					std::swap(vhs[i + 1], vhs[j]);
					break;
				}
		qmesh->DeleteVertex(vid, false);
		qmesh->AddFace(vhs.data(), vhs.size());
		res = true;
	}
	//单元闭合
	for (igIndex fid = 0; fid < qmesh->GetNumberOfFaces(); fid++)
	{
		if (!qmesh->IsValidFace(fid) || qmesh->GetFace(fid).GetVertNum() != 4)
			continue;
		vhs.resize(4);
		qmesh->GetFaceVertIds(fid, vhs.data());
		int idx = -1;
		for (int i = 0; i < 4 && idx < 0; i++)
		{
			if (qmesh->IsOnBoundaryVert(vhs[i]))
				continue;
			if (qmesh->GetVertNeighborFaces(vhs[i]).Size == 3)
			{
				idx = i;
				break;
			}
		}
		if (idx < 0)
			continue;
		auto tvhs = vhs;
		for (size_t i = 0; i < tvhs.size(); i++)
			vhs[i] = tvhs[(i + idx) % tvhs.size()];
		if (qmesh->IsOnBoundaryVert(vhs[2]))
			continue;
		if (!(qmesh->GetVertNeighborEdges(vhs[1]).Size >= 4 && qmesh->GetVertNeighborEdges(vhs[2]).Size == 3 && qmesh->GetVertNeighborEdges(vhs[3]).Size >= 4))
			continue;
		//检测闭合后是否会出现非流型面
		bool fg = true;
		auto nvhs = qmesh->GetVertNeighborVerts(vhs[2]);
		for (int i = 0; i < nvhs.Size && fg; i++)
		{
			if (nvhs[i] != vhs[0] && nvhs[i] != vhs[1] && nvhs[i] != vhs[3] && qmesh->GetEdgeId(nvhs[i], vhs[0]) >= 0)
				fg = false;
		}
		if (!fg)
			continue;
		//进行闭合
		vh1 = vhs[0];
		vh2 = vhs[2];
		mv = (qmesh->GetPoint(vh1) + qmesh->GetPoint(vh2)) / 2;
		auto nfhs = qmesh->GetVertNeighborFaces(vh2);
		std::vector<std::vector<igIndex>> nf_vhs;
		for (int i = 0; i < nfhs.Size; i++)
		{
			if (nfhs[i] == fid)
				continue;
			vhs.resize(qmesh->GetFace(nfhs[i]).GetVertNum());
			qmesh->GetFaceVertIds(nfhs[i], vhs.data());
			for (int j = 0; j < vhs.size(); j++)
			{
				if (vhs[j] == vh1)
					vhs[j] = -1;
				else if (vhs[j] == vh2)
					vhs[j] = vh1;
			}
			for (int j = 0; j < vhs.size();)
				if (vhs[j] == -1)
					vhs.erase(vhs.begin() + j);
				else
					j++;
			if (vhs.size() > 2)
				nf_vhs.push_back(vhs);
		}
		qmesh->DeleteVertex(vh2, false);
		for (auto& p : nf_vhs)
			qmesh->AddFace(p.data(), p.size());
		iGame::Point& _v = qmesh->GetPoint(vh1);
		_v[0] = mv[0];
		_v[1] = mv[1];
		_v[2] = mv[2];
		res = true;
	}

	clock_t t2 = clock();
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
	return res;
}

//网格光顺
void QuadDomainGeneratorAdFront::SurfaceSmoothing()
{
	std::cout << "Smoothing....";
	clock_t t1 = clock();

	int num_iter = smooth_iter;
	double step = smooth_step;
	//标记特征线上的点（特征线引导的分区生成，因此边界就是特征线）
	std::unordered_set<igIndex> featurevhs;
	for (igIndex eid = 0; eid < qmesh->GetNumberOfEdges(); eid++)
	{
		if (qmesh->IsValidEdge(eid) && qmesh->IsOnBoundaryEdge(eid))
		{
			std::vector<igIndex> vhs(2);
			qmesh->GetEdgeVertIds(eid, vhs.data());
			featurevhs.insert(vhs[0]);
			featurevhs.insert(vhs[1]);
		}
	}

	//面积计算
	std::function<double(igIndex)> Area = [&](igIndex fh)
		{
			double A = 0;
			std::vector<igIndex> vhs(qmesh->GetFace(fh).GetVertNum());
			if (vhs.size() < 3)
				return 0.0;
			qmesh->GetFaceVertIds(fh, vhs.data());
			//sort
			for (int i = 0; i < vhs.size() - 1; i++)
				for (int j = i + 1; j < vhs.size(); j++)
					if (qmesh->GetEdgeId(vhs[i], vhs[j]) != -1)
					{
						std::swap(vhs[i + 1], vhs[j]);
						break;
					}
			if (vhs.size() == 4)
				std::swap(vhs[2], vhs[vhs.size() - 1]);
			std::vector<iGame::Point> pts;
			for (int i = 0; i < vhs.size(); i++)
				pts.push_back(qmesh->GetPoint(vhs[i]));
			if (pts.size() == 3)
			{
				double a = (pts[0] - pts[1]).Norm();
				double b = (pts[1] - pts[2]).Norm();
				double c = (pts[2] - pts[0]).Norm();
				double p = (a + b + c) / 2;
				A = sqrt(p * (p - a) * (p - b) * (p - c));
			}
			else
			{
				iGame::Vector3d q1(0.5 - sqrt(3.0) / 6.0, 0.5 - sqrt(3.0) / 6.0, 0);
				iGame::Vector3d q2(0.5 + sqrt(3.0) / 6.0, 0.5 - sqrt(3.0) / 6.0, 0);
				iGame::Vector3d q3(0.5 - sqrt(3.0) / 6.0, 0.5 + sqrt(3.0) / 6.0, 0);
				iGame::Vector3d q4(0.5 + sqrt(3.0) / 6.0, 0.5 + sqrt(3.0) / 6.0, 0);
				auto f = [=](iGame::Vector3d v)
					{
						iGame::Vector3d su = (pts[1] - pts[0]) * (1 - v[1]) + (pts[3] - pts[2]) * v[1];
						iGame::Vector3d sv = (pts[2] - pts[0]) * (1 - v[0]) + (pts[3] - pts[1]) * v[0];
						return sqrt(pow(su.Norm(), 2) * pow(sv.Norm(), 2) - pow(su * sv, 2));
					};
				A = (f(q1) + f(q2) + f(q3) + f(q4)) / 4;
			}
			return A;
		};

	//质心计算
	std::function<iGame::Vector3d(igIndex)> MassCenter = [&](igIndex vh)
		{
			auto nfhs = qmesh->GetVertNeighborFaces(vh);
			iGame::Vector3d mc(0, 0, 0);
			double sum_A = 0.0;
			for (int i = 0; i < nfhs.Size; i++)
			{
				iGame::Vector3d pt(0, 0, 0);
				std::vector<igIndex> vhs(qmesh->GetFace(nfhs[i]).GetVertNum());
				if (vhs.size() < 3)
					continue;
				qmesh->GetFaceVertIds(nfhs[i], vhs.data());
				for (auto p : vhs)
					pt += qmesh->GetPoint(p);
				double A = Area(nfhs[i]);
				mc += pt * A / vhs.size();
				sum_A += A;
			}
			if (sum_A < 1e-10)
				mc = qmesh->GetPoint(vh);
			else
				mc /= sum_A;
			return mc;
		};

	//判断质心是否在1-邻域里面
	std::function<bool(igIndex, iGame::Vector3d)> IsInArea =
		[&](igIndex pvh, iGame::Vector3d mv)
		{
			if (isnan(mv[0]) || isnan(mv[1]) || isnan(mv[2]))
				return false;
			//判断移动前后是否发生面翻转即可
			auto nfhs = qmesh->GetVertNeighborFaces(pvh);
			for (int i = 0; i < nfhs.Size; i++)
			{
				std::vector<iGame::Vector3d> vs(2);
				int idx = 0;
				std::vector<igIndex> vhs(qmesh->GetFace(nfhs[i]).GetVertNum());
				qmesh->GetFaceVertIds(nfhs[i], vhs.data());
				for (auto vh : vhs)
				{
					if (vh != pvh && qmesh->GetEdgeId(pvh, vh) != -1)
					{
						vs[idx++] = qmesh->GetPoint(vh);
						if (idx == 2)
							break;
					}
				}
				iGame::Vector3d n1 = (vs[0] - qmesh->GetPoint(pvh)).Cross(vs[1] - qmesh->GetPoint(pvh));
				iGame::Vector3d n2 = (vs[0] - mv).Cross(vs[1] - mv);
				if (n1 * n2 <= 0)
					return false;
			}
			return true;
		};

	//网格顶点切向移动调整
	iGame::Vector3d v, mv, nv;
	Eigen::Vector3d x, mx, nx;
	while (num_iter--)
	{
		////std::cout << "vertices' tangent movement... | rest iterations: " << num_itr << "\n";
		for (igIndex vid = 0; vid < qmesh->GetNumberOfPoints(); vid++)
		{
			if (!qmesh->IsValidVert(vid) || featurevhs.find(vid) != featurevhs.end())
				continue;
			v = qmesh->GetPoint(vid);
			mv = MassCenter(vid);
			if (!IsInArea(vid, mv))
				continue;
			nv = qmesh->GetVertexNormal(vid);
			x = { v[0],v[1],v[2] };
			mx = { mv[0],mv[1],mv[2] };
			nx = { nv[0],nv[1],nv[2] };
			x = mx - x - nx.transpose() * (mx - x) * nx;
			mv = { x[0],x[1],x[2] };
			v += mv * step;
			if (isnan(mv[0]) || isnan(mv[1]) || isnan(mv[2]))
				continue;
			iGame::Point& _v = qmesh->GetPoint(vid);
			_v[0] = v[0];
			_v[1] = v[1];
			_v[2] = v[2];
		}
	}

	clock_t t2 = clock();
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
}

//投影回原表面
void QuadDomainGeneratorAdFront::ProjectionSurface()
{
	std::cout << "Projection to surface....";
	clock_t t1 = clock();

	std::string file_name;
	gmsh::model::getFileName(file_name);
	if (!file_name.empty())
	{
		//CAD物面投影
		for (igIndex vid = 0; vid < qmesh->GetNumberOfPoints(); vid++)
		{
			if (!qmesh->IsValidVert(vid))
				continue;
			iGame::Point& _v = qmesh->GetPoint(vid);
			std::vector<double> p{ _v[0], _v[1], _v[2] };
			std::vector<double> cp, pp;
			gmsh::model::getClosestPoint(2, pid + 1, p, cp, pp);
			_v[0] = cp[0];
			_v[1] = cp[1];
			_v[2] = cp[2];
		}
	}
	else
	{
		//AABB-Tree投影
		auto _map = [&](const tbb::blocked_range<uint32_t>& range) {
			for (uint32_t vid = range.begin(); vid < range.end(); ++vid)
			{
				if (!qmesh->IsValidVert(vid))
					continue;
				iGame::Point& _v = qmesh->GetPoint(vid);
				Vector3f p;
				p[0] = _v[0];
				p[1] = _v[1];
				p[2] = _v[2];
				Vector3f ab_nearst_point;
				abtree->findNearstPoint(p, ab_nearst_point);
				_v[0] = ab_nearst_point[0];
				_v[1] = ab_nearst_point[1];
				_v[2] = ab_nearst_point[2];
			}
			};
		int _numv = qmesh->GetNumberOfPoints();
		tbb::parallel_for(tbb::blocked_range<uint32_t>(0, _numv), _map);
	}

	clock_t t2 = clock();
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
}

inline void QuadDomainGeneratorAdFront::tree_insert(igIndex fh)
{
	double _min[3] = { DBL_MAX, DBL_MAX, DBL_MAX };
	double _max[3] = { -DBL_MAX, -DBL_MAX, -DBL_MAX };
	std::vector<igIndex> vhs(tmesh->GetFace(fh).GetVertNum());
	tmesh->GetFaceVertIds(fh, vhs.data());
	for (auto p : vhs)
	{
		iGame::Point v = tmesh->GetPoint(p);
		_min[0] = min(_min[0], v[0]);
		_min[1] = min(_min[1], v[1]);
		_min[2] = min(_min[2], v[2]);
		_max[0] = max(_max[0], v[0]);
		_max[1] = max(_max[1], v[1]);
		_max[2] = max(_max[2], v[2]);
	}
	tree.Insert(_min, _max, fh);
}

inline void QuadDomainGeneratorAdFront::tree_erase(igIndex fh)
{
	double _min[3] = { DBL_MAX, DBL_MAX, DBL_MAX };
	double _max[3] = { -DBL_MAX, -DBL_MAX, -DBL_MAX };
	std::vector<igIndex> vhs(tmesh->GetFace(fh).GetVertNum());
	tmesh->GetFaceVertIds(fh, vhs.data());
	for (auto p : vhs)
	{
		iGame::Point v = tmesh->GetPoint(p);
		_min[0] = min(_min[0], v[0]);
		_min[1] = min(_min[1], v[1]);
		_min[2] = min(_min[2], v[2]);
		_max[0] = max(_max[0], v[0]);
		_max[1] = max(_max[1], v[1]);
		_max[2] = max(_max[2], v[2]);
	}
	tree.Remove(_min, _max, fh);
}

inline void QuadDomainGeneratorAdFront::tree_search(std::vector<double>& _min, std::vector<double>& _max)
{
	std::function<bool(igIndex)> tree_search_callback = [&](igIndex fh)
		{
			tree_fhs.push_back(fh);
			return true;
		};
	tree_fhs.resize(0);
	tree.Search(_min.data(), _max.data(), tree_search_callback);
}

inline void QuadDomainGeneratorAdFront::tree_search(igIndex vh, int k)
{
	//将k-邻域三角形作为遍历区
	std::unordered_set<igIndex> LFHS;
	std::unordered_set<igIndex> vhs1, vhs2;
	vhs1.insert(vh);
	while (k--)
	{
		for (auto p : vhs1)
		{
			auto nvhs = tmesh->GetVertNeighborVerts(p);
			for (int i = 0; i < nvhs.Size; i++)
				vhs2.insert(nvhs[i]);
			auto nfhs = tmesh->GetVertNeighborFaces(p);
			for (int i = 0; i < nfhs.Size; i++)
				LFHS.insert(nfhs[i]);
		}
		vhs1 = vhs2;
		vhs2.clear();
	}
	tree_fhs.resize(0);
	for (auto p : LFHS)
		tree_fhs.push_back(p);
}