#ifndef iGamePyrMesh_h
#define iGamePyrMesh_h

#include "iGameGenericVolumeMesh.h"

IGAME_NAMESPACE_BEGIN
class iGamePyrMesh : public iGameGenericVolumeMesh<iGamePyramid, iGamePolygon> {
	typedef iGameGenericVolumeMesh<iGamePyramid, iGamePolygon> SuperType;
	iGameDefineNewObjectMacro(iGamePyrMesh, SuperType);
	
public:
	static iGamePyrMesh* New() { return new iGamePyrMesh; }
	~iGamePyrMesh() {
		delete this->Tris;
	}

	void Mapping() override
	{
		if (!this->Faces) {
			this->BuildFaces();
		}
		this->Tris->Resize(0);
		for (int i = 0; i < this->GetNumberOfFaces(); i++) {
			auto f = this->GetFace(i);
			int fsize = f.GetVertNum();

			for (int j = 2; j < fsize; j++) {
				Tris->AddTuple3(f.v(0), f.v(j - 1), f.v(j));
			}
		}
		this->RenderData->SetTriData(this->Tris->GetRawPointer(), this->Tris->GetNumberOfTuples());
	}
protected:
	iGamePyrMesh() {
		Tris = iGameIntArray::New();
		Tris->SetNumberOfComponents(3);
	}

	iGameIntArray* Tris;
};

IGAME_NAMESPACE_END
#endif