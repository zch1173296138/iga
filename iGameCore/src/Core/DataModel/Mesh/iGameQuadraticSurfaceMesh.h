#ifndef iGameQuadraticSurfaceMesh_h
#define iGameQuadraticSurfaceMesh_h

#include "iGameSurfaceMeshBase.h"

IGAME_NAMESPACE_BEGIN

// TODO: 二次表面网格
class iGameQuadraticSurfaceMesh : public iGameSurfaceMeshBase {
	iGameDefineNewObjectMacro(iGameQuadraticSurfaceMesh, iGameSurfaceMeshBase);
public:
	~iGameQuadraticSurfaceMesh() {};

protected:
	iGameQuadraticSurfaceMesh() { };
};
IGAME_NAMESPACE_END
#endif