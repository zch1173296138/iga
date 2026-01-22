#pragma once
#include "InstantMeshesField/src/batch.h"

inline bool run_instant_meshes(std::vector<std::vector<int>>& faces,
	std::vector<Eigen::Vector3d>& vertexs,
	std::vector<Eigen::Vector3d>& normals,
	std::vector<Eigen::Vector3d>& fdirs,
	float crease_angle,
	std::vector<std::pair<int, int>>& boundary_vids)
{

	batch_process(faces, vertexs, normals, fdirs, crease_angle, boundary_vids);

	return true;
}