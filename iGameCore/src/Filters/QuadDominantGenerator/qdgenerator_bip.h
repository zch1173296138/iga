/******
基于二分图生成四边形占优网格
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
typedef RTree<igIndex, double, 3> QDTFRTree;
typedef RTree<igIndex, double, 3> QDTPRTree;

#ifndef PI
#define PI 3.14159265358979323846
#endif 

class QuadDomainGeneratorBipartite
{
public:
	QuadDomainGeneratorBipartite();
	~QuadDomainGeneratorBipartite();

	//初始化
	void initial(int _pid, iGame::iGamePolyMesh* _surfaceMesh,
		std::unordered_map<igIndex, std::vector<iGame::Vector3d>>& _fields,
		std::unordered_map<igIndex, std::vector<double>>& _sizings,
		bool _asy_ani,
		int _smooth_iter, double _smooth_step,
		double _max_angle, double _min_angle,
		double _para_collision,
		double _para_axis,
		double _para_point,
		double _para_edge,
		double _para_innerTri);

	//执行四边形占优网格生成
	void run();

	//获取生成的网格
	iGame::iGamePolyMesh* getMesh() {
		return surfaceMesh;
	};

	//获取点标架（引用）
	std::vector<iGame::Vector3d>& vertexField(igIndex vh) {
		return fields[vh];
	};

	//获取二分标记
	std::unordered_map<igIndex, int> getBipartites() {
		return bipartites;
	};

private:
	iGame::iGamePolyMesh* surfaceMesh; //表面网格

	std::unordered_map<igIndex, std::vector<igIndex>> bifacepoint;//插入的顶点所在的面的三个顶点序号
	std::unordered_set<igIndex> nonallbifacepoint;//插入的顶点在非面上的集合，有可能在点上，或者边上

	std::unordered_map<igIndex, int> bipartites; //顶点二分标记（0|1）
	std::unordered_map<igIndex, std::vector<bool>> front_dirs; //推进方向：四个标架方向的可取状态

	std::unordered_map<igIndex, std::vector<iGame::Vector3d>> fields; //点标架
	std::unordered_map<igIndex, std::vector<double>> sizings; //尺寸场

	std::queue<igIndex> qbvhs;//前沿位置点队列

	std::unordered_set<igIndex> boundaryVerts0; //边界点
	std::unordered_set<igIndex> boundaryVerts1; //边界点推出来的第一层的点

	AABB_Tree* abtree; //用于投影的AABB_tree

	bool asy_ani = false;//各向异性模式
	int smooth_iter;//光顺迭代次数（小于1时不进行光顺）
	double smooth_step;//光顺步长（小于等于0时不进行光顺）
	double max_angle;//最大角
	double min_angle;//最小角
	double para_collision; //二分图碰撞检测参数
	double para_axis; //法向平行于某个坐标面
	double para_point; //侧边点投影计算的点容差
	double para_edge; //侧边点投影计算的边容差
	double para_innerTri; //三角形内部点一周角之和的容差
	int pid;//id编号
	int touying = 0;//投影次数
	std::vector<std::pair<igIndex,int>> POINTLIST;//边界点表
	std::unordered_map<igIndex, int> PHunger;//顶点饥饿度
	std::unordered_set<igIndex>  yueshuev;//约束边上的点
	//顶点重定位
	void Vertexrelocation(igIndex q, iGame::Vector3d p);
	//更新边界点表
	void updatePL(std::vector<igIndex> pl,int cnt);
	//向量夹角
	double angle_vectors(iGame::Vector3d v1, iGame::Vector3d v2);
	double angle_boundary(igIndex vh0);

	//判断点是否在多边形内部
	bool isInPoly(std::vector<iGame::Vector3d>& vs, iGame::Vector3d p, double angle_diff = -1);

	//判断是否可塌缩(vh2->vh1)
	bool IsCollapseOk(igIndex eh, igIndex vh1, igIndex vh2);

	//判断是否发生碰撞
	bool isCollision(iGame::Vector3d pv, double pr);

	//各向异性flip边误差值计算
	double edgeTolerence(igIndex vh1, igIndex vh2);

	//flip
	igIndex flip(igIndex eh);//各向同性
	igIndex flipRestB(igIndex eh, igIndex bvh);//翻转边界点连接的多余边

	//找投影点
	bool getPos(igIndex ovh, iGame::Vector3d rv, iGame::Vector3d dv, double r, igIndex& pvh);

	//生成位置场
	void generatePositionField();

	//去除原背景网格顶点
	void removeOrigionVertices();

	//提取四边形占优网格
	void ExtractQuadDominantMesh();

	//缝处理
	bool repairGaps();

	//拓扑优化
	bool optTopology();
	bool optTopology1();
	bool optTopology2();
	bool optTopology3();

	//求差值
	double maxMinDifference(std::vector<double> angles, std::vector<double> rs);

	//两个顶点是否连接
	bool isconnect(igIndex v1, igIndex v2);

	//重新计算该点的标架和尺寸
	void computerv(igIndex q);

	//计算每个点的优先级
	int computerpointpriority(igIndex p);

	//判断四边形的质量
	double panduanq(std::vector<igIndex> vex);
	double panduanq2(std::vector<igIndex> vex);

	//边界三角形翻转
	void tritoquad();
	//计算四边形雅可比质量
	double getfaceJacobian(igIndex fh);
	//处理单色三角形的情况
	void dansetri();
	//单色三角形分割边
	void splite(igIndex eid,bool flag);
	//网格光顺
	void SurfaceSmoothing();

	//投影回原表面
	void ProjectionSurface();

	//用于投影点计算的RTree
	QDTFRTree ftree;
	std::vector<igIndex> ftree_fhs;//搜索到的面片
	void ftree_insert(igIndex fh);
	void ftree_erase(igIndex fh);
	void ftree_search(std::vector<double>& _min, std::vector<double>& _max);
	void ftree_search(igIndex vh, int k);

	//用于前沿推进时碰撞检测的RTree
	QDTPRTree ptree;
	std::vector<igIndex> ptree_vhs;//搜索到的点
	void ptree_insert(igIndex vh);
	void ptree_erase(igIndex vh);
	void ptree_search(std::vector<double>& _min, std::vector<double>& _max);
};