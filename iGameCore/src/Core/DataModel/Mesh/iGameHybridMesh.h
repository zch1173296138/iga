#ifndef iGameHybridMesh_h
#define iGameHybridMesh_h

#include "iGameGenericVolumeMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameHybridMesh : public iGameGenericVolumeMesh<iGamePolyhedron, iGamePolygon> {
	typedef iGameGenericVolumeMesh<iGamePolyhedron, iGamePolygon> SuperType;
	iGameDefineNewObjectMacro(iGameHybridMesh, SuperType);

public:
	static iGameHybridMesh* New() { return new iGameHybridMesh; }
	~iGameHybridMesh() { }

	void Mapping() override
	{
		if (!this->Faces) {
			this->BuildFaces();
		}


		this->RenderData->SetTriData(this->Tris->GetRawPointer(), this->Tris->GetNumberOfTuples());
	}

protected:
	iGameHybridMesh() {
		Tris = iGameIntArray::New();
		Tris->SetNumberOfComponents(3);
	}
	iGameIntArray* Tris;
};
IGAME_NAMESPACE_END
#endif