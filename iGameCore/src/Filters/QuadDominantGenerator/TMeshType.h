#pragma once
#include "iGamePolyMesh.h"
#include <unordered_map>
#include <unordered_set>

IGAME_NAMESPACE_BEGIN
//三角网格分区信息(T-网格)
struct TFace {//一个面指一块分区
	std::unordered_set<igIndex> fids;//组成该面的三角面片id（注：在计算尺寸场时不会更新该项）
	iGame::iGamePolyMesh* mesh; //子网格
	std::unordered_map<igIndex, igIndex> vidmaps; //子网格点到父网格点的handle映射
	std::unordered_map<igIndex, std::vector<iGame::Vector3d>> fields; //位于子网格上的标架场
	std::unordered_map<igIndex, std::vector<double>> sizings; //位于子网格上的尺寸场
};

struct TMesh {
	std::vector<TFace> faces;//T网格的面
};
IGAME_NAMESPACE_END