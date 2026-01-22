#ifndef iGameVolumeMesh_h
#define iGameVolumeMesh_h

#include "iGameVolumeMeshBase.h"

IGAME_NAMESPACE_BEGIN

class iGameVolumeMesh : public iGameVolumeMeshBase {
	iGameDefineNewObjectMacro(iGameVolumeMesh, iGameVolumeMeshBase);
	
public:
	~iGameVolumeMesh() {}

	enum MeshType {
		None,
		Tetra,
		Hex,
		Prism,
		Pyramid,
		Hybrid
	};

	virtual iGameEdge GetEdge(igIndex edgeId) const = 0;
	virtual iGameFace GetFace(igIndex faceId) const = 0;
	virtual iGameVolume GetVolume(igIndex volumeId) const = 0;

	virtual igIndex AddVertex(const Point& v) = 0;
	virtual igIndex AddEdge(igIndex vertId1, igIndex vertId2) = 0;
	virtual igIndex AddFace(igIndex* face, igIndex size) = 0;
	virtual igIndex AddVolume(igIndex* volume, igIndex size) = 0;

	virtual void GarbageCollection(bool delete_isolated_vertices = true) = 0;
	virtual void SetMeshType(MeshType type) { this->Type = type; }
	virtual int GetMeshType() const { return this->Type; }

protected:
	iGameVolumeMesh() {};

	MeshType Type{ None };
};

IGAME_NAMESPACE_END
#endif