/*
	batch.cpp -- command line interface to Instant Meshes

	This file is part of the implementation of

		Instant Field-Aligned Meshes
		Wenzel Jakob, Daniele Panozzo, Marco Tarini, and Olga Sorkine-Hornung
		In ACM Transactions on Graphics (Proc. SIGGRAPH Asia 2015)

	All rights reserved. Use of this source code is governed by a
	BSD-style license that can be found in the LICENSE.txt file.
*/

#include "batch.h"
#include "dedge.h"
#include "hierarchy.h"
#include "field.h"
#include "normal.h"
#include "meshstats.h"

void batch_process(std::vector<std::vector<int>>& faces,
	std::vector<Eigen::Vector3d>& vertexs,
	std::vector<Eigen::Vector3d>& normals,
	std::vector<Eigen::Vector3d>& fdirs,
	float creaseAngle,
	std::vector<std::pair<int, int>>& boundary_vids)
{
	tbb::task_scheduler_init init(tbb::task_scheduler_init::automatic);

	eMatrixXu F;
	eMatrixXf V, N;
	eVectorXf A;
	std::set<uint32_t> crease_in, crease_out;

	AdjacencyMatrix adj = nullptr;

	//initial input mesh
	F.resize(3, faces.size());
	for (size_t i = 0; i < faces.size(); i++)
		for (size_t j = 0; j < faces[i].size(); j++)
			F(j, i) = faces[i][j];
	V.resize(3, vertexs.size());
	for (size_t i = 0; i < vertexs.size(); i++)
		for (size_t j = 0; j < vertexs[i].size(); j++)
			V(j, i) = vertexs[i][j];

	Timer<> timer;

	MultiResolutionHierarchy mRes;

	eVectorXu V2E, E2E;
	eVectorXb boundary, nonManifold;

	/* Compute a directed edge data structure */
	build_dedge(F, V, V2E, E2E, boundary, nonManifold);

	/* Compute adjacency matrix */
	adj = generate_adjacency_matrix_uniform(F, V2E, E2E, nonManifold);

	/* Compute vertex/crease normals */
	if (creaseAngle >= 0)
		generate_crease_normals(F, V, V2E, E2E, boundary, nonManifold, creaseAngle, N, crease_in);
	else
		generate_smooth_normals(F, V, V2E, E2E, nonManifold, N);

	/* Compute dual vertex areas */
	compute_dual_vertex_areas(F, V, V2E, E2E, nonManifold, A);

	mRes.setE2E(std::move(E2E));

	/* Build multi-resolution hierarrchy */
	mRes.setAdj(std::move(adj));
	mRes.setF(std::move(F));
	mRes.setV(std::move(V));
	mRes.setA(std::move(A));
	mRes.setN(std::move(N));
	mRes.setScale(1);
	mRes.build();
	mRes.resetSolution();

	//add constraints
	if (!boundary_vids.empty())
	{
		mRes.clearConstraints();
		for (uint32_t i = 0; i < boundary_vids.size(); ++i)
		{
			uint32_t i0 = boundary_vids[i].first;
			uint32_t i1 = boundary_vids[i].second;
			eVector3f p0 = mRes.V().col(i0), p1 = mRes.V().col(i1);
			eVector3f edge = p1 - p0;
			if (edge.squaredNorm() > 0) {
				edge.normalize();
				mRes.CO().col(i0) = p0;
				mRes.CO().col(i1) = p1;
				mRes.CQ().col(i0) = edge;
				mRes.CQw()[i0] = mRes.CQw()[i1] = mRes.COw()[i0] =
					mRes.COw()[i1] = 1.0f;
			}
		}
		mRes.propagateConstraints(4, 4);
	}

	Optimizer optimizer(mRes, false);
	optimizer.setRoSy(4);
	optimizer.setPoSy(4);
	optimizer.setExtrinsic(true);

	cout << "Optimizing orientation field .. ";
	cout.flush();
	optimizer.optimizeOrientations(-1);
	optimizer.notify();
	optimizer.wait();
	cout << "done. (took " << timeString(timer.reset()) << ")" << endl;

	std::map<uint32_t, uint32_t> sing;
	compute_orientation_singularities(mRes, sing, true, 4);
	cout << "Orientation field has " << sing.size() << " singularities." << endl;
	timer.reset();

	optimizer.shutdown();

	//output field
	eMatrixXf field = mRes.Q();
	fdirs.resize(field.cols());
	for (size_t i = 0; i < fdirs.size(); i++)
	{
		fdirs[i] = { field(0,i),field(1,i) ,field(2,i) };
	}
	//output normal
	eMatrixXf VNs = mRes.N();
	normals.resize(VNs.cols());
	for (size_t i = 0; i < normals.size(); i++)
	{
		normals[i] = { VNs(0,i),VNs(1,i),VNs(2,i) };
	}
}
