#ifndef iGameTetMesh_h
#define iGameTetMesh_h

#include "iGameVolumeMesh.h"
#include "iGameQuadraticTetra.h"
#include "iGameQuadraticTriangle.h"
#include "iGameQuadraticEdge.h"

IGAME_NAMESPACE_BEGIN
class iGameQuadTetMesh : public iGameVolumeMesh<iGameQuadraticTetra, iGameQuadraticTriangle, iGameQuadraticEdge> {
	typedef iGameVolumeMesh<iGameQuadraticTetra, iGameQuadraticTriangle, iGameQuadraticEdge> SuperType;
	iGameDefineNewObjectMacro(iGameQuadTetMesh, SuperType);
	
public:
	static iGameQuadTetMesh* New() { return new iGameQuadTetMesh; }
	~iGameQuadTetMesh() { }

	void Mapping() override
	{
		if (!this->Faces) {
			this->BuildFaces();
		}
		this->RenderData->SetTriData(this->Faces->GetRawPointer(), this->GetNumberOfFaces());
	}

	void MappingWithCellColor() {
		delete tmpTris;
		tmpTris = iGameIntArray::New();
		int ccnt = this->GetNumberOfVolumes();
		//int ccnt = 10;
		tmpTris->Resize(ccnt * 4 * 3);
		int size = ccnt * 12;
		for (int i = 0; i < size; i++) {
			tmpTris->AddValue(i);
		}
		this->RenderData->SetTriData(tmpTris->GetRawPointer(), ccnt * 4);
	}
protected:
	iGameQuadTetMesh() { }

};
IGAME_NAMESPACE_END
#endif