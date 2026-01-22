#include "iGameVolumeMeshBase.h"

IGAME_NAMESPACE_BEGIN
iGameVolumeMeshBase::~iGameVolumeMeshBase()
{
    for (int i = 0; i < NUM_NEIGHBOR; i++) {
        delete this->Tables[i];
    }
    //delete this->F2VTable;
}

Links iGameVolumeMeshBase::GetVertNeighborVerts(igIndex vertId)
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
            if (IsValidEdge(link[k])) {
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
Links iGameVolumeMeshBase::GetVertNeighborEdges(igIndex vertId)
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
Links iGameVolumeMeshBase::GetVertNeighborFaces(igIndex vertId)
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

Links iGameVolumeMeshBase::GetVertNeighborVolumes(igIndex vertId)
{
    if (!this->Tables[VERT2VOLUME]) {
        igError("Neighbors VERT2VOLUME is not built");
    }

    Links link = this->Tables[VERT2VOLUME]->GetLinks(vertId);

    if (this->Status) {
        int k = 0;
        for (int i = 0; i < link.Size; i++) {
            igIndex volumeId = link[i];
            if (IsValidVolume(volumeId)) {
                link[k++] = volumeId;
            }
        }
        link.Size = k;
    }

    return link;
}

Links iGameVolumeMeshBase::GetEdgeNeighborFaces(igIndex edgeId)
{
    if (!this->Tables[EDGE2FACE]) {
        igError("Neighbors EDGE2FACE is not built");
    }

    Links link = this->Tables[EDGE2FACE]->GetLinks(edgeId);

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
Links iGameVolumeMeshBase::GetEdgeNeighborVolumes(igIndex edgeId)
{
    if (!this->Tables[EDGE2VOLUME]) {
        igError("Neighbors EDGE2VOLUME is not built");
    }

    Links link = this->Tables[EDGE2VOLUME]->GetLinks(edgeId);

    if (this->Status) {
        int k = 0;
        for (int i = 0; i < link.Size; i++) {
            igIndex volumeId = link[i];
            if (IsValidVolume(volumeId)) {
                link[k++] = volumeId;
            }
        }
        link.Size = k;
    }

    return link;
}
Links iGameVolumeMeshBase::GetFaceNeighborFaces(igIndex faceId)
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
Links iGameVolumeMeshBase::GetFaceNeighborVolumes(igIndex faceId)
{
    if (!this->Tables[FACE2VOLUME]) {
        igError("Neighbors FACE2VOLUME is not built");
    }

    Links link = this->Tables[FACE2VOLUME]->GetLinks(faceId);

    if (this->Status) {
        int k = 0;
        for (int i = 0; i < link.Size; i++) {
            igIndex volumeId = link[i];
            if (IsValidVolume(volumeId)) {
                link[k++] = volumeId;
            }
        }
        link.Size = k;
    }

    return link;
}
Links iGameVolumeMeshBase::GetFaceRingFaces(igIndex faceId)
{
    return Links();
}
Links iGameVolumeMeshBase::GetVolumeNeighborVolumes(igIndex volumeId)
{
    if (!this->Tables[VOLUME2VOLUME]) {
        igError("Neighbors VOLUME2VOLUME is not built");
    }

    Links link = this->Tables[VOLUME2VOLUME]->GetLinks(volumeId);

    if (this->Status) {
        int k = 0;
        for (int i = 0; i < link.Size; i++) {
            igIndex volumeId = link[i];
            if (IsValidVolume(volumeId)) {
                link[k++] = volumeId;
            }
        }
        link.Size = k;
    }

    return link;
}
Links iGameVolumeMeshBase::GetVolumeRingVolumes(igIndex volumeId)
{
    return Links();
}
Links iGameVolumeMeshBase::GetEdgeRingFaces(igIndex edgeId) {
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

bool iGameVolumeMeshBase::IsOnBoundaryVert(igIndex vertId) 
{
    Links link = this->GetVertNeighborEdges(vertId);
    for (int i = 0; i < link.Size; i++) {
        if (IsOnBoundaryEdge(link[i])) {
            return true;
        }
    }
    return false;
}
bool iGameVolumeMeshBase::IsOnBoundaryEdge(igIndex edgeId) 
{
    // 如果相邻体的数量比相邻面的数量少1，说明是在边界上
    int nNeiFaces = this->GetEdgeNeighborFaces(edgeId).Size;
    int nNeiVolumes = this->GetEdgeNeighborVolumes(edgeId).Size;
    if (nNeiFaces == 0 || nNeiVolumes == 0) return true;
    return nNeiVolumes == nNeiFaces - 1;
}
bool iGameVolumeMeshBase::IsOnBoundaryFace(igIndex faceId) 
{
    Links link = this->GetFaceNeighborVolumes(faceId);
    return link.Size == 1;
}
bool iGameVolumeMeshBase::IsOnBoundaryVolume(igIndex volumeId)
{
    igIndex faceIds[16], ncell;
    ncell = this->GetVolumeFaceIds(volumeId, faceIds);
    for (int i = 0; i < ncell; i++) {
        if (this->IsOnBoundaryFace(faceIds[i])) {
            return true;
        }
    }
    return false;
}

void iGameVolumeMeshBase::RequestCellStatus()
{
    if (this->Status)
    {
        return;
    }
    this->Status = true;
    this->DelMask.Init(4);
    if (NotBuild(B_FACE))
    {
        this->BuildFaces();
    }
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
    if (NotBuild(B_VERT2VOLUME))
    {
        this->BuildVertToVolumeLink();
    }
    if (NotBuild(B_EDGE2FACE))
    {
        this->BuildEdgeToFaceLink();
    }
    if (NotBuild(B_EDGE2VOLUME))
    {
        this->BuildEdgeToVolumeLink();
    }
    if (NotBuild(B_FACE2VOLUME))
    {
        this->BuildFaceToVolumeLink();
    }
    this->Tables[VERT2EDGE]->RequestStatus();
    this->Tables[VERT2FACE]->RequestStatus();
    this->Tables[VERT2VOLUME]->RequestStatus();
    this->Tables[EDGE2FACE]->RequestStatus();
    this->Tables[EDGE2VOLUME]->RequestStatus();
    this->Tables[FACE2VOLUME]->RequestStatus();

    this->DelMask[VERT]->Init(this->GetNumberOfPoints());
    this->DelMask[EDGE]->Init(this->GetNumberOfEdges());
    this->DelMask[FACE]->Init(this->GetNumberOfFaces());
    this->DelMask[VOLUME]->Init(this->GetNumberOfVolumes());
}

bool iGameVolumeMeshBase::IsValidVert(igIndex vertId)
{
    return !this->DelMask[VERT]->IsDeleted(vertId);
}
bool iGameVolumeMeshBase::IsValidEdge(igIndex edgeId)
{
    return !this->DelMask[EDGE]->IsDeleted(edgeId);
}
bool iGameVolumeMeshBase::IsValidFace(igIndex faceId)
{
    return !this->DelMask[FACE]->IsDeleted(faceId);
}
bool iGameVolumeMeshBase::IsValidVolume(igIndex volumeId)
{
    return !this->DelMask[VOLUME]->IsDeleted(volumeId);
}

igIndex iGameVolumeMeshBase::GetEdgeId(igIndex vertId1, igIndex vertId2)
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
igIndex iGameVolumeMeshBase::GetFaceId(igIndex* face, int size)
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

void iGameVolumeMeshBase::DeleteVolume(igIndex volumeId, bool delete_isolated_vertices)
{
    if (!IsValidVolume(volumeId)) return;

    igIndex ids[64], nids;
    nids = this->GetVolumeFaceIds(volumeId, ids);

    for (int i = 0; i < nids; i++) {
        this->DeleteFaceReference(ids[i], delete_isolated_vertices);
    }

    this->DelMask[VOLUME]->MarkDeleted(volumeId);
}
void iGameVolumeMeshBase::DeleteFace(igIndex faceId, bool delete_isolated_vertices)
{
    if (!IsValidFace(faceId)) return;

    Links link = this->GetFaceNeighborVolumes(faceId);
    for (int i = 0; i < link.Size; i++)
    {
        this->DeleteVolume(link[i], delete_isolated_vertices);
    }

    this->DelMask[FACE]->MarkDeleted(faceId);
}
void iGameVolumeMeshBase::DeleteEdge(igIndex edgeId, bool delete_isolated_vertices)
{
    if (!IsValidEdge(edgeId)) return;

    Links link = this->GetEdgeNeighborVolumes(edgeId);
    for (int i = 0; i < link.Size; i++)
    {
        this->DeleteVolume(link[i], delete_isolated_vertices);
    }

    this->DelMask[EDGE]->MarkDeleted(edgeId);
}
void iGameVolumeMeshBase::DeleteVertex(igIndex vertId, bool delete_isolated_vertices)
{
    if (!IsValidVert(vertId)) return;

    Links link = this->GetVertNeighborVolumes(vertId);
    for (int i = 0; i < link.Size; i++)
    {
        this->DeleteVolume(link[i], delete_isolated_vertices);
    }

    if (delete_isolated_vertices) {
        this->DelMask[VERT]->MarkDeleted(vertId);
    }
}

void iGameVolumeMeshBase::DeleteVertReference(igIndex vertId, bool delete_isolated_vertices) 
{
    this->ReferenceCountOfVertex[vertId]--;
    if (this->ReferenceCountOfVertex[vertId] == 0 && delete_isolated_vertices) {
        this->DelMask[VERT]->MarkDeleted(vertId);
    }
}
void iGameVolumeMeshBase::DeleteEdgeReference(igIndex edgeId, bool delete_isolated_vertices)
{
    this->ReferenceCountOfEdge[edgeId]--;
    if (this->ReferenceCountOfEdge[edgeId] == 0) {
        this->DelMask[EDGE]->MarkDeleted(edgeId);
        igIndex ids[64], nids;
        nids = this->GetEdgeVertIds(edgeId, ids);
        for (int i = 0; i < nids; i++) {
            this->DeleteVertReference(ids[i], delete_isolated_vertices);
        }
    }
}
void iGameVolumeMeshBase::DeleteFaceReference(igIndex faceId, bool delete_isolated_vertices)
{
    this->ReferenceCountOfFace[faceId]--;
    if (this->ReferenceCountOfFace[faceId] == 0) {
        this->DelMask[FACE]->MarkDeleted(faceId);
        igIndex ids[64], nids;
        nids = this->GetFaceEdgeIds(faceId, ids);
        for (int i = 0; i < nids; i++) {
            this->DeleteEdgeReference(ids[i], delete_isolated_vertices);
        }
    }
}
IGAME_NAMESPACE_END