#pragma once
#include "qdgenerator_adf.h"
#include "qdgenerator_bip.h"
#include "iGameTriMesh.h"
#include <array>
#include <set>

class QDT
{
public:
	QDT();
	~QDT();

	void loadMesh(iGame::iGameTriMesh* mesh);//加载网格
	iGame::TMesh getTMesh(); //获取分区结构信息
	iGame::iGamePolyMesh* getMesh(); //获取网格
	iGame::iGameDataSet* getDataSet(); //获取网格data
	void saveQuadMesh();//保存生成的网格
	void savevfield();//保存生成的点标架
	void loadvfield();//加载生成的点标架
	void savetrimeshandfieldandfeature();//保存生成的三角网格,点标架,初始队列点,约束边
	void savetri2meshandBipTypes();//保存生成的位置场，二分标记类型
	void savetri3meshandBipTypes();//保存移除原始网格顶点的三角网格，二分标记类型
	void savequadmeshandBipTypes();//保存合并边后的四边形网格以及二分标记类型

	std::unordered_map<igIndex, std::vector<iGame::Vector3d>> v_crossfields;//点标架
	std::unordered_map<igIndex, int> getVerticeBipTypes(); //获取顶点二分图标记类型

	void buildTMesh(); // 构造分区数据结构
	void computeSizingFields(double inner_cons_th, double avl_size); //生成尺寸场（各向同性）
	void computeSizingFieldsAni(double inner_cons_th, double avl_size); //生成尺寸场（各向异性）
	void computeSizingFieldsConstant(double avl_size); //生成尺寸场（固定值）
	void genStructuralDominanceMeshBIP(
		bool asy_ani,
		int smooth_iter, double smooth_step,
		double max_angle, double min_angle,
		double para_collision, double para_axis, double para_point, double para_edge, double para_innerTri);//生成四边形占优网格（二分图法）
	void genStructuralDominanceMeshADF(
		int tri_layer,
		int smooth_iter, double smooth_step,
		double max_angle, double min_angle,
		double para_axis, double para_point, double para_edge, double para_innerTri);//生成四边形占优网格（前沿推进法）

private:
	iGame::iGameTriMesh* surfaceMesh; //表面背景三角网格
	iGame::iGamePolyMesh* quadMesh; //生成的四边形占优网格
	iGame::TMesh tMesh; //T网格，用来保存分区信息
	iGame::iGameDataSet* dataSet; //输出网格数据

	std::unordered_map<igIndex, int> verticeBipTypes; //顶点二分图标记类型
	std::unordered_map<igIndex, std::vector<double>> sizingfields;//尺寸场

	//计算各向异性程度
	template <class T>
	double calcuAniValue(T* mesh, igIndex pvid, double inner_cons_th);

	//计算边界尺寸（平行于边界的方向）
	template <class T>
	double calcuBoundarySize(T* mesh, igIndex vid);

	//获取下一个边界点
	template <class T>
	std::pair<igIndex, igIndex> getNexBvh(T* mesh, igIndex vid, igIndex eid);

	//向量夹角
	double angle_vectors(iGame::Vector3d v1, iGame::Vector3d v2);
};