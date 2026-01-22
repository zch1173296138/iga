#ifndef iGameDataSet_h
#define iGameDataSet_h

#include "iGameDataArrayTemplate.h"
#include "iGameEdge.h"
#include "iGameTriangle.h"
#include "iGameQuad.h"
#include "iGamePolygon.h"
#include "iGameTetra.h"
#include "iGameHexahedron.h"
#include "iGamePolyhedron.h"
#include "iGamePoints.h"
#include "iGameCellArray.h"
#include "iGamePrism.h"
#include "iGamePyramid.h"
#include "iGameAttributeData.h"
#include "iGameBox3.h"
IGAME_NAMESPACE_BEGIN
class iGameMesh;
class iGameDataSet : public iGameObject {
	iGameDefineNewObjectMacro(iGameDataSet, iGameObject);
public:
	static iGameDataSet* New() { return new iGameDataSet; }
	~iGameDataSet();

	iGamePoints* GetPoints() { return this->Points; }
	iGamePointData* GetPointData() { return this->PointData; }
	iGameCellArray<iGameEdge>* GetLines() { return this->Lines; }
	iGameCellArray<iGameTriangle>* GetTriangles() { return this->Triangles; }
	iGameCellArray<iGameQuad>* GetQuads() { return this->Quads; }
	iGameCellArray<iGamePolygon>* GetPolygons() { return this->Polygons; }
	iGameCellArray<iGameTetra>* GetTetras() { return this->Tetras; }
	iGameCellArray<iGameHexahedron>* GetHexahedrons() { return this->Hexahedrons; }
	iGameCellArray<iGamePolyhedron>* GetPolyhedrons() { return this->Polyhedrons; }
	iGameCellArray<iGamePrism>* GetPrisms() { return this->Prisms; }
	iGameCellArray<iGamePyramid>* GetPyramids() { return this->Pyramids; }

	void SetPoints(iGamePoints* o) { this->Points = o; }
	void SetPointData(iGamePointData* o) { this->PointData = o; }
	void SetLines(iGameCellArray<iGameEdge>* o) { this->Lines = o; }
	void SetPolygons(iGameCellArray<iGamePolygon>* o) { this->Polygons = o; }
	void SetTriangles(iGameCellArray<iGameTriangle>* o) { this->Triangles = o; }
	void SetQuads(iGameCellArray<iGameQuad>* o) { this->Quads = o; }
	void SetPolyhedrons(iGameCellArray<iGamePolyhedron>* o) { this->Polyhedrons = o; }
	void SetTetras(iGameCellArray<iGameTetra>* o) { this->Tetras = o; }
	void SetHexahedrons(iGameCellArray<iGameHexahedron>* o) { this->Hexahedrons = o; }
	void SetPrisms(iGameCellArray<iGamePrism>* o) { this->Prisms = o; }
	void SetPyramids(iGameCellArray<iGamePyramid>* o) { this->Pyramids = o; }

	//设置分区
	void SetFaceDomains(std::unordered_map<size_t, size_t>& o) { this->faceDomains = o; }
	const std::unordered_map<size_t, size_t>& GetFaceDomains() { return this->faceDomains; }
	void SetDomainSize(size_t o) { this->domainSize = o; }
	size_t GetDomainSize() { return this->domainSize; }

	void DeletePoints() { delete this->Points; this->Points = nullptr; }
	void DeletePointData() { delete this->PointData; this->PointData = nullptr; }
	void DeleteLines() { delete this->Lines; this->Lines = nullptr; }
	void DeletePolygons() { delete this->Polygons; this->Polygons = nullptr; }
	void DeleteTriangles() { delete this->Triangles; this->Triangles = nullptr; }
	void DeleteQuads() { delete this->Quads; this->Quads = nullptr; }
	void DeletePolyhedrons() { delete this->Polyhedrons; this->Polyhedrons = nullptr; }
	void DeleteTetras() { delete this->Tetras; this->Tetras = nullptr; }
	void DeleteHexahedrons() { delete this->Hexahedrons; this->Hexahedrons = nullptr; }
	void DeletePrisms() { delete this->Prisms; this->Prisms = nullptr; }
	void DeletePyramids() { delete this->Pyramids; this->Pyramids = nullptr; }

	int GetNumberOfPoints() { return this->Points == nullptr ? 0 : this->Points->GetNumberOfPoints(); }
	int GetNumberOfLines() { return this->Lines == nullptr ? 0 : this->Lines->GetNumberOfCells(); }
	int GetNumberOfPolygons() { return this->Polygons == nullptr ? 0 : this->Polygons->GetNumberOfCells(); }
	int GetNumberOfTriangles() { return this->Triangles == nullptr ? 0 : this->Triangles->GetNumberOfCells(); }
	int GetNumberOfQuads() { return this->Quads == nullptr ? 0 : this->Quads->GetNumberOfCells(); }
	int GetNumberOfPolyhedrons() { return this->Polyhedrons == nullptr ? 0 : this->Polyhedrons->GetNumberOfCells(); }
	int GetNumberOfTetras() { return this->Tetras == nullptr ? 0 : this->Tetras->GetNumberOfCells(); }
	int GetNumberOfHexahedrons() { return this->Hexahedrons == nullptr ? 0 : this->Hexahedrons->GetNumberOfCells(); }
	int GetNumberOfPrisms() { return this->Prisms == nullptr ? 0 : this->Prisms->GetNumberOfCells(); }
	int GetNumberOfPyramids() { return this->Pyramids == nullptr ? 0 : this->Pyramids->GetNumberOfCells(); }

	int GetNumberOfEdges() { return GetNumberOfLines(); }
	int GetNumberOfFaces() { return GetNumberOfTriangles() + GetNumberOfQuads() + GetNumberOfPolygons(); }
	int GetNumberOfVolumes() { return GetNumberOfTetras() + GetNumberOfHexahedrons() + GetNumberOfPolyhedrons() + GetNumberOfPrisms() + GetNumberOfPyramids(); }
	int GetNumberOfCells() { return GetNumberOfFaces() + GetNumberOfVolumes(); }

	enum MeshType {
		NONE = 0,
		MIXED,
		POLY,
		TRI,
		QUAD,
		HYBRID,
		TET,
		HEX,
		PRI,
		PYR,
	};

	iGameMesh* GenTypedMesh();
	int GetMeshType() const { return this->Type; }

	Box3d GetBounds() {
		if (this->Bounds.IsNull()) {
			this->ComputeBounds();
		}
		return this->Bounds;
	}


	void ComputeBounds();
protected:
	iGameDataSet() {};
	Box3d Bounds;
	iGamePoints* Points{ nullptr };
	iGamePointData* PointData{ nullptr };
	iGameCellArray<iGameEdge>* Lines{ nullptr };

	// 表面结构
	iGameCellArray<iGamePolygon>* Polygons{ nullptr };
	iGameCellArray<iGameTriangle>* Triangles{ nullptr };
	iGameCellArray<iGameQuad>* Quads{ nullptr };

	std::unordered_map<size_t, size_t> faceDomains;
	size_t domainSize = 1;

	// 体结构
	iGameCellArray<iGameTetra>* Tetras{ nullptr };
	iGameCellArray<iGameHexahedron>* Hexahedrons{ nullptr };
	iGameCellArray<iGamePrism>* Prisms{ nullptr };
	iGameCellArray<iGamePyramid>* Pyramids{ nullptr };
	iGameCellArray<iGamePolyhedron>* Polyhedrons{ nullptr };

	MeshType Type{ NONE };
};

inline iGameDataSet::~iGameDataSet()
{
	delete this->Points;
	delete this->PointData;
	delete this->Lines;
	delete this->Triangles;
	delete this->Quads;
	delete this->Polygons;
	delete this->Tetras;
	delete this->Hexahedrons;
	delete this->Polyhedrons;
	delete this->Prisms;
	delete this->Pyramids;
}

IGAME_NAMESPACE_END
#endif