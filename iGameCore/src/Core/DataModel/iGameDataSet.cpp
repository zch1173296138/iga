#include "iGameDataSet.h"
#include "iGameTriMesh.h"
#include "iGameQuadMesh.h"
#include "iGamePolyMesh.h"
#include "iGameTetMesh.h"
#include "iGameHexMesh.h"
#include "iGamePriMesh.h"
#include "iGamePyrMesh.h"
#include "iGameHybridMesh.h"

IGAME_NAMESPACE_BEGIN
void iGameDataSet::ComputeBounds() {
	this->Bounds.SetNull();
	if (!this->Points || this->Points->GetNumberOfPoints() == 0) return;

	for (int i = 0; i < this->Points->GetNumberOfPoints(); ++i) {
		this->Bounds.Add(this->Points->GetPoint(i));
	}

	Vector3d dim = this->Bounds.Dim();
	double diag = std::sqrt(dim[0]*dim[0] + dim[1]*dim[1] + dim[2]*dim[2]);

	// 基于尺度的 epsilon（避免绝对值不适配）
	double eps = std::max(1e-9, diag * 1e-6);

	// 如果某轴退化，就只扩 Bounds（不改点）
	if (dim[0] < eps) { this->Bounds.min[0] -= eps; this->Bounds.max[0] += eps; }
	if (dim[1] < eps) { this->Bounds.min[1] -= eps; this->Bounds.max[1] += eps; }
	if (dim[2] < eps) { this->Bounds.min[2] -= eps; this->Bounds.max[2] += eps; }
}

iGameMesh* iGameDataSet::GenTypedMesh() {
	// 统计各类型元素的数量
	int numFaces = GetNumberOfFaces();
	int numVolumes = GetNumberOfVolumes();
	int numPolygons = GetNumberOfPolygons();
	int numTriangles = GetNumberOfTriangles();
	int numQuads = GetNumberOfQuads();
	int numTetras = GetNumberOfTetras();
	int numHexahedrons = GetNumberOfHexahedrons();
	int numPrisms = GetNumberOfPrisms();
	int numPyramids = GetNumberOfPyramids();

	// 混合网格类型判断
	if (numFaces && numVolumes) {
		this->Type = MIXED;
	}

	// 表面网格类型判断
	else if (numFaces) {
		if (numPolygons || (numTriangles && numQuads)) {
			this->Type = POLY;
		}
		else if (numTriangles) {
			this->Type = TRI;
		}
		else if (numQuads) {
			this->Type = QUAD;
		}
	}

	// 体网格类型判断
	else if (numVolumes) {
		if (numPolygons) {
			this->Type = HYBRID;
		}

		// 统计不同类型体元素的数量
		int count = 0;
		if (numTetras) count++;
		if (numHexahedrons) count++;
		if (numPrisms) count++;
		if (numPyramids) count++;

		// 判断体网格类型
		if (count > 1) {
			this->Type = HYBRID;
		}
		else if (numTetras) {
			this->Type = TET;
		}
		else if (numHexahedrons) {
			this->Type = HEX;
		}
		else if (numPrisms) {
			this->Type = PRI;
		}
		else if (numPyramids) {
			this->Type = PYR;
		}
	}

	switch (this->Type)
	{
	case iGameDataSet::MeshType::MIXED:
	{
		this->Type = iGameDataSet::MeshType::HYBRID;
		igDebug("Mixed Surface and Volume Mesh");
		return iGameHybridMesh::New();
	}
	break;
	case iGameDataSet::MeshType::POLY:
	{
		igDebug("Surface PolyMesh");
		return iGamePolyMesh::New();
	}
	break;
	case iGameDataSet::MeshType::TRI:
	{
		igDebug("Surface TriMesh");
		return iGameTriMesh::New();
	}
	break;
	case iGameDataSet::MeshType::QUAD:
	{
		igDebug("Surface QuadMesh");
		return iGameQuadMesh::New();
	}
	break;
	case iGameDataSet::MeshType::HYBRID:
	{
		igDebug("Volume HybridMesh");
		return iGameHybridMesh::New();
	}
	break;
	case iGameDataSet::MeshType::TET:
	{
		igDebug("Volume TetMesh");
		return iGameTetMesh::New();
	}
	break;
	case iGameDataSet::MeshType::HEX:
	{
		igDebug("Volume HexMesh");
		return iGameHexMesh::New();
	}
	break;
	case iGameDataSet::MeshType::PRI:
	{
		igDebug("Volume PriMesh");
		return iGamePriMesh::New();
	}
	break;
	case iGameDataSet::MeshType::PYR:
	{
		igDebug("Volume PyrMesh");
		return iGamePyrMesh::New();
	}
	break;
	default:
		break;
	}
	return nullptr;
}
IGAME_NAMESPACE_END