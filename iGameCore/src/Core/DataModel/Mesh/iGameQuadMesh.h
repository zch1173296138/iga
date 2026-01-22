#ifndef iGameQuadMesh_h
#define iGameQuadMesh_h

#include "iGameGenericSurfaceMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameQuadMesh : public iGameGenericSurfaceMesh<iGameQuad> {
	typedef iGameGenericSurfaceMesh<iGameQuad> SuperType;
	iGameDefineNewObjectMacro(iGameQuadMesh, SuperType);
	GET_FACE_TYPE(Quad);

public:
	static iGameQuadMesh* New() { return new iGameQuadMesh; }
	~iGameQuadMesh() { }

	void Mapping() override;
	void MappingWithCellColor();
protected:
	iGameQuadMesh() { }
};

inline void iGameQuadMesh::Mapping()
{
	this->RenderData->SetQuadData(this->Faces->GetRawPointer(), this->GetNumberOfFaces());
}
inline void iGameQuadMesh::MappingWithCellColor() {
	delete tmpQuads;
	tmpQuads = iGameIntArray::New();
	int fcnt = this->GetNumberOfFaces();
	tmpQuads->Resize(fcnt * 4);
	for (int i = 0; i < fcnt; i++) {
		tmpQuads->AddValue(i * 4 + 0);
		tmpQuads->AddValue(i * 4 + 1);
		tmpQuads->AddValue(i * 4 + 2);
		tmpQuads->AddValue(i * 4 + 3);
	}
	this->RenderData->SetQuadData(tmpQuads->GetRawPointer(), this->GetNumberOfFaces());

}
IGAME_NAMESPACE_END
#endif