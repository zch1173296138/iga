/*
	meshstats.h: Routines to efficiently compute various mesh statistics such
	as the bounding box, surface area, etc.

	This file is part of the implementation of

		Instant Field-Aligned Meshes
		Wenzel Jakob, Daniele Panozzo, Marco Tarini, and Olga Sorkine-Hornung
		In ACM Transactions on Graphics (Proc. SIGGRAPH Asia 2015)

	All rights reserved. Use of this source code is governed by a
	BSD-style license that can be found in the LICENSE.txt file.
*/

#pragma once

#include "aabb.h"

struct MeshStats {
	AABB mAABB;
	eVector3f mWeightedCenter;
	double mAverageEdgeLength;
	double mMaximumEdgeLength;
	double mSurfaceArea;

	MeshStats() :
		mWeightedCenter(eVector3f::Zero()),
		mAverageEdgeLength(0.0f),
		mMaximumEdgeLength(0.0f),
		mSurfaceArea(0.0f) { }
};

extern MeshStats
compute_mesh_stats(const eMatrixXu& F, const eMatrixXf& V,
	bool deterministic = false,
	const ProgressCallback& progress = ProgressCallback());

void compute_dual_vertex_areas(
	const eMatrixXu& F, const eMatrixXf& V, const eVectorXu& V2E,
	const eVectorXu& E2E, const eVectorXb& nonManifold, eVectorXf& A,
	const ProgressCallback& progress = ProgressCallback());
