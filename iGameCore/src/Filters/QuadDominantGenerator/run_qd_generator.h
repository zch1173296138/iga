#pragma once
#include "iGameMeshAlgorithm.h"
#include "iGamePolyMesh.h"
#include "qdm_tools.h"
#include "run_instant_mesh_field.h"
/*
* 二分图法四边形占优
*/

IGAME_NAMESPACE_BEGIN
class QuadDominant : public iGameMeshAlgorithm {
	iGameDefineNewObjectMacro(QuadDominant, iGameMeshAlgorithm);
public:
	static QuadDominant* New() { return new QuadDominant; }
	~QuadDominant() {};

	const char* GetAlgorithmName() override {
		return "QuadDominantRemeshing";
	}

protected:
	QuadDominant() { };
	iGamePolyMesh* Mesh{ nullptr };

	bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
		// 输入数据从 inInfo 中获取，输出数据放到 outInfo
		if (!inInfo)
		{
			return false;
		}

		// 获取网格数据，inInfo->GetObject(MESH_KEY()) 得到 iGameObject 对象，
		// 通过向下转换得到想要的网格对象，注意该算法针对的网格种类，获取对应
		// 的类，如果不是该类或者该类的子类，则会返回 nullptr。
		iGameTriMesh* mesh = iGameTriMesh::SafeDownCast(inInfo->GetObject(MESH_KEY()));
		if (mesh == nullptr)
			return false;

		// TODO: 获取参数
		//通过面板获取自定义参数
		int qd_mode = inInfo->GetInt("qd_mode");//生成方法：0-二分图，1-前沿推进
		int tri_layer = inInfo->GetInt("tri_layer");//前沿推进三角形过渡起始层级
		double re_scale = inInfo->GetDouble("re_scale");//resize固定尺寸
		bool re_do_ang = inInfo->GetBool("re_do_ang");//resize是否进行二面角检测
		bool re_keep_feature = inInfo->GetBool("re_keep_feature");//resize是否保持输入特征线
		double crease_angle = inInfo->GetDouble("crease_angle"); //特征检测二面角
		int size_mode = inInfo->GetInt("size_mode");//尺寸模式：0-各向同性，1-各向异性，2-固定尺寸
		double sf_inner_cons_th = inInfo->GetDouble("sf_inner_cons_th");//内部尺寸约束
		double avl_sizeK = inInfo->GetDouble("avl_sizeK");//背景网格平均尺寸系数
		int smooth_iter = inInfo->GetInt("smooth_iter");//光顺迭代次数（小于1时不进行光顺）
		double smooth_step = inInfo->GetDouble("smooth_step");//光顺步长（小于等于0时不进行光顺）
		double max_angle = inInfo->GetDouble("max_angle") * PI / 180;//最大角
		double min_angle = inInfo->GetDouble("min_angle") * PI / 180;//最小角
		double para_collision = inInfo->GetDouble("para_collision"); //碰撞检测参数

		//固定参数
		double para_axis = inInfo->GetDouble("para_axis");  //法向平行于某个坐标面的容差
		double para_point = inInfo->GetDouble("para_point"); //侧边点投影计算的点的容差
		double para_edge = inInfo->GetDouble("para_edge"); //侧边点投影计算的边的容差
		double para_innerTri = inInfo->GetDouble("para_innerTri");//三角形内部点一周角之和的容差

		double avl_size = 0; //平均尺寸

		//处理前沿推进方法的参数
		if (qd_mode == 1)
		{
			if (tri_layer < 0)
				tri_layer = 0;
			re_scale = -1;
		}

		// 更新进度，会自动反应到界面
		this->UpdateProgress(0.01);

		// 初始化网格，表面网格对象初始只有点和面，需要自己手动建立边以及需要的连接关系
		mesh->RequestCellStatus();
		mesh->InitFaceDomain();

		this->UpdateProgress(0.1);
		//开始执行算法，进度相当于重新从0开始
		this->ResetProgressShiftScale();

		///////////////
		/**************************************四边形占优*************************************/
		//////////////

		//
		//设置固定尺寸==============================
		//
		std::cout << "resizing...\n";
		clock_t time1 = clock();

		//向量夹角
		std::function<double(iGame::Vector3d, iGame::Vector3d)> angle_vectors =
			[=](iGame::Vector3d v1, iGame::Vector3d v2)
			{
				double a = v1 * v2 / (v1.Norm() * v2.Norm());
				if (a < -1)a = -1;
				if (a > 1)a = 1;
				return acos(a);
			};

		int nk = 0;
		double avl = 0;

		if (mesh->DomainSize() < 2)
			re_do_ang = true;

		//标记边界和特征边
		mesh->meshBeids.clear();
		mesh->meshBvids.clear();
		if (re_do_ang && crease_angle >= 0)
		{
			double sizeAng = crease_angle * PI / 180;
			for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++)
			{
				if (!mesh->IsValidEdge(eid))
					continue;
				std::vector<igIndex> evhs(2);
				mesh->GetEdgeVertIds(eid, evhs.data());
				auto nfhs = mesh->GetEdgeNeighborFaces(eid);
				if (nfhs.Size != 2)
				{
					mesh->meshBeids.insert(eid);
					mesh->meshBvids.insert(evhs[0]);
					mesh->meshBvids.insert(evhs[1]);
					avl += (mesh->GetPoint(evhs[0]) - mesh->GetPoint(evhs[1])).Norm();
					nk++;
					continue;
				}
				//二面角计算
				std::vector<igIndex> vhs;
				vhs.push_back(evhs[0]);
				vhs.push_back(evhs[1]);
				for (int i = 0; i < nfhs.Size; i++)
				{
					std::vector<igIndex> _vhs(3);
					mesh->GetFaceVertIds(nfhs[i], _vhs.data());
					for (auto vh : _vhs)
						if (vh != vhs[0] && vh != vhs[1])
						{
							vhs.push_back(vh);
							break;
						}
				}
				iGame::Vector3d v0 = mesh->GetPoint(vhs[1]) - mesh->GetPoint(vhs[0]);
				iGame::Vector3d n1 = v0.Cross(mesh->GetPoint(vhs[2]) - mesh->GetPoint(vhs[0]));
				iGame::Vector3d n2 = (mesh->GetPoint(vhs[3]) - mesh->GetPoint(vhs[0])).Cross(v0);
				if ((n1 * n2) / (n1.Norm() * n2.Norm()) <= cos(sizeAng))
				{
					mesh->meshBeids.insert(eid);
					mesh->meshBvids.insert(evhs[0]);
					mesh->meshBvids.insert(evhs[1]);
					avl += (mesh->GetPoint(evhs[0]) - mesh->GetPoint(evhs[1])).Norm();
					nk++;
				}
			}
		}
		if (re_keep_feature)
		{
			for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++)
			{
				if (!mesh->IsValidEdge(eid) || mesh->meshBeids.count(eid))
					continue;
				std::vector<igIndex> evhs(2);
				mesh->GetEdgeVertIds(eid, evhs.data());
				auto nfhs = mesh->GetEdgeNeighborFaces(eid);
				if (nfhs.Size != 2 || mesh->faceD(nfhs[0]) != mesh->faceD(nfhs[1]))
				{
					mesh->meshBeids.insert(eid);
					mesh->meshBvids.insert(evhs[0]);
					mesh->meshBvids.insert(evhs[1]);
					avl += (mesh->GetPoint(evhs[0]) - mesh->GetPoint(evhs[1])).Norm();
					nk++;
				}
			}
		}

		//找边界线
		if (size_mode != 2 || re_scale <= 0 || nk == 0)
		{
			if (re_scale <= 0)
				std::cout << "Resize : no change.\n";
			if (nk == 0)
				std::cout << "Warn : no feature!!!\n";
		}
		else
		{
			avl /= nk;
			avl *= re_scale;
			//avl = 1.11152;
			avl_size = avl;
			std::cout << "The target size = " << avl_size << "\n";

			/******对于每一个分区，从角点出发做边界查找******/
			//存储角点
			std::unordered_set<igIndex> corner_vhs;
			for (igIndex vid = 0; vid < mesh->GetNumberOfPoints(); vid++)
			{
				if (!mesh->IsValidVert(vid) || !mesh->IsOnBoundaryVert(vid))
					continue;
				int m = 0;
				auto nehs = mesh->GetVertNeighborEdges(vid);
				for (int i = 0; i < nehs.Size; i++)
				{
					if (mesh->meshBeids.count(nehs[i]))
						m++;
				}
				if (m == 0)
					continue;
				if (m != 2)
				{
					corner_vhs.insert(vid);
				}
				else
				{
					//计算角度
					std::vector<iGame::Vector3d> vs;
					for (int i = 0; i < nehs.Size; i++)
					{
						if (mesh->IsOnBoundaryEdge(nehs[i]))
							vs.push_back(mesh->GetPoint(mesh->GetVertFromEdge(vid, nehs[i])) - mesh->GetPoint(vid));
					}
					if (angle_vectors(vs[0], vs[1]) < 3.0 * PI / 4)
						corner_vhs.insert(vid);
				}
			}
			//无角点边界（圆）
			std::unordered_set<igIndex> sdvhs;
			while (true)
			{
				bool isok = true;
				igIndex vh0, pvh;
				igIndex peh;
				//找一个非角点作为起始点
				for (auto vh : mesh->meshBvids)
				{
					if (sdvhs.count(vh) || corner_vhs.count(vh))
						continue;
					vh0 = vh;
					pvh = vh0;
					auto nehs = mesh->GetVertNeighborEdges(pvh);
					for (int i = 0; i < nehs.Size; i++)
					{
						if (!mesh->IsOnBoundaryEdge(nehs[i]))
							continue;
						peh = nehs[i];
						break;
					}
					sdvhs.insert(vh);
					isok = false;
					break;
				}
				if (isok)
					break;
				//继续找边界点，若不能达到角点，则设为角点
				while (true)
				{
					pvh = mesh->GetVertFromEdge(pvh, peh);
					if (pvh == vh0 || pvh < 0)
						break;
					if (corner_vhs.count(pvh) || sdvhs.count(pvh))
					{
						isok = true;
						break;
					}
					sdvhs.insert(pvh);
					bool fg = true;
					auto nehs = mesh->GetVertNeighborEdges(pvh);
					for (int i = 0; i < nehs.Size; i++)
					{
						if (mesh->IsOnBoundaryEdge(nehs[i]) && nehs[i] != peh)
						{
							peh = nehs[i];
							fg = false;
							break;
						}
					}
					if (fg)
						break;
				}
				if (!isok)
				{
					corner_vhs.insert(vh0);
				}
			}

			//查找分区边界
			std::unordered_set<igIndex> seleted_ehs;
			std::vector<std::vector<igIndex>> sevhs;
			for (auto cvh : corner_vhs)
			{
				//找起始边
				std::vector<igIndex> ehs;
				auto nehs = mesh->GetVertNeighborEdges(cvh);
				for (int i = 0; i < nehs.Size; i++)
				{
					if (seleted_ehs.find(nehs[i]) != seleted_ehs.end())
						continue;
					if (mesh->meshBeids.count(nehs[i]))
						ehs.push_back(nehs[i]);
				}
				if (ehs.empty())
					continue;
				//从每条起始边出发追踪边界线
				for (auto peh : ehs)
				{
					if (seleted_ehs.find(peh) != seleted_ehs.end())
						continue;
					igIndex eh = peh;
					std::vector<igIndex> evhs;
					igIndex pvh = mesh->GetVertFromEdge(cvh, eh);
					evhs.push_back(cvh);
					evhs.push_back(pvh);
					seleted_ehs.insert(eh);
					while (true)
					{
						//判断是否已到角点
						if (corner_vhs.find(pvh) != corner_vhs.end())
							break;
						//找下一条可连接边
						eh = -1;
						auto nehs = mesh->GetVertNeighborEdges(pvh);
						for (int i = 0; i < nehs.Size; i++)
						{
							if (seleted_ehs.count(nehs[i]) == 0 && mesh->meshBeids.count(nehs[i]) != 0)
							{
								eh = nehs[i];
								break;
							}
						}
						if (eh < 0)
							break;
						pvh = mesh->GetVertFromEdge(pvh, eh);
						evhs.push_back(pvh);
						seleted_ehs.insert(eh);
					}
					//将边保存
					sevhs.push_back(evhs);
				}
			}

			/***********************将每条边界线按照平均边长量化************************/
			int K, pid, ti;
			double d, ed, sumL;
			iGame::Point v1, v2, pv;
			igIndex peh, pvh, qvh, pfh;
			std::vector<igIndex> tvhs;
			for (int i = 0; i < sevhs.size(); i++)
			{
				tvhs = sevhs[i];
				sevhs[i].resize(0);
				sumL = 0.0;
				for (int j = 0; j < tvhs.size() - 1; j++)
					sumL += (mesh->GetPoint(tvhs[j]) - mesh->GetPoint(tvhs[j + 1])).Norm();
				K = int(sumL / avl);
				if (K % 2 != 0)
					K++;
				ed = sumL / K;
				ti = 0;
				sevhs[i].push_back(tvhs[0]);
				for (int j = 0; j < K - 1; j++)
				{
					d = 0;
					while (ti < tvhs.size() - 1)
					{
						v1 = mesh->GetPoint(tvhs[ti]);
						v2 = mesh->GetPoint(tvhs[ti + 1]);
						if (abs(d + (v1 - v2).Norm() - ed) < ed * 0.01)
						{
							sevhs[i].push_back(tvhs[ti + 1]);
							ti++;
							break;
						}
						else if (d + (v1 - v2).Norm() > ed)
						{
							pv = v1 + (v2 - v1).Normalized() * (ed - d);
							pvh = mesh->AddVertex(pv);
							sevhs[i].push_back(pvh);
							//split
							peh = mesh->GetEdgeId(tvhs[ti], tvhs[ti + 1]);
							auto nfhs = mesh->GetEdgeNeighborFaces(peh);
							std::vector<std::vector<igIndex>> nf_vhs;
							std::vector<int> nf_pids;
							for (int k = 0; k < nfhs.Size; k++)
							{
								std::vector<igIndex> _vhs(3);
								mesh->GetFaceVertIds(nfhs[k], _vhs.data());
								for (auto p : _vhs)
									if (p != tvhs[ti] && p != tvhs[ti + 1])
									{
										qvh = p;
										break;
									}
								int flag = -1;
								for (int i = 0; i < 3; i++) {
									if (_vhs[i] == tvhs[ti] && _vhs[(i + 1) % 3] == tvhs[ti + 1]) {
										flag = 1;
										break;
									}
								}
								if (flag == 1) {
									nf_vhs.push_back({ qvh,tvhs[ti],pvh });
									nf_vhs.push_back({ qvh,pvh,tvhs[ti + 1] });
								}
								else {
									nf_vhs.push_back({ qvh,tvhs[ti+1],pvh });
									nf_vhs.push_back({ qvh,pvh,tvhs[ti] });
								}
								//nf_vhs.push_back({ qvh,pvh,tvhs[ti] });
								//nf_vhs.push_back({ qvh,pvh,tvhs[ti + 1] });
								pid = mesh->faceD(nfhs[k]);
								nf_pids.push_back(pid);
								nf_pids.push_back(pid);
							}
							mesh->DeleteEdge(peh, false);
							for (int k = 0; k < nf_vhs.size(); k++)
							{
								igIndex _fh = mesh->AddFace(nf_vhs[k].data(), nf_vhs[k].size());
								mesh->setFaceD(_fh, nf_pids[k]);
							}
							mesh->meshBeids.erase(peh);
							mesh->meshBeids.insert(mesh->GetEdgeId(tvhs[ti], pvh));
							mesh->meshBeids.insert(mesh->GetEdgeId(pvh, tvhs[ti + 1]));
							tvhs[ti] = pvh;
							break;
						}
						d += (v1 - v2).Norm();
						ti++;
					}
				}
				sevhs[i].push_back(tvhs.back());
			}

			//标记边界点
			mesh->meshBvids.clear();
			for (int i = 0; i < sevhs.size(); i++)
			{
				for (int j = 0; j < sevhs[i].size(); j++)
				{
					mesh->meshBvids.insert(sevhs[i][j]);
				}
			}
		}
		clock_t time2 = clock();
		std::cout << "resizing done. Time cost: " << time2 - time1 << "ms.\n";

		this->UpdateProgress(0.2);

		//
		//标架场求解==============================
		//
		std::cout << "computing crossfield by instant-meshes...\n";
		time1 = clock();

		//initial
		std::vector<std::vector<int>> faces;
		std::vector<Eigen::Vector3d> vertexs;
		std::unordered_map<igIndex, int> vh2idx;
		std::vector<std::pair<int, int>> boundary_vids; //特征边
		for (igIndex fid = 0; fid < mesh->GetNumberOfFaces(); fid++)
		{
			if (!mesh->IsValidFace(fid))
				continue;
			std::vector<int> vex;
			igIndex vids[3];
			mesh->GetFaceVertIds(fid, vids);
			if (vids == nullptr)
				continue;
			for (int i = 0; i < 3; i++)
			{
				if (!vh2idx.count(vids[i]))
				{
					vh2idx[vids[i]] = vertexs.size();
					iGame::Point v = mesh->GetPoint(vids[i]);
					vertexs.push_back({ v[0],v[1],v[2] });
				}
				vex.push_back(vh2idx[vids[i]]);
			}
			faces.push_back(vex);
		}
		for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++)
		{
			if (mesh->IsValidEdge(eid) && mesh->IsOnBoundaryEdge(eid))
			{
				igIndex vids[2];
				mesh->GetEdgeVertIds(eid, vids);
				boundary_vids.push_back({ vh2idx[vids[0]],vh2idx[vids[1]] });
			}
		}

		std::vector<Eigen::Vector3d> normals; //输出的点法向
		std::vector<Eigen::Vector3d> fdirs; //输出的点标架的0-方向
		//proccessing
		//boundary_vids.clear();
		//crease_angle = -1.0;
		run_instant_meshes(faces, vertexs, normals, fdirs, crease_angle, boundary_vids);

		int sn = 0;
		for (int i = 0; i < fdirs.size(); i++)
		{
			double t = fdirs[i].norm();
			if (t < 1e-8 || isnan(t))
				sn++;
		}
		//output fields
		std::unordered_map<igIndex, std::vector<iGame::Vector3d>> crossfields; //点标架
		for (igIndex vid = 0; vid < mesh->GetNumberOfPoints(); vid++)
		{
			if (!mesh->IsValidVert(vid))
				continue;
			int id = vh2idx[vid];
			std::vector<iGame::Vector3d> fds(4);
			fds[0] = { fdirs[id].x(),fdirs[id].y() ,fdirs[id].z() };
			if (fds[0].Norm() < 1e-8)
			{
				auto nvhs = mesh->GetVertNeighborVerts(vid);
				for (int i = 0; i < nvhs.Size; i++)
				{
					auto fd = fdirs[vh2idx[nvhs[i]]];
					if (fd.norm() > 1e-8)
					{
						fds[0] = { fd.x(),fd.y(),fd.z() };
						break;
					}
				}
			}
			fds[0].Normalize();
			iGame::Vector3d nv = { normals[id].x(),normals[id].y(),normals[id].z() };
			for (int k = 1; k < 4; k++)
				fds[k] = (nv.Cross(fds[k - 1])).Normalized();
			crossfields[vid] = fds;
			mesh->SetVertexNormal(vid, nv);
		}

		time2 = clock();
		std::cout << "instant-meshs-field done. Time cost: " << time2 - time1 << "ms.\n";

		this->UpdateProgress(0.3);
		//
		//尺寸场求解=======================================
		//

		std::cout << "computeSizingFields...\n";
		time1 = clock();

		//初始化四边形占优数据结构
		QDT* qdt = new QDT();
		qdt->loadMesh(mesh); //加载网格
		qdt->v_crossfields = crossfields;//加载标架场
		//qdt->savevfield();//保存点标架
		//qdt->loadvfield();//加载点标架
		//qdt->savetrimeshandfieldandfeature();//保存三角网格和点标架,约束点
		qdt->buildTMesh(); //构建分区结构
		
		if (avl_size <= 0) //计算三角网格平均尺寸
		{
			avl_size = 0;
			int ecnt = 0;
			for (igIndex eid = 0; eid < mesh->GetNumberOfEdges(); eid++)
			{
				if (!mesh->IsValidEdge(eid))
					continue;
				avl_size += mesh->GetEdgeLength(eid);
				ecnt++;
			}
			if (avl_size == 0 || ecnt == 0)
				return false;
			avl_size = avl_sizeK * avl_size / ecnt;
		}

		//生成尺寸场
		if (size_mode == 0)
			qdt->computeSizingFields(sf_inner_cons_th, avl_size);
		else if (size_mode == 1)
			qdt->computeSizingFieldsAni(sf_inner_cons_th, avl_size);
		else
			qdt->computeSizingFieldsConstant(avl_size);

		time2 = clock();
		std::cout << "computeSizingFields done. Time cost: " << time2 - time1 << "ms.\n";

		this->UpdateProgress(0.4);

		//
		//生成四边形占优网格=======================================
		//

		time1 = clock();
		std::cout << "running QuadDominantGenerator";

		bool asy_ani = size_mode == 1 ? true : false;
		if (qd_mode == 0)
		{
			std::cout << "-BIP...\n";
			qdt->genStructuralDominanceMeshBIP(asy_ani, smooth_iter, smooth_step, max_angle, min_angle, para_collision, para_axis, para_point, para_edge, para_innerTri);
		}
		else
		{
			std::cout << "-ADF...\n";
			qdt->genStructuralDominanceMeshADF(tri_layer, smooth_iter, smooth_step, max_angle, min_angle, para_axis, para_point, para_edge, para_innerTri);
		}
		// output mesh
		outInfo->Add(MESH_KEY(), qdt->getMesh());
		outInfo->Add(DATASET_KEY(), qdt->getDataSet());
		//qdt->savetrimeshandfieldandfeature();;
		delete qdt;
		time2 = clock();
		std::cout << "QuadDominantGenerator done. Time cost: " << time2 - time1 << "ms.\n";

		//结束，进度为1
		this->UpdateProgress(1.0);
		return true;
	}

};
IGAME_NAMESPACE_END