#ifndef iGameMapping_h
#define iGameMapping_h

#include "iGameObject.h"
#include "iGameMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameMapping : public iGameObject {
	iGameDefineNewObjectMacro(iGameMapping, iGameObject);
public:

	enum Mode {




	};

	virtual void Mapping() = 0;

protected:
	iGameMapping() {}
	~iGameMapping() {}
};

class iGameMeshMapping : public iGameMapping {
	iGameDefineNewObjectMacro(iGameMeshMapping, iGameMapping);
public:
	static iGameMapping* New() { return new iGameMeshMapping; }
	~iGameMeshMapping() {}

	void SetMesh(iGameMesh* mesh) {
		this->Mesh = mesh;
	}

	void Mapping() override {

	}

protected:
	iGameMeshMapping() {}
	iGameMesh* Mesh{ nullptr };
};
IGAME_NAMESPACE_END
#endif