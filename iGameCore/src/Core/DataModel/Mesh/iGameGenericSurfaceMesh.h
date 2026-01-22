#ifndef iGameGenericSurfaceMesh_h
#define iGameGenericSurfaceMesh_h

#include "iGameSurfaceMesh.h"

IGAME_NAMESPACE_BEGIN
template<class CellType>
class iGameGenericSurfaceMesh : public iGameSurfaceMesh {
	typedef iGameGenericSurfaceMesh<CellType> SelfType;
	iGameDefineNewTemplateObjectMacro(SelfType, iGameSurfaceMesh);

	static_assert(std::is_base_of<iGameFace, CellType>::value,
		"Argument type is not compatible with iGameGenericSurfaceMesh<CellType>'s CellType type.");
	static constexpr int CELL_TYPE = CellType::CELL_TYPE;
	static constexpr int VERT_NUM = CellType::VERT_NUM;
	static constexpr int EDGE_NUM = CellType::EDGE_NUM;
	static constexpr bool CELL_CHECK(int type) { return type == CELL_TYPE; }

public:
	static iGameGenericSurfaceMesh* New() { return new iGameGenericSurfaceMesh; }
	~iGameGenericSurfaceMesh();

	void InitElements(iGameDataSet* DataSet) override;

	// 获取边
	iGameEdge GetEdge(igIndex edgeId) const override { return this->Edges->GetCell(edgeId); }
	// 获取边的顶点序号
	int GetEdgeVertIds(igIndex edgeId, igIndex* ids) override { return this->Edges->GetCell(edgeId, ids); }
	// 获取所有的边（包括已删除的）
	iGameCellArray<iGameEdge>* GetEdges() const { return this->Edges; }
	// 获取边的数量（包括已删除的）
	size_t GetNumberOfEdges() const override { return this->Edges ? this->Edges->GetNumberOfCells() : 0; }

	// 获取面
	iGameFace GetFace(igIndex faceId) const override;
	// 获取面的顶点序号
	int GetFaceVertIds(igIndex faceId, igIndex* ids) override { return this->Faces->GetCell(faceId, ids); }
	// 获取面的边序号
	int GetFaceEdgeIds(igIndex faceId, igIndex* ids) override { return this->EdgeIds->GetIds(faceId, ids); }
	// 获取所有的面（包括已删除的）
	iGameCellArray<CellType>* GetFaces() const { return this->Faces; }
	// 获取面的数量（包括已删除的）
	size_t GetNumberOfFaces() const override { return this->Faces ? this->Faces->GetNumberOfCells() : 0; }

	void BuildEdges() override;
	void BuildVertToEdgeLink() override;
	void BuildVertToFaceLink() override;
	void BuildEdgeToFaceLink() override;
	void BuildFaceToFaceLink() override;

	igIndex AddVertex(const Point& v) override;
	igIndex AddEdge(igIndex vert_id1, igIndex vert_id2) override;
	igIndex AddFace(igIndex* face, igIndex nface) override;

	void GarbageCollection(bool delete_isolated_vertices = true) override;

protected:
	iGameGenericSurfaceMesh() { };

	iGameCellArray<iGameEdge>* Edges{ nullptr };
	iGameCellArray<CellType>* Faces{ nullptr };
	iGameIdsArray* EdgeIds{ nullptr };
};

#define GET_FACE_TYPE(name)                              \
inline iGame##name Get##name(igIndex faceId) {           \
	iGame##name t = this->Faces->GetCell(faceId);        \
	if (this->EdgeIds) {                                 \
		igIndex* edgeIds = this->EdgeIds->GetIds(faceId);\
		t.SetEdges(edgeIds);                             \
	}                                                    \
	return t;                                            \
}                                                        \
inline int GetMeshType() const override { return MeshType::##name; }

template<class CellType>
inline iGameGenericSurfaceMesh<CellType>::~iGameGenericSurfaceMesh()
{
	delete this->Edges;
	delete this->EdgeIds;
}

template<class CellType>
inline void iGameGenericSurfaceMesh<CellType>::InitElements(iGameDataSet* DataSet) {
	this->SuperClass::InitElements(DataSet);

	if constexpr (CELL_CHECK(IG_TRIANGLE)) {
		this->Faces = DataSet->GetTriangles();
		this->Type = Triangle;
	}
	else if constexpr (CELL_CHECK(IG_QUAD)) {
		this->Faces = DataSet->GetQuads();
		this->Type = Quad;
	}
	else if constexpr (CELL_CHECK(IG_POLYGON)) {
		this->Faces = iGameCellArray<iGamePolygon>::New();
		this->Type = Polygon;

		igIndex i, ncells;
		igIndex cell[64]{ 0 };

		if (DataSet->GetNumberOfTriangles()) {
			iGameCellArray<iGameTriangle>* Triangles = DataSet->GetTriangles();
			for (i = 0; i < DataSet->GetNumberOfTriangles(); i++) {
				ncells = Triangles->GetCell(i, cell);
				this->Faces->AddCell(cell, ncells);
			}
			DataSet->DeleteTriangles();
		}

		if (DataSet->GetNumberOfQuads()) {
			iGameCellArray<iGameQuad>* Quads = DataSet->GetQuads();
			for (i = 0; i < DataSet->GetNumberOfQuads(); i++) {
				ncells = Quads->GetCell(i, cell);
				this->Faces->AddCell(cell, ncells);
			}
			DataSet->DeleteQuads();
		}

		if (DataSet->GetNumberOfPolygons()) {
			iGameCellArray<iGamePolygon>* Polygons = DataSet->GetPolygons();
			for (i = 0; i < DataSet->GetNumberOfPolygons(); i++) {
				ncells = Polygons->GetCell(i, cell);
				this->Faces->AddCell(cell, ncells);
			}
			DataSet->DeletePolygons();
		}
		DataSet->SetPolygons(this->Faces);
	}
}

template<class CellType>
inline iGameFace iGameGenericSurfaceMesh<CellType>::GetFace(igIndex faceId) const {
	iGameFace t = this->Faces->GetCell(faceId);
	if (this->EdgeIds) {
		igIndex* edgeIds = this->EdgeIds->GetIds(faceId);
		t.SetEdges(edgeIds);
	}
	return t;
}

template<class CellType>
inline void iGameGenericSurfaceMesh<CellType>::BuildEdges()
{
	igIndex i, ncell;
	iGameEdgeTable* EdgeTable = iGameEdgeTable::New();
	igIndex nfaces = this->GetNumberOfFaces();
	igIndex face[16]{}, edgeIds[16]{};

	if (this->EdgeIds)
	{
		delete this->EdgeIds;
		this->EdgeIds = nullptr;
	}

	this->EdgeIds = iGameIdsArray::New();
	if constexpr (!CELL_CHECK(IG_POLYGON)) {
		this->EdgeIds->SetNumberOfOffset(VERT_NUM);
	}

	EdgeTable->Initialize(GetNumberOfPoints());

	for (i = 0; i < nfaces; i++)
	{
		ncell = this->GetFaceVertIds(i, face);
		for (int j = 0; j < ncell; j++)
		{
			igIndex idx;
			if ((idx = EdgeTable->IsEdge(face[j], face[(j + 1) % ncell])) == -1)
			{
				idx = EdgeTable->GetNumberOfEdges();
				EdgeTable->InsertEdge(face[j], face[(j + 1) % ncell]);
			}
			edgeIds[j] = idx;
		}
		this->EdgeIds->AddIds(edgeIds, ncell);
	}

	this->Edges = EdgeTable->GetOutput();
	delete EdgeTable;
	this->MakeBuild(B_EDGE);
}

template<class CellType>
inline void iGameGenericSurfaceMesh<CellType>::BuildVertToEdgeLink()
{
	if (this->NotBuild(B_EDGE))
	{
		igError("Edges is not built");
		return;
	}

	igIndex i, cellId, ncell;
	igIndex cell[16]{};

	size_t nlinks = this->GetNumberOfPoints();
	size_t ncells = this->GetNumberOfEdges();

	this->VertexDegree.clear();
	this->VertexDegree.resize(nlinks, 0);
	for (cellId = 0; cellId < ncells; cellId++) {
		ncell = this->GetEdgeVertIds(cellId, cell);
		for (i = 0; i < ncell; i++) {
			this->VertexDegree[cell[i]]++;
		}
	}

	this->Tables[VERT2EDGE] = iGameLinkTable::New();
	this->Tables[VERT2EDGE]->Initialize(this->VertexDegree);

	for (cellId = 0; cellId < ncells; cellId++) {
		ncell = this->GetEdgeVertIds(cellId, cell);
		for (i = 0; i < ncell; i++) {
			this->Tables[VERT2EDGE]->InsertLink(cell[i], cellId);
		}
	}

	this->Tables[VERT2EDGE]->Build();
	this->MakeBuild(B_VERT2EDGE);

	if (this->Status) {
		this->Tables[VERT2EDGE]->RequestStatus();
	}
}

template<class CellType>
inline void iGameGenericSurfaceMesh<CellType>::BuildVertToFaceLink()
{
	igIndex i, cellId, ncell;
	igIndex cell[16]{};

	size_t nlinks = this->GetNumberOfPoints();
	size_t ncells = this->GetNumberOfFaces();

	std::vector<int> size(nlinks, 0);
	for (cellId = 0; cellId < ncells; cellId++) {
		ncell = this->GetFaceVertIds(cellId, cell);
		for (i = 0; i < ncell; i++) {
			size[cell[i]]++;
		}
	}

	this->Tables[VERT2FACE] = iGameLinkTable::New();
	this->Tables[VERT2FACE]->Initialize(size);

	for (cellId = 0; cellId < ncells; cellId++) {
		ncell = this->GetFaceVertIds(cellId, cell);
		for (i = 0; i < ncell; i++) {
			this->Tables[VERT2FACE]->InsertLink(cell[i], cellId);
		}
	}

	this->Tables[VERT2FACE]->Build();
	this->MakeBuild(B_VERT2FACE);

	if (this->Status) {
		this->Tables[VERT2FACE]->RequestStatus();
	}
}

template<class CellType>
inline void iGameGenericSurfaceMesh<CellType>::BuildEdgeToFaceLink()
{
	if (this->NotBuild(B_EDGE))
	{
		igError("Edges is not built");
		return;
	}

	igIndex i, cellId, ncell;
	igIndex cell[16]{};

	size_t nlinks = this->GetNumberOfEdges();
	size_t ncells = this->GetNumberOfFaces();

	this->EdgeDegree.clear();
	this->EdgeDegree.resize(nlinks, 0);
	this->E2FTable = iGameIdsArray::New();
	this->E2FTable->SetNumberOfOffset(2);
	for (i = 0; i < nlinks; i++) {
		this->E2FTable->AddIds2(-1, -1);
	}

	for (cellId = 0; cellId < ncells; cellId++) {
		ncell = this->GetFaceEdgeIds(cellId, cell);
		for (i = 0; i < ncell; i++) {
			igIndex edgeId = cell[i];
			int ned = EdgeDegree[edgeId];
			if (ned >= 2)
			{
				//igError("The mesh has Non-manifold face");
				igDebug("The mesh has Non-manifold face");
			}
			else
			{
				this->E2FTable->SetId(edgeId * 2 + ned, cellId);
				this->EdgeDegree[edgeId]++;
			}
		}
	}
	this->MakeBuild(B_EDGE2FACE);
}

template<class CellType>
inline void iGameGenericSurfaceMesh<CellType>::BuildFaceToFaceLink()
{
	if (this->NotBuild(B_EDGE2FACE))
	{
		igError("Neighbor EDGE2FACE is not built");
		return;
	}

	igIndex i;
	size_t nedges = this->GetNumberOfEdges();
	size_t nfaces = this->GetNumberOfFaces();

	std::vector<int> size(nfaces, 0);
	for (i = 0; i < nedges; i++) {
		Links link = this->GetEdgeNeighborFaces(i);
		if (link.Size == 2)
		{
			size[link[0]]++;
			size[link[1]]++;
		}
	}

	this->Tables[FACE2FACE] = iGameLinkTable::New();
	this->Tables[FACE2FACE]->Initialize(size);
	for (i = 0; i < nedges; i++) {
		Links link = this->GetEdgeNeighborFaces(i);
		if (link.Size == 2)
		{
			this->Tables[FACE2FACE]->InsertLink(link[0], link[1]);
			this->Tables[FACE2FACE]->InsertLink(link[1], link[0]);
		}
	}
	this->Tables[FACE2FACE]->Build();
	this->MakeBuild(B_FACE2FACE);

	if (this->Status) {
		this->Tables[FACE2FACE]->RequestStatus();
	}
}

template<class CellType>
inline igIndex iGameGenericSurfaceMesh<CellType>::AddVertex(const Point& v)
{
	igIndex vh = this->GetNumberOfPoints();
	this->Points->AddPoint(v);
	this->VertexDegree.push_back(0);
	if (this->Status)
	{
		this->DelMask[VERT]->AddTag();
	}
	if (!this->NotBuild(B_VERT2EDGE))
	{
		this->Tables[VERT2EDGE]->NewLinks();
	}
	if (!this->NotBuild(B_VERT2FACE))
	{
		this->Tables[VERT2FACE]->NewLinks();
	}
	return vh;
}

template<class CellType>
inline igIndex iGameGenericSurfaceMesh<CellType>::AddEdge(igIndex vert_id1, igIndex vert_id2)
{
	igIndex edgeId = GetEdgeId(vert_id1, vert_id2);
	if (edgeId == -1) {
		edgeId = this->GetNumberOfEdges();
		this->Edges->AddCell2(vert_id1, vert_id2);
		this->VertexDegree[vert_id1]++;
		this->VertexDegree[vert_id2]++;
		this->EdgeDegree.push_back(0);
		if (this->Status)
		{
			this->DelMask[EDGE]->AddTag();
		}
		if (!this->NotBuild(B_VERT2EDGE))
		{
			this->Tables[VERT2EDGE]->InsertLink(vert_id1, edgeId);
			this->Tables[VERT2EDGE]->InsertLink(vert_id2, edgeId);
		}
		if (!this->NotBuild(B_EDGE2FACE))
		{
			this->E2FTable->AddIds2(-1, -1);
		}
	}
	return edgeId;
}


template<class CellType>
inline igIndex iGameGenericSurfaceMesh<CellType>::AddFace(igIndex* face, igIndex nface)
{

	int npoints = GetNumberOfPoints();
	for (int i = 0; i < nface; ++i) {
		if (face[i] >= npoints || face[i] < 0) {
			return (-1);
		}
	}




	igIndex faceId = this->GetFaceId(face, nface);
	if (faceId == -1) {
		faceId = this->GetNumberOfFaces();
		this->Faces->AddCell(face, nface);
		if (this->Status)
		{
			this->DelMask[FACE]->AddTag();
		}
		igIndex edgeIds[16]{ 0 };
		if (!this->NotBuild(B_EDGE))
		{
			for (int i = 0; i < nface; ++i) {
				edgeIds[i] = AddEdge(face[i], face[(i + 1) % nface]);
				this->EdgeDegree[edgeIds[i]]++;
			}
			this->EdgeIds->AddIds(edgeIds, nface);
		}
		if (!this->NotBuild(B_VERT2FACE))
		{
			for (int i = 0; i < nface; ++i) {
				this->Tables[VERT2FACE]->InsertLink(face[i], faceId);
			}
		}
		if (!this->NotBuild(B_EDGE2FACE))
		{
			igIndex cell[2], ncell;
			for (int i = 0; i < nface; i++) {
				ncell = this->E2FTable->GetIds(edgeIds[i], cell);
				if (cell[0] == -1) {
					this->E2FTable->SetId(edgeIds[i] * 2, faceId);
				}
				else if (cell[1] == -1) {
					this->E2FTable->SetId(edgeIds[i] * 2 + 1, faceId);
				}
				else {
					//igError("Add Non-manifold face");
					igDebug("Add Non-manifold face");
				}
			}
		}


		if (!this->NotBuild(B_FACE2FACE))
		{
			this->Tables[FACE2FACE]->NewLinks();
			for (int i = 0; i < nface; i++) {
				Links link = this->GetEdgeNeighborFaces(edgeIds[i]);
				if (link.Size == 2)
				{
					this->Tables[FACE2FACE]->InsertLink(link[0], link[1]);
					this->Tables[FACE2FACE]->InsertLink(link[1], link[0]);
				}
			}
		}
	}
	return faceId;
}


template<class CellType>
inline void iGameGenericSurfaceMesh<CellType>::GarbageCollection(bool delete_isolated_vertices)
{
	igIndex i, j, vertId, edgeId, faceId, ncell;
	igIndex cell[64]{};
	vertId = edgeId = faceId = 0;

	std::vector<int> mp(GetNumberOfPoints());
	for (i = 0; i < GetNumberOfPoints(); i++) {
		if (!IsValidVert(i)) continue;
		if (delete_isolated_vertices && this->VertexDegree[i] == 0) continue;
		if (i != vertId) {
			this->Points->SetPoint(vertId, this->Points->GetPoint(i));
		}
		mp[i] = vertId;
		this->VertexDegree[vertId] = this->VertexDegree[i];
		vertId++;
	}
	this->Points->Resize(vertId);
	this->VertexDegree.resize(vertId);
	DelMask[VERT]->Reset();
	DelMask[VERT]->Init(vertId);

	igIndex* Data = this->Edges->GetRawPointer();
	std::vector<int> edgemp(GetNumberOfEdges());
	for (i = 0; i < GetNumberOfEdges(); i++) {
		if (!IsValidEdge(i)) continue;
		Data[edgeId * 2] = mp[Data[i * 2]];
		Data[edgeId * 2 + 1] = mp[Data[i * 2 + 1]];
		edgemp[i] = edgeId;
		this->EdgeDegree[edgeId] = this->EdgeDegree[i];
		edgeId++;
	}
	this->Edges->GetBuffer()->Resize(edgeId * 2);
	this->Edges->SetNumberOfCells(edgeId);
	this->EdgeDegree.resize(edgeId);
	DelMask[EDGE]->Reset();
	DelMask[EDGE]->Init(edgeId);

	Data = this->Faces->GetRawPointer();
	igIndex* EdgeIdsData = this->EdgeIds->GetRawPointer();
	if constexpr (CELL_CHECK(IG_POLYGON)) {
		igIndex* Offset = this->Faces->GetOffsetRawPointer();
		igIndex* EdgeIdsOffset = this->EdgeIds->GetOffsetRawPointer();
		igIndex maxId = 0, maxId2 = 0;
		for (i = 0; i < GetNumberOfFaces(); i++) {
			if (!IsValidFace(i)) continue;
			Offset[faceId] = maxId;
			EdgeIdsOffset[faceId] = maxId2;
			ncell = this->Faces->GetCell(i, cell);
			for (j = 0; j < ncell; j++) {
				Data[maxId++] = mp[cell[j]];
			}
			ncell = this->EdgeIds->GetIds(i, cell);
			for (j = 0; j < ncell; j++) {
				EdgeIdsData[maxId2++] = edgemp[cell[j]];
			}
			faceId++;
		}
		Offset[faceId] = maxId;
		EdgeIdsOffset[faceId] = maxId2;
		this->Faces->GetBuffer()->Resize(maxId);
		this->Faces->GetOffset()->Resize(faceId + 1);

		this->EdgeIds->GetBuffer()->Resize(maxId2);
		this->EdgeIds->GetOffset()->Resize(faceId + 1);
	}
	else {
		for (i = 0; i < GetNumberOfFaces(); i++) {
			if (!IsValidFace(i)) continue;
			this->Faces->GetCell(i, cell);
			for (j = 0; j < VERT_NUM; j++) {
				Data[faceId * VERT_NUM + j] = mp[cell[j]];
			}
			this->EdgeIds->GetIds(i, cell);
			for (j = 0; j < EDGE_NUM; j++) {
				EdgeIdsData[faceId * EDGE_NUM + j] = edgemp[cell[j]];
			}
			faceId++;
		}
		this->Faces->GetBuffer()->Resize(faceId * VERT_NUM);
		this->EdgeIds->GetBuffer()->Resize(faceId * EDGE_NUM);
	}
	this->Faces->SetNumberOfCells(faceId);
	this->EdgeIds->SetNumberOfIds(faceId);
	DelMask[FACE]->Reset();
	DelMask[FACE]->Init(faceId);

	if (!this->NotBuild(B_VERT2EDGE))
	{
		delete this->Tables[VERT2EDGE];
		this->Tables[VERT2EDGE] = nullptr;
		this->BuildVertToEdgeLink();
	}
	if (!this->NotBuild(B_VERT2FACE))
	{
		delete this->Tables[VERT2FACE];
		this->Tables[VERT2FACE] = nullptr;
		this->BuildVertToFaceLink();
	}
	if (!this->NotBuild(B_EDGE2FACE))
	{
		delete this->E2FTable;
		this->E2FTable = nullptr;
		this->BuildEdgeToFaceLink();
	}
	if (!this->NotBuild(B_FACE2FACE))
	{
		delete this->Tables[FACE2FACE];
		this->Tables[FACE2FACE] = nullptr;
		this->BuildFaceToFaceLink();
	}

}

IGAME_NAMESPACE_END
#endif