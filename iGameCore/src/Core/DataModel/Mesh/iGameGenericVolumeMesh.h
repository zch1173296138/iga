#ifndef iGameGenericVolumeMesh_h
#define iGameGenericVolumeMesh_h

#include "iGameVolumeMesh.h"
#include <set>

IGAME_NAMESPACE_BEGIN
template<class CellType, class FaceType>
class iGameGenericVolumeMesh : public iGameVolumeMesh {
	typedef iGameGenericVolumeMesh<CellType, FaceType> SelfType;
	iGameDefineNewTemplateObjectMacro(SelfType, iGameVolumeMesh);
	
	static_assert(std::is_base_of<iGameVolume, CellType>::value,
		"Argument type is not compatible with iGameVolumeMesh<CellType,FaceType>'s CellType type.");
	static_assert(std::is_base_of<iGameFace, FaceType>::value,
		"Argument type is not compatible with iGameVolumeMesh<CellType,FaceType>'s FaceType type.");
	static constexpr int CELL_TYPE = CellType::CELL_TYPE;
	static constexpr int FACE_TYPE = CellType::FACE_TYPE;
 	static constexpr int VERT_NUM = CellType::VERT_NUM;
	static constexpr int EDGE_NUM = CellType::EDGE_NUM;
	static constexpr int FACE_NUM = CellType::FACE_NUM;

	static constexpr int FACE_VERT_NUM = FaceType::VERT_NUM;
	static constexpr int FACE_EDGE_NUM = FaceType::EDGE_NUM;
	static constexpr bool CELL_CHECK(int type) { return type == CELL_TYPE; }
	static constexpr bool FACE_CHECK(int type) { return type == FACE_TYPE; }

public:
	static iGameGenericVolumeMesh* New() { return new iGameGenericVolumeMesh; }
	~iGameGenericVolumeMesh();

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
	iGameFace GetFace(igIndex faceId) const override {
		iGameFace t = this->Faces->GetCell(faceId);
		if (this->FaceEdgeIds) {
			igIndex* edgeIds = this->FaceEdgeIds->GetIds(faceId);
			t.SetEdges(edgeIds);
		}
		return t;
	}
	// 获取面的顶点序号
	int GetFaceVertIds(igIndex faceId, igIndex* ids) override { return this->Faces->GetCell(faceId, ids); }
	// 获取面的边序号
	int GetFaceEdgeIds(igIndex faceId, igIndex* ids) override { return this->FaceEdgeIds->GetIds(faceId, ids); }
	// 获取所有的面（包括已删除的）
	iGameCellArray<FaceType>* GetFaces() const { return this->Faces; }
	// 获取面的数量（包括已删除的）
	size_t GetNumberOfFaces() const override { return this->Faces ? this->Faces->GetNumberOfCells() : 0; }
	
	iGameVolume GetVolume(igIndex volumeId) const override {
		iGameVolume t = this->Volumes->GetCell(volumeId);
		if constexpr (CELL_CHECK(IG_TETRA)) {
			t.SetVolumeType(IG_TETRA);
		}
		else if constexpr (CELL_CHECK(IG_HEXAHEDRON)) {
			t.SetVolumeType(IG_HEXAHEDRON);
		}
		else if constexpr (CELL_CHECK(IG_PRISM)) {
			t.SetVolumeType(IG_PRISM);
		}
		else if constexpr (CELL_CHECK(IG_PYRAMID)) {
			t.SetVolumeType(IG_PYRAMID);
		}
		else if constexpr (CELL_CHECK(IG_POLYHEDRON)) {
			t.SetPolyhedron();
		}
		
		if (this->FaceIds) {
			int size;
			igIndex* f = this->FaceIds->GetIds(volumeId, size);
			t.SetFaces(f, size);
		}
		if (this->EdgeIds) {
			int size;
			igIndex* edge = this->EdgeIds->GetIds(volumeId, size);
			t.SetEdges(edge, size);
		}
		return t;
	}
	int GetVolumeVertIds(igIndex volumeId, igIndex* ids) override { return this->Volumes->GetCell(volumeId, ids); }
	int GetVolumeEdgeIds(igIndex volumeId, igIndex* ids) override { return this->EdgeIds->GetIds(volumeId, ids); }
	int GetVolumeFaceIds(igIndex volumeId, igIndex* ids) override { return this->FaceIds->GetIds(volumeId, ids); }
	iGameCellArray<CellType>* GetVolumes() const { return this->Volumes; }
	size_t GetNumberOfVolumes() const override { return this->Volumes ? this->Volumes->GetNumberOfCells() : 0; }


	void BuildFaces()
	{
		igIndex i, j, k;
		igIndex ncell;

		iGameFaceTable<FaceType>* FaceTable = iGameFaceTable<FaceType>::New();
		igIndex cell[64]{}, faceIds[64]{}, face[64]{};

		if (this->FaceIds)
		{
			delete this->FaceIds;
			this->FaceIds = nullptr;
		}

		this->FaceIds = iGameIdsArray::New();
		if constexpr (!CELL_CHECK(IG_POLYHEDRON)) {
			this->FaceIds->SetNumberOfOffset(FACE_NUM);

			for (i = 0; i < this->GetNumberOfVolumes(); i++)
			{
				ncell = this->Volumes->GetCell(i, cell);
				for (j = 0; j < FACE_NUM; j++) // number of faces
				{
					int size = CellType::FACE_INDEX_COUNT[j]; // this face's number of vertices 
					for (k = 0; k < size; k++) {
						face[k] = cell[CellType::FACE_INDEX_ARRAY[j][k]];
					}
					igIndex idx;
					if ((idx = FaceTable->IsFace(face, size)) == -1) {
						idx = FaceTable->GetNumberOfFaces();
						FaceTable->InsertFace(face, size);
					}
					faceIds[j] = idx;
				}
				this->FaceIds->AddIds(faceIds, FACE_NUM);
			}
		}
		else 
		{
			int faceSize;
			for (i = 0; i < this->GetNumberOfVolumes(); i++)
			{
				ncell = this->Volumes->GetCell(i, cell);
				switch (ncell - 1)
				{
				case iGameTetra::VERT_NUM:
					faceSize = iGameTetra::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int size = iGameTetra::FACE_INDEX_COUNT[j];
						for (k = 0; k < size; k++) {
							face[k] = cell[iGameTetra::FACE_INDEX_ARRAY[j][k]];
						}
						igIndex idx;
						if ((idx = FaceTable->IsFace(face, size)) == -1) {
							idx = FaceTable->GetNumberOfFaces();
							FaceTable->InsertFace(face, size);
						}
						faceIds[j] = idx;
					}
					break;
				case iGameHexahedron::VERT_NUM:
					faceSize = iGameHexahedron::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int size = iGameHexahedron::FACE_INDEX_COUNT[j];
						for (k = 0; k < size; k++) {
							face[k] = cell[iGameHexahedron::FACE_INDEX_ARRAY[j][k]];
						}
						igIndex idx;
						if ((idx = FaceTable->IsFace(face, size)) == -1) {
							idx = FaceTable->GetNumberOfFaces();
							FaceTable->InsertFace(face, size);
						}
						faceIds[j] = idx;
					}
					break;
				case iGamePyramid::VERT_NUM:
					faceSize = iGamePyramid::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int size = iGamePyramid::FACE_INDEX_COUNT[j];
						for (k = 0; k < size; k++) {
							face[k] = cell[iGamePyramid::FACE_INDEX_ARRAY[j][k]];
						}
						igIndex idx;
						if ((idx = FaceTable->IsFace(face, size)) == -1) {
							idx = FaceTable->GetNumberOfFaces();
							FaceTable->InsertFace(face, size);
						}
						faceIds[j] = idx;
					}
					break;
				case iGamePrism::VERT_NUM:
					faceSize = iGamePrism::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int size = iGamePrism::FACE_INDEX_COUNT[j];
						for (k = 0; k < size; k++) {
							face[k] = cell[iGamePrism::FACE_INDEX_ARRAY[j][k]];
						}
						igIndex idx;
						if ((idx = FaceTable->IsFace(face, size)) == -1) {
							idx = FaceTable->GetNumberOfFaces();
							FaceTable->InsertFace(face, size);
						}
						faceIds[j] = idx;
					}
					break;

				default:
					break;
				}
				this->FaceIds->AddIds(faceIds, faceSize);
			}

		}

		this->Faces = FaceTable->GetOutput();
		delete FaceTable;
		this->MakeBuild(B_FACE);
	}
	void BuildEdges()
	{
		if (NotBuild(B_FACE)) {
			igError("Faces is not built");
		}

		igIndex i, j, k, ncell;
		iGameEdgeTable* EdgeTable = iGameEdgeTable::New();
		igIndex nfaces = this->GetNumberOfFaces();
		igIndex nvolumes = this->GetNumberOfVolumes();
		igIndex faceIds[64]{}, face[64]{}, edgeIds[64]{};

		// 生成边和面的边id
		if (this->FaceEdgeIds)
		{
			delete this->FaceEdgeIds;
			this->FaceEdgeIds = nullptr;
		}

		this->FaceEdgeIds = iGameIdsArray::New();
		if constexpr (!FACE_CHECK(IG_POLYGON)) {
			this->FaceEdgeIds->SetNumberOfOffset(FACE_VERT_NUM);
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
			this->FaceEdgeIds->AddIds(edgeIds, ncell);
		}

		this->Edges = EdgeTable->GetOutput();
		delete EdgeTable;
		this->MakeBuild(B_EDGE);

		// 生成体的边id
		if (this->EdgeIds)
		{
			delete this->EdgeIds;
			this->EdgeIds = nullptr;
		}

		this->EdgeIds = iGameIdsArray::New();
		if constexpr (!CELL_CHECK(IG_POLYHEDRON)) {
			this->EdgeIds->SetNumberOfOffset(EDGE_NUM);
		}


		for (i = 0; i < nvolumes; i++)
		{
			std::set<igIndex> st;
			int nface = this->GetVolumeFaceIds(i, faceIds);
			for (j = 0; j < nface; j++)
			{
				int nedge = this->GetFaceEdgeIds(faceIds[j], edgeIds);
				for (k = 0; k < nedge; k++)
				{
					st.insert(edgeIds[k]);
				}
			}
			j = 0;
			for (auto id : st) {
				edgeIds[j++] = id;
			}
			this->EdgeIds->AddIds(edgeIds, j);
		}
	}
	void BuildVertToEdgeLink()
	{
		if (this->NotBuild(B_EDGE))
		{
			igError("Edges is not built");
		}

		igIndex i, id, nids;
		igIndex ids[64]{};

		size_t nlinks = this->GetNumberOfPoints();
		size_t ncells = this->GetNumberOfEdges();

		this->ReferenceCountOfVertex.clear();
		this->ReferenceCountOfVertex.resize(nlinks, 0);
		for (id = 0; id < ncells; id++) {
			nids = this->GetEdgeVertIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->ReferenceCountOfVertex[ids[i]]++;
			}
		}

		this->Tables[VERT2EDGE] = iGameLinkTable::New();
		this->Tables[VERT2EDGE]->Initialize(this->ReferenceCountOfVertex);

		for (id = 0; id < ncells; id++) {
			nids = this->GetEdgeVertIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->Tables[VERT2EDGE]->InsertLink(ids[i], id);
			}
		}

		this->Tables[VERT2EDGE]->Build();
		this->MakeBuild(B_VERT2EDGE);

		if (this->Status) {
			this->Tables[VERT2EDGE]->RequestStatus();
		}
	}
	void BuildVertToFaceLink()
	{
		if (this->NotBuild(B_FACE))
		{
			igError("Faces is not built");
		}

		igIndex i, id, nids;
		igIndex ids[64]{};

		size_t nlinks = this->GetNumberOfPoints();
		size_t ncells = this->GetNumberOfFaces();

		std::vector<uint8_t> size(nlinks, 0);
		for (id = 0; id < ncells; id++) {
			nids = this->GetFaceVertIds(id, ids);
			for (i = 0; i < nids; i++) {
				size[ids[i]]++;
			}
		}

		this->Tables[VERT2FACE] = iGameLinkTable::New();
		this->Tables[VERT2FACE]->Initialize(size);

		for (id = 0; id < ncells; id++) {
			nids = this->GetFaceVertIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->Tables[VERT2FACE]->InsertLink(ids[i], id);
			}
		}

		this->Tables[VERT2FACE]->Build();
		this->MakeBuild(B_VERT2FACE);

		if (this->Status) {
			this->Tables[VERT2FACE]->RequestStatus();
		}
	}
	void BuildVertToVolumeLink()
	{
		igIndex i, id, nids;
		igIndex ids[64]{};

		size_t nlinks = this->GetNumberOfPoints();
		size_t ncells = this->GetNumberOfVolumes();

		std::vector<uint8_t> size(nlinks, 0);
		for (id = 0; id < ncells; id++) {
			nids = this->GetVolumeVertIds(id, ids);
			for (i = 0; i < nids; i++) {
				size[ids[i]]++;
			}
		}

		this->Tables[VERT2VOLUME] = iGameLinkTable::New();
		this->Tables[VERT2VOLUME]->Initialize(size);

		for (id = 0; id < ncells; id++) {
			nids = this->GetVolumeVertIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->Tables[VERT2VOLUME]->InsertLink(ids[i], id);
			}
		}

		this->Tables[VERT2VOLUME]->Build();
		this->MakeBuild(B_VERT2VOLUME);

		if (this->Status) {
			this->Tables[VERT2VOLUME]->RequestStatus();
		}
	}
	void BuildEdgeToFaceLink() 
	{
		if (this->NotBuild(B_EDGE))
		{
			igError("Edges is not built");
		}

		igIndex i, id, nids;
		igIndex ids[64]{};

		size_t nlinks = this->GetNumberOfEdges();
		size_t ncells = this->GetNumberOfFaces();

		this->ReferenceCountOfEdge.clear();
		this->ReferenceCountOfEdge.resize(nlinks, 0);
		for (id = 0; id < ncells; id++) {
			nids = this->GetFaceEdgeIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->ReferenceCountOfEdge[ids[i]]++;
			}
		}

		this->Tables[EDGE2FACE] = iGameLinkTable::New();
		this->Tables[EDGE2FACE]->Initialize(this->ReferenceCountOfEdge);

		for (id = 0; id < ncells; id++) {
			nids = this->GetFaceEdgeIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->Tables[EDGE2FACE]->InsertLink(ids[i], id);
			}
		}

		this->Tables[EDGE2FACE]->Build();
		this->MakeBuild(B_EDGE2FACE);

		if (this->Status) {
			this->Tables[EDGE2FACE]->RequestStatus();
		}
	}
	void BuildEdgeToVolumeLink()
	{
		if (this->NotBuild(B_EDGE))
		{
			igError("Edges is not built");
		}

		igIndex i, id, nids;
		igIndex ids[64]{};

		size_t nlinks = this->GetNumberOfEdges();
		size_t ncells = this->GetNumberOfVolumes();

		std::vector<int> size(nlinks, 0);
		for (id = 0; id < ncells; id++) {
			nids = this->GetVolumeEdgeIds(id, ids);
			for (i = 0; i < nids; i++) {
				size[ids[i]]++;
			}
		}

		this->Tables[EDGE2VOLUME] = iGameLinkTable::New();
		this->Tables[EDGE2VOLUME]->Initialize(size);

		for (id = 0; id < ncells; id++) {
			nids = this->GetVolumeEdgeIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->Tables[EDGE2VOLUME]->InsertLink(ids[i], id);
			}
		}

		this->Tables[EDGE2VOLUME]->Build();
		this->MakeBuild(B_EDGE2VOLUME);

		if (this->Status) {
			this->Tables[EDGE2VOLUME]->RequestStatus();
		}
	}
	void BuildFaceToFaceLink()
	{

	}
	void BuildFaceToVolumeLink()
	{
		if (this->NotBuild(B_FACE))
		{
			igError("Faces is not built");
		}

		igIndex i, id, nids;
		igIndex ids[64]{};

		size_t nlinks = this->GetNumberOfFaces();
		size_t ncells = this->GetNumberOfVolumes();

		this->ReferenceCountOfFace.clear();
		this->ReferenceCountOfFace.resize(nlinks, 0);
		for (id = 0; id < ncells; id++) {
			nids = this->GetVolumeFaceIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->ReferenceCountOfFace[ids[i]]++;
			}
		}

		this->Tables[FACE2VOLUME] = iGameLinkTable::New();
		this->Tables[FACE2VOLUME]->Initialize(this->ReferenceCountOfFace);

		for (id = 0; id < ncells; id++) {
			nids = this->GetVolumeFaceIds(id, ids);
			for (i = 0; i < nids; i++) {
				this->Tables[FACE2VOLUME]->InsertLink(ids[i], id);
			}
		}

		this->Tables[FACE2VOLUME]->Build();
		this->MakeBuild(B_FACE2VOLUME);

		if (this->Status) {
			this->Tables[FACE2VOLUME]->RequestStatus();
		}
	}
	void BuildVolumeToVolumeLink()
	{
		//if (this->NotBuild(B_EDGE2VOLUME))
		//{
		//	igError("Neighbor EDGE2VOLUME is not built");
		//}

		igIndex i, j, k;
		size_t nfaces = this->GetNumberOfFaces();
		size_t nvolumes = this->GetNumberOfVolumes();

		std::vector<uint8_t> size(nvolumes, 0);
		for (i = 0; i < nfaces; i++) {
			Links link = this->GetFaceNeighborVolumes(i);
			for (j = 0; j < link.Size - 1; j++) {
				for (k = j + 1; k < link.Size; k++) {
					size[link[j]]++;
					size[link[k]]++;
				}
			}
		}

		this->Tables[VOLUME2VOLUME] = iGameLinkTable::New();
		this->Tables[VOLUME2VOLUME]->Initialize(size);
		for (i = 0; i < nfaces; i++) {
			Links link = this->GetFaceNeighborVolumes(i);
			for (j = 0; j < link.Size - 1; j++) {
				for (k = j + 1; k < link.Size; k++) {
					this->Tables[VOLUME2VOLUME]->InsertLink(link[j], link[k]);
					this->Tables[VOLUME2VOLUME]->InsertLink(link[k], link[j]);
				}
			}
		}

		this->Tables[VOLUME2VOLUME]->Build();
		this->MakeBuild(B_VOLUME2VOLUME);

		if (this->Status) {
			this->Tables[VOLUME2VOLUME]->RequestStatus();
		}
	}


	igIndex AddVertex(const Point& v)
	{
		igIndex vh = this->GetNumberOfPoints();
		this->Points->AddPoint(v);
		this->ReferenceCountOfVertex.push_back(0);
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
		if (!this->NotBuild(B_VERT2VOLUME))
		{
			this->Tables[VERT2VOLUME]->NewLinks();
		}
		return vh;
	}
	igIndex AddEdge(igIndex vertId1, igIndex vertId2) override
	{
		igIndex edgeId = GetEdgeId(vertId1, vertId2);
		if (edgeId == -1) {
			edgeId = this->GetNumberOfEdges();
			this->Edges->AddCell2(vertId1, vertId2);
			this->ReferenceCountOfVertex[vertId1]++;
			this->ReferenceCountOfVertex[vertId2]++;
			this->ReferenceCountOfEdge.push_back(0);
			if (this->Status)
			{
				this->DelMask[EDGE]->AddTag();
			}
			if (!this->NotBuild(B_VERT2EDGE))
			{
				this->Tables[VERT2EDGE]->InsertLink(vertId1, vertId2);
				this->Tables[VERT2EDGE]->InsertLink(vertId2, vertId1);
			}
			if (!this->NotBuild(B_EDGE2FACE))
			{
				this->Tables[EDGE2FACE]->NewLinks();
			}
			if (!this->NotBuild(B_EDGE2VOLUME))
			{
				this->Tables[EDGE2VOLUME]->NewLinks();
			}
		}
		return edgeId;
	}
	igIndex AddFace(igIndex* face, igIndex size) override
	{
		igIndex faceId = this->GetFaceId(face, size);
		if (faceId == -1) {
			faceId = this->GetNumberOfFaces();
			this->Faces->AddCell(face, size);
			this->ReferenceCountOfFace.push_back(0);
			if (this->Status)
			{
				this->DelMask[FACE]->AddTag();
			}
			igIndex edgeIds[64]{ 0 };
			if (!this->NotBuild(B_EDGE))
			{
				for (int i = 0; i < size; ++i) {
					edgeIds[i] = AddEdge(face[i], face[(i + 1) % size]);
					this->ReferenceCountOfEdge[edgeIds[i]]++;
				}
				this->FaceEdgeIds->AddIds(edgeIds, size);
			}
			if (!this->NotBuild(B_VERT2FACE))
			{
				for (int i = 0; i < size; ++i) {
					this->Tables[VERT2FACE]->InsertLink(face[i], faceId);
				}
			}
			if (!this->NotBuild(B_EDGE2FACE))
			{
				for (int i = 0; i < size; ++i) {
					this->Tables[EDGE2FACE]->InsertLink(edgeIds[i], faceId);
				}
			}
			if (!this->NotBuild(B_FACE2VOLUME))
			{
				this->Tables[FACE2VOLUME]->NewLinks();
			}
		}
		return faceId;
	}
	igIndex AddVolume(igIndex* volume, igIndex size) override
	{
		int nPoints = this->GetNumberOfPoints();
		for (int i = 0; i < size; ++i) {
			if (volume[i] >= nPoints || volume[i] < 0) {
				return (-1);
			}
		}

		igIndex i, j, k;
		igIndex faceIds[64]{}, edgeIds[64]{}, face[64]{};
		igIndex volumeId = this->GetNumberOfVolumes();
		this->Volumes->AddCell(volume, size);
		this->DelMask[VOLUME]->AddTag();
		if (!this->NotBuild(B_FACE))
		{
			if constexpr (CELL_CHECK(IG_POLYHEDRON))
			{
				int faceSize;
				switch (size)
				{
				case iGameTetra::VERT_NUM:
					faceSize = iGameTetra::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int count = iGameTetra::FACE_INDEX_COUNT[j];
						for (k = 0; k < count; k++) {
							face[k] = volume[iGameTetra::FACE_INDEX_ARRAY[j][k]];
						}
						faceIds[j] = this->AddFace(face, count);
					}
					break;
				case iGameHexahedron::VERT_NUM:
					faceSize = iGameHexahedron::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int count = iGameHexahedron::FACE_INDEX_COUNT[j];
						for (k = 0; k < count; k++) {
							face[k] = volume[iGameHexahedron::FACE_INDEX_ARRAY[j][k]];
						}
						faceIds[j] = this->AddFace(face, count);
					}
					break;
				case iGamePyramid::VERT_NUM:
					faceSize = iGamePyramid::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int count = iGamePyramid::FACE_INDEX_COUNT[j];
						for (k = 0; k < count; k++) {
							face[k] = volume[iGamePyramid::FACE_INDEX_ARRAY[j][k]];
						}
						faceIds[j] = this->AddFace(face, count);
					}
					break;
				case iGamePrism::VERT_NUM:
					faceSize = iGamePrism::FACE_NUM;
					for (j = 0; j < faceSize; j++) {
						int count = iGamePrism::FACE_INDEX_COUNT[j];
						for (k = 0; k < count; k++) {
							face[k] = volume[iGamePrism::FACE_INDEX_ARRAY[j][k]];
						}
						faceIds[j] = this->AddFace(face, count);
					}
					break;

				default:
					break;
				}
				this->FaceIds->AddIds(faceIds, faceSize);
			}
			else
			{
				assert(size == VERT_NUM);
				for (i = 0; i < FACE_NUM; i++) // number of faces
				{
					int count = CellType::FACE_INDEX_COUNT[i]; // this face's number of vertices 
					for (j = 0; j < count; j++) {
						face[j] = volume[CellType::FACE_INDEX_ARRAY[i][j]];
					}
					faceIds[i] = this->AddFace(face, count);
					this->ReferenceCountOfFace[faceIds[i]]++;
				}
				this->FaceIds->AddIds(faceIds, FACE_NUM);
			}
		}

		if (!this->NotBuild(B_EDGE))
		{
			std::set<igIndex> st;
			int nface = this->GetVolumeFaceIds(volumeId, faceIds);
			for (j = 0; j < nface; j++)
			{
				int nedge = this->GetFaceEdgeIds(faceIds[j], edgeIds);
				for (k = 0; k < nedge; k++)
				{
					st.insert(edgeIds[k]);
				}
			}
			j = 0;
			for (auto id : st) {
				edgeIds[j++] = id;
			}
			this->EdgeIds->AddIds(edgeIds, j);
		}

		return volumeId;
	}
	void GarbageCollection(bool delete_isolated_vertices = true) override
	{
		igIndex i, j, vertId, edgeId, faceId, volumeId;
		igIndex ids[64]{}, nids;
		vertId = edgeId = faceId = volumeId = 0;

		std::vector<igIndex> vertMap(this->GetNumberOfPoints());
		for (i = 0; i < this->GetNumberOfPoints(); i++) {
			if (!IsValidVert(i)) continue;
			if (delete_isolated_vertices && this->ReferenceCountOfVertex[i] == 0) continue;
			if (i != vertId) {
				this->Points->SetPoint(vertId, this->Points->GetPoint(i));
			}
			vertMap[i] = vertId;
			this->ReferenceCountOfVertex[vertId] = this->ReferenceCountOfVertex[i];
			vertId++;
		}
		this->Points->Resize(vertId);
		this->ReferenceCountOfVertex.resize(vertId);
		DelMask[VERT]->Reset();
		DelMask[VERT]->Init(vertId);

		igIndex* Data = this->Edges->GetRawPointer();
		std::vector<igIndex> edgeMap(this->GetNumberOfEdges());
		for (i = 0; i < this->GetNumberOfEdges(); i++) {
			if (!IsValidEdge(i)) continue;
			Data[edgeId * 2] = vertMap[Data[i * 2]];
			Data[edgeId * 2 + 1] = vertMap[Data[i * 2 + 1]];
			edgeMap[i] = edgeId;
			this->ReferenceCountOfEdge[edgeId] = this->ReferenceCountOfEdge[i];
			edgeId++;
		}
		this->Edges->GetBuffer()->Resize(edgeId * 2);
		this->Edges->SetNumberOfCells(edgeId);
		this->ReferenceCountOfEdge.resize(edgeId);
		DelMask[EDGE]->Reset();
		DelMask[EDGE]->Init(edgeId);


		Data = this->Faces->GetRawPointer();
		igIndex* EdgeIdsData = this->FaceEdgeIds->GetRawPointer();
		std::vector<igIndex> faceMap(this->GetNumberOfFaces());
		if constexpr (FACE_CHECK(IG_POLYGON)) 
		{
			igIndex* Offset = this->Faces->GetOffsetRawPointer();
			igIndex* EdgeIdsOffset = this->FaceEdgeIds->GetOffsetRawPointer();
			igIndex maxId = 0, maxId2 = 0;
			for (i = 0; i < this->GetNumberOfFaces(); i++) {
				if (!IsValidFace(i)) continue;
				Offset[faceId] = maxId;
				EdgeIdsOffset[faceId] = maxId2;
				nids = this->Faces->GetCell(i, ids);
				for (j = 0; j < nids; j++) {
					Data[maxId++] = vertMap[ids[j]];
				}
				nids = this->FaceEdgeIds->GetIds(i, ids);
				for (j = 0; j < nids; j++) {
					EdgeIdsData[maxId2++] = edgeMap[ids[j]];
				}
				faceMap[i] = faceId;
				faceId++;
			}
			Offset[faceId] = maxId;
			EdgeIdsOffset[faceId] = maxId2;
			this->Faces->GetBuffer()->Resize(maxId);
			this->Faces->GetOffset()->Resize(faceId + 1);

			this->FaceEdgeIds->GetBuffer()->Resize(maxId2);
			this->FaceEdgeIds->GetOffset()->Resize(faceId + 1);
		}
		else {
			for (i = 0; i < this->GetNumberOfFaces(); i++) {
				if (!IsValidFace(i)) continue;
				nids = this->Faces->GetCell(i, ids);
				for (j = 0; j < FACE_VERT_NUM; j++) {
					Data[faceId * FACE_VERT_NUM + j] = vertMap[ids[j]];
				}
				nids = this->FaceEdgeIds->GetIds(i, ids);
				for (j = 0; j < FACE_EDGE_NUM; j++) {
					EdgeIdsData[faceId * FACE_EDGE_NUM + j] = edgeMap[ids[j]];
				}
				faceMap[i] = faceId;
				faceId++;
			}
			this->Faces->GetBuffer()->Resize(faceId * FACE_VERT_NUM);
			this->FaceEdgeIds->GetBuffer()->Resize(faceId * FACE_EDGE_NUM);
		}
		this->Faces->SetNumberOfCells(faceId);
		this->FaceEdgeIds->SetNumberOfIds(faceId);
		DelMask[FACE]->Reset();
		DelMask[FACE]->Init(faceId);


		Data = this->Volumes->GetRawPointer();
		EdgeIdsData = this->EdgeIds->GetRawPointer();
		igIndex* FaceIdsData = this->FaceIds->GetRawPointer();
		if constexpr (CELL_CHECK(IG_POLYHEDRON))
		{
			igIndex* Offset = this->Volumes->GetOffsetRawPointer();
			igIndex* EdgeIdsOffset = this->EdgeIds->GetOffsetRawPointer();
			igIndex* FaceIdsOffset = this->FaceIds->GetOffsetRawPointer();
			igIndex maxId = 0, maxId1 = 0, maxId2 = 0;
			for (i = 0; i < this->GetNumberOfFaces(); i++) {
				if (!IsValidVolume(i)) continue;
				Offset[volumeId] = maxId;
				EdgeIdsOffset[volumeId] = maxId1;
				FaceIdsOffset[volumeId] = maxId2;
				nids = this->Volumes->GetCell(i, ids);
				for (j = 0; j < nids; j++) {
					Data[maxId++] = vertMap[ids[j]];
				}
				nids = this->EdgeIds->GetIds(i, ids);
				for (j = 0; j < nids; j++) {
					EdgeIdsData[maxId1++] = edgeMap[ids[j]];
				}
				nids = this->FaceIds->GetIds(i, ids);
				for (j = 0; j < nids; j++) {
					FaceIdsData[maxId2++] = edgeMap[ids[j]];
				}
				volumeId++;
			}
			Offset[volumeId] = maxId;
			EdgeIdsOffset[volumeId] = maxId1;
			FaceIdsOffset[volumeId] = maxId2;
			this->Faces->GetBuffer()->Resize(maxId);
			this->Faces->GetOffset()->Resize(faceId + 1);

			this->EdgeIds->GetBuffer()->Resize(maxId1);
			this->EdgeIds->GetOffset()->Resize(faceId + 1);

			this->FaceIds->GetBuffer()->Resize(maxId2);
			this->FaceIds->GetOffset()->Resize(faceId + 1);
		}
		else
		{
			for (i = 0; i < this->GetNumberOfVolumes(); i++) {
				if (!IsValidVolume(i)) continue;
				nids = this->Volumes->GetCell(i, ids);
				for (j = 0; j < VERT_NUM; j++) {
					Data[volumeId * VERT_NUM + j] = vertMap[ids[j]];
				}
				nids = this->FaceIds->GetIds(i, ids);
				for (j = 0; j < FACE_NUM; j++) {
					FaceIdsData[volumeId * FACE_NUM + j] = faceMap[ids[j]];
				}
				nids = this->EdgeIds->GetIds(i, ids);
				for (j = 0; j < EDGE_NUM; j++) {
					EdgeIdsData[volumeId * EDGE_NUM + j] = edgeMap[ids[j]];
				}
				volumeId++;
			}
			this->Volumes->GetBuffer()->Resize(volumeId * VERT_NUM);
			this->FaceIds->GetBuffer()->Resize(volumeId * FACE_NUM);
			this->EdgeIds->GetBuffer()->Resize(volumeId * EDGE_NUM);
		}
		this->Volumes->SetNumberOfCells(volumeId);
		this->FaceIds->SetNumberOfIds(volumeId);
		this->EdgeIds->SetNumberOfIds(volumeId);
		DelMask[VOLUME]->Reset();
		DelMask[VOLUME]->Init(volumeId);

		//delete this->Tables[VERT2EDGE];
		//this->Tables[VERT2EDGE] = nullptr;
		//this->BuildVertToEdgeLink();

		//delete this->Tables[VERT2FACE];
		//this->Tables[VERT2FACE] = nullptr;
		//this->BuildVertToFaceLink();

		//delete this->Tables[VERT2VOLUME];
		//this->Tables[VERT2VOLUME] = nullptr;
		//this->BuildVertToVolumeLink();

		//delete this->Tables[EDGE2FACE];
		//this->Tables[EDGE2FACE] = nullptr;
		//this->BuildEdgeToFaceLink();

		//delete this->Tables[EDGE2VOLUME];
		//this->Tables[EDGE2VOLUME] = nullptr;
		//this->BuildEdgeToVolumeLink();

		//delete this->Tables[FACE2VOLUME];
		//this->Tables[FACE2VOLUME] = nullptr;
		//this->BuildFaceToVolumeLink();
	}

protected:
	iGameGenericVolumeMesh() {};

	iGameCellArray<iGameEdge>* Edges{ nullptr };
	iGameCellArray<FaceType>* Faces{ nullptr };
	iGameCellArray<CellType>* Volumes{ nullptr };

	iGameIdsArray* FaceEdgeIds{ nullptr };
	iGameIdsArray* FaceIds{ nullptr };
    iGameIdsArray* EdgeIds{ nullptr };
};

template<class CellType, class FaceType>
inline iGameGenericVolumeMesh<CellType, FaceType>::~iGameGenericVolumeMesh()
{
	delete this->Edges;
	delete this->Faces;
	delete this->FaceEdgeIds;
	delete this->FaceIds;
	delete this->EdgeIds;
}

template<class CellType, class FaceType>
inline void iGameGenericVolumeMesh<CellType, FaceType>::InitElements(iGameDataSet* DataSet)
{
	this->SuperClass::InitElements(DataSet);

	if constexpr (CELL_CHECK(IG_TETRA)) {
		this->Volumes = DataSet->GetTetras();
		this->SetMeshType(Tetra);
	}
	else if constexpr (CELL_CHECK(IG_HEXAHEDRON)) {
		this->Volumes = DataSet->GetHexahedrons();
		this->SetMeshType(Hex);
	}
	else if constexpr (CELL_CHECK(IG_PRISM)) {
		this->Volumes = DataSet->GetPrisms();
		this->SetMeshType(Prism);
	}
	else if constexpr (CELL_CHECK(IG_PYRAMID)) {
		this->Volumes = DataSet->GetPyramids();
		this->SetMeshType(Pyramid);
	}
	else if constexpr (CELL_CHECK(IG_POLYHEDRON)) {
		this->Volumes = iGameCellArray<iGamePolyhedron>::New();
		this->SetMeshType(Hybrid);
		igIndex i, ncells;
		igIndex cell[64]{ 0 };
		if (DataSet->GetNumberOfTetras()) {
			iGameCellArray<iGameTetra>* Tetras = DataSet->GetTetras();
			for (i = 0; i < DataSet->GetNumberOfTetras(); i++) {
				ncells = Tetras->GetCell(i, cell);
				cell[ncells++] = IG_TETRA;
				this->Volumes->AddCell(cell, ncells);
			}
			DataSet->DeleteTetras();
		}
		if (DataSet->GetNumberOfHexahedrons()) {
			iGameCellArray<iGameHexahedron>* Hexahedron = DataSet->GetHexahedrons();
			for (i = 0; i < DataSet->GetNumberOfHexahedrons(); i++) {
				ncells = Hexahedron->GetCell(i, cell);
				cell[ncells++] = IG_HEXAHEDRON;
				this->Volumes->AddCell(cell, ncells);
			}
			DataSet->DeleteHexahedrons();
		}
		if (DataSet->GetNumberOfPrisms()) {
			iGameCellArray<iGamePrism>* Prism = DataSet->GetPrisms();
			for (i = 0; i < DataSet->GetNumberOfPrisms(); i++) {
				ncells = Prism->GetCell(i, cell);
				cell[ncells++] = IG_PRISM;
				this->Volumes->AddCell(cell, ncells);
			}
			DataSet->DeletePrisms();
		}
		if (DataSet->GetNumberOfPyramids()) {
			iGameCellArray<iGamePyramid>* Pyramid = DataSet->GetPyramids();
			for (i = 0; i < DataSet->GetNumberOfPyramids(); i++) {
				ncells = Pyramid->GetCell(i, cell);
				cell[ncells++] = IG_PYRAMID;
				this->Volumes->AddCell(cell, ncells);
			}
			DataSet->DeletePyramids();
		}
		if (DataSet->GetNumberOfPolyhedrons()) {
			iGameCellArray<iGamePolyhedron>* Polyhedrons = DataSet->GetPolyhedrons();
			for (i = 0; i < DataSet->GetNumberOfPolyhedrons(); i++) {
				ncells = Polyhedrons->GetCell(i, cell);
				this->Volumes->AddCell(cell, ncells);
			}
			DataSet->DeletePolyhedrons();
		}
		DataSet->SetPolyhedrons(this->Volumes);
	}
}

IGAME_NAMESPACE_END
#endif