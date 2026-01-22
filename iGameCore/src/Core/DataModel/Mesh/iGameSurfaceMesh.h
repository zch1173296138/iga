#ifndef iGameSurfaceMesh_h
#define iGameSurfaceMesh_h

#include "iGameSurfaceMeshBase.h"

IGAME_NAMESPACE_BEGIN
class iGameSurfaceMesh : public iGameSurfaceMeshBase {
	iGameDefineNewObjectMacro(iGameSurfaceMesh, iGameSurfaceMeshBase);
public:
	~iGameSurfaceMesh() {};

	enum MeshType {
		Triangle,
		Quad,
		Polygon
	};

	double GetEdgeLength(igIndex edgeId);

	virtual iGameEdge GetEdge(igIndex edgeId) const = 0;
	virtual iGameFace GetFace(igIndex faceId) const = 0;

	virtual igIndex AddVertex(const Point& v) = 0;
	virtual igIndex AddEdge(igIndex vert_id1, igIndex vert_id2) = 0;
	virtual igIndex AddFace(igIndex* face, igIndex nface) = 0;

	virtual void GarbageCollection(bool delete_isolated_vertices = true) = 0;
	virtual int GetMeshType() const { return this->Type; }

protected:
	iGameSurfaceMesh() { };

	MeshType Type;
};

inline double iGameSurfaceMesh::GetEdgeLength(igIndex edgeId)
{
	iGameEdge e = this->GetEdge(edgeId);
	Point v0 = GetPoint(e.v(0));
	Point v1 = GetPoint(e.v(1));
	return (v1 - v0).Norm();
}
IGAME_NAMESPACE_END
#endif