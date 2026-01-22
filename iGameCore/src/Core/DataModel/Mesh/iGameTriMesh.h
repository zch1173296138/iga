#ifndef iGameTriMesh_h
#define iGameTriMesh_h

#include "iGameGenericSurfaceMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameTriMesh : public iGameGenericSurfaceMesh<iGameTriangle> {
	typedef iGameGenericSurfaceMesh<iGameTriangle> SuperType;
	iGameDefineNewObjectMacro(iGameTriMesh, SuperType);
	GET_FACE_TYPE(Triangle);

public:
	static iGameTriMesh* New() { return new iGameTriMesh; }
	~iGameTriMesh() {}

	void Mapping() override;
	void MappingWithCellColor();

	Vector3d GetFaceNormal(igIndex faceId);
	double GetFaceQuality(igIndex faceId);
	double GetFaceArea(igIndex faceId);

	// 获取顶点的对边
	igIndex GetSideOppositeVertex(igIndex vertId, igIndex faceId);

	// 边坍缩
	bool IsCollapsable(igIndex edgeId);
	void CollapseEdge(igIndex edgeId);

protected:
	iGameTriMesh() {}
};

inline void iGameTriMesh::Mapping()
{
	this->RenderData->SetTriData(this->Faces->GetRawPointer(), this->GetNumberOfFaces());

}
inline void iGameTriMesh::MappingWithCellColor() {
	delete tmpTris;
	tmpTris = iGameIntArray::New();
	int fcnt = this->GetNumberOfFaces();
	tmpTris->Resize(fcnt * 3);
	for (int i = 0; i < fcnt; i++) {
		tmpTris->AddValue(i * 3 + 0);
		tmpTris->AddValue(i * 3 + 1);
		tmpTris->AddValue(i * 3 + 2);
	}
	this->RenderData->SetTriData(tmpTris->GetRawPointer(), this->GetNumberOfFaces());
}
inline Vector3d iGameTriMesh::GetFaceNormal(igIndex fh)
{
	auto f = this->GetFace(fh);
	Point v0 = GetPoint(f.v(0));
	Point v1 = GetPoint(f.v(1));
	Point v2 = GetPoint(f.v(2));
	return  CrossProduct(v1 - v0, v2 - v0).Normalized();
}

inline double iGameTriMesh::GetFaceArea(igIndex faceId)
{
	auto f = this->GetTriangle(faceId);
	Point v0 = this->GetPoint(f.v0());
	Point v1 = this->GetPoint(f.v1());
	Point v2 = this->GetPoint(f.v2());
	return  CrossProduct(v1 - v0, v2 - v0).Norm() * 0.5;
}

inline double iGameTriMesh::GetFaceQuality(igIndex faceId)
{
	auto f = this->GetTriangle(faceId);
	Point v0 = this->GetPoint(f.v0());
	Point v1 = this->GetPoint(f.v1());
	Point v2 = this->GetPoint(f.v2());

	Vector3f d10 = v1 - v0;
	Vector3f d20 = v2 - v0;
	Vector3f d12 = v1 - v2;

	Vector3f normal = CrossProduct(d10, d20);

	double a = normal.Norm();
	if (a == 0) return 0;
	double b = std::max(d10.SquaredNorm(), std::max(d20.SquaredNorm(), d12.SquaredNorm()));
	if (b == 0) return 0;
	return a / b;
}

inline igIndex iGameTriMesh::GetSideOppositeVertex(igIndex vertId, igIndex faceId) {
	auto f = this->GetTriangle(faceId);
	int i = 0;
	while (f.v(i) != vertId && i < 3) i++;
	if (i == 3) return -1;
	return f.e((i + 1) % 3);
}

inline bool iGameTriMesh::IsCollapsable(igIndex edgeId) {
	if (!this->Status || !IsValidEdge(edgeId))
	{
		return false;
	}

	igIndex e[2];
	this->Edges->GetCell(edgeId, e);

	// 如果两个顶点在边界，边却没在边界，则不能坍缩
	if (IsOnBoundaryVert(e[0]) && IsOnBoundaryVert(e[1]) && !IsOnBoundaryEdge(edgeId))
	{
		return false;
	}

	// 只有两个顶点的邻接顶点的交集个数小于2，才能坍缩
	Links link1 = this->GetVertNeighborVerts(e[0]);
	Links link2 = this->GetVertNeighborVerts(e[1]);
	int count = 0;
	for (int i = 0; i < link1.Size; i++) {
		for (int j = 0; j < link2.Size; j++) {
			if (link1[i] == link2[j]) {
				count++;
			}
		}
	}
	return (count <= 2);
}

inline void iGameTriMesh::CollapseEdge(igIndex edgeId) {
	assert(IsCollapsable(edgeId) && "please call IsCollapsable before CollapseEdge");

	igIndex e[2];
	this->Edges->GetCell(edgeId, e);
	igIndex from = e[0];
	igIndex to = e[1];

	if (this->GetDegree(from) == 1)
	{
		DeleteVertex(from);
		return;
	}
	if (this->GetDegree(to) == 1)
	{
		DeleteVertex(to);
		return;
	}

	auto GetOppoFaceId = [&](igIndex edgeId, igIndex faceId) -> igIndex {
		Links link = this->GetEdgeNeighborFaces(edgeId);
		if (link.Size < 2) {
			return -1;
		}
		return link[0] + link[1] - faceId;
		};

	struct Nei {
		igIndex eid[2], fid[2];
		void swap() {
			std::swap(eid[0], eid[1]);
			std::swap(fid[0], fid[1]);
		}
	}nei[2];

	igIndex ovids[2]{};
	Links e2f = this->GetEdgeNeighborFaces(edgeId);
	for (int i = 0; i < e2f.Size; i++) {
		igIndex fid = e2f[i];
		auto f = this->GetTriangle(fid);

		// 该边对应的顶点id
		ovids[i] = f.v(0) + f.v(1) + f.v(2) - from - to;

		int k = 0;
		for (int j = 0; j < 3; j++) {
			if (f.e(j) != edgeId) {
				nei[i].eid[k] = f.e(j);
				nei[i].fid[k] = GetOppoFaceId(f.e(j), fid);
				k++;
			}
		}

		igIndex te[2];
		for (int j = 0; j < 3; j++) {
			this->Edges->GetCell(f.e(j), te);
			if ((te[0] == ovids[i] && te[1] == from) || (te[1] == ovids[i] && te[0] == from)) {
				if (f.e(j) == nei[i].eid[1]) {
					nei[i].swap();
				}
				break;
			}
		}

		if (nei[i].fid[0] != -1 || nei[i].fid[1] != -1)
		{
			this->VertexDegree[ovids[i]]--;
		}

		if (!this->Face2FaceNotBuild() && nei[i].fid[0] != -1 && nei[i].fid[1] != -1)
		{
			this->Tables[FACE2FACE]->InsertLink(nei[i].fid[0], nei[i].fid[1]);
			this->Tables[FACE2FACE]->InsertLink(nei[i].fid[1], nei[i].fid[0]);
		}

		if (nei[i].fid[0] != -1)
		{
			igIndex* t = this->E2FTable->GetIds(nei[i].eid[1]);
			if (t[0] == fid) t[0] = nei[i].fid[0];
			else if (t[1] == fid) t[1] = nei[i].fid[0];
			if (t[0] == -1) {
				std::swap(t[0], t[1]);
			}

			auto of = this->GetTriangle(nei[i].fid[0]);
			for (int j = 0; j < 3; j++) {
				if (of.e(j) == nei[i].eid[0]) {
					of.e(j) = f.e(0) + f.e(1) + f.e(2) - edgeId - nei[i].eid[0];
					break;
				}
			}
		}

		this->DelMask[EDGE]->MarkDeleted(nei[i].eid[0]);
		this->DelMask[FACE]->MarkDeleted(fid);
	}

	Links v2f = this->GetVertNeighborFaces(from);
	for (int i = 0; i < v2f.Size; i++) {
		auto f = this->GetTriangle(v2f[i]);
		bool flag = true;
		for (int j = 0; j < e2f.Size; j++) {
			if (v2f[i] == e2f[j]) {
				flag = false;
				break;
			}
		}
		if (flag) {
			this->Tables[VERT2FACE]->InsertLink(to, v2f[i]);
			for (int j = 0; j < 3; j++) {
				if (f.v(j) == from) {
					f.v(j) = to;
					break;
				}
			}
		}
	}

	Links v2e = this->GetVertNeighborEdges(from);
	for (int i = 0; i < v2e.Size; i++) {
		auto edge = this->GetEdge(v2e[i]);

		igIndex vid = edge.v(0) + edge.v(1) - from;
		bool flag = true;
		for (int j = 0; j < e2f.Size; j++) {
			if (vid == ovids[j]) {
				flag = false;
				break;
			}
		}
		if (flag) {
			this->VertexDegree[to]++;
			this->Tables[VERT2EDGE]->InsertLink(to, v2e[i]);
		}

		if (edge.v0() == from) {
			edge.v0() = to;
		}
		else {
			edge.v1() = to;
		}
	}
	this->VertexDegree[to] -= 2;
	this->DelMask[VERT]->MarkDeleted(from);
	this->DelMask[EDGE]->MarkDeleted(edgeId);
}
IGAME_NAMESPACE_END
#endif