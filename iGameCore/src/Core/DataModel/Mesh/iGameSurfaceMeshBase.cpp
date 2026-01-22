#include "iGameSurfaceMeshBase.h"
#include "iGameSurfaceMeshBase.h"

IGAME_NAMESPACE_BEGIN

iGameSurfaceMeshBase::~iGameSurfaceMeshBase()
{
	for (int i = 0; i < NUM_NEIGHBOR; i++) {
		delete this->Tables[i];
	}
	delete this->E2FTable;
}

Links iGameSurfaceMeshBase::GetVertNeighborVerts(igIndex vertId)
{
	if (!this->Tables[VERT2EDGE]) {
		igError("Neighbors VERT2EDGE is not built");
	}

	Links link = this->Tables[VERT2EDGE]->GetLinks(vertId);
	igIndex e[8];

	if (this->Status) {
		int k = 0;
		for (int i = 0; i < link.Size; i++) {
			this->GetEdgeVertIds(link[i], e);
			if (IsValidEdge(link[i])) {
				link[k] = (e[0] + e[1] - vertId);
				k++;
			}
		}
		link.Size = k;
	}
	else {
		for (int i = 0; i < link.Size; i++) {
			this->GetEdgeVertIds(link[i], e);
			link[i] = (e[0] + e[1] - vertId);
		}
	}

	return link;
}
Links iGameSurfaceMeshBase::GetVertNeighborEdges(igIndex vertId)
{
	if (!this->Tables[VERT2EDGE]) {
		igError("Neighbors VERT2EDGE is not built");
	}

	Links link = this->Tables[VERT2EDGE]->GetLinks(vertId);

	if (this->Status) {
		int k = 0;
		for (int i = 0; i < link.Size; i++) {
			igIndex edgeId = link[i];
			if (IsValidEdge(edgeId)) {
				link[k++] = edgeId;
			}
		}
		link.Size = k;
	}

	return link;
}
Links iGameSurfaceMeshBase::GetVertNeighborFaces(igIndex vertId)
{
	if (!this->Tables[VERT2FACE]) {
		igError("Neighbors VERT2FACE is not built");
	}

	Links link = this->Tables[VERT2FACE]->GetLinks(vertId);

	if (this->Status) {
		int k = 0;
		for (int i = 0; i < link.Size; i++) {
			igIndex faceId = link[i];
			if (IsValidFace(faceId)) {
				link[k++] = faceId;
			}
		}
		link.Size = k;
	}

	return link;
}
Links iGameSurfaceMeshBase::GetEdgeNeighborFaces(igIndex edgeId)
{
	if (!this->E2FTable) {
		igError("Neighbors EDGE2FACE is not built");
	}

	Links link;
	igIndex cell[2], ncell, i;
	ncell = this->E2FTable->GetIds(edgeId, cell);
	for (i = 0; i < ncell; i++) {
		if (cell[i] != -1) {
			link.Insert(cell[i]);
		}
	}

	if (this->Status) {
		int k = 0;
		for (int i = 0; i < link.Size; i++) {
			igIndex faceId = link[i];
			if (IsValidFace(faceId)) {
				link[k++] = faceId;
			}
		}
		link.Size = k;
	}

	return link;
}
Links iGameSurfaceMeshBase::GetFaceNeighborFaces(igIndex faceId)
{
	if (!this->Tables[FACE2FACE]) {
		igError("Neighbors FACE2FACE is not built");
	}

	Links link = this->Tables[FACE2FACE]->GetLinks(faceId);

	if (this->Status) {
		int k = 0;
		for (int i = 0; i < link.Size; i++) {
			igIndex faceId = link[i];
			if (IsValidFace(faceId)) {
				link[k++] = faceId;
			}
		}
		link.Size = k;
	}

	return link;
}
Links iGameSurfaceMeshBase::GetEdgeRingFaces(igIndex edgeId) {
	igIndex e[2];
	this->GetEdgeVertIds(edgeId, e);
	Links link1 = this->GetVertNeighborFaces(e[0]);
	Links link2 = this->GetVertNeighborFaces(e[1]);
	Links link3 = this->GetEdgeNeighborFaces(edgeId);

	Links link;
	for (int i = 0; i < link1.Size; i++) {
		link.Insert(link1[i]);
	}
	for (int i = 0; i < link2.Size; i++) {
		bool flag = true;
		for (int j = 0; j < link3.Size; j++) {
			if (link2[i] == link3[j]) {
				flag = false;
				break;
			}
		}
		if (flag) link.Insert(link2[i]);
	}
	return link;
}

igIndex iGameSurfaceMeshBase::GetVertFromEdge(igIndex vertId, igIndex edgeId)
{
	igIndex e[2];
	this->GetEdgeVertIds(edgeId, e);
	if (e[0] == vertId) return e[1];
	else if (e[1] == vertId) return e[0];
	return (-1);
}

bool iGameSurfaceMeshBase::IsOnBoundaryVert(igIndex vertId) {
	if (meshBvids.count(vertId))
		return true;
	// 如果相邻面的数量比相邻边的数量少1，说明是在边界上
	//int nNeiEdges = this->GetVertNeighborEdges(vertId).Size;
	int nNeiEdges = this->GetDegree(vertId);
	int nNeiFaces = this->GetVertNeighborFaces(vertId).Size;
	if (nNeiEdges == 0 || nNeiFaces == 0) return true; // 孤立点
	return nNeiFaces == nNeiEdges - 1;
}
bool iGameSurfaceMeshBase::IsOnBoundaryEdge(igIndex edgeId) {
	if (meshBeids.count(edgeId))
		return true;
	Links link = this->GetEdgeNeighborFaces(edgeId);
	return link.Size == 1;
}
bool iGameSurfaceMeshBase::IsOnBoundaryFace(igIndex faceId) {
	igIndex edgeIds[16], ncell;
	ncell = this->GetFaceEdgeIds(faceId, edgeIds);
	for (int i = 0; i < ncell; i++) {
		if (this->IsOnBoundaryEdge(edgeIds[i])) {
			return true;
		}
	}
	return false;
}

void iGameSurfaceMeshBase::RequestCellStatus()
{
	if (this->Status)
	{
		return;
	}
	this->Status = true;
	this->DelMask.Init(3);
	if (NotBuild(B_EDGE))
	{
		this->BuildEdges();
	}
	if (NotBuild(B_VERT2EDGE))
	{
		this->BuildVertToEdgeLink();
	}
	if (NotBuild(B_VERT2FACE))
	{
		this->BuildVertToFaceLink();
	}
	if (NotBuild(B_EDGE2FACE))
	{
		this->BuildEdgeToFaceLink();
	}
	this->Tables[VERT2EDGE]->RequestStatus();
	this->Tables[VERT2FACE]->RequestStatus();
	if (!NotBuild(B_FACE2FACE))
	{
		this->Tables[FACE2FACE]->RequestStatus();
	}
	this->DelMask[VERT]->Init(this->GetNumberOfPoints());
	this->DelMask[EDGE]->Init(this->GetNumberOfEdges());
	this->DelMask[FACE]->Init(this->GetNumberOfFaces());
}

bool iGameSurfaceMeshBase::IsValidVert(igIndex vertId)
{
	return vertId >= 0 && !this->DelMask[VERT]->IsDeleted(vertId);
}
bool iGameSurfaceMeshBase::IsValidEdge(igIndex edgeId)
{
	return edgeId >= 0 && !this->DelMask[EDGE]->IsDeleted(edgeId);
}
bool iGameSurfaceMeshBase::IsValidFace(igIndex faceId)
{
	return faceId >= 0 && !this->DelMask[FACE]->IsDeleted(faceId);
}

igIndex iGameSurfaceMeshBase::GetEdgeId(igIndex vertId1, igIndex vertId2)
{
	igIndex index, search;
	index = vertId1;
	search = vertId2;

	if (index >= this->GetNumberOfPoints() ||
		search >= this->GetNumberOfPoints() ||
		NotBuild(B_EDGE) || NotBuild(B_EDGE2FACE))
	{
		return (-1);
	}

	igIndex e[2];
	Links link = this->GetVertNeighborEdges(index);
	for (int i = 0; i < link.Size; i++)
	{
		igIndex edgeId = link[i];
		this->GetEdgeVertIds(edgeId, e);
		if (index + search == e[0] + e[1]) {
			return edgeId;
		}
	}
	return (-1);
}
igIndex iGameSurfaceMeshBase::GetFaceId(igIndex* face, int size)
{
	igIndex i, j, k, sum = 0;

	if (NotBuild(B_VERT2FACE))
	{
		return (-1);
	}

	for (i = 0; i < size; i++) {
		if (face[i] >= this->GetNumberOfPoints()) {
			return (-1);
		}
		sum += face[i];
	}

	igIndex f[16];
	igIndex ncell;
	Links link = this->GetVertNeighborFaces(face[0]);
	for (i = 0; i < link.Size; i++)
	{
		igIndex faceId = link[i];
		igIndex index_sum = 0;
		ncell = this->GetFaceVertIds(faceId, f);
		for (j = 0; j < ncell; j++)
		{
			index_sum += f[j];
		}
		if (sum == index_sum)
		{
			int s = 0;
			for (j = 1; j < size; j++) {
				for (k = 1; k < size; k++) {
					if (face[j] == f[k]) {
						s++;
						break;
					}
				}
			}
			if (s == size - 1) return faceId;
		}
	}
	return (-1);
}

void iGameSurfaceMeshBase::DeleteFace(igIndex faceId, bool delete_isolated_vertices)
{
	if (!IsValidFace(faceId)) return;

	igIndex ids[16], nids, e[2], ne;
	nids = this->GetFaceEdgeIds(faceId, ids);
	//std::cout<<"nids:"<<nids<<'\n';
	for (int i = 0; i < nids; i++) {
		ne = this->E2FTable->GetIds(ids[i], e);
		if (e[0] == faceId) {
			this->E2FTable->SetId(ids[i] * 2, e[1]);
			this->E2FTable->SetId(ids[i] * 2 + 1, -1);
		}
		else if (e[1] == faceId) {
			this->E2FTable->SetId(ids[i] * 2 + 1, -1);
		}
		this->DeleteEdgeReference(ids[i], delete_isolated_vertices);
	}

	this->DelMask[FACE]->MarkDeleted(faceId);
}
void iGameSurfaceMeshBase::DeleteEdge(igIndex edgeId, bool delete_isolated_vertices)
{
	if (!IsValidEdge(edgeId)) return;

	Links link = this->GetEdgeNeighborFaces(edgeId);
	for (int i = 0; i < link.Size; i++)
	{
		this->DeleteFace(link[i], delete_isolated_vertices);
	}

	this->DelMask[EDGE]->MarkDeleted(edgeId);
}
void iGameSurfaceMeshBase::DeleteVertex(igIndex vertId, bool delete_isolated_vertices)
{
	if (!IsValidVert(vertId)) return;

	Links link = this->GetVertNeighborFaces(vertId);
	for (int i = 0; i < link.Size; i++)
	{
		this->DeleteFace(link[i], delete_isolated_vertices);
	}

	this->DelMask[VERT]->MarkDeleted(vertId);
}

void iGameSurfaceMeshBase::DeleteVertReference(igIndex vertId, bool delete_isolated_vertices) {
	this->VertexDegree[vertId]--;
	if (this->VertexDegree[vertId] == 0 && delete_isolated_vertices) {
		this->DelMask[VERT]->MarkDeleted(vertId);
	}
}

void iGameSurfaceMeshBase::DeleteEdgeReference(igIndex edgeId, bool delete_isolated_vertices) {
	this->EdgeDegree[edgeId]--;
	if (this->EdgeDegree[edgeId] == 0) {
		this->DelMask[EDGE]->MarkDeleted(edgeId);
		igIndex e[2], ne;
		ne = this->GetEdgeVertIds(edgeId, e);
		for (int i = 0; i < ne; i++) {
			this->DeleteVertReference(e[i], delete_isolated_vertices);
		}
	}
}
IGAME_NAMESPACE_END