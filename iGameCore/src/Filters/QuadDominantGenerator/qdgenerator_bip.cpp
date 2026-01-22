#include "qdgenerator_bip.h"
#include <tbb/tbb.h>
#include <Eigen/Dense>
#include <gmsh/include/gmsh.h>

//#define COUT_INFO

QuadDomainGeneratorBipartite::QuadDomainGeneratorBipartite()
{
	surfaceMesh = nullptr;
	abtree = nullptr;
	smooth_iter = 10;
	smooth_step = 0.1;
	max_angle = 0.833 * PI;
	min_angle = 1.0 * PI / 6;
	para_collision = 0.7;
	para_axis = 1e-8;
	para_point = 0.005;
	para_edge = 0.005;
	para_innerTri = 1e-4;
	pid = 0;
}

QuadDomainGeneratorBipartite::~QuadDomainGeneratorBipartite()
{
	if (abtree != nullptr)
		delete abtree;
}

//初始化
void QuadDomainGeneratorBipartite::initial(int _pid, iGame::iGamePolyMesh* _surfaceMesh,
	std::unordered_map<igIndex, std::vector<iGame::Vector3d>>& _fields,
	std::unordered_map<igIndex, std::vector<double>>& _sizings,
	bool _asy_ani,
	int _smooth_iter, double _smooth_step,
	double _max_angle, double _min_angle,
	double _para_collision,
	double _para_axis,
	double _para_point,
	double _para_edge,
	double _para_innerTri)
{
	pid = _pid;
	surfaceMesh = _surfaceMesh;
	fields = _fields;
	sizings = _sizings;
	asy_ani = _asy_ani;
	smooth_iter = _smooth_iter;
	smooth_step = _smooth_step;
	max_angle = _max_angle;
	min_angle = _min_angle;
	para_collision = _para_collision;
	para_axis = _para_axis;
	para_point = _para_point;
	para_edge = _para_edge;
	para_innerTri = _para_innerTri;

	//初始化边界点队列
	std::unordered_set<igIndex> sdvhs;
	int b_state = 0;
	while (true)
	{
		//找一个角点作为起始点
		igIndex svh = -1;
		igIndex seh = -1;
		double ang = 0;
		for (auto vh : surfaceMesh->meshBvids)
		{
			ang = angle_boundary(vh);
			if (ang > 3.0 * PI / 4 && ang < 5.0 * PI / 4)
				continue;
			if (sdvhs.count(vh))
			{
				bool fg = true;
				auto nehs = surfaceMesh->GetVertNeighborEdges(vh);
				for (int i = 0; i < nehs.Size; i++)
				{
					if (surfaceMesh->meshBeids.count(nehs[i]) && !sdvhs.count(surfaceMesh->GetVertFromEdge(vh, nehs[i])))
					{
						seh = nehs[i];
						fg = false;
						break;
					}
				}
				if (fg)
					continue;
			}
			if (!bipartites.count(vh))
				b_state = 0;
			else
				b_state = bipartites[vh];
			svh = vh;
			break;
		}
		if (svh < 0)//是圆边界，随便找一个边界点为起始点
		{
			for (auto vh : surfaceMesh->meshBvids)
			{
				if (sdvhs.count(vh))
					continue;
				bool fg = true;
				auto nehs = surfaceMesh->GetVertNeighborEdges(vh);
				for (int i = 0; i < nehs.Size; i++)
				{
					if (surfaceMesh->meshBeids.count(nehs[i]))
					{
						seh = nehs[i];
						fg = false;
						break;
					}
				}
				if (fg)
					continue;
				ang = PI;
				svh = vh;
				b_state = 0;
				break;
			}
		}
		if (svh < 0)
			break;
		//设置起始点属性
		if (!sdvhs.count(svh))
		{
			sdvhs.insert(svh);
			qbvhs.push(svh);
			boundaryVerts0.insert(svh);
			//二分标记
			bipartites[svh] = b_state;
			//设置包围盒
			ptree_insert(svh);
			//标记推进方向（小角不推进）
			if (ang < 2.0 * PI / 3 || ang > 5.0 * PI / 4)
				front_dirs[svh] = { false,false,false,false };
			else
				front_dirs[svh] = { true,true,true,true };
		}
		//继续找边界点
		igIndex pvh = svh;
		igIndex peh = seh;
		while (true)
		{
			pvh = surfaceMesh->GetVertFromEdge(pvh, peh);
			if (pvh == svh || pvh < 0 || sdvhs.count(pvh))
				break;
			sdvhs.insert(pvh);
			bool isok = true;
			auto nehs = surfaceMesh->GetVertNeighborEdges(pvh);
			for (int i = 0; i < nehs.Size; i++)
			{
				if (surfaceMesh->meshBeids.count(nehs[i]) && nehs[i] != peh)
				{
					peh = nehs[i];
					isok = false;
					break;
				}
			}
			//if (isok)
			//	break;
			if (!surfaceMesh->meshBvids.count(pvh))
				continue;
			qbvhs.push(pvh);
			boundaryVerts0.insert(pvh);
			//二分标记
			b_state = (b_state + 1) % 2;
			bipartites[pvh] = b_state;
			//设置包围盒
			ptree_insert(pvh);
			//标记推进方向（小角不推进）
			ang = angle_boundary(pvh);
			if (ang < 2.0 * PI / 3)
				front_dirs[pvh] = { false,false,false,false };
			else
				front_dirs[pvh] = { true,true,true,true };
			if (isok)
				break;
		}
	}
	//初始化RTree
	for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
	{
		if (surfaceMesh->IsValidFace(fid))
			ftree_insert(fid);
	}

	//初始化AABB-Tree
	std::vector<Vector3f> point_set;
	point_set.clear();
	for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
	{
		if (!surfaceMesh->IsValidFace(fid))
			continue;
		std::vector<igIndex> vhs(3);
		surfaceMesh->GetFaceVertIds(fid, vhs.data());
		for (auto vh : vhs)
		{
			iGame::Point v = surfaceMesh->GetPoint(vh);
			Vector3f p;
			p[0] = float(v[0]);
			p[1] = float(v[1]);
			p[2] = float(v[2]);
			point_set.push_back(p);
		}
	}
	abtree = new AABB_Tree(point_set);
}

//执行四边形占优网格生成
void QuadDomainGeneratorBipartite::run()
{
	//std::cout << surfaceMesh->meshBvids.size() << "666" << std::endl;
	//std::cout << qbvhs.size() <<"666" << std::endl;
	//std::cout << surfaceMesh->meshBeids.size() << "666" << std::endl;
	//return;
	generatePositionField();//生成位置场
    //return;
	removeOrigionVertices();//移除原始网格顶点
	//return;
	//dansetri();//单色三角形
	ExtractQuadDominantMesh();//提取四边形占优网格
	//return;
	repairGaps();//缝处理
	//return;

	optTopology1();
	tritoquad();//边界三角变四边形
	tritoquad();//边界三角变四边形
	tritoquad();//边界三角变四边形
	optTopology2();
	optTopology2();
	optTopology2();
	SurfaceSmoothing();//光顺 
	optTopology2();
	optTopology3();
	SurfaceSmoothing();//光顺 
	optTopology2();
	repairGaps();//缝处理
	tritoquad();//边界三角变四边形
	optTopology3();
	SurfaceSmoothing();//光顺 
	
	//if (smooth_iter > 0 && smooth_step > 0)
	//{
	//	int num_iter = 2;
	//	bool iscontinue = true, is_first = true;
	//	while (iscontinue && num_iter--)
	//	{
	//		iscontinue = optTopology();//拓扑优化
	//		if (is_first || iscontinue)
	//			SurfaceSmoothing();//光顺 
	//		is_first = false;
	//	}
	//}
	//else
	//	optTopology();//拓扑优化
	//ProjectionSurface();//投影回原表面

	//optTopology();//拓扑优化
	ProjectionSurface();//投影回原表面
	//计算四边形平均雅可比
	//int fnum1 = surfaceMesh->GetNumberOfFaces();
	//int qnum = 0;
	//double Jacobian = 0.0;
	//for (igIndex fid = 0; fid < fnum1; fid++) {
	//	if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
	//		continue;
	//	qnum++;
	//	double j = getfaceJacobian(fid);
	//	if (j > 1) j = 1;
	//	Jacobian += j;
	//}
	//std::cout << "Q:" << Jacobian <<" "<< Jacobian / qnum << std::endl;
	
	//计算平均投影次数
	std::cout << getBipartites().size() <<" "<< touying <<" "<< touying * 1.0 / getBipartites().size() << std::endl;
}

//生成位置场
void QuadDomainGeneratorBipartite::generatePositionField()
{
#ifdef COUT_INFO
	std::cout << "generatePositionField......";
#endif
	clock_t t1 = clock();
	std::vector<igIndex> rePL;
	int nums = qbvhs.size();
	// 将队列中的元素放入 vector
	while (!qbvhs.empty()) {
		rePL.push_back(qbvhs.front());  // 将队列的前端元素添加到 vector
		PHunger[qbvhs.front()] = 0;//设置饥饿度
		qbvhs.pop();  // 从队列中移除该元素
	}
	//for (size_t i = 0; i < rePL.size() - 1; i++) {
	//	for (size_t j = i + 1; j < rePL.size(); j++) {
	//		if (isconnect(rePL[i], rePL[j])) {
	//			std::swap(rePL[i + 1], rePL[j]);
	//			break;
	//		}
	//	}
	//}
	updatePL(rePL,0);
	for (size_t i = 0; i < POINTLIST.size(); ++i) {
		igIndex index = POINTLIST[i].first;  // 获取 pair 的第一个元素
		qbvhs.push(index);
	}
	rePL.clear();
	POINTLIST.clear();
	//前沿推进生成位置点
	//int num_kl = 0;//for debug
	int cnt = 1;
	while (!qbvhs.empty())
	{
		igIndex pvh = qbvhs.front();
		qbvhs.pop();
		int b_state = (bipartites[pvh] + 1) % 2;
		std::vector<bool> dir_isok = front_dirs[pvh];
		std::vector<iGame::Vector3d> dirs = fields[pvh];
		std::vector<double> rs = sizings[pvh];
		for (int i = 0; i < 4; i++)
		{
			if (!dir_isok[i] || isnan(rs[i]))
				continue;
			igIndex qvh = -1;
			//std::cout << "\npvh=" << pvh << ", r=" << rs[i] << ", i=" << i << "\n";
			if (!getPos(pvh, dirs[(i + 1) % 4], dirs[i], rs[i], qvh))
				continue;
			//qbvhs.push(qvh);
			rePL.push_back(qvh);
			PHunger[qvh] = 0;
			if (boundaryVerts0.count(pvh))
				boundaryVerts1.insert(qvh);
			//二分标记
			bipartites[qvh] = b_state;
			//设置包围盒
			ptree_insert(qvh);
			//标记推进方向
			std::vector<bool> dir(4, true);
			iGame::Vector3d dv = (surfaceMesh->GetPoint(pvh) - surfaceMesh->GetPoint(qvh)).Normalized();
			int fdi = 0;
			double mind = DBL_MAX, d = 0;
			for (int j = 0; j < 4; j++)
			{
				d = angle_vectors(dv, fields[qvh][j]);
				if (d < mind)
				{
					mind = d;
					fdi = j;
				}
			}
			dir[fdi] = false;
			front_dirs[qvh] = dir;
			//num_kl++;
			////std::cout << num_kl << "\n";
			//if (num_kl == 157)
			//	//std::cout << "deg\n";
			//if (num_kl == 158)
			//	return;
		}
		//if (cnt <=1 && qbvhs.size() == 0) {//过渡层
		//	updatePL(rePL, cnt);
		//	for (size_t i = 0; i < POINTLIST.size(); ++i) {
		//		igIndex index = POINTLIST[i].first;  // 获取 pair 的第一个元素
		//		qbvhs.push(index);
		//	}
		//	rePL.clear();
		//	POINTLIST.clear();
		//	nums = qbvhs.size();
		//	cnt++;
		//}
		if (qbvhs.size()==1*nums/2) {//可更改
			while (!qbvhs.empty()) {
				rePL.push_back(qbvhs.front());  // 将队列的前端元素添加到 vector
				PHunger[qbvhs.front()]++;
				qbvhs.pop();  // 从队列中移除该元素
			}
			updatePL(rePL,cnt);
			for (size_t i = 0; i < POINTLIST.size(); ++i) {
				igIndex index = POINTLIST[i].first;  // 获取 pair 的第一个元素
				qbvhs.push(index);
			}
			rePL.clear();
			POINTLIST.clear();
			nums = qbvhs.size();
		}
	}

	clock_t t2 = clock();
#ifdef COUT_INFO
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
#endif
}

//去除原背景网格顶点
void QuadDomainGeneratorBipartite::removeOrigionVertices()
{
#ifdef COUT_INFO
	std::cout << "removeOrigionVertices......";
#endif
	clock_t t1 = clock();

	for (auto e : surfaceMesh->meshBeids) {
		std::vector<igIndex> evhs(2);
		surfaceMesh->GetEdgeVertIds(e, evhs.data());
		yueshuev.insert(evhs[0]);
		yueshuev.insert(evhs[1]);
	}
	//剔除未染色的三角形内点
	bool iscontinue = false;
	while (iscontinue)
	{
		iscontinue = false;
		for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
		{
			if (!surfaceMesh->IsValidVert(vid) || bipartites.count(vid) || surfaceMesh->IsOnBoundaryVert(vid))
				continue;
			auto nfhs = surfaceMesh->GetVertNeighborFaces(vid);
			if (nfhs.Size != 3)continue;
			bool isok = true;
			for (int i = 0; i < nfhs.Size; i++)
			{
				if (surfaceMesh->GetFace(nfhs[i]).GetVertNum() != 3)
				{
					isok = false;
					break;
				}
			}
			if (!isok)continue;
			//delete v
			std::vector<igIndex> vhs;
			auto nehs = surfaceMesh->GetVertNeighborEdges(vid);
			for (int i = 0; i < nehs.Size; i++)
				vhs.push_back(surfaceMesh->GetVertFromEdge(vid, nehs[i]));
			surfaceMesh->DeleteVertex(vid, false);
			surfaceMesh->AddFace(vhs.data(), vhs.size());
			iscontinue = true;
		}
	}
	bool do_loop = true;
	while (do_loop)
	{
		do_loop = false;
		//通过边塌缩的方式去除原始网格点
		iscontinue = true;
		while (iscontinue)
		{
			iscontinue = false;
			//按边长较短优先塌缩
			std::vector<std::pair<igIndex, double>> seleted_eids;
			for (igIndex eid = 0; eid < surfaceMesh->GetNumberOfEdges(); eid++)
			{
				if (!surfaceMesh->IsValidEdge(eid))
					continue;
				std::vector<igIndex> evhs(2);
				surfaceMesh->GetEdgeVertIds(eid, evhs.data());
				if (bipartites.count(evhs[0]) + bipartites.count(evhs[1]) != 1)//边的两个顶点有且只有一个未染色点
					continue;
				//if (!bipartites.count(evhs[0]) && yueshuev.count(evhs[0]) && !surfaceMesh->meshBeids.count(eid))
				//	continue;
				//if (!bipartites.count(evhs[1]) && yueshuev.count(evhs[1]) && !surfaceMesh->meshBeids.count(eid))
				//	continue;
				seleted_eids.push_back({ eid,(surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[1])).Norm() });
			}
			std::sort(seleted_eids.begin(), seleted_eids.end(), [](std::pair<igIndex, double>& a, std::pair<igIndex, double>& b) {return a.second < b.second; });
			for (auto& sed : seleted_eids)
			{
				igIndex eid = sed.first;
				if (!surfaceMesh->IsValidEdge(eid))
					continue;
				std::vector<igIndex> evhs(2);
				surfaceMesh->GetEdgeVertIds(eid, evhs.data());
				//vh2->vh1
				if (!bipartites.count(evhs[0]))
					std::swap(evhs[0], evhs[1]);
				if (!IsCollapseOk(eid, evhs[0], evhs[1]))
					continue;
				//collapse
				std::vector<igIndex> nvhs;
				auto nehs = surfaceMesh->GetVertNeighborEdges(evhs[1]);
				for (int i = 0; i < nehs.Size; i++)
				{
					if (!surfaceMesh->meshBeids.count(nehs[i]))
						continue;
					surfaceMesh->meshBeids.erase(nehs[i]);
					igIndex vh = surfaceMesh->GetVertFromEdge(evhs[1], nehs[i]);
					if (vh != evhs[0])
						nvhs.push_back(vh);
				}
				auto nfhs = surfaceMesh->GetVertNeighborFaces(evhs[1]);
				std::vector<std::vector<igIndex>> nf_vhs;
				for (int i = 0; i < nfhs.Size; i++)
				{
					std::vector<igIndex> vhs(3);
					surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
					for (int j = 0; j < vhs.size(); j++)
					{
						if (vhs[j] == evhs[0])
							vhs[j] = -1;
						else if (vhs[j] == evhs[1])
							vhs[j] = evhs[0];
					}
					for (int j = 0; j < vhs.size();)
					{
						if (vhs[j] == -1)
							vhs.erase(vhs.begin() + j);
						else
							j++;
					}
					if (vhs.size() > 2)
						nf_vhs.push_back(vhs);
				}
				surfaceMesh->DeleteVertex(evhs[1], false);
				for (auto& p : nf_vhs)
					surfaceMesh->AddFace(p.data(), p.size());
				for (auto& vh : nvhs)
				{
					igIndex eh = surfaceMesh->GetEdgeId(vh, evhs[0]);
					if (eh >= 0)
						surfaceMesh->meshBeids.insert(eh);
				}
				iscontinue = true;
				do_loop = true;
			}
		}
		//通过flip操作去除角度过大的三角形
		iscontinue = true;
		while (iscontinue)
		{
			iscontinue = false;
			for (igIndex eid = 0; eid < surfaceMesh->GetNumberOfEdges(); eid++)
			{
				if (!surfaceMesh->IsValidEdge(eid))
					continue;
				if (flip(eid) >= 0)
				{
					iscontinue = true;
					do_loop = true;
				}
			}
		}
	}
	////翻转边界点连接的多余边
	//for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
	//{
	//	if (surfaceMesh->IsValidVert(vid) && boundaryVerts0.count(vid))
	//	{
	//		auto nehs = surfaceMesh->GetVertNeighborEdges(vid);
	//		for (int i = 0; i < nehs.Size; i++)
	//			flipRestB(nehs[i], vid);
	//	}
	//}

	clock_t t2 = clock();
#ifdef COUT_INFO
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
#endif
}

//提取四边形占优网格
void QuadDomainGeneratorBipartite::ExtractQuadDominantMesh()
{
#ifdef COUT_INFO
	std::cout << "ExtractQuadDominantMesh......";
#endif
	clock_t t1 = clock();
	/****************通过删除两端点同色的边来提取四边形占优网格******************/

	//同色边及合并优先级（值越大越低）
	std::vector<std::pair<igIndex, double>> slt_ehs;
	for (igIndex eid = 0; eid < surfaceMesh->GetNumberOfEdges(); eid++)
	{
		if (!surfaceMesh->IsValidEdge(eid) || surfaceMesh->meshBeids.count(eid))//约束边不能合并
			continue;
		std::vector<igIndex> evhs(2);
		surfaceMesh->GetEdgeVertIds(eid, evhs.data());
		//if (!bipartites.count(evhs[0]) || !bipartites.count(evhs[1]) || (bipartites[evhs[0]] != bipartites[evhs[1]]))
		//	continue;
		auto nfhs = surfaceMesh->GetEdgeNeighborFaces(eid);
		if (nfhs.Size != 2 || surfaceMesh->GetFace(nfhs[0]).GetVertNum() != 3 || surfaceMesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		for (int i = 0; i < nfhs.Size; i++)
		{
			std::vector<igIndex> vhs(3);
			surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
			for (int j = 0; j < vhs.size(); j++)
			{
				if (vhs[j] != evhs[0] && vhs[j] != evhs[1])
				{
					evhs.emplace_back(vhs[j]);
					break;
				}
			}
		}
		double adf = 0;
		iGame::Vector3d va, vb;
		va = surfaceMesh->GetPoint(evhs[1]) - surfaceMesh->GetPoint(evhs[0]);
		vb = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle) //大角不合并
			continue;
		adf += abs(alpha - 0.5 * PI);
		va = surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[1]);
		vb = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle) //大角不合并
			continue;
		adf += abs(alpha - 0.5 * PI);
		if (!bipartites.count(evhs[0]) || !bipartites.count(evhs[1]) || (bipartites[evhs[0]] != bipartites[evhs[1]]))
			adf *= 3;
		slt_ehs.push_back({ eid,adf });
	}
	std::sort(slt_ehs.begin(), slt_ehs.end(), [](std::pair<igIndex, double>a, std::pair<igIndex, double>b) {return a.second < b.second; });

	//合并三角形
	for (auto& e : slt_ehs)
	{
		auto nfhs = surfaceMesh->GetEdgeNeighborFaces(e.first);
		if (nfhs.Size != 2 || surfaceMesh->GetFace(nfhs[0]).GetVertNum() != 3 || surfaceMesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		std::vector<igIndex> evhs(2);
		surfaceMesh->GetEdgeVertIds(e.first, evhs.data());
		//for (int i = 0; i < nfhs.Size; i++)
		//{
		//	std::vector<igIndex> vhs(3);
		//	surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
		//	for (int j = 0; j < vhs.size(); j++)
		//	{
		//		if (vhs[j] != evhs[0] && vhs[j] != evhs[1])
		//		{
		//			evhs.emplace_back(vhs[j]);
		//			break;
		//		}
		//	}
		//}
		//std::swap(evhs[1], evhs[2]);
		std::vector<igIndex> vhs(4);
		igIndex v1 = evhs[0], v2 = evhs[1];
		vhs[0] = v1;
		vhs[2] = v2;
		for (int i = 0; i < nfhs.Size; i++) {
			std::vector<igIndex> vex(3);
			surfaceMesh->GetFaceVertIds(nfhs[i], vex.data());
			for (int j = 0; j < vex.size(); j++) {
				if (vex[j] == v2 && vex[(j + 1) % vex.size()] == v1) {
					vhs[1] = vex[(j + 2) % vex.size()];
					break;
				}
			}
			for (int j = 0; j < vex.size(); j++) {
				if (vex[j] == v1 && vex[(j + 1) % vex.size()] == v2) {
					vhs[3] = vex[(j + 2) % vex.size()];
					break;
				}
			}
		}
		surfaceMesh->DeleteEdge(e.first, false);
		//surfaceMesh->AddFace(evhs.data(), evhs.size());
		surfaceMesh->AddFace(vhs.data(), vhs.size());
	}

	clock_t t2 = clock();
#ifdef COUT_INFO
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
#endif
}

//向量夹角
inline double QuadDomainGeneratorBipartite::angle_vectors(iGame::Vector3d v1, iGame::Vector3d v2)
{
	double a = v1 * v2 / (v1.Norm() * v2.Norm());
	if (a < -0.999999)a = -1.0;
	if (a > 0.999999)a = 1.0;
	//if (isnan(a))
	//	//std::cout << "-------------------------------------nan: " << a << "\n";
	return acos(a);
};
inline double QuadDomainGeneratorBipartite::angle_boundary(igIndex vh)
{
	//计算角度
	std::vector<iGame::Vector3d> vs;
	auto nehs = surfaceMesh->GetVertNeighborEdges(vh);
	for (int i = 0; i < nehs.Size; i++)
	{
		if (surfaceMesh->meshBeids.count(nehs[i]))
			vs.push_back(surfaceMesh->GetPoint(surfaceMesh->GetVertFromEdge(vh, nehs[i])));
	}
	if (vs.size() < 2)
		return 2 * PI;
	if (vs.size() > 2)
		return 0;
	iGame::Vector3d v = surfaceMesh->GetPoint(vh);
	return angle_vectors(vs[0] - v, vs[1] - v);
}

//判断点是否在多边形（凸）内部，angle_diff>=0：有共面要求，一周角之和与2*PI的差小于等于angle_diff
inline bool QuadDomainGeneratorBipartite::isInPoly(std::vector<iGame::Vector3d>& vs, iGame::Vector3d p, double angle_diff)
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

//判断是否发生碰撞
bool QuadDomainGeneratorBipartite::isCollision(iGame::Vector3d pv, double pr)
{
	std::vector<double> _min = { pv[0] - pr,pv[1] - pr,pv[2] - pr };
	std::vector<double> _max = { pv[0] + pr,pv[1] + pr,pv[2] + pr };
	ptree_search(_min, _max);

	//double mindis = DBL_MAX;
	//igIndex mingt;
	//for (auto vh : ptree_vhs)//找到一个最近的点
	//{
	//	if (surfaceMesh->IsOnBoundaryVert(vh)==true) continue;//非边界的点
	//	if (nonallbifacepoint.count(vh)) continue;
	//	iGame::Vector3d v = pv - surfaceMesh->GetPoint(vh);
	//	if (v.Norm() < mindis) {
	//		mindis = v.Norm();
	//		mingt = vh;
	//	}
	//}
	//if (mindis < 0.05 * pr * 10) {
	//	if (mingt != -1) {
	//		Vertexrelocation(mingt, pv);
	//	}
	//	return true;
	//}

	for (auto vh : ptree_vhs)
	{
		iGame::Vector3d v = pv - surfaceMesh->GetPoint(vh);
		std::vector<iGame::Vector3d> fd = fields[vh];
		std::vector<double>sz = sizings[vh];
		iGame::Vector3d _v(v * fd[0], v * fd[1], 0);
		_v = _v.Normalized() * v.Norm();
		if (abs(_v[0]) < 0.70 * sz[0] && abs(_v[1]) < 0.70* sz[1])
			return true;
		if (v.Norm() < 0.70 * pr * 10)
			return true;
	}
	return false;

}

//计算每个点的优先级
int QuadDomainGeneratorBipartite::computerpointpriority(igIndex p) {
	iGame::Vector3d pv = surfaceMesh->GetPoint(p);
	std::vector<double> rs = sizings[p];
	double r = max(rs[0], rs[1]);
	std::vector<double> _min = { pv[0] - 1.5 * r,pv[1] - 1.5 * r,pv[2] - 1.5 * r };//定义搜索范围
	std::vector<double> _max = { pv[0] + 1.5 * r,pv[1] + 1.5 * r,pv[2] + 1.5 * r };
	ptree_search(_min, _max);
	std::vector<igIndex> sousupoint;//在该点半径为1.21r范围内搜索到的点(小于pi/6)
	std::vector<igIndex> sousupoint2;//在该点半径1.5r-1.21r范围内搜索到的点(小于pi/12)
	for (auto vh : ptree_vhs)
	{
		iGame::Vector3d d = pv - surfaceMesh->GetPoint(vh);
		double len = d.Norm();
		if (len <=1.21 * r&&vh!=p) {
			sousupoint.emplace_back(vh);
		}
		else if (len > 1.21 * r && len <= 1.5*r && vh != p) {
			sousupoint2.emplace_back(vh);
		}
	}
	//计算优先级，角度，距离
	double maxangle = 0.0;
	double maxdr = 0.0;
	int anglepriority = 0;
	int drpriorit=0;
	std::vector<iGame::Vector3d> alldirs = fields[p];//标架的四个方向
	iGame::Vector3d vn = surfaceMesh->GetVertexNormal(p);//顶点的法向量
	double A = vn[0];
	double B = vn[1];
	double C = vn[2];
	double D = (A * pv[0] + B * pv[1] + C * pv[2]) * (-1);
	double sq = std::sqrt(A * A + B * B + C * C);
	for (auto q : sousupoint) {
		double minangle = DBL_MAX;
		iGame::Vector3d q1 = surfaceMesh->GetPoint(q);
		double d = (A * q1[0] + B * q1[1] + C * q1[2] + D) / (sq);
		iGame::Vector3d q_(q1[0] - d * A / (sq),
			q1[1] - d * B / (sq),
			q1[2] - d * C / (sq));
		iGame::Vector3d pq = q_ -pv;
		int mink = -1;
		for (int i = 0; i < alldirs.size();i++) {
			double dirangle = angle_vectors(pq, alldirs[i]);
			if (dirangle < minangle) {
				minangle = dirangle;
				mink = i;
			}
		}
		double dr = abs((q1 - pv).Norm() / r - 1);
		if (minangle < PI / 6.0) {//之后这个点这个标架方向设置为false
			front_dirs[p][mink] = false;
		}
		if (minangle > maxangle) {
			maxangle = minangle;
		}
		if (dr > maxdr) {
			maxdr = dr;
		}
	}

	if (maxangle < PI/12.0) {
		anglepriority = 0;
	}
	else if (maxangle < PI / 6.0) {
		anglepriority = 1;
	}
	else {
		anglepriority = 2;
	}

	if (maxdr < 0.07) {
		drpriorit = 0;
	}
	else if (maxdr < 0.14) {
		drpriorit = 1;
	}
	else {
		drpriorit = 2;
	}
	for (auto q : sousupoint2) {
		double minangle = DBL_MAX;
		iGame::Vector3d q1 = surfaceMesh->GetPoint(q);
		double d = (A * q1[0] + B * q1[1] + C * q1[2] + D) / (sq);
		iGame::Vector3d q_(q1[0] - d * A / (sq),
			q1[1] - d * B / (sq),
			q1[2] - d * C / (sq));
		iGame::Vector3d pq = q_ - pv;
		int mink = -1;
		for (int i = 0; i < alldirs.size(); i++) {
			double dirangle = angle_vectors(pq, alldirs[i]);
			if (dirangle < minangle) {
				minangle = dirangle;
				mink = i;
			}
		}
		if (minangle < PI / 12.0) {//之后这个点这个标架方向设置为false
			front_dirs[p][mink] = false;
		}
	}

	if (boundaryVerts0.count(p)) {
		return -1;
	}
	return anglepriority + drpriorit;
}

//求差值
double QuadDomainGeneratorBipartite::maxMinDifference(std::vector<double> angles, std::vector<double> rs) {

	// 计算angles中的最大值与最小值之差
	auto minItangle = std::min_element(angles.begin(), angles.end());
	auto maxItangle = std::max_element(angles.begin(), angles.end());
	double minValueangle = *minItangle;
	double maxValueangle = *maxItangle;
	double diffAngle = maxValueangle - minValueangle;
	double  diffAnglepriority = 0.0;

	if (diffAngle < PI / 12.0) {
		diffAnglepriority = 0.0;
	}
	else if (diffAngle < PI / 6.0) {
		diffAnglepriority = 1.0;
	}
	else {
		diffAnglepriority = 2.0;
	}

	// 计算rs中的最大值与最小值之差
	auto minItrs = std::min_element(rs.begin(), rs.end());
	auto maxItrs = std::max_element(rs.begin(), rs.end());
	double minValuers = *minItrs;
	double maxValuers = *maxItrs;
	double diffRs = maxValuers - minValuers;
	double diffRspriority = 0.0;
	if (diffRs < 0.07) {
		diffRspriority = 0.0;
	}
	else if (diffRs < 0.14) {
		diffRspriority = 1.0;
	}
	else {
		diffRspriority = 2.0;
	}
	return diffAnglepriority + diffRspriority;
}

//更新边界点表
void QuadDomainGeneratorBipartite::updatePL(std::vector<igIndex> pl,int cnt) {
	for (auto p : pl) {
		//int priority = 0;
		int priority = computerpointpriority(p);
		POINTLIST.push_back(std::make_pair(p, priority));
	}
	//if (cnt <= 3) return;
	std::stable_sort(POINTLIST.begin(), POINTLIST.end(), [&](std::pair<igIndex, int>a, std::pair<igIndex, int>b) {
		if (a.second == b.second) {
			return PHunger[a.first] > PHunger[b.first];
		}
		return a.second < b.second;
	});
	//std::stable_sort(POINTLIST.begin(), POINTLIST.end(), [&](std::pair<igIndex, int>a, std::pair<igIndex, int>b) {
	//	 //如果a.second是-1而b.second不是，a应该排在前面
	//	//if (a.second == -1 && b.second != -1) {
	//	//	return true;
	//	//}
	//	// //如果b.second是-1而a.second不是，b应该排在前面
	//	//if (a.second != -1 && b.second == -1) {
	//	//	return false;
	//	//}
	//	// 如果两者都是-1或者都不是-1，则按照a.second + PHunger[a.first] < b.second + PHunger[b.first]排序
	//	return (a.second+PHunger[a.first]) < (b.second+PHunger[b.first]);
	//});
}

//边界三角形翻转
void QuadDomainGeneratorBipartite::tritoquad() {
	int fnum = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->IsOnBoundaryFace(fid) == false)
			continue;
		if (surfaceMesh->GetFace(fid).GetVertNum() != 3)
			continue;
		std::vector<igIndex> vex(3);
		surfaceMesh->GetFaceVertIds(fid, vex.data());
		//找到三角形的长边
		double  maxlen = 0;
		int flaglen = -1;
		int k = 0;
		std::vector<igIndex> ehs(3);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (auto eid : ehs) {
			std::vector<igIndex> evhs(2);
			surfaceMesh->GetEdgeVertIds(eid, evhs.data());
			igIndex v1 = evhs[0];
			igIndex v2 = evhs[1];
			double len = (surfaceMesh->GetPoint(v1) - surfaceMesh->GetPoint(v2)).Norm();
			if (len > maxlen) {
				maxlen = len;
				flaglen = k;
			}
			k++;
		}
		if (flaglen == -1) continue;
		igIndex flage = ehs[flaglen];//三角形长边
		if (surfaceMesh->meshBeids.count(flage)) continue;
		auto nf = surfaceMesh->GetEdgeNeighborFaces(flage);
		if (nf.Size != 2) continue;
		igIndex flagf = -1;//四边形
		for (int i = 0; i < 2; i++) {
			if (nf[i] != fid) {
				flagf = nf[i];
				break;
			}
		}
		if (flagf == -1)continue;
		if (surfaceMesh->GetFace(flagf).GetVertNum() != 4) continue;
		//切割四边形最短的两条边,不违反拓扑结构
		std::vector<igIndex> vex2(4);//四边形的四个点
		surfaceMesh->GetFaceVertIds(flagf, vex2.data());
		std::vector<igIndex> vhs;//四个顶点
		if ((surfaceMesh->GetPoint(vex2[0]) - surfaceMesh->GetPoint(vex2[2])).Norm() > (surfaceMesh->GetPoint(vex2[1]) - surfaceMesh->GetPoint(vex2[3])).Norm()) {
			vhs.emplace_back(vex2[0]);//边的两个顶点
			vhs.emplace_back(vex2[2]);
			vhs.emplace_back(vex2[1]);
			vhs.emplace_back(vex2[3]);
		}
		else {
			vhs.emplace_back(vex2[1]);//边的两个顶点
			vhs.emplace_back(vex2[3]);
			vhs.emplace_back(vex2[0]);
			vhs.emplace_back(vex2[2]);
		}
		//判断拓扑合法性
		bool isflag = true;
		iGame::Vector3d va, vb;
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		if (isflag == true) {
			//判断四边形质量，删除边增加边
			std::vector<igIndex> vex3, vex4;//四个顶点,两个顶点
			igIndex flagtriv;
			std::vector<igIndex> flagevhs(2);
			surfaceMesh->GetEdgeVertIds(flage, flagevhs.data());
			igIndex v1 = flagevhs[0];
			igIndex v2 = flagevhs[1];
			for (int i = 0; i < 3; i++) {
				if (vex[i] != v1 && vex[i] != v2) {
					vex4.emplace_back(vex[(i + 1) % 3]);
					vex4.emplace_back(vex[(i + 2) % 3]);
					flagtriv = vex[i];
					break;
				}
			}
			if (vhs[2] == vex4[0] || vhs[2] == vex4[1]) {
				vex3.emplace_back(vhs[3]);
				vex3.emplace_back(vex4[1]);
				vex3.emplace_back(flagtriv);
				vex3.emplace_back(vex4[0]);
			}
			else {
				vex3.emplace_back(vhs[2]);
				vex3.emplace_back(vex4[1]);
				vex3.emplace_back(flagtriv);
				vex3.emplace_back(vex4[0]);
			}
			if (true) {//质量更好
				surfaceMesh->DeleteEdge(flage, false);
				surfaceMesh->AddFace(vex3.data(), vex3.size());
				std::vector<igIndex> vex5;
				if (vhs[0] == vex[0] || vhs[0] == vex[1] || vhs[0] == vex[2]) vex5.emplace_back(vhs[1]);
				else vex5.emplace_back(vhs[0]);
				for (int i = 0; i < 4; i++) {
					if (vex2[i] == vex5[0]) {
						vex5.emplace_back(vex2[(i + 1) % 4]);
						vex5.emplace_back(vex2[(i + 3) % 4]);
						break;
					}
				}
				surfaceMesh->AddFace(vex5.data(), vex5.size());
			}
		}
	}
}
//计算四边形雅可比质量
double QuadDomainGeneratorBipartite::getfaceJacobian(igIndex fh) {
	std::vector<igIndex> vex(4);
	surfaceMesh->GetFaceVertIds(fh, vex.data());
	std::vector<iGame::Vector3d> v(4);
	for (int i = 0; i < 4; i++) { 
		v[i] = surfaceMesh->GetPoint(vex[i]);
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
}
//处理单色三角形的情况
void QuadDomainGeneratorBipartite::dansetri() {
	std::unordered_set<igIndex> dansetri;
	int fnum = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum; fid++) {
		if (!surfaceMesh->IsValidFace(fid))continue;
		int flagvexnum = 0;
		std::vector<igIndex> vhs(3);
		surfaceMesh->GetFaceVertIds(fid, vhs.data());
		for (int i = 0; i < vhs.size(); i++) {
			if (bipartites.count(vhs[i])&&bipartites[vhs[i]]==0)flagvexnum++;
		}
		if (flagvexnum == 0 || flagvexnum == 3) {//标记为单色三角形
			dansetri.insert(fid);
		}
	}

	int edgenum = surfaceMesh->GetNumberOfEdges();
	for (igIndex eid = 0; eid < edgenum; eid++) {
		if (!surfaceMesh->IsValidEdge(eid)||surfaceMesh->IsOnBoundaryEdge(eid)) continue;
		auto fhs = surfaceMesh->GetEdgeNeighborFaces(eid);
		if (fhs.Size != 2) continue;
		int num = 0;
		for (int i = 0; i < 2; i++) {
			if (dansetri.count(fhs[i])) num++;
		}
		if (num == 2) {//单色三角形成对
			dansetri.erase(fhs[0]);
			dansetri.erase(fhs[1]);
			splite(eid,false);
		}
	}
	for (auto fid : dansetri) {
		std::vector<igIndex> ehs(3);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		igIndex flagedge=-1;
		for (int i = 0; i < 3; i++) {
			if (surfaceMesh->IsOnBoundaryEdge(ehs[i]) || surfaceMesh->GetEdgeNeighborFaces(ehs[i]).Size != 2) continue;
			std::vector<igIndex> evhs(2);
			surfaceMesh->GetEdgeVertIds(ehs[i], evhs.data());
			double mm = -1;
			double d = (surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[1])).Norm();
			if (d > mm) {
				mm = d;
				flagedge = ehs[i];
			}
		}
		if (flagedge != -1) {
			splite(flagedge,true);
		}
	}
}
//单色三角形分割边
void QuadDomainGeneratorBipartite::splite(igIndex eid,bool flag) {
	if (!surfaceMesh->IsValidEdge(eid)) return;
	std::vector<igIndex> evhs(2);
	surfaceMesh->GetEdgeVertIds(eid, evhs.data());
	iGame::Vector3d p1 = surfaceMesh->GetPoint(evhs[0]);
	iGame::Vector3d p2 = surfaceMesh->GetPoint(evhs[1]);
	iGame::Vector3d avg =  p1*0.5+ p2 * 0.5;
	//如果是单色三角形的，调整位置
	if (flag == true) {
		//判断是否违反拓扑结构
		std::vector<igIndex> vhs(4);
		vhs[0] = evhs[0];
		vhs[1] = evhs[1];
		auto fhs = surfaceMesh->GetEdgeNeighborFaces(eid);
		if (fhs.Size != 2) return;
		for (int i = 0; i < fhs.Size; i++) {
			std::vector<igIndex> vex(3);
			surfaceMesh->GetFaceVertIds(fhs[i], vex.data());
			for (int j = 0; j < 3; j++) {
				if (vex[j] != evhs[0] && vex[j] != evhs[1]) {
					if (bipartites[vex[j]] == bipartites[evhs[0]]) {
						vhs[2] = vex[j];
					}
					else {
						vhs[3] = vex[j];
					}
					break;
				}
			}
		}
		iGame::Vector3d va, vb;
		bool isflag = true;
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;

		if (isflag == true) {
			avg = surfaceMesh->GetPoint(vhs[2]) * 0.67 + surfaceMesh->GetPoint(vhs[3]) * 0.33;
		}
	}
	igIndex pvh = surfaceMesh->AddVertex(avg);//添加一个点
	bipartites[pvh] = (bipartites[evhs[0]] + 1) % 2;
	std::vector<std::vector<igIndex>> new_triangles;
	auto fhs = surfaceMesh->GetEdgeNeighborFaces(eid);
	if (fhs.Size != 2) return;
	for (int i = 0; i < fhs.Size; i++) {
		std::vector<igIndex> vhs(3);
		surfaceMesh->GetFaceVertIds(fhs[i], vhs.data());
		for (int j = 0; j < 3; j++) {
			if (vhs[j] == evhs[1]) {
				vhs[j] = pvh;
				new_triangles.push_back(vhs);
				break;
			}
		}
	}
	for (int i = 0; i < fhs.Size; i++) {
		std::vector<igIndex> vhs(3);
		surfaceMesh->GetFaceVertIds(fhs[i], vhs.data());
		for (int j = 0; j < 3; j++) {
			if (vhs[j] == evhs[0]) {
				vhs[j] = pvh;
				new_triangles.push_back(vhs);
				break;
			}
		}
	}
	surfaceMesh->DeleteEdge(eid, false);
	for (auto& tri : new_triangles) {
		surfaceMesh->AddFace(tri.data(), tri.size());
	}
}
//两个顶点是否连接
bool QuadDomainGeneratorBipartite::isconnect(igIndex v1, igIndex v2) {
	if (v1 == v2)
		return true;
	auto vhs = surfaceMesh->GetVertNeighborVerts(v1);
	for (int i = 0; i < vhs.Size;i++) {
		if (vhs[i] == v2) return true;
	}
	return false;
}
//重新计算该点的标架和尺寸
void QuadDomainGeneratorBipartite::computerv(igIndex q) {
	std::vector<igIndex> vhs = bifacepoint[q];
	iGame::Vector3d pos = surfaceMesh->GetPoint(q);
	std::vector<iGame::Vector3d> vs;
	vs.emplace_back(surfaceMesh->GetPoint(vhs[0]));
	vs.emplace_back(surfaceMesh->GetPoint(vhs[1]));
	vs.emplace_back(surfaceMesh->GetPoint(vhs[2]));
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
	//计算新点的法向、标架和尺寸（重心插值）
	iGame::Vector3d A = vs[0], B = vs[1], C = vs[2];
	double alpha = Area(pos, B, C);
	double beta = Area(pos, A, C);
	double gama = Area(pos, A, B);
	double sa = alpha + beta + gama;
	alpha /= sa;
	beta /= sa;
	gama /= sa;
	if (isnan(alpha)|| isnan(beta)|| isnan(gama))
	{
		std::cout << "warn: there is some nan size.\n";
	}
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
			iGame::Vector3d vn = surfaceMesh->GetVertexNormal(vhs[0]) * alpha + surfaceMesh->GetVertexNormal(vhs[1]) * beta + surfaceMesh->GetVertexNormal(vhs[2]) * gama;
			vn.Normalize();
			surfaceMesh->SetVertexNormal(q, vn);
			std::vector<iGame::Vector3d>fds(4);
			fds[0] = (tfds[0].Normalized() * alpha + tfds[1].Normalized() * beta + tfds[2].Normalized() * gama).Normalized();
			fds[0] = ((vn.Cross(fds[0])).Normalized().Cross(vn)).Normalized();
			for (int i = 1; i < 4; i++)
				fds[i] = (fds[i - 1].Cross(vn)).Normalized();
			fields[q] = fds;
		}
		if (sizings[q].size() != 4)
			sizings[q].resize(4);
		double sr = tfds[0].Norm() * alpha + tfds[1].Norm() * beta + tfds[2].Norm() * gama;
		if (isnan(sr))
		{
			std::cout << "warn: there is some nan size.\n";
			sr = sizings[vhs[0]][k];
		}
		sizings[q][k] = sr;
		sizings[q][(k + 2) % 4] = sr;
	}
}

//顶点重定位
void QuadDomainGeneratorBipartite::Vertexrelocation(igIndex q, iGame::Vector3d p) {
	//不在面上
	if (nonallbifacepoint.count(q)) {
		////判断质心是否在1-邻域里面
		//std::function<bool(igIndex, iGame::Vector3d)> IsInArea =
		//	[&](igIndex pvh, iGame::Vector3d mv)
		//{
		//	if (isnan(mv[0]) || isnan(mv[1]) || isnan(mv[2]))
		//		return false;
		//	//判断移动前后是否发生面翻转即可
		//	auto nfhs = surfaceMesh->GetVertNeighborFaces(pvh);
		//	for (int i = 0; i < nfhs.Size; i++)
		//	{
		//		std::vector<iGame::Vector3d> vs(2);
		//		int idx = 0;
		//		std::vector<igIndex> vhs(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
		//		surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
		//		for (auto vh : vhs)
		//		{
		//			if (vh != pvh && surfaceMesh->GetEdgeId(pvh, vh) != -1)
		//			{
		//				vs[idx++] = surfaceMesh->GetPoint(vh);
		//				if (idx == 2)
		//					break;
		//			}
		//		}
		//		iGame::Vector3d n1 = (vs[0] - surfaceMesh->GetPoint(pvh)).Cross(vs[1] - surfaceMesh->GetPoint(pvh));
		//		iGame::Vector3d n2 = (vs[0] - mv).Cross(vs[1] - mv);
		//		if (n1 * n2 <= 0)
		//			return false;
		//	}
		//	return true;
		//};
		////得到该点的法向
		//iGame::Vector3d oldfn = surfaceMesh->GetVertexNormal(q);
		//double A = oldfn[0];
		//double B = oldfn[1];
		//double C = oldfn[2];
		//iGame::Vector3d& pf = surfaceMesh->GetPoint(q);
		//double D = (A * pf[0] + B * pf[1] + C * pf[2]) * (-1);
		//double d = abs(A * p[0] + B * p[1] + C * p[2] + D) / (std::sqrt(A * A + B * B + C * C));
		//iGame::Vector3d p_(p[0] - d * A / (std::sqrt(A * A + B * B + C * C)),
		//	p[1] - d * B / (std::sqrt(A * A + B * B + C * C)),
		//	p[2] - d * C / (std::sqrt(A * A + B * B + C * C)));
		//iGame::Vector3d avg(pf[0] + (p_[0] - pf[0]) / 30.0, pf[1] + (p_[1] - pf[1]) / 30.0, pf[2] + (p_[2] - pf[2]) / 30.0);
		////判断该点是否在1-邻域里面
		//if (IsInArea(q, avg) == true) {
		//	ptree_erase(q);
		//	pf[0] = avg[0];
		//	pf[1] = avg[1];
		//	pf[2] = avg[2];
		//	ptree_insert(q);
		//}
		//else {

		//}
	}
	else {//在面上
		//p点投影到q所在的三角形面上，然后改变q的位置
		std::vector<igIndex> vhs = bifacepoint[q];
		if (vhs.size() != 3)
			return;
		std::vector<iGame::Vector3d> vs{ surfaceMesh->GetPoint(vhs[0]),surfaceMesh->GetPoint(vhs[1]),surfaceMesh->GetPoint(vhs[2]) };
		iGame::Vector3d oldfn = ((vs[1] - vs[0]).Cross(vs[2] - vs[0])).Normalized();
		double A = oldfn[0];
		double B = oldfn[1];
		double C = oldfn[2];
		iGame::Vector3d& pf = surfaceMesh->GetPoint(q);
		double D = (A * pf[0] + B * pf[1] + C * pf[2]) * (-1);
		double d = abs(A * p[0] + B * p[1] + C * p[2] + D) / (std::sqrt(A * A + B * B + C * C));
		iGame::Vector3d p_(p[0] - d * A / (std::sqrt(A * A + B * B + C * C)),
			p[1] - d * B / (std::sqrt(A * A + B * B + C * C)),
			p[2] - d * C / (std::sqrt(A * A + B * B + C * C)));
		iGame::Vector3d avg(pf[0] + (p_[0] - pf[0]) /2.0, pf[1] + (p_[1] - pf[1]) / 2.0, pf[2] + (p_[2] - pf[2]) / 2.0);
		//判断是否在三角形内部
		if (isInPoly(vs, avg, para_innerTri)==true) {
			ptree_erase(q);
			pf[0] = avg[0];
			pf[1] = avg[1];
			pf[2] = avg[2];
			//重新计算该点的标架和尺寸（重心插值）
			computerv(q);
			ptree_insert(q);
		}
		else {//如果改变后的位置，不在原三角形面上，按照一定的步长，在原三角形上找到一个合适的点
			double viax = avg[0] - pf[0];
			double viay = avg[1] - pf[1];
			double viaz = avg[2] - pf[2];
			for (int t = 1; t < 4; t++) {//点不在三角形内部，取一定步长找到里面一点, 再找3次
				iGame::Vector3d newavg(avg[0] - viax * t / 4.0, avg[1] - viay * t / 4.0, avg[2] - viaz * t / 4.0);
				if (isInPoly(vs, newavg, para_innerTri)==true) {
					ptree_erase(q);
					pf[0] = newavg[0];
					pf[1] = newavg[1];
					pf[2] = newavg[2];
					//重新计算该点的标架和尺寸（重心插值）
					computerv(q);
					ptree_insert(q);
					break;
				}
			}
		}
	}
}

//各向异性flip边误差值计算
double QuadDomainGeneratorBipartite::edgeTolerence(igIndex vh1, igIndex vh2)
{
	//与局部标架场和局部尺寸场的对齐误差
	double ka = 1.0, kb = 3.0;
	auto fd = fields[vh1];
	double mind = DBL_MAX;
	iGame::Vector3d va = surfaceMesh->GetPoint(vh2) - surfaceMesh->GetPoint(vh1);
	int id1 = 0;
	for (int i = 0; i < 4; i++)
	{
		double d = angle_vectors(fd[i], va);
		if (d < mind)
		{
			mind = d;
			id1 = i;
		}
	}
	double alpha = mind;
	va = fd[(id1 + 2) % 4];
	fd = fields[vh2];
	mind = DBL_MAX;
	int id2 = 0;
	for (int i = 0; i < 4; i++)
	{
		double d = angle_vectors(fd[i], va);
		if (d < mind)
		{
			mind = d;
			id2 = i;
		}
	}
	va = surfaceMesh->GetPoint(vh1) - surfaceMesh->GetPoint(vh2);
	alpha += angle_vectors(fd[id2], va);
	alpha = 2.0 * alpha / PI;
	double beta = abs(va * fields[vh1][id1]) / sizings[vh1][id1] + abs(va * fields[vh2][id2]) / sizings[vh2][id2];
	beta = abs(beta / 2 - 1);
	return pow(1 + alpha, ka) + pow(1 + beta, kb);
}

//flip
igIndex QuadDomainGeneratorBipartite::flip(igIndex eh)
{
	igIndex res = -1;
	if (surfaceMesh->meshBeids.count(eh))
		return res;
	auto nfhs = surfaceMesh->GetEdgeNeighborFaces(eh);
	if (nfhs.Size != 2)
		return res;
	std::vector<igIndex> evhs(2);
	surfaceMesh->GetEdgeVertIds(eh, evhs.data());
	for (int i = 0; i < nfhs.Size; i++)
	{
		std::vector<igIndex> vhs(3);
		surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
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
	if (surfaceMesh->GetEdgeId(evhs[2], evhs[3]) >= 0)
		return res;

	//凹四边形不做翻转
	iGame::Vector3d va, vb;
	double alpha;
	va = surfaceMesh->GetPoint(evhs[1]) - surfaceMesh->GetPoint(evhs[0]);
	vb = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[0]);
	alpha = angle_vectors(va, vb);
	vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[0]);
	alpha += angle_vectors(va, vb);
	if (alpha >= 0.95 * PI)
		return res;
	va = surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[1]);
	vb = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[1]);
	alpha = angle_vectors(va, vb);
	vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[1]);
	alpha += angle_vectors(va, vb);
	if (alpha >= 0.95 * PI)
		return res;

	if (asy_ani)
	{
		double tole1 = edgeTolerence(evhs[0], evhs[1]);
		double tole2 = edgeTolerence(evhs[2], evhs[3]);
		if (tole1 <= tole2)
			return res;
	}
	else
	{
		//翻转后的最大钝角不能大于翻转前的最大钝角（只算翻转边的对角）
		va = surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[2]);
		vb = surfaceMesh->GetPoint(evhs[1]) - surfaceMesh->GetPoint(evhs[2]);
		alpha = angle_vectors(va, vb);
		va = surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[3]);
		vb = surfaceMesh->GetPoint(evhs[1]) - surfaceMesh->GetPoint(evhs[3]);
		alpha = max(alpha, angle_vectors(va, vb));
		if (alpha <= PI * 0.5)
			return res;
		va = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[0]);
		vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[0]);
		double alpha2 = angle_vectors(va, vb);
		va = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[1]);
		vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[1]);
		alpha2 = max(alpha2, angle_vectors(va, vb));
		if (alpha2 >= alpha)
			return res;
	}

	//flip
	igIndex v1 = evhs[0];
	igIndex v2 = evhs[1];
	igIndex v3 = evhs[2];
	igIndex v4 = evhs[3];
	std::vector<std::vector<igIndex>> new_triangles;
	int t = 1;
	for (int i = 0; i < nfhs.Size; i++) {
		std::vector<igIndex> vex(3);
		surfaceMesh->GetFaceVertIds(nfhs[i], vex.data());
		for (int i = 0; i < vex.size(); ++i) {
			if (t == 1) {
				if (vex[i] == v2) {
					if (std::find(vex.begin(), vex.end(), v3) != vex.end()) vex[i] = v4;
					else vex[i] = v3;
					new_triangles.push_back(vex);
					t++;
					break;
				}
			}
			else {
				if (vex[i] == v1) {
					if (std::find(vex.begin(), vex.end(), v3) != vex.end()) vex[i] = v4;
					else vex[i] = v3;
					new_triangles.push_back(vex);
					break;
				}
			}
		}
	}
	surfaceMesh->DeleteEdge(eh, false);
	for (auto& tri : new_triangles) {
		surfaceMesh->AddFace(tri.data(), 3);
	}
	//std::vector<igIndex> vhs = { evhs[0], evhs[2], evhs[3] };
	//surfaceMesh->AddFace(vhs.data(), 3);
	//vhs = { evhs[1], evhs[2], evhs[3] };
	//surfaceMesh->AddFace(vhs.data(), 3);
	res = surfaceMesh->GetEdgeId(evhs[2], evhs[3]);
	return res;
}

//翻转边界点连接的多余边
inline igIndex QuadDomainGeneratorBipartite::flipRestB(igIndex eh, igIndex bvh)
{
	igIndex res = -1;
	if (surfaceMesh->meshBeids.count(eh))
		return res;
	auto nfhs = surfaceMesh->GetEdgeNeighborFaces(eh);
	if (nfhs.Size != 2)
		return res;
	std::vector<igIndex> evhs;
	evhs.emplace_back(bvh);
	evhs.emplace_back(surfaceMesh->GetVertFromEdge(bvh, eh));
	//如果该边的两个端点为边界0或1层的点，则不翻转
	if (boundaryVerts0.count(evhs[1]) || boundaryVerts1.count(evhs[1]))
		return res;
	for (int i = 0; i < nfhs.Size; i++)
	{
		std::vector<igIndex> vhs(3);
		surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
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
	if (surfaceMesh->GetEdgeId(evhs[2], evhs[3]) >= 0)
		return res;

	//如果该边是边界点所连接的多余边且翻转后的两个端点为边界1层的点，则翻转
	if (!boundaryVerts0.count(evhs[1]) && !boundaryVerts1.count(evhs[1]) &&
		boundaryVerts1.count(evhs[2]) && boundaryVerts1.count(evhs[3]))
	{
		//凹四边形不做翻转
		iGame::Vector3d va, vb;
		double alpha;
		va = surfaceMesh->GetPoint(evhs[1]) - surfaceMesh->GetPoint(evhs[0]);
		vb = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[0]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle)
			return res;
		va = surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[1]);
		vb = surfaceMesh->GetPoint(evhs[2]) - surfaceMesh->GetPoint(evhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(evhs[3]) - surfaceMesh->GetPoint(evhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle)
			return res;
		//flip
		igIndex v1 = evhs[0];
		igIndex v2 = evhs[1];
		igIndex v3 = evhs[2];
		igIndex v4 = evhs[3];
		std::vector<std::vector<igIndex>> new_triangles;
		int t = 1;
		for (int i = 0; i < nfhs.Size; i++) {
			std::vector<igIndex> vex(3);
			surfaceMesh->GetFaceVertIds(nfhs[i], vex.data());
			for (int i = 0; i < vex.size(); ++i) {
				if (t == 1) {
					if (vex[i] == v2) {
						if (std::find(vex.begin(), vex.end(), v3) != vex.end()) vex[i] = v4;
						else vex[i] = v3;
						new_triangles.push_back(vex);
						t++;
						break;
					}
				}
				else {
					if (vex[i] == v1) {
						if (std::find(vex.begin(), vex.end(), v3) != vex.end()) vex[i] = v4;
						else vex[i] = v3;
						new_triangles.push_back(vex);
						break;
					}
				}
			}
		}
		surfaceMesh->DeleteEdge(eh, false);
		for (auto& tri : new_triangles) {
			surfaceMesh->AddFace(tri.data(), 3);
		}
		//std::vector<igIndex> vhs = { evhs[0], evhs[2], evhs[3] };
		//surfaceMesh->AddFace(vhs.data(), 3);
		//vhs = { evhs[1], evhs[2], evhs[3] };
		//surfaceMesh->AddFace(vhs.data(), 3);
		res = surfaceMesh->GetEdgeId(evhs[2], evhs[3]);
	}
	return res;
}

//在背景网格上找一个投影点作为侧边点
bool QuadDomainGeneratorBipartite::getPos(igIndex ovh,
	iGame::Vector3d rv,
	iGame::Vector3d dv,
	double r,
	igIndex& pvh)
{
	touying++;
	int p_state = (bipartites[ovh] + 1) % 2;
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
	iGame::Vector3d ov = surfaceMesh->GetPoint(ovh), pos, nv, av;
	std::vector<igIndex> vhs, tvhs;
	std::vector<iGame::Vector3d> vs;
	std::vector<double> xs;
	int xs_state = 0;
	//Rtree---空间圆包围盒
	std::vector<double> rt_min = { ov[0] - r,ov[1] - r,ov[2] - r };
	std::vector<double> rt_max = { ov[0] + r,ov[1] + r,ov[2] + r };
	ftree_search(rt_min, rt_max);
	//ftree_search(ovh, 3);
	//计算是否有投影点
	for (auto fh : ftree_fhs)
	{
		if (surfaceMesh->GetFace(fh).GetVertNum() != 3)
			continue;
		av *= 0;
		vs.resize(0);
		vhs.resize(3);
		surfaceMesh->GetFaceVertIds(fh, vhs.data());
		for (auto p : vhs)
		{
			pos = surfaceMesh->GetPoint(p) - ov;
			//如果目标点很靠近该三角形顶点、正向且未发生碰撞，则返回该三角形顶点
			if (p != ovh &&
				pos * dv >= 0 &&
				abs(pos.Norm() - r) / r + abs(angle_vectors(pos, rv) - PI * 0.5) / (PI * 0.5) < para_point &&
				!isCollision(pos + ov, max(sizings[p][0], sizings[p][1]) * 0.1))
			{
				pvh = p;			
				nonallbifacepoint.insert(pvh);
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
			vs[i] = surfaceMesh->GetPoint(vhs[i]);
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
			//if (pos * dv < 0)//反向
			//	continue;
			pos += ov;
			////std::cout << "pos = (" << pos[0] << "," << pos[1] << "," << pos[2] << ")\n";
			//判断是否碰撞
			if (isCollision(pos, pr))
				continue;
			//判断是否在三角形内部
			if (!isInPoly(vs, pos, para_innerTri))
				continue;
			//判断是否在三角形边上
			int deid = -1;
			double _md = DBL_MAX;
			igIndex deh = -1;
			for (int i = 0; i < 3; i++)
			{
				igIndex _eh = surfaceMesh->GetEdgeId(vhs[i], vhs[(i + 1) % 3]);
				if (surfaceMesh->meshBeids.count(_eh))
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
				auto nfhs = surfaceMesh->GetEdgeNeighborFaces(deh);
				//for (int i = 0; i < nfhs.Size; i++)
				//{
				//	std::vector<igIndex> fvhs(3);
				//	surfaceMesh->GetFaceVertIds(nfhs[i], fvhs.data());
				//	for (auto p : fvhs)
				//	{
				//		if (p != tvhs[0] && p != tvhs[1])
				//			tvhs.push_back(p);
				//	}
				//	ftree_erase(nfhs[i]);
				//}
				pvh = surfaceMesh->AddVertex(pos);
				std::vector<std::vector<igIndex>> nf_vhs;
				for (int i = 0; i < nfhs.Size; i++)
				{
					std::vector<igIndex> fvhs(3);
					surfaceMesh->GetFaceVertIds(nfhs[i], fvhs.data());
					igIndex qvh;
					for (auto p : fvhs)
					{
						if (p != tvhs[0] && p != tvhs[1]) {
							qvh = p;
							break;
						}
					}
					int flag = -1;
					for (int i = 0; i < 3; i++) {
						if (fvhs[i] == tvhs[0] && fvhs[(i + 1) % 3] == tvhs[1]) {
							flag = 1;
							break;
						}
					}
					if (flag == 1) {
						nf_vhs.push_back({ qvh,tvhs[0],pvh });
						nf_vhs.push_back({ qvh,pvh,tvhs[1] });
					}
					else {
						nf_vhs.push_back({ qvh,tvhs[1],pvh });
						nf_vhs.push_back({ qvh,pvh,tvhs[0] });
					}
					ftree_erase(nfhs[i]);
				}
				surfaceMesh->DeleteEdge(deh, false);
				//pvh = surfaceMesh->AddVertex(pos);
				nonallbifacepoint.insert(pvh);
				//std::swap(tvhs[1], tvhs[2]);
				//for (int i = 0; i < tvhs.size(); i++)
				//{
				//	std::vector<igIndex> fvhs = { pvh,tvhs[i],tvhs[(i + 1) % tvhs.size()] };
				//	igIndex _fh = surfaceMesh->AddFace(fvhs.data(), 3);
				//	ftree_insert(_fh);
				//}
				for (int k = 0; k < nf_vhs.size(); k++)
				{
					igIndex _fh = surfaceMesh->AddFace(nf_vhs[k].data(), nf_vhs[k].size());
					ftree_insert(_fh);
				}
				if (surfaceMesh->meshBeids.count(deh))
				{
					surfaceMesh->meshBeids.erase(deh);
					surfaceMesh->meshBeids.insert(surfaceMesh->GetEdgeId(pvh, tvhs[0]));
					surfaceMesh->meshBeids.insert(surfaceMesh->GetEdgeId(pvh, tvhs[1]));
					//surfaceMesh->meshBvids.insert(pvh);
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
						iGame::Vector3d vn = surfaceMesh->GetVertexNormal(vhs[deid]) * d2 + surfaceMesh->GetVertexNormal(vhs[(deid + 1) % 3]) * d1;
						vn.Normalize();
						surfaceMesh->SetVertexNormal(pvh, vn);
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
						std::cout << "warn: there is some nan size.\n";
						sr = sizings[vhs[deid]][k];
					}
					sizings[pvh][k] = sr;
					sizings[pvh][(k + 2) % 4] = sr;
				}
			}
			else //剖分三角形 
			{
				ftree_erase(fh);
				surfaceMesh->DeleteFace(fh, false);
				pvh = surfaceMesh->AddVertex(pos);
				bifacepoint[pvh] = vhs;
				//nonallbifacepoint.insert(pvh);
				tvhs.resize(3);
				tvhs[0] = pvh;
				for (int i = 0; i < 3; i++)
				{
					tvhs[1] = vhs[i];
					tvhs[2] = vhs[(i + 1) % 3];
					igIndex _fh = surfaceMesh->AddFace(tvhs.data(), tvhs.size());
					ftree_insert(_fh);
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
						iGame::Vector3d vn = surfaceMesh->GetVertexNormal(vhs[0]) * alpha + surfaceMesh->GetVertexNormal(vhs[1]) * beta + surfaceMesh->GetVertexNormal(vhs[2]) * gama;
						vn.Normalize();
						surfaceMesh->SetVertexNormal(pvh, vn);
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
						std::cout << "warn: there is some nan size.\n";
						sr = sizings[vhs[0]][k];
					}
					sizings[pvh][k] = sr;
					sizings[pvh][(k + 2) % 4] = sr;
				}
			}
			return true;
		}
	}

	return pvh != -1;
};

//判断是否可塌缩(vh2->vh1)
bool QuadDomainGeneratorBipartite::IsCollapseOk(igIndex eh, igIndex vh1, igIndex vh2)
{
	if (yueshuev.count(vh2) && !surfaceMesh->IsOnBoundaryEdge(eh))
		return false;
	if (surfaceMesh->IsOnBoundaryVert(vh2) && !surfaceMesh->IsOnBoundaryEdge(eh))
		return false;
	//检测塌缩后是否会出现非流型面
	auto nfhs = surfaceMesh->GetEdgeNeighborFaces(eh);
	std::unordered_set<igIndex> _shvhs;
	for (int i = 0; i < nfhs.Size; i++)
	{
		igIndex _vhs[3];
		surfaceMesh->GetFaceVertIds(nfhs[i], _vhs);
		for (auto& p : _vhs)
			if (p != vh1 && p != vh2)
				_shvhs.insert(p);
	}
	auto nvhs = surfaceMesh->GetVertNeighborVerts(vh2);
	for (int i = 0; i < nvhs.Size; i++)
		if (nvhs[i] != vh1 && !_shvhs.count(nvhs[i]) && surfaceMesh->GetEdgeId(nvhs[i], vh1) >= 0)
			return false;
	//检测collapse后是否会发生翻转
	iGame::Vector3d mv = surfaceMesh->GetPoint(vh1);
	nfhs = surfaceMesh->GetVertNeighborFaces(vh2);
	for (int i = 0; i < nfhs.Size; i++)
	{
		std::vector<igIndex> vhs(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
		surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
		std::vector<iGame::Vector3d> pts1(vhs.size()), pts2(vhs.size());
		bool fg = false;
		for (int j = 0; j < vhs.size(); j++)
		{
			if (vhs[j] == vh1)
			{
				fg = true;
				break;
			}
			pts1[j] = surfaceMesh->GetPoint(vhs[j]);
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

//缝处理
bool QuadDomainGeneratorBipartite::repairGaps()
{
#ifdef COUT_INFO
	std::cout << "Repairing gaps....";
#endif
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
		for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
		{
			if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 3)
				continue;
			vhs.resize(3);
			surfaceMesh->GetFaceVertIds(fid, vhs.data());
			//若三个角均大于min_angle，则跳过
			mind = -1;
			for (size_t i = 0; i < 3 && mind < 0; i++)
				if (angle_vectors(surfaceMesh->GetPoint(vhs[(i + 1) % 3]) - surfaceMesh->GetPoint(vhs[i]), surfaceMesh->GetPoint(vhs[(i + 2) % 3]) - surfaceMesh->GetPoint(vhs[i])) < min_angle)
					mind = DBL_MAX;
			if (mind < 0)
				continue;
			//找最短边
			surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
			int eidx = -1;
			for (int i = 0; i < 3; i++)
			{
				surfaceMesh->GetEdgeVertIds(ehs[i], evhs.data());
				d = (surfaceMesh->GetPoint(evhs[0]) - surfaceMesh->GetPoint(evhs[1])).Norm();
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
			if (surfaceMesh->IsOnBoundaryVert(vh1) && surfaceMesh->IsOnBoundaryVert(vh2))
				continue;
			if (surfaceMesh->IsOnBoundaryVert(vh2))
				std::swap(vh1, vh2);
			//collapse 如果vh1不在边界，则将vh2和vh1移到中点位置
			if (!surfaceMesh->IsOnBoundaryVert(vh1))
				mv = (surfaceMesh->GetPoint(vh1) + surfaceMesh->GetPoint(vh2)) / 2;
			else
				mv = surfaceMesh->GetPoint(vh1);
			if (!IsCollapseOk(eidx, vh1, vh2))continue;
			auto nfhs = surfaceMesh->GetVertNeighborFaces(vh2);
			std::vector<std::vector<igIndex>> nf_vhs;
			for (int i = 0; i < nfhs.Size; i++)
			{
				vhs.resize(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
				surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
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
			surfaceMesh->DeleteVertex(vh2, false);
			for (auto& p : nf_vhs)
				surfaceMesh->AddFace(p.data(), p.size());
			if (!surfaceMesh->IsOnBoundaryVert(vh1))
			{
				iGame::Point& _v = surfaceMesh->GetPoint(vh1);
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
#ifdef COUT_INFO
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
#endif
	return res;
}

//拓扑优化
bool QuadDomainGeneratorBipartite::optTopology()
{
#ifdef COUT_INFO
	std::cout << "Optimizing topology....";
#endif
	clock_t t1 = clock();

	std::vector<igIndex> vhs, ehs;
	igIndex pvh, vh1, vh2;
	iGame::Point mv;
	bool res = false;
	//剖分有>=3个邻接三角形的四边形
	for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
	{
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		vhs.resize(4);
		surfaceMesh->GetFaceVertIds(fid, vhs.data());
		int count = 0;
		ehs.resize(4);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++)
		{
			auto nfhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			if (nfhs.Size != 2)
				continue;
			for (int j = 0; j < 2; j++)
				if (nfhs[j] != fid && surfaceMesh->GetFace(nfhs[j]).GetVertNum() == 3)
					count++;
		}
		if (count < 3)
			continue;
		mv = { 0,0,0 };
		for (int i = 0; i < vhs.size(); i++)
			mv += surfaceMesh->GetPoint(vhs[i]);
		mv /= vhs.size();
		surfaceMesh->DeleteFace(fid, false);
		pvh = surfaceMesh->AddVertex(mv);
		for (int i = 0; i < vhs.size(); i++)
		{
			std::vector<igIndex> _vhs = { vhs[i],vhs[(i + 1) % 4],pvh };
			surfaceMesh->AddFace(_vhs.data(), 3);
		}
		res = true;
	}
	//合并三角形
	std::vector<std::pair<igIndex, double>> slt_ehs;
	for (igIndex eid = 0; eid < surfaceMesh->GetNumberOfEdges(); eid++)
	{
		if (!surfaceMesh->IsValidEdge(eid))
			continue;
		auto nfhs = surfaceMesh->GetEdgeNeighborFaces(eid);
		if (nfhs.Size != 2 ||
			surfaceMesh->GetFace(nfhs[0]).GetVertNum() != 3 ||
			surfaceMesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		std::vector<igIndex> vhs(2);
		surfaceMesh->GetEdgeVertIds(eid, vhs.data());
		for (int i = 0; i < 2; i++)
		{
			std::vector<igIndex> _vhs(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
			surfaceMesh->GetFaceVertIds(nfhs[i], _vhs.data());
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
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle) //大角不合并
			continue;
		adf += abs(alpha - 0.5 * PI);
		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha > max_angle) //大角不合并
			continue;
		adf += abs(alpha - 0.5 * PI);
		slt_ehs.push_back({ eid,adf });
	}
	std::sort(slt_ehs.begin(), slt_ehs.end(), [](std::pair<igIndex, double>a, std::pair<igIndex, double>b) {return a.second < b.second; });
	for (auto& e : slt_ehs)
	{
		auto nfhs = surfaceMesh->GetEdgeNeighborFaces(e.first);
		if (nfhs.Size != 2 ||
			surfaceMesh->GetFace(nfhs[0]).GetVertNum() != 3 ||
			surfaceMesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		std::vector<igIndex> vhs(2);
		surfaceMesh->GetEdgeVertIds(e.first, vhs.data());
		for (int i = 0; i < 2; i++)
		{
			std::vector<igIndex> _vhs(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
			surfaceMesh->GetFaceVertIds(nfhs[i], _vhs.data());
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
		surfaceMesh->DeleteEdge(e.first, false);
		surfaceMesh->AddFace(vhs.data(), vhs.size());
		res = true;
	}
	//剖分大角四边形
	for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
	{
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		vhs.resize(4);
		surfaceMesh->GetFaceVertIds(fid, vhs.data());
		//若所有角都小于max_angle则不剖分
		int vid = -1;
		for (int i = 0; i < 4; i++)
		{
			if (angle_vectors(surfaceMesh->GetPoint(vhs[(i + 1) % 4]) - surfaceMesh->GetPoint(vhs[i]), surfaceMesh->GetPoint(vhs[(i + 2) % 4]) - surfaceMesh->GetPoint(vhs[i])) +
				angle_vectors(surfaceMesh->GetPoint(vhs[(i + 3) % 4]) - surfaceMesh->GetPoint(vhs[i]), surfaceMesh->GetPoint(vhs[(i + 2) % 4]) - surfaceMesh->GetPoint(vhs[i])) > 1.1 * max_angle &&
				surfaceMesh->GetEdgeId(vhs[i], vhs[(i + 2) % 4]) < 0)//防止出现非流形
			{
				vid = i;
				break;
			}
		}
		if (vid < 0)
			continue;
		surfaceMesh->DeleteFace(fid, false);
		std::vector<igIndex> _vhs = { vhs[vid], vhs[(vid + 1) % 4],vhs[(vid + 2) % 4] };
		surfaceMesh->AddFace(_vhs.data(), _vhs.size());
		_vhs = { vhs[vid], vhs[(vid + 2) % 4],vhs[(vid + 3) % 4] };
		surfaceMesh->AddFace(_vhs.data(), _vhs.size());
		res = true;
	}
	//去除邻接面为两个三角形+一个四边形的内结点
	for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
	{
		if (!surfaceMesh->IsValidVert(vid))
			continue;
		auto nfhs = surfaceMesh->GetVertNeighborFaces(vid);
		if (nfhs.Size != 3 || surfaceMesh->IsOnBoundaryVert(vid))
			continue;
		int t = 0;
		vhs.resize(4);
		for (int i = 0; i < nfhs.Size; i++)
		{
			if (surfaceMesh->GetFace(nfhs[i]).GetVertNum() == 3)
				t++;
			else
				surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
		}
		if (t != 2)
			continue;
		auto nehs = surfaceMesh->GetVertNeighborEdges(vid);
		for (int i = 0; i < nehs.Size; i++)
		{
			t = 0;
			nfhs = surfaceMesh->GetEdgeNeighborFaces(nehs[i]);
			for (int j = 0; j < nfhs.Size; j++)
				if (surfaceMesh->GetFace(nfhs[j]).GetVertNum() == 3)
					t++;
			if (t == 2)
			{
				pvh = surfaceMesh->GetVertFromEdge(vid, nehs[i]);
				break;
			}
		}
		for (int i = 0; i < vhs.size(); i++)
			if (vhs[i] == vid)
			{
				vhs[i] = pvh;
				break;
			}
		surfaceMesh->DeleteVertex(vid, false);
		surfaceMesh->AddFace(vhs.data(), vhs.size());
		res = true;
	}
	//去除有3个或4个邻接面且均为三角形的点
	for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
	{
		if (!surfaceMesh->IsValidVert(vid))
			continue;
		auto nfhs = surfaceMesh->GetVertNeighborFaces(vid);
		if (nfhs.Size < 3 || nfhs.Size > 4 || surfaceMesh->IsOnBoundaryVert(vid))
			continue;
		int t = 0;
		for (int i = 0; i < nfhs.Size; i++)
			if (surfaceMesh->GetFace(nfhs[i]).GetVertNum() == 3)
				t++;
		if (t != nfhs.Size)
			continue;
		vhs.resize(0);
		auto nvhs = surfaceMesh->GetVertNeighborVerts(vid);
		if (nvhs.Size < 2)
			continue;
		for (int i = 0; i < nvhs.Size; i++)
			vhs.push_back(nvhs[i]);
		for (int i = 0; i < vhs.size() - 1; i++)
			for (int j = i + 1; j < vhs.size(); j++)
				if (surfaceMesh->GetEdgeId(vhs[i], vhs[j]) != -1)
				{
					std::swap(vhs[i + 1], vhs[j]);
					break;
				}
		surfaceMesh->DeleteVertex(vid, false);
		surfaceMesh->AddFace(vhs.data(), vhs.size());
		res = true;
	}
	//单元闭合
	for (igIndex fid = 0; fid < surfaceMesh->GetNumberOfFaces(); fid++)
	{
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		vhs.resize(4);
		surfaceMesh->GetFaceVertIds(fid, vhs.data());
		int idx = -1;
		for (int i = 0; i < 4 && idx < 0; i++)
		{
			if (surfaceMesh->IsOnBoundaryVert(vhs[i]))
				continue;
			if (surfaceMesh->GetVertNeighborFaces(vhs[i]).Size == 3)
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
		if (surfaceMesh->IsOnBoundaryVert(vhs[2]))
			continue;
		if (!(surfaceMesh->GetVertNeighborEdges(vhs[1]).Size >= 4 && surfaceMesh->GetVertNeighborEdges(vhs[2]).Size == 3 && surfaceMesh->GetVertNeighborEdges(vhs[3]).Size >= 4))
			continue;
		//检测闭合后是否会出现非流型面
		bool fg = true;
		auto nvhs = surfaceMesh->GetVertNeighborVerts(vhs[2]);
		for (int i = 0; i < nvhs.Size && fg; i++)
		{
			if (nvhs[i] != vhs[0] && nvhs[i] != vhs[1] && nvhs[i] != vhs[3] && surfaceMesh->GetEdgeId(nvhs[i], vhs[0]) >= 0)
				fg = false;
		}
		if (!fg)
			continue;
		//进行闭合
		vh1 = vhs[0];
		vh2 = vhs[2];
		mv = (surfaceMesh->GetPoint(vh1) + surfaceMesh->GetPoint(vh2)) / 2;
		auto nfhs = surfaceMesh->GetVertNeighborFaces(vh2);
		std::vector<std::vector<igIndex>> nf_vhs;
		for (int i = 0; i < nfhs.Size; i++)
		{
			if (nfhs[i] == fid)
				continue;
			vhs.resize(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
			surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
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
		surfaceMesh->DeleteVertex(vh2, false);
		for (auto& p : nf_vhs)
			surfaceMesh->AddFace(p.data(), p.size());
		iGame::Point& _v = surfaceMesh->GetPoint(vh1);
		_v[0] = mv[0];
		_v[1] = mv[1];
		_v[2] = mv[2];
		res = true;
	}

	clock_t t2 = clock();
#ifdef COUT_INFO
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
#endif
	return res;
}

bool QuadDomainGeneratorBipartite::optTopology1() {
	//一个四边形旁边是四个三角形,变成四个四边形
	int fnum1 = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum1; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		std::vector<igIndex> fhs;
		std::vector<igIndex> ehs(4);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++) {
			auto efhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			for (int j = 0; j < efhs.Size; j++)
				if (efhs[j] != fid)
					fhs.push_back(efhs[j]);
		}
		if (fhs.size() != 4 || surfaceMesh->GetFace(fhs[0]).GetVertNum() != 3 || surfaceMesh->GetFace(fhs[1]).GetVertNum() != 3
			|| surfaceMesh->GetFace(fhs[2]).GetVertNum() != 3 || surfaceMesh->GetFace(fhs[3]).GetVertNum() != 3)
			continue;
		if (surfaceMesh->meshBeids.count(ehs[0]) || surfaceMesh->meshBeids.count(ehs[1]) ||
			surfaceMesh->meshBeids.count(ehs[2]) || surfaceMesh->meshBeids.count(ehs[3]))
			continue;
		std::vector<igIndex> vex(4);
		surfaceMesh->GetFaceVertIds(fid, vex.data());
		if (panduanq(vex) > 3 * PI / 4.0) continue;
		//从四边形中选取一个点，不违反拓扑结构的点
		int flagi = -1;
		bool isflag = true;
		double maxag = 0.0;
		for (int i = 0; i < 4; i++) {
			auto v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
			auto v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
			double ag = angle_vectors(v1, v2);
			if (ag > maxag) {
				maxag = ag;
				flagi = i;
			}
		}
		std::vector<igIndex> vhs;//四个顶点
		vhs.emplace_back(vex[(flagi + 1) % 4]);
		vhs.emplace_back(vex[(flagi + 3) % 4]);
		vhs.emplace_back(vex[flagi]);//边的两个顶点
		vhs.emplace_back(vex[(flagi + 2) % 4]);
		//判断拓扑合法性
		iGame::Vector3d va, vb;
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;

		if (isflag == true) {
			//取中点
			iGame::Vector3d p((surfaceMesh->GetPoint(vex[flagi])[0] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[0]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[1] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[1]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[2] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[2]) / 2);
			surfaceMesh->DeleteFace(fid, false);
			igIndex pvh = surfaceMesh->AddVertex(p);
			for (auto f2 : fhs) {
				std::vector<igIndex> vex2(3);
				surfaceMesh->GetFaceVertIds(f2, vex2.data());
				surfaceMesh->DeleteFace(f2, false);
				std::vector<igIndex> vhs(4);
				bool flag0 = true;
				bool flag1 = true;
				bool flag2 = true;
				for (int i = 0; i < 3; i++) {
					for (int j = 0; j < 4; j++) {
						if (vex2[i] == vex[j]) {
							if (i == 0) { flag0 = false; break; }
							else if (i == 1) { flag1 = false; break; }
							else { flag2 = false; break; }
						}
					}
				}
				int flagti = -1;
				if (flag0 == true) flagti = 0;
				else if (flag1 == true) flagti = 1;
				else flagti = 2;
				vhs[0] = vex2[flagti];
				vhs[1] = vex2[(flagti + 1) % 3];
				vhs[2] = pvh;
				vhs[3] = vex2[(flagti + 2) % 3];
				surfaceMesh->AddFace(vhs.data(), vhs.size());
			}
		}
	}

	//一个四边形旁边是三个三角形一个四边形,变成三个四边形
	int fnum2 = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum2; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		std::vector<igIndex> fhs;
		std::vector<igIndex> ehs(4);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++) {
			auto efhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			for (int j = 0; j < efhs.Size; j++)
				if (efhs[j] != fid)
					fhs.push_back(efhs[j]);
		}
		if (fhs.size() != 4) continue;
		int iscon = 0;
		for (auto f : fhs) {
			if (surfaceMesh->GetFace(f).GetVertNum() == 4) {
				iscon++;
			}
		}
		if (iscon != 1) continue;
		if (surfaceMesh->meshBeids.count(ehs[0]) || surfaceMesh->meshBeids.count(ehs[1]) ||
			surfaceMesh->meshBeids.count(ehs[2]) || surfaceMesh->meshBeids.count(ehs[3]))
			continue;
		std::vector<igIndex> vex(4);
		surfaceMesh->GetFaceVertIds(fid, vex.data());
		if (panduanq(vex) > 3 * PI / 4.0) continue;
		//从四边形中选取一个点，不违反拓扑结构的点
		int flagi = -1;
		bool isflag = true;
		double maxag = 0.0;
		for (int i = 0; i < 4; i++) {
			auto v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
			auto v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
			double ag = angle_vectors(v1, v2);
			if (ag > maxag) {
				maxag = ag;
				flagi = i;
			}
		}
		std::vector<igIndex> vhs;//四个顶点
		vhs.emplace_back(vex[(flagi + 1) % 4]);
		vhs.emplace_back(vex[(flagi + 3) % 4]);
		vhs.emplace_back(vex[flagi]);//边的两个顶点
		vhs.emplace_back(vex[(flagi + 2) % 4]);
		//判断拓扑合法性
		iGame::Vector3d va, vb;
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		if (isflag == true) {
			//取中点
			iGame::Vector3d p((surfaceMesh->GetPoint(vex[flagi])[0] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[0]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[1] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[1]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[2] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[2]) / 2);
			surfaceMesh->DeleteFace(fid, false);
			igIndex pvh = surfaceMesh->AddVertex(p);
			for (auto f2 : fhs) {
				if (surfaceMesh->GetFace(f2).GetVertNum() == 3) {
					std::vector<igIndex> vex2(3);
					surfaceMesh->GetFaceVertIds(f2, vex2.data());
					surfaceMesh->DeleteFace(f2, false);
					std::vector<igIndex> vhs(4);
					bool flag0 = true;
					bool flag1 = true;
					bool flag2 = true;
					for (int i = 0; i < 3; i++) {
						for (int j = 0; j < 4; j++) {
							if (vex2[i] == vex[j]) {
								if (i == 0) { flag0 = false; break; }
								else if (i == 1) { flag1 = false; break; }
								else { flag2 = false; break; }
							}
						}
					}
					int flagti = -1;
					if (flag0 == true) flagti = 0;
					else if (flag1 == true) flagti = 1;
					else flagti = 2;
					vhs[0] = vex2[flagti];
					vhs[1] = vex2[(flagti + 1) % 3];
					vhs[2] = pvh;
					vhs[3] = vex2[(flagti + 2) % 3];
					surfaceMesh->AddFace(vhs.data(), vhs.size());
				}
				else {
					std::vector<igIndex> vex2(4);
					surfaceMesh->GetFaceVertIds(f2, vex2.data());
					std::vector<igIndex> re;
					for (int i = 0; i < 4; i++) {
						for (int j = 0; j < 4; j++) {
							if (vex2[i] == vex[j]) {
								re.push_back(vex2[i]);
							}
						}
					}
					bool dui = false;
					for (int i = 0; i < 4; i++) {
						if (re[0] == vex[i] && re[1] == vex[(i + 1) % 4]) {
							dui = true;
							break;
						}
					}
					if (dui == true) {
						std::vector<igIndex> vhs(3);
						vhs[0] = re[0];
						vhs[1] = re[1];
						vhs[2] = pvh;
						surfaceMesh->AddFace(vhs.data(), vhs.size());
					}
					else {
						std::vector<igIndex> vhs(3);
						vhs[0] = re[0];
						vhs[1] = pvh;
						vhs[2] = re[1];
						surfaceMesh->AddFace(vhs.data(), vhs.size());
					}
				}
			}
		}
	}
	optTopology3();
	return true;

}
bool QuadDomainGeneratorBipartite::optTopology2() {

	//一个四边形旁边是四个三角形,变成四个四边形
	int fnum1=surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum1; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		std::vector<igIndex> fhs;
		std::vector<igIndex> ehs(4);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++) {
			auto efhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			for (int j = 0; j < efhs.Size; j++)
				if (efhs[j] != fid)
					fhs.push_back(efhs[j]);
		}
		if (fhs.size() != 4 || surfaceMesh->GetFace(fhs[0]).GetVertNum() != 3 || surfaceMesh->GetFace(fhs[1]).GetVertNum() != 3
			|| surfaceMesh->GetFace(fhs[2]).GetVertNum() != 3 || surfaceMesh->GetFace(fhs[3]).GetVertNum() != 3)
			continue;
		if (surfaceMesh->meshBeids.count(ehs[0]) || surfaceMesh->meshBeids.count(ehs[1]) ||
			surfaceMesh->meshBeids.count(ehs[2]) || surfaceMesh->meshBeids.count(ehs[3]))
			continue;
		std::vector<igIndex> vex(4);
		surfaceMesh->GetFaceVertIds(fid, vex.data());
		if (panduanq(vex) > 3 * PI / 4.0) continue;
		//从四边形中选取一个点，不违反拓扑结构的点
		int flagi = -1;
		bool isflag = true;
		double maxag = 0.0;
		for (int i = 0; i < 4; i++) {
			auto v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
			auto v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
			double ag = angle_vectors(v1, v2);
			if (ag > maxag) {
				maxag = ag;
				flagi = i;
			}
		}
		std::vector<igIndex> vhs;//四个顶点
		vhs.emplace_back(vex[(flagi + 1) % 4]);
		vhs.emplace_back(vex[(flagi + 3) % 4]);
		vhs.emplace_back(vex[flagi]);//边的两个顶点
		vhs.emplace_back(vex[(flagi + 2) % 4]);
		//判断拓扑合法性
		iGame::Vector3d va, vb;
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;

		if (isflag == true) {
			//取中点
			iGame::Vector3d p((surfaceMesh->GetPoint(vex[flagi])[0] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[0]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[1] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[1]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[2] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[2]) / 2);
			surfaceMesh->DeleteFace(fid, false);
			igIndex pvh = surfaceMesh->AddVertex(p);
			for (auto f2 : fhs) {
				std::vector<igIndex> vex2(3);
				surfaceMesh->GetFaceVertIds(f2, vex2.data());
				surfaceMesh->DeleteFace(f2, false);
				std::vector<igIndex> vhs(4);
				bool flag0 = true;
				bool flag1 = true;
				bool flag2 = true;
				for (int i = 0; i < 3; i++) {
					for (int j = 0; j < 4; j++) {
						if (vex2[i] == vex[j]) {
							if (i == 0) { flag0 = false; break; }
							else if (i == 1) { flag1 = false; break; }
							else { flag2 = false; break; }
						}
					}
				}
				int flagti = -1;
				if (flag0 == true) flagti = 0;
				else if (flag1 == true) flagti = 1;
				else flagti = 2;
				vhs[0] = vex2[flagti];
				vhs[1] = vex2[(flagti + 1) % 3];
				vhs[2] = pvh;
				vhs[3] = vex2[(flagti + 2) % 3];
				surfaceMesh->AddFace(vhs.data(), vhs.size());
			}
		}
	}

	//一个四边形旁边是三个三角形一个四边形,变成三个四边形
	int fnum2 = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum2; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		std::vector<igIndex> fhs;
		std::vector<igIndex> ehs(4);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++) {
			auto efhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			for (int j = 0; j < efhs.Size; j++)
				if (efhs[j] != fid)
					fhs.push_back(efhs[j]);
		}
		if (fhs.size() != 4) continue;
		int iscon = 0;
		for (auto f : fhs) {
			if (surfaceMesh->GetFace(f).GetVertNum() == 4) {
				iscon++;
			}
		}
		if (iscon != 1) continue;
		if (surfaceMesh->meshBeids.count(ehs[0]) || surfaceMesh->meshBeids.count(ehs[1]) ||
			surfaceMesh->meshBeids.count(ehs[2]) || surfaceMesh->meshBeids.count(ehs[3]))
			continue;
		std::vector<igIndex> vex(4);
		surfaceMesh->GetFaceVertIds(fid, vex.data());
		if (panduanq(vex) > 3 * PI / 4.0) continue;
		//从四边形中选取一个点，不违反拓扑结构的点
		int flagi = -1;
		bool isflag = true;
		double maxag = 0.0;
		for (int i = 0; i < 4; i++) {
			auto v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
			auto v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
			double ag = angle_vectors(v1, v2);
			if (ag > maxag) {
				maxag = ag;
				flagi = i;
			}
		}
		std::vector<igIndex> vhs;//四个顶点
		vhs.emplace_back(vex[(flagi + 1) % 4]);
		vhs.emplace_back(vex[(flagi + 3) % 4]);
		vhs.emplace_back(vex[flagi]);//边的两个顶点
		vhs.emplace_back(vex[(flagi + 2) % 4]);
		//判断拓扑合法性
		iGame::Vector3d va, vb;
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		double alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		if (alpha >= 0.98 * PI) isflag = false;
		if (isflag == true) {
			//取中点
			iGame::Vector3d p((surfaceMesh->GetPoint(vex[flagi])[0] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[0]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[1] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[1]) / 2,
				(surfaceMesh->GetPoint(vex[flagi])[2] + surfaceMesh->GetPoint(vex[(flagi + 2) % 4])[2]) / 2);
			surfaceMesh->DeleteFace(fid, false);
			igIndex pvh = surfaceMesh->AddVertex(p);
			for (auto f2 : fhs) {
				if (surfaceMesh->GetFace(f2).GetVertNum() == 3) {
					std::vector<igIndex> vex2(3);
					surfaceMesh->GetFaceVertIds(f2, vex2.data());
					surfaceMesh->DeleteFace(f2, false);
					std::vector<igIndex> vhs(4);
					bool flag0 = true;
					bool flag1 = true;
					bool flag2 = true;
					for (int i = 0; i < 3; i++) {
						for (int j = 0; j < 4; j++) {
							if (vex2[i] == vex[j]) {
								if (i == 0) { flag0 = false; break; }
								else if (i == 1) { flag1 = false; break; }
								else { flag2 = false; break; }
							}
						}
					}
					int flagti = -1;
					if (flag0 == true) flagti = 0;
					else if (flag1 == true) flagti = 1;
					else flagti = 2;
					vhs[0] = vex2[flagti];
					vhs[1] = vex2[(flagti + 1) % 3];
					vhs[2] = pvh;
					vhs[3] = vex2[(flagti + 2) % 3];
					surfaceMesh->AddFace(vhs.data(), vhs.size());
				}
				else {
					std::vector<igIndex> vex2(4);
					surfaceMesh->GetFaceVertIds(f2, vex2.data());
					std::vector<igIndex> re;
					for (int i = 0; i < 4; i++) {
						for (int j = 0; j < 4; j++) {
							if (vex2[i] == vex[j]) {
								re.push_back(vex2[i]);
							}
						}
					}
					bool dui = false;
					for (int i = 0; i < 4; i++) {
						if (re[0] == vex[i] && re[1] == vex[(i + 1) % 4]) {
							dui = true;
							break;
						}
					}
					if (dui == true) {
						std::vector<igIndex> vhs(3);
						vhs[0] = re[0];
						vhs[1] = re[1];
						vhs[2] = pvh;
						surfaceMesh->AddFace(vhs.data(), vhs.size());
					}
					else {
						std::vector<igIndex> vhs(3);
						vhs[0] = re[0];
						vhs[1] = pvh;
						vhs[2] = re[1];
						surfaceMesh->AddFace(vhs.data(), vhs.size());
					}
				}
			}
		}
	}

	//一个四边形的分成两个三角形
	int fnum3 = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum3; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		std::vector<igIndex> vex(4);
		surfaceMesh->GetFaceVertIds(fid, vex.data());
		//如果是一个四边形,找到角度最大的角，分割
		int flagi = -1;
		bool isflag = true;
		double maxag = 0.0;
		double absag = 0;
		for (int i = 0; i < 4; i++) {
			iGame::Vector3d v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
			iGame::Vector3d v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
			double ag = angle_vectors(v1, v2);
			absag += abs(PI / 2 - ag);
			if (ag > maxag) {
				maxag = ag;
				flagi = i;
			}
		}
		if ((maxag > PI * 11 / 16 && absag >  2*PI / 3)|| maxag>3.14*PI/4) {//找个一个角度过大的角
			std::vector<igIndex> vhs;//两个面的四个顶点
			vhs.emplace_back(vex[(flagi + 1) % 4]);
			vhs.emplace_back(vex[(flagi + 3) % 4]);
			vhs.emplace_back(vex[flagi]);//边的两个顶点
			vhs.emplace_back(vex[(flagi + 2) % 4]);
			//判断拓扑合法性
			iGame::Vector3d va, vb;
			va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
			double alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98*PI) isflag = false;
			va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
			alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0,98*PI) isflag = false;
			if (isflag == true) {//合法
				surfaceMesh->DeleteFace(fid,false);//删除四边形
				//添加两个三角形，按照逆时针的顺序
				std::vector<igIndex> vs1(3), vs2(3);
				vs1[0] = vex[flagi];
				vs1[1] = vex[(flagi + 1) % 4];
				vs1[2] = vex[(flagi + 2) % 4];
				vs2[0] = vex[flagi];
				vs2[1] = vex[(flagi + 2) % 4];
				vs2[2] = vex[(flagi + 3) % 4];
				surfaceMesh->AddFace(vs1.data(),vs1.size());
				surfaceMesh->AddFace(vs2.data(),vs2.size());
			}
		}
	}

	//两个三角形合成一个四边形
	std::vector < std::pair < igIndex, double >> slt_ehs;
	int edgenum=surfaceMesh->GetNumberOfEdges();
	for (igIndex eid = 0; eid < edgenum; eid++) {
		if (!surfaceMesh->IsValidEdge(eid)||surfaceMesh->meshBeids.count(eid))
			continue;
		std::vector<igIndex> evhs(2);
		surfaceMesh->GetEdgeVertIds(eid, evhs.data());
		auto nfhs = surfaceMesh->GetEdgeNeighborFaces(eid);
		if (nfhs.Size != 2 || surfaceMesh->GetFace(nfhs[0]).GetVertNum() != 3 || surfaceMesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		std::vector<igIndex> vhs;//四个点
		vhs.push_back(evhs[0]);
		vhs.push_back(evhs[1]);
		for (int i = 0; i < nfhs.Size; i++)
		{
			std::vector<igIndex> vv(3);
			surfaceMesh->GetFaceVertIds(nfhs[i], vv.data());
			for (int j = 0; j < vv.size(); j++)
			{
				if (vv[j] != vhs[0] && vv[j] != vhs[1])
				{
					vhs.emplace_back(vv[j]);
					break;
				}
			}
		}

		iGame::Vector3d va, vb;
		double adf = 0;
		double alpha = 0.0;
		va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
		alpha += angle_vectors(va, vb);
		adf += abs(alpha - 0.5 * PI);

		va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
		vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
		alpha = angle_vectors(va, vb);
		vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
		alpha += angle_vectors(va, vb);
		adf += abs(alpha - 0.5 * PI);

		slt_ehs.push_back({ eid,adf });	
	}
	std::sort(slt_ehs.begin(), slt_ehs.end(), [](std::pair<igIndex, double>a, std::pair<igIndex, double>b) {return a.second < b.second; });
	//合并三角形
	for (auto e : slt_ehs) {
		if (!surfaceMesh->IsValidEdge(e.first))
			continue;
		auto nfhs = surfaceMesh->GetEdgeNeighborFaces(e.first);
		if (nfhs.Size != 2 || surfaceMesh->GetFace(nfhs[0]).GetVertNum() != 3 || surfaceMesh->GetFace(nfhs[1]).GetVertNum() != 3)
			continue;
		std::vector<igIndex> evhs(2);
		surfaceMesh->GetEdgeVertIds(e.first, evhs.data());
		std::vector< igIndex> vhs(4);
		vhs[0] = evhs[0];
		vhs[2] = evhs[1];
		for (int i = 0; i < nfhs.Size; i++)
		{
			std::vector<igIndex> vex(3);
			surfaceMesh->GetFaceVertIds(nfhs[i], vex.data());
			for (int j = 0; j < vex.size(); j++) {
				if (vex[j] == vhs[2] && vex[(j + 1) % vex.size()] == vhs[0]) {
					vhs[1] = vex[(j + 2) % vex.size()];
					break;
				}
			}
			for (int j = 0; j < vex.size(); j++) {
				if (vex[j] == vhs[0] && vex[(j + 1) % vex.size()] == vhs[2]) {
					vhs[3] = vex[(j + 2) % vex.size()];
					break;
				}
			}
		}
		surfaceMesh->DeleteEdge(e.first, false);
		surfaceMesh->AddFace(vhs.data(), vhs.size());
	}

	//两个四边形合成一个四边形
	int vnum = surfaceMesh->GetNumberOfPoints();
	for (igIndex vid = 0; vid < vnum; vid++) {
		if (surfaceMesh->IsOnBoundaryVert(vid) == true||!surfaceMesh->IsValidVert(vid)) continue;
		auto fhs = surfaceMesh->GetVertNeighborFaces(vid);
		std::vector<igIndex> vhs(4);
		bool flag = true;
		if (fhs.Size == 2) {
			for (int i = 0; i < fhs.Size;i++) {
				if (surfaceMesh->GetFace(fhs[i]).GetVertNum() != 4) {
					flag = false;
					break;
				}
			}
			if (flag == false) continue;
			for (int i = 0; i < fhs.Size; i++) {
				std::vector<igIndex> vex(4);
				surfaceMesh->GetFaceVertIds(fhs[i], vex.data());
				for (int j = 0; j < vex.size(); j++) {
					if (vex[j] == vid) {
						vhs[0] = vex[(j + 1) % vex.size()];
						vhs[1] = vex[(j + 2) % vex.size()];
						vhs[2] = vex[(j + 3) % vex.size()];
						break;
					}
				}
			}
			for (int i = 0; i < fhs.Size; i++) {
				std::vector<igIndex> vex(4);
				surfaceMesh->GetFaceVertIds(fhs[i], vex.data());
				for (int j = 0; j < vex.size(); j++) {
					if (vex[j] != vid && vex[j] != vhs[0] && vex[j] != vhs[1] && vex[j] != vhs[2]) {
						vhs[3] = vex[j];
						break;
					}
				}
			}
			surfaceMesh->DeleteVertex(vid, false);
			surfaceMesh->AddFace(vhs.data(), vhs.size());
		}
	}

	//三角形和旁边是四边形的情况
	int triqnum =3;
	while (triqnum > 0)
	{
		int fnum4 = surfaceMesh->GetNumberOfFaces();
		for (igIndex fid = 0; fid < fnum4; fid++) {
			if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 3) continue;
			std::vector<igIndex> vex(3);
			surfaceMesh->GetFaceVertIds(fid, vex.data());
			//找到三角形的长边
			double  maxlen = 0;
			int flaglen = -1;
			int k = 0;
			std::vector<igIndex> ehs(3);
			surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
			for (auto eid : ehs) {
				std::vector<igIndex> evhs(2);
				surfaceMesh->GetEdgeVertIds(eid, evhs.data());
				igIndex v1 = evhs[0];
				igIndex v2 = evhs[1];
				double len = (surfaceMesh->GetPoint(v1)- surfaceMesh->GetPoint(v2)).Norm();
				if (len > maxlen) {
					maxlen = len;
					flaglen = k;
				}
				k++;
			}
			if (flaglen == -1) continue;
			igIndex flage = ehs[flaglen];//三角形长边
			if (surfaceMesh->meshBeids.count(flage)) continue;
			auto nf = surfaceMesh->GetEdgeNeighborFaces(flage);
			if (nf.Size != 2) continue;
			igIndex flagf=-1;//四边形
			for (int i = 0; i < 2; i++) {
				if (nf[i]!=fid) {
					flagf = nf[i];
					break;
				}
			}
			if (flagf == -1)continue;
			if (surfaceMesh->GetFace(flagf).GetVertNum() != 4) continue;
			//切割四边形最短的两条边,不违反拓扑结构
			std::vector<igIndex> vex2(4);//四边形的四个点
			surfaceMesh->GetFaceVertIds(flagf, vex2.data());
			std::vector<igIndex> vhs;//四个顶点
			if ((surfaceMesh->GetPoint(vex2[0]) - surfaceMesh->GetPoint(vex2[2])).Norm() > (surfaceMesh->GetPoint(vex2[1]) - surfaceMesh->GetPoint(vex2[3])).Norm()) {
				vhs.emplace_back(vex2[0]);//边的两个顶点
				vhs.emplace_back(vex2[2]);
				vhs.emplace_back(vex2[1]);
				vhs.emplace_back(vex2[3]);
			}
			else {
				vhs.emplace_back(vex2[1]);//边的两个顶点
				vhs.emplace_back(vex2[3]);
				vhs.emplace_back(vex2[0]);
				vhs.emplace_back(vex2[2]);
			}

			//判断拓扑合法性
			bool isflag = true;
			iGame::Vector3d va, vb;
			va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
			double alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
			alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			if (isflag == true) {
				//判断四边形质量，删除边增加边
				std::vector<igIndex> vex3, vex4;//四个顶点,两个顶点
				igIndex flagtriv;
				std::vector<igIndex> flagevhs(2);
				surfaceMesh->GetEdgeVertIds(flage, flagevhs.data());
				igIndex v1 = flagevhs[0];
				igIndex v2 = flagevhs[1];
				for (int i = 0; i < 3; i++) {
					if (vex[i] != v1 && vex[i] != v2) {
						vex4.emplace_back(vex[(i + 1) % 3]);
						vex4.emplace_back(vex[(i + 2) % 3]);
						flagtriv = vex[i];
						break;
					}
				}
				if (vhs[2] == vex4[0] || vhs[2] == vex4[1]) {
					vex3.emplace_back(vhs[3]);
					vex3.emplace_back(vex4[1]);
					vex3.emplace_back(flagtriv);
					vex3.emplace_back(vex4[0]);
				}
				else {
					vex3.emplace_back(vhs[2]);
					vex3.emplace_back(vex4[1]);
					vex3.emplace_back(flagtriv);
					vex3.emplace_back(vex4[0]);
				}
				if (panduanq2(vex2) > panduanq2(vex3)) {//质量更好
					surfaceMesh->DeleteEdge(flage,false);
					surfaceMesh->AddFace(vex3.data(), vex3.size());
					std::vector<igIndex> vex5;
					if (vhs[0] == vex[0] || vhs[0] == vex[1] || vhs[0] == vex[2]) vex5.emplace_back(vhs[1]);
					else vex5.emplace_back(vhs[0]);
					for (int i = 0; i < 4; i++) {
						if (vex2[i] == vex5[0]) {
							vex5.emplace_back(vex2[(i + 1) % 4]);
							vex5.emplace_back(vex2[(i + 3) % 4]);
							break;
						}
					}
					surfaceMesh->AddFace(vex5.data(), vex5.size());
				}
			}
		}
		triqnum--;
	}

	int triqnum2 = 3;
	while (triqnum2 > 0)
	{
		int fnum4 = surfaceMesh->GetNumberOfFaces();
		for (igIndex fid = 0; fid < fnum4; fid++) {
			if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 3) continue;
			std::vector<igIndex> vex(3);
			surfaceMesh->GetFaceVertIds(fid, vex.data());
			//找到三角形的短边
			double  minlen = DBL_MAX;
			int flaglen = -1;
			int k = 0;
			std::vector<igIndex> ehs(3);
			surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
			for (auto eid : ehs) {
				std::vector<igIndex> evhs(2);
				surfaceMesh->GetEdgeVertIds(eid, evhs.data());
				igIndex v1 = evhs[0];
				igIndex v2 = evhs[1];
				double len = (surfaceMesh->GetPoint(v1) - surfaceMesh->GetPoint(v2)).Norm();
				if (len < minlen) {
					minlen = len;
					flaglen = k;
				}
				k++;
			}
			if (flaglen == -1) continue;
			igIndex flage = ehs[flaglen];//三角形短边
			if (surfaceMesh->meshBeids.count(flage)) continue;
			auto nf = surfaceMesh->GetEdgeNeighborFaces(flage);
			if (nf.Size != 2) continue;
			igIndex flagf = -1;//四边形
			for (int i = 0; i < 2; i++) {
				if (nf[i] != fid) {
					flagf = nf[i];
					break;
				}
			}
			if (flagf == -1)continue;
			if (surfaceMesh->GetFace(flagf).GetVertNum() != 4) continue;
			//切割四边形最短的两条边,不违反拓扑结构
			std::vector<igIndex> vex2(4);//四边形的四个点
			surfaceMesh->GetFaceVertIds(flagf, vex2.data());
			std::vector<igIndex> vhs;//四个顶点
			if ((surfaceMesh->GetPoint(vex2[0]) - surfaceMesh->GetPoint(vex2[2])).Norm() > (surfaceMesh->GetPoint(vex2[1]) - surfaceMesh->GetPoint(vex2[3])).Norm()) {
				vhs.emplace_back(vex2[0]);//边的两个顶点
				vhs.emplace_back(vex2[2]);
				vhs.emplace_back(vex2[1]);
				vhs.emplace_back(vex2[3]);
			}
			else {
				vhs.emplace_back(vex2[1]);//边的两个顶点
				vhs.emplace_back(vex2[3]);
				vhs.emplace_back(vex2[0]);
				vhs.emplace_back(vex2[2]);
			}

			//判断拓扑合法性
			bool isflag = true;
			iGame::Vector3d va, vb;
			va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
			double alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
			alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			if (isflag == true) {
				//判断四边形质量，删除边增加边
				std::vector<igIndex> vex3, vex4;//四个顶点,两个顶点
				igIndex flagtriv;
				std::vector<igIndex> flagevhs(2);
				surfaceMesh->GetEdgeVertIds(flage, flagevhs.data());
				igIndex v1 = flagevhs[0];
				igIndex v2 = flagevhs[1];
				for (int i = 0; i < 3; i++) {
					if (vex[i] != v1 && vex[i] != v2) {
						vex4.emplace_back(vex[(i + 1) % 3]);
						vex4.emplace_back(vex[(i + 2) % 3]);
						flagtriv = vex[i];
						break;
					}
				}
				if (vhs[2] == vex4[0] || vhs[2] == vex4[1]) {
					vex3.emplace_back(vhs[3]);
					vex3.emplace_back(vex4[1]);
					vex3.emplace_back(flagtriv);
					vex3.emplace_back(vex4[0]);
				}
				else {
					vex3.emplace_back(vhs[2]);
					vex3.emplace_back(vex4[1]);
					vex3.emplace_back(flagtriv);
					vex3.emplace_back(vex4[0]);
				}
				if (panduanq2(vex2) > panduanq2(vex3)) {//质量更好
					surfaceMesh->DeleteEdge(flage, false);
					surfaceMesh->AddFace(vex3.data(), vex3.size());
					std::vector<igIndex> vex5;
					if (vhs[0] == vex[0] || vhs[0] == vex[1] || vhs[0] == vex[2]) vex5.emplace_back(vhs[1]);
					else vex5.emplace_back(vhs[0]);
					for (int i = 0; i < 4; i++) {
						if (vex2[i] == vex5[0]) {
							vex5.emplace_back(vex2[(i + 1) % 4]);
							vex5.emplace_back(vex2[(i + 3) % 4]);
							break;
						}
					}
					surfaceMesh->AddFace(vex5.data(), vex5.size());
				}
			}
		}
		triqnum2--;
	}

	int triqnum3 = 3;
	while (triqnum3 > 0)
	{
		int fnum4 = surfaceMesh->GetNumberOfFaces();
		for (igIndex fid = 0; fid < fnum4; fid++) {
			if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 3) continue;
			std::vector<igIndex> vex(3);
			surfaceMesh->GetFaceVertIds(fid, vex.data());
			//找到三角形的中边
			double  minlen = DBL_MAX;
			double  maxlen = 0;
			int flaglen = -1;
			int k = 0;
			std::vector<igIndex> ehs(3);
			surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
			//for (auto eid : ehs) {
			//	std::vector<igIndex> evhs(2);
			//	surfaceMesh->GetEdgeVertIds(eid, evhs.data());
			//	igIndex v1 = evhs[0];
			//	igIndex v2 = evhs[1];
			//	double len = (surfaceMesh->GetPoint(v1) - surfaceMesh->GetPoint(v2)).Norm();
			//	if (len < minlen) {
			//		minlen = len;
			//		flaglen = k;
			//	}
			//	k++;
			//}
			std::vector<double> LEN(3);
			for (int i = 0; i < 3; i++) {
				std::vector<igIndex> evhs(2);
				surfaceMesh->GetEdgeVertIds(ehs[i], evhs.data());
				igIndex v1 = evhs[0];
				igIndex v2 = evhs[1];
				LEN[i] = (surfaceMesh->GetPoint(v1) - surfaceMesh->GetPoint(v2)).Norm();
				if (LEN[i] < minlen) minlen = LEN[i];
				if (LEN[i] > maxlen) maxlen = LEN[i];
			}
			if (LEN[0] > minlen && LEN[0] < maxlen) flaglen = 0;
			else if (LEN[1] > minlen && LEN[1] < maxlen) flaglen = 1;
			else flaglen = 2;
			
			if (flaglen == -1) continue;
			igIndex flage = ehs[flaglen];//三角形中边
			if (surfaceMesh->meshBeids.count(flage)) continue;
			auto nf = surfaceMesh->GetEdgeNeighborFaces(flage);
			if (nf.Size != 2) continue;
			igIndex flagf = -1;//四边形
			for (int i = 0; i < 2; i++) {
				if (nf[i] != fid) {
					flagf = nf[i];
					break;
				}
			}
			if (flagf == -1)continue;
			if (surfaceMesh->GetFace(flagf).GetVertNum() != 4) continue;
			//切割四边形最短的两条边,不违反拓扑结构
			std::vector<igIndex> vex2(4);//四边形的四个点
			surfaceMesh->GetFaceVertIds(flagf, vex2.data());
			std::vector<igIndex> vhs;//四个顶点
			if ((surfaceMesh->GetPoint(vex2[0]) - surfaceMesh->GetPoint(vex2[2])).Norm() > (surfaceMesh->GetPoint(vex2[1]) - surfaceMesh->GetPoint(vex2[3])).Norm()) {
				vhs.emplace_back(vex2[0]);//边的两个顶点
				vhs.emplace_back(vex2[2]);
				vhs.emplace_back(vex2[1]);
				vhs.emplace_back(vex2[3]);
			}
			else {
				vhs.emplace_back(vex2[1]);//边的两个顶点
				vhs.emplace_back(vex2[3]);
				vhs.emplace_back(vex2[0]);
				vhs.emplace_back(vex2[2]);
			}

			//判断拓扑合法性
			bool isflag = true;
			iGame::Vector3d va, vb;
			va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
			double alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
			alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			if (isflag == true) {
				//判断四边形质量，删除边增加边
				std::vector<igIndex> vex3, vex4;//四个顶点,两个顶点
				igIndex flagtriv;
				std::vector<igIndex> flagevhs(2);
				surfaceMesh->GetEdgeVertIds(flage, flagevhs.data());
				igIndex v1 = flagevhs[0];
				igIndex v2 = flagevhs[1];
				for (int i = 0; i < 3; i++) {
					if (vex[i] != v1 && vex[i] != v2) {
						vex4.emplace_back(vex[(i + 1) % 3]);
						vex4.emplace_back(vex[(i + 2) % 3]);
						flagtriv = vex[i];
						break;
					}
				}
				if (vhs[2] == vex4[0] || vhs[2] == vex4[1]) {
					vex3.emplace_back(vhs[3]);
					vex3.emplace_back(vex4[1]);
					vex3.emplace_back(flagtriv);
					vex3.emplace_back(vex4[0]);
				}
				else {
					vex3.emplace_back(vhs[2]);
					vex3.emplace_back(vex4[1]);
					vex3.emplace_back(flagtriv);
					vex3.emplace_back(vex4[0]);
				}
				if (panduanq2(vex2) > panduanq2(vex3)) {//质量更好
					surfaceMesh->DeleteEdge(flage, false);
					surfaceMesh->AddFace(vex3.data(), vex3.size());
					std::vector<igIndex> vex5;
					if (vhs[0] == vex[0] || vhs[0] == vex[1] || vhs[0] == vex[2]) vex5.emplace_back(vhs[1]);
					else vex5.emplace_back(vhs[0]);
					for (int i = 0; i < 4; i++) {
						if (vex2[i] == vex5[0]) {
							vex5.emplace_back(vex2[(i + 1) % 4]);
							vex5.emplace_back(vex2[(i + 3) % 4]);
							break;
						}
					}
					surfaceMesh->AddFace(vex5.data(), vex5.size());
				}
			}
		}
		triqnum3--;
	}

	//swap 3-5-5-3 (5-4-3-5  5-3-4-5 2个四边形)
	int edgenum2 = surfaceMesh->GetNumberOfEdges();
	for (igIndex eid = 0; eid < edgenum2; eid++) {
		if (!surfaceMesh->IsValidEdge(eid)||surfaceMesh->IsOnBoundaryEdge(eid)==true)
			continue;
		std::vector<igIndex> evhs(2);
		surfaceMesh->GetEdgeVertIds(eid, evhs.data());
		auto nfhs = surfaceMesh->GetEdgeNeighborFaces(eid);
		if (nfhs.Size != 2 || surfaceMesh->GetFace(nfhs[0]).GetVertNum() != 4 || surfaceMesh->GetFace(nfhs[1]).GetVertNum() != 4
			|| surfaceMesh->GetVertNeighborEdges(evhs[0]).Size!=5 || surfaceMesh->GetVertNeighborEdges(evhs[1]).Size != 5)
			continue;
		std::vector<igIndex> newq;
		for (int k = 0; k < nfhs.Size; k++) {
			std::vector<igIndex> vex(4);
			surfaceMesh->GetFaceVertIds(nfhs[k], vex.data());
			for (int i = 0; i < 4; i++) {
				if (surfaceMesh->GetVertNeighborEdges(vex[i]).Size == 5 && surfaceMesh->GetVertNeighborEdges(vex[(i + 1) % 4]).Size == 4 &&
					surfaceMesh->GetVertNeighborEdges(vex[(i + 2) % 4]).Size == 3 && surfaceMesh->GetVertNeighborEdges(vex[(i + 3) % 4]).Size == 5) {
					newq.push_back(vex[i]);
					newq.push_back(vex[(i + 1) % 4]);
					newq.push_back(vex[(i + 2) % 4]);
					newq.push_back(vex[(i + 3) % 4]);
					break;
				}
			}
		}
		if (newq.size() == 8) {
			surfaceMesh->DeleteEdge(eid, false);
			std::vector<igIndex> vhs(4);
			vhs[0] = newq[2];
			vhs[1] = newq[4];
			vhs[2] = newq[5];
			vhs[3] = newq[6];
			surfaceMesh->AddFace(vhs.data(), vhs.size());
			vhs[0] = newq[1];
			vhs[1] = newq[2];
			vhs[2] = newq[6];
			vhs[3] = newq[7];
			surfaceMesh->AddFace(vhs.data(), vhs.size());
		}
		else {
			std::vector<igIndex> newq2;
			for (int k = 0; k < nfhs.Size; k++) {
				std::vector<igIndex> vex(4);
				surfaceMesh->GetFaceVertIds(nfhs[k], vex.data());
				for (int i = 0; i < 4; i++) {
					if (surfaceMesh->GetVertNeighborEdges(vex[i]).Size == 5 && surfaceMesh->GetVertNeighborEdges(vex[(i + 1) % 4]).Size == 3 &&
						surfaceMesh->GetVertNeighborEdges(vex[(i + 2) % 4]).Size == 4 && surfaceMesh->GetVertNeighborEdges(vex[(i + 3) % 4]).Size == 5) {
						newq2.push_back(vex[i]);
						newq2.push_back(vex[(i + 1) % 4]);
						newq2.push_back(vex[(i + 2) % 4]);
						newq2.push_back(vex[(i + 3) % 4]);
						break;
					}
				}
			}
			if (newq2.size() == 8) {
				surfaceMesh->DeleteEdge(eid, false);
				std::vector<igIndex> vhs(4);
				vhs[0] = newq2[2];
				vhs[1] = newq2[4];
				vhs[2] = newq2[5];
				vhs[3] = newq2[1];
				surfaceMesh->AddFace(vhs.data(), vhs.size());
				vhs[0] = newq2[1];
				vhs[1] = newq2[5];
				vhs[2] = newq2[6];
				vhs[3] = newq2[7];
				surfaceMesh->AddFace(vhs.data(), vhs.size());
			}
		}
	}
	//collapse (5-3-5-3)(坍缩四边形)
	int fnum5= surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum5; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4||surfaceMesh->IsOnBoundaryFace(fid)==true)
			continue;
		std::vector<igIndex> vex(4);
		surfaceMesh->GetFaceVertIds(fid, vex.data());
		for (int i = 0; i < 2; i++) {//找到三价顶点
			if (surfaceMesh->GetVertNeighborEdges(vex[i]).Size == 3 && surfaceMesh->GetVertNeighborEdges(vex[(i + 1) % 4]).Size == 5
				&& surfaceMesh->GetVertNeighborEdges(vex[(i + 2) % 4]).Size == 3 && surfaceMesh->GetVertNeighborEdges(vex[(i + 3) % 4]).Size == 5) {
				igIndex v1 = vex[i];
				igIndex v2 = vex[(i + 2)%4];
				std::vector<igIndex> vhs;//四个顶点
				vhs.emplace_back(vex[(i + 1) % 4]);
				vhs.emplace_back(vex[(i + 3) % 4]);
				vhs.emplace_back(vex[i]);
				vhs.emplace_back(vex[(i + 2) % 4]);
				//判断拓扑合法性
				bool isflag = true;
				iGame::Vector3d va, vb;
				va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
				vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
				double alpha = angle_vectors(va, vb);
				vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
				alpha += angle_vectors(va, vb);
				if (alpha >= 0.98 * PI) isflag = false;
				va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
				vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
				alpha = angle_vectors(va, vb);
				vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
				alpha += angle_vectors(va, vb);
				if (alpha >= 0.98 * PI) isflag = false;
				if (isflag == true) {
					std::vector<std::vector<igIndex>> new_q;
					iGame::Vector3d newv= (surfaceMesh->GetPoint(v1) + surfaceMesh->GetPoint(v2))/2.0;
					iGame::Point& _v = surfaceMesh->GetPoint(v1);
					_v[0] = newv[0];
					_v[1] = newv[1];
					_v[2] = newv[2];
					auto fhs = surfaceMesh->GetVertNeighborFaces(v2);
					for (int j = 0; j < fhs.Size; j++) {
						std::vector<igIndex> vex2(surfaceMesh->GetFace(fhs[j]).GetVertNum());
						surfaceMesh->GetFaceVertIds(fhs[j], vex2.data());
						if (std::find(vex2.begin(), vex2.end(), v1) != vex2.end()) continue;
						for (int k = 0; k < vex2.size(); k++) {
							if (vex2[k] == v2) {
								vex2[k] = v1;
								new_q.push_back(vex2);
								break;
							}
						}
					}
					surfaceMesh->DeleteVertex(v2, false);
					for (auto& tri : new_q) {
						surfaceMesh->AddFace(tri.data(), tri.size());
					}
				}
			}
		}
	}
	return true;
}
bool QuadDomainGeneratorBipartite::optTopology3() {
	//处理两对边是三角形，中间是四边形的情况

	//中间有一个四边形
	int fnum1 = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum1; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		std::vector<igIndex> fhs;
		std::vector<igIndex> delefhs;//待删除的两个三角形
		std::vector<igIndex> ehs(4);
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++) {
			auto efhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			for (int j = 0; j < efhs.Size; j++){
				if (efhs[j] != fid) {
					fhs.push_back(efhs[j]);
				}
			}
		}
		//if (fhs.size() != 4) continue;
		if (surfaceMesh->meshBeids.count(ehs[0]) || surfaceMesh->meshBeids.count(ehs[1]) ||
			surfaceMesh->meshBeids.count(ehs[2]) || surfaceMesh->meshBeids.count(ehs[3]))
			continue;
		int iscon = 0;
		std::unordered_set<igIndex> alltriv;
		for (auto f : fhs) {
			if (surfaceMesh->GetFace(f).GetVertNum() == 3) {
				std::vector<igIndex> vex2(3);
				surfaceMesh->GetFaceVertIds(f, vex2.data());
				iscon++;
				alltriv.insert(vex2[0]);
				alltriv.insert(vex2[1]);
				alltriv.insert(vex2[2]);
				delefhs.push_back(f);
			}
		}
		if (iscon != 2) continue;
		if (alltriv.size() == 6) {//在对边
			std::vector<igIndex> vex(4);
			surfaceMesh->GetFaceVertIds(fid, vex.data());
			//从四边形中选取一个点，不违反拓扑结构的点
			int flagi = -1;
			double maxag = 0.0;
			for (int i = 0; i < 4; i++) {
				auto v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
				auto v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
				double ag = angle_vectors(v1, v2);
				if (ag > maxag) {
					maxag = ag;
					flagi = i;
				}
			}
			if (flagi == -1) continue;

			std::vector<igIndex> vhs;//四个顶点
			vhs.emplace_back(vex[(flagi + 1) % 4]);
			vhs.emplace_back(vex[(flagi + 3) % 4]);
			vhs.emplace_back(vex[flagi]);//边的两个顶点
			vhs.emplace_back(vex[(flagi + 2) % 4]);
			//判断拓扑合法性
			iGame::Vector3d va, vb;
			bool isflag = true;
			va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
			double alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
			alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;

			if (isflag == false) continue;


			surfaceMesh->DeleteFace(fid, false);
			std::vector<igIndex> re;
			re.push_back(vex[flagi]);
			re.push_back(vex[(flagi + 2) % 4]);
			for (auto f : delefhs) {
				std::vector<igIndex> vex2(3);
				surfaceMesh->GetFaceVertIds(f, vex2.data());
				surfaceMesh->DeleteFace(f, false);
				std::vector<igIndex> vhs2(4);
				bool flag0 = true;
				bool flag1 = true;
				bool flag2 = true;
				for (int i = 0; i < 3; i++) {
					for (int j = 0; j < 4; j++) {
						if (vex2[i] == vex[j]) {
							if (i == 0) { flag0 = false; break; }
							else if (i == 1) { flag1 = false; break; }
							else { flag2 = false; break; }
						}
					}
				}
				int flagti = -1;
				if (flag0 == true) flagti = 0;
				else if (flag1 == true) flagti = 1;
				else flagti = 2;
				igIndex pvh;
				if (vex2[0] != re[0] && vex2[1] != re[0] && vex2[2] != re[0]) {
					pvh = re[0];
				}
				else {
					pvh = re[1];
				}
				vhs2[0] = vex2[flagti];
				vhs2[1] = vex2[(flagti + 1) % 3];
				vhs2[2] = pvh;
				vhs2[3] = vex2[(flagti + 2) % 3];
				surfaceMesh->AddFace(vhs2.data(), vhs2.size());
			}
		}
	}

	//中间有两个四边形

	//中间有三个四边形
	
	//处理两邻边是三角形，中间是四边形的情况，变成三个四边形 
	int fnum4 = surfaceMesh->GetNumberOfFaces();
	for (igIndex fid = 0; fid < fnum4; fid++) {
		if (!surfaceMesh->IsValidFace(fid) || surfaceMesh->GetFace(fid).GetVertNum() != 4)
			continue;
		std::vector<igIndex> fhs;//邻接面
		std::vector<igIndex> delefhs;//待删除的两个三角形
		std::vector<igIndex> ehs(4);//邻接边
		surfaceMesh->GetFaceEdgeIds(fid, ehs.data());
		for (int i = 0; i < 4; i++) {
			auto efhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			for (int j = 0; j < efhs.Size; j++)
				if (efhs[j] != fid)
					fhs.push_back(efhs[j]);
		}
		//if (fhs.size() != 4) continue;
		if (surfaceMesh->meshBeids.count(ehs[0]) || surfaceMesh->meshBeids.count(ehs[1]) ||
			surfaceMesh->meshBeids.count(ehs[2]) || surfaceMesh->meshBeids.count(ehs[3]))
			continue;
		int iscon = 0;
		std::unordered_set<igIndex> alltriv;
		for (auto f : fhs) {
			if (surfaceMesh->GetFace(f).GetVertNum() == 3) {
				std::vector<igIndex> vex2(3);
				surfaceMesh->GetFaceVertIds(f, vex2.data());
				iscon++;
				alltriv.insert(vex2[0]);
				alltriv.insert(vex2[1]);
				alltriv.insert(vex2[2]);
				delefhs.push_back(f);
			}
		}
		if (iscon != 2) continue;
		if (alltriv.size() == 5) {//在邻边
			std::vector<igIndex> vex(4);
			surfaceMesh->GetFaceVertIds(fid, vex.data());
			//找到四边形中的某个点不在这5个点中，不违反拓扑结构的点
			int flagi = -1;
			bool flag0 = true;
			bool flag1 = true;
			bool flag2 = true;
			bool flag3 = true;
			for (int i = 0; i < 4; i++) {
				for (auto triv : alltriv) {
					if (vex[i] == triv) {
						if (i == 0) {flag0 = false;}
						else if (i == 1) {flag1 = false;}
						else if (i == 2) {flag2 = false;}
						else {flag3 = false;}
						break;
					}
				}
			}
			if (flag0 == true) { flagi = 0; }
			else if (flag1 == true) { flagi = 1; }
			else if (flag2 == true) { flagi = 2; }
			else { flagi = 3; }

			std::vector<igIndex> vhs;//四个顶点
			vhs.emplace_back(vex[(flagi + 1) % 4]);
			vhs.emplace_back(vex[(flagi + 3) % 4]);
			vhs.emplace_back(vex[flagi]);//边的两个顶点
			vhs.emplace_back(vex[(flagi + 2) % 4]);
			//判断拓扑合法性
			iGame::Vector3d va, vb;
			bool isflag = true;
			va = surfaceMesh->GetPoint(vhs[1]) - surfaceMesh->GetPoint(vhs[0]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[0]);
			double alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[0]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;
			va = surfaceMesh->GetPoint(vhs[0]) - surfaceMesh->GetPoint(vhs[1]);
			vb = surfaceMesh->GetPoint(vhs[2]) - surfaceMesh->GetPoint(vhs[1]);
			alpha = angle_vectors(va, vb);
			vb = surfaceMesh->GetPoint(vhs[3]) - surfaceMesh->GetPoint(vhs[1]);
			alpha += angle_vectors(va, vb);
			if (alpha >= 0.98 * PI) isflag = false;

			if (isflag == false) continue;

			surfaceMesh->DeleteFace(fid, false);
			iGame::Vector3d p1 = surfaceMesh->GetPoint(vex[flagi]);
			iGame::Vector3d p2 = surfaceMesh->GetPoint(vex[(flagi + 2) % 4]);
			iGame::Vector3d avg = (p2 * 0.667) + (p1 * 0.333);
			igIndex pvh = surfaceMesh->AddVertex(avg);//添加一个点
			for (auto f : delefhs) {//添加两个四边形
				std::vector<igIndex> vex2(3);
				surfaceMesh->GetFaceVertIds(f, vex2.data());
				surfaceMesh->DeleteFace(f, false);
				std::vector<igIndex> vhs2(4);
				//找到三角形中一个点，不在四边形的点中，
				bool flag0 = true;
				bool flag1 = true;
				bool flag2 = true;
				for (int i = 0; i < 3; i++) {
					for (int j = 0; j < 4; j++) {
						if (vex2[i] == vex[j]) {
							if (i == 0) { flag0 = false; break; }
							else if (i == 1) { flag1 = false; break; }
							else { flag2 = false; break; }
						}
					}
				}
				int flagti = -1;
				if (flag0 == true) flagti = 0;
				else if (flag1 == true) flagti = 1;
				else flagti = 2;
				
				vhs2[0] = vex2[flagti];
				vhs2[1] = vex2[(flagti + 1) % 3];
				vhs2[2] = pvh;
				vhs2[3] = vex2[(flagti + 2) % 3];
				surfaceMesh->AddFace(vhs2.data(), vhs2.size());
			}
			//添加一个四边形
			std::vector<igIndex> vhs3(4);
			vhs3[0] = vex[flagi];
			vhs3[1] = vex[(flagi + 1) % 4];
			vhs3[2] = pvh;
			vhs3[3] = vex[(flagi + 3) % 4];
			surfaceMesh->AddFace(vhs3.data(), vhs3.size());
		}
	}



	//处理顶点的邻接面为两个四边形和一个三角形的情况，坍缩边
	int vnum1 = surfaceMesh->GetNumberOfPoints();
	for (igIndex vid = 0; vid < vnum1; vid++) {
		if (!surfaceMesh->IsValidVert(vid) || surfaceMesh->IsOnBoundaryVert(vid)==true)
			continue;
		auto fhs = surfaceMesh->GetVertNeighborFaces(vid);
		if (fhs.Size != 3) continue;
		int t = 0;
		int k = -1;
		for (int i = 0; i < 3;i++) {
			if (surfaceMesh->GetFace(fhs[i]).GetVertNum() == 3) {
				t++;
			}
		}
		if (t != 1) continue;
		auto ehs = surfaceMesh->GetVertNeighborEdges(vid);
		for (int i = 0; i < ehs.Size; i++) {
			auto efhs = surfaceMesh->GetEdgeNeighborFaces(ehs[i]);
			if (efhs.Size == 2) {
				if (surfaceMesh->GetFace(efhs[0]).GetVertNum() == 4 && surfaceMesh->GetFace(efhs[0]).GetVertNum() == 4) {
					k = i;
					break;
				}
			}
		}
		if (k == -1) continue;
		igIndex vh2 = vid;
		igIndex eh = ehs[k];
		igIndex vh1 = surfaceMesh->GetVertFromEdge(vh2, eh);
		if (IsCollapseOk(eh, vh1, vh2) == true) {
			//std::cout << "555555555555555" << std::endl;
			auto nfhs = surfaceMesh->GetVertNeighborFaces(vh2);
			std::vector<std::vector<igIndex>> nf_vhs;
			for (int i = 0; i < nfhs.Size; i++)
			{
				std::vector<igIndex> vhs;
				vhs.resize(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
				surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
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
			surfaceMesh->DeleteVertex(vh2, false);
			for (auto& p : nf_vhs)
				surfaceMesh->AddFace(p.data(), p.size());
		}
	}


	return true;
}

//判断四边形的质量
double QuadDomainGeneratorBipartite::panduanq(std::vector<igIndex> vex) {
	if (vex.size() != 4) return 999;
	double angle = 0;
	double maxangle = 0.0;
	for (auto i = 0; i < 4; i++) {
		auto v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
		auto v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
		double ag = angle_vectors(v1, v2);
		double cha = abs(ag - 0.5 * PI);
		angle += cha;
	}
	return angle;
}

double QuadDomainGeneratorBipartite::panduanq2(std::vector<igIndex> vex) {
	if (vex.size() != 4) return 999;
	double angle = 0;
	double maxangle = 0.0;
	double minabgle = 999.0;
	for (auto i = 0; i < 4; i++) {
		auto v1 = surfaceMesh->GetPoint(vex[(i + 1) % 4]) - surfaceMesh->GetPoint(vex[i]);
		auto v2 = surfaceMesh->GetPoint(vex[(i + 3) % 4]) - surfaceMesh->GetPoint(vex[i]);
		double ag = angle_vectors(v1, v2);
		double cha = abs(ag - 0.5 * PI);
		if (ag - 0.5 * PI > maxangle) maxangle = ag - 0.5 * PI;
		if (ag - 0.5 * PI < minabgle) minabgle = ag - 0.5 * PI;
		angle += cha;
	}
	return angle+maxangle-minabgle;
}

//网格光顺
void QuadDomainGeneratorBipartite::SurfaceSmoothing()
{
#ifdef COUT_INFO
	std::cout << "Smoothing....";
#endif
	clock_t t1 = clock();

	int num_iter = smooth_iter;
	double step = smooth_step;
	//标记特征线上的点（特征线引导的分区生成，因此边界就是特征线）
	std::unordered_set<igIndex> featurevhs;
	for (igIndex eid = 0; eid < surfaceMesh->GetNumberOfEdges(); eid++)
	{
		if (surfaceMesh->IsValidEdge(eid) && surfaceMesh->IsOnBoundaryEdge(eid))
		{
			std::vector<igIndex> vhs(2);
			surfaceMesh->GetEdgeVertIds(eid, vhs.data());
			featurevhs.insert(vhs[0]);
			featurevhs.insert(vhs[1]);
		}
	}

	//面积计算
	std::function<double(igIndex)> Area = [&](igIndex fh)
		{
			double A = 0;
			std::vector<igIndex> vhs(surfaceMesh->GetFace(fh).GetVertNum());
			if (vhs.size() < 3)
				return 0.0;
			surfaceMesh->GetFaceVertIds(fh, vhs.data());
			//sort
			for (int i = 0; i < vhs.size() - 1; i++)
				for (int j = i + 1; j < vhs.size(); j++)
					if (surfaceMesh->GetEdgeId(vhs[i], vhs[j]) != -1)
					{
						std::swap(vhs[i + 1], vhs[j]);
						break;
					}
			if (vhs.size() == 4)
				std::swap(vhs[2], vhs[vhs.size() - 1]);
			std::vector<iGame::Point> pts;
			for (int i = 0; i < vhs.size(); i++)
				pts.push_back(surfaceMesh->GetPoint(vhs[i]));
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
			auto nfhs = surfaceMesh->GetVertNeighborFaces(vh);
			iGame::Vector3d mc(0, 0, 0);
			double sum_A = 0.0;
			for (int i = 0; i < nfhs.Size; i++)
			{
				iGame::Vector3d pt(0, 0, 0);
				std::vector<igIndex> vhs(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
				if (vhs.size() < 3)
					continue;
				surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
				for (auto p : vhs)
					pt += surfaceMesh->GetPoint(p);
				double A = Area(nfhs[i]);
				mc += pt * A / vhs.size();
				sum_A += A;
			}
			if (sum_A < 1e-10)
				mc = surfaceMesh->GetPoint(vh);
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
			auto nfhs = surfaceMesh->GetVertNeighborFaces(pvh);
			for (int i = 0; i < nfhs.Size; i++)
			{
				std::vector<iGame::Vector3d> vs(2);
				int idx = 0;
				std::vector<igIndex> vhs(surfaceMesh->GetFace(nfhs[i]).GetVertNum());
				surfaceMesh->GetFaceVertIds(nfhs[i], vhs.data());
				for (auto vh : vhs)
				{
					if (vh != pvh && surfaceMesh->GetEdgeId(pvh, vh) != -1)
					{
						vs[idx++] = surfaceMesh->GetPoint(vh);
						if (idx == 2)
							break;
					}
				}
				iGame::Vector3d n1 = (vs[0] - surfaceMesh->GetPoint(pvh)).Cross(vs[1] - surfaceMesh->GetPoint(pvh));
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
		for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
		{
			if (!surfaceMesh->IsValidVert(vid) || featurevhs.find(vid) != featurevhs.end())
				continue;
			v = surfaceMesh->GetPoint(vid);
			mv = MassCenter(vid);
			if (!IsInArea(vid, mv))
				continue;
			nv = surfaceMesh->GetVertexNormal(vid);
			x = { v[0],v[1],v[2] };
			mx = { mv[0],mv[1],mv[2] };
			nx = { nv[0],nv[1],nv[2] };
			x = mx - x - nx.transpose() * (mx - x) * nx;
			mv = { x[0],x[1],x[2] };
			v += mv * step;
			if (isnan(mv[0]) || isnan(mv[1]) || isnan(mv[2]))
				continue;
			iGame::Point& _v = surfaceMesh->GetPoint(vid);
			_v[0] = v[0];
			_v[1] = v[1];
			_v[2] = v[2];
		}
	}

	clock_t t2 = clock();
#ifdef COUT_INFO
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
#endif
}

//投影回原表面
void QuadDomainGeneratorBipartite::ProjectionSurface()
{
#ifdef COUT_INFO
	std::cout << "Projection to surface....";
#endif
	clock_t t1 = clock();

	std::string file_name;
	gmsh::model::getFileName(file_name);
	if (!file_name.empty())
	{
		//CAD物面投影
		for (igIndex vid = 0; vid < surfaceMesh->GetNumberOfPoints(); vid++)
		{
			if (!surfaceMesh->IsValidVert(vid))
				continue;
			iGame::Point& _v = surfaceMesh->GetPoint(vid);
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
				if (!surfaceMesh->IsValidVert(vid))
					continue;
				iGame::Point& _v = surfaceMesh->GetPoint(vid);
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
		int _numv = surfaceMesh->GetNumberOfPoints();
		tbb::parallel_for(tbb::blocked_range<uint32_t>(0, _numv), _map);
	}

	clock_t t2 = clock();
#ifdef COUT_INFO
	std::cout << "done. time cost=" << t2 - t1 << "ms.\n";
#endif
}

inline void QuadDomainGeneratorBipartite::ftree_insert(igIndex fh)
{
	double _min[3] = { DBL_MAX, DBL_MAX, DBL_MAX };
	double _max[3] = { -DBL_MAX, -DBL_MAX, -DBL_MAX };
	std::vector<igIndex> vhs(surfaceMesh->GetFace(fh).GetVertNum());
	surfaceMesh->GetFaceVertIds(fh, vhs.data());
	for (auto p : vhs)
	{
		iGame::Vector3d v = surfaceMesh->GetPoint(p);
		_min[0] = min(_min[0], (double)v[0]);
		_min[1] = min(_min[1], (double)v[1]);
		_min[2] = min(_min[2], (double)v[2]);
		_max[0] = max(_max[0], (double)v[0]);
		_max[1] = max(_max[1], (double)v[1]);
		_max[2] = max(_max[2], (double)v[2]);
	}
	ftree.Insert(_min, _max, fh);
}

inline void QuadDomainGeneratorBipartite::ftree_erase(igIndex fh)
{
	double _min[3] = { DBL_MAX, DBL_MAX, DBL_MAX };
	double _max[3] = { -DBL_MAX, -DBL_MAX, -DBL_MAX };
	std::vector<igIndex> vhs(surfaceMesh->GetFace(fh).GetVertNum());
	surfaceMesh->GetFaceVertIds(fh, vhs.data());
	for (auto p : vhs)
	{
		iGame::Vector3d v = surfaceMesh->GetPoint(p);
		_min[0] = min(_min[0], (double)v[0]);
		_min[1] = min(_min[1], (double)v[1]);
		_min[2] = min(_min[2], (double)v[2]);
		_max[0] = max(_max[0], (double)v[0]);
		_max[1] = max(_max[1], (double)v[1]);
		_max[2] = max(_max[2], (double)v[2]);
	}
	ftree.Remove(_min, _max, fh);
}

inline void QuadDomainGeneratorBipartite::ftree_search(std::vector<double>& _min, std::vector<double>& _max)
{
	std::function<bool(igIndex)> tree_search_callback = [&](igIndex fh)
		{
			ftree_fhs.push_back(fh);
			return true;
		};
	ftree_fhs.resize(0);
	ftree.Search(_min.data(), _max.data(), tree_search_callback);
}

inline void QuadDomainGeneratorBipartite::ftree_search(igIndex vh, int k)
{
	//将k-邻域三角形作为遍历区
	std::unordered_set<igIndex> LFHS;
	std::unordered_set<igIndex> vhs1, vhs2;
	vhs1.insert(vh);
	while (k--)
	{
		for (auto p : vhs1)
		{
			auto nvhs = surfaceMesh->GetVertNeighborVerts(p);
			for (int i = 0; i < nvhs.Size; i++)
				vhs2.insert(nvhs[i]);
			auto nfhs = surfaceMesh->GetVertNeighborFaces(p);
			for (int i = 0; i < nfhs.Size; i++)
				LFHS.insert(nfhs[i]);
		}
		vhs1 = vhs2;
		vhs2.clear();
	}
	ftree_fhs.resize(0);
	for (auto p : LFHS)
		ftree_fhs.push_back(p);
}

inline void QuadDomainGeneratorBipartite::ptree_insert(igIndex vh)
{
	double _min[3], _max[3];
	std::vector<double> rs = sizings[vh];
	double r = max(rs[0], rs[1]);
	//double r = 0;
	iGame::Vector3d v = surfaceMesh->GetPoint(vh);
	_min[0] = v[0] - r;
	_min[1] = v[1] - r;
	_min[2] = v[2] - r;
	_max[0] = v[0] + r;
	_max[1] = v[1] + r;
	_max[2] = v[2] + r;
	ptree.Insert(_min, _max, vh);
}

inline void QuadDomainGeneratorBipartite::ptree_erase(igIndex vh)
{
	double _min[3], _max[3];
	std::vector<double> rs = sizings[vh];
	double r = max(rs[0], rs[1]);
	//double r = 0;
	iGame::Vector3d v = surfaceMesh->GetPoint(vh);
	_min[0] = v[0] - r;
	_min[1] = v[1] - r;
	_min[2] = v[2] - r;
	_max[0] = v[0] + r;
	_max[1] = v[1] + r;
	_max[2] = v[2] + r;
	ptree.Remove(_min, _max, vh);
}

inline void QuadDomainGeneratorBipartite::ptree_search(std::vector<double>& _min, std::vector<double>& _max)
{
	std::function<bool(igIndex)> tree_search_callback = [&](igIndex vh)
		{
			ptree_vhs.push_back(vh);
			return true;
		};
	ptree_vhs.resize(0);
	ptree.Search(_min.data(), _max.data(), tree_search_callback);
}