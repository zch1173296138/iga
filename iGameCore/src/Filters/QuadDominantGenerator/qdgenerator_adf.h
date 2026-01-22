/******
基于修改型的Qmorph前沿推进生成四边形占优网格
******/
#pragma once
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <queue>
#include <fstream>
#include <include/RTree.h>
#include <include/AABB_Tree.h>
#include "iGamePolyMesh.h"
#include "TMeshType.h"

#ifndef RTREE
#define RTREE
typedef RTree<igIndex, double, 3> QDTRTree;
#endif // !RTREE

#ifndef PI
#define PI 3.14159265358979323846
#endif 

class QuadDomainGeneratorAdFront
{
public:
	QuadDomainGeneratorAdFront();
	~QuadDomainGeneratorAdFront();

	//初始化
	void initial(int _pid, iGame::iGamePolyMesh* _tmesh,
		std::unordered_map<igIndex, std::vector<iGame::Vector3d>>& _fields,
		std::unordered_map<igIndex, std::vector<double>>& _sizings,
		int _tri_layer,
		int _smooth_iter, double _smooth_step,
		double _max_angle, double _min_angle,
		double _para_axis,
		double _para_point,
		double _para_edge,
		double _para_innerTri);

	//执行结构占优网格生成
	void run();

	//获取生成的网格
	iGame::iGamePolyMesh* getMesh() {
		return qmesh;
	}

	//获取点标架（引用）
	std::vector<iGame::Vector3d>& vertexField(igIndex vh) {
		return fields[vh];
	};

private:
	iGame::iGamePolyMesh* tmesh; //背景三角形网格
	iGame::iGamePolyMesh* qmesh; //生成的四边形占优网格
	std::unordered_map<igIndex, std::vector<iGame::Vector3d>> fields; //点标架
	std::unordered_map<igIndex, std::vector<double>> sizings; //尺寸场
	std::vector<std::pair<igIndex, int>> bound_ehs; //边界表
	std::vector<std::array<igIndex, 2>> bound_evids; //边界表点对id
	int tri_layer; //第几层开始三角形过渡
	int smooth_iter;//光顺迭代次数（小于1时不进行光顺）
	double smooth_step;//光顺步长（小于等于0时不进行光顺）
	double max_angle;//最大角
	double min_angle;//最小角
	double para_axis; //法向平行于某个坐标面
	double para_point; //侧边点投影计算的点容差
	double para_edge; //侧边点投影计算的边容差
	double para_innerTri; //三角形内部点一周角之和的容差

	int pid;//id编号
	int num_kl;//生成的网格数

	std::vector<std::pair<igIndex, std::pair<int, double>>> BELIST; //边界表优先级，优先级0>1>2...
	std::unordered_map<igIndex, int> BEPS; //边界边饥饿度
	std::unordered_map<igIndex, double> bound_angs; //边界点角度

	AABB_Tree* abtree; //AABB-Tree投影

	//更新边界表优先级
	void updateBL();

	//向量夹角
	double angle_vectors(iGame::Vector3d v1, iGame::Vector3d v2);
	double angle_boundary(igIndex vh0);

	//bound_ehs相关操作
	bool isInBoundEhs(igIndex eh);
	void delInBoundEhs(igIndex eh);

	//判断点是否在多边形内部
	bool isInPoly(std::vector<iGame::Point>& vs, iGame::Point p, double angle_diff = -1);

	//找邻接边界点
	igIndex getNBV(igIndex vh, igIndex eh);

	//找投影点
	bool getPos(igIndex ovh, iGame::Vector3d rv, iGame::Vector3d dv, double r, igIndex& pvh);

	//通过flip连接两个顶点
	bool connect_by_flip(igIndex vh1, igIndex vh2);
	igIndex flip(igIndex eh);

	//删除新生成的网格单元的内部三角形
	void delInnerTriOfQuad(igIndex eh0, std::unordered_set<igIndex>& qehs);

	//生成一个前缘对应的四边形网格
	bool generateOneQFace();

	//判断是否可塌缩(vh2->vh1->mv)
	bool IsCollapseOk(igIndex eh, igIndex vh1, igIndex vh2, iGame::Point mv);

	//剔除1-邻域为三个三角形的内部顶点
	bool EliminateVerts();

	//将生成的网格与剩余背景网格合并
	void mergeQuadWithRestTri();

	//缝处理
	bool repairGaps();

	//拓扑优化
	bool optTopology();

	//网格光顺
	void SurfaceSmoothing();

	//投影回原表面
	void ProjectionSurface();

	//用于RTree
	QDTRTree tree;
	std::vector<igIndex> tree_fhs;//搜索到的面片
	void tree_insert(igIndex fh);
	void tree_erase(igIndex fh);
	void tree_search(std::vector<double>& _min, std::vector<double>& _max);
	void tree_search(igIndex vh, int k);
};