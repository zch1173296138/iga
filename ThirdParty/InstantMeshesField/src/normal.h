/*
	normal.h: Helper routines for computing vertex normals

	This file is part of the implementation of

		Instant Field-Aligned Meshes
		Wenzel Jakob, Daniele Panozzo, Marco Tarini, and Olga Sorkine-Hornung
		In ACM Transactions on Graphics (Proc. SIGGRAPH Asia 2015)

	All rights reserved. Use of this source code is governed by a
	BSD-style license that can be found in the LICENSE.txt file.
*/

#pragma once

#include "common.h"
#include <map>
#include <set>

extern void
generate_smooth_normals(const eMatrixXu& F, const eMatrixXf& V, eMatrixXf& N,
	bool deterministic,
	const ProgressCallback& progress = ProgressCallback());

extern void
generate_smooth_normals(const eMatrixXu& F, const eMatrixXf& V,
	const eVectorXu& V2E, const eVectorXu& E2E,
	const eVectorXb& nonManifold, eMatrixXf& N,
	const ProgressCallback& progress = ProgressCallback());

extern void
generate_crease_normals(eMatrixXu& F, eMatrixXf& V, const eVectorXu& V2E,
	const eVectorXu& E2E, const eVectorXb boundary,
	const eVectorXb& nonManifold, Float angleThreshold,
	eMatrixXf& N, std::map<uint32_t, uint32_t>& creases,
	const ProgressCallback& progress = ProgressCallback());

extern void
generate_crease_normals(
	const eMatrixXu& F, const eMatrixXf& V, const eVectorXu& V2E, const eVectorXu& E2E,
	const eVectorXb boundary, const eVectorXb& nonManifold, Float angleThreshold,
	eMatrixXf& N, std::set<uint32_t>& creases,
	const ProgressCallback& progress = ProgressCallback());
