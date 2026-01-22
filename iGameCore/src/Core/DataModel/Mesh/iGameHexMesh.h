#ifndef iGameHexMesh_h
#define iGameHexMesh_h

#include "iGameGenericVolumeMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameHexMesh : public iGameGenericVolumeMesh<iGameHexahedron, iGameQuad> {
	typedef iGameGenericVolumeMesh<iGameHexahedron, iGameQuad> SuperType;
	iGameDefineNewObjectMacro(iGameHexMesh, SuperType);
	
public:
	static iGameHexMesh* New() { return new iGameHexMesh; }
	~iGameHexMesh() { }

	void Mapping() override
	{
		if (!this->Faces) {
			this->BuildFaces();
		}
		this->RenderData->SetQuadData(this->Faces->GetRawPointer(), this->GetNumberOfFaces());
	}

	void MappingWithCellColor() {

		delete tmpQuads;
		tmpQuads = iGameIntArray::New();
		int ccnt = this->GetNumberOfFaces();
		tmpQuads->Resize(ccnt * 6 * 4);
		for (int i = 0; i < ccnt; i++) {
			for (int j = 0; j < 24; j++) {
				tmpQuads->AddValue(i * 24 + j);
			}
		}
		this->RenderData->SetQuadData(tmpQuads->GetRawPointer(), ccnt * 6);
	}
protected:
	iGameHexMesh() { }

};

IGAME_NAMESPACE_END
#endif