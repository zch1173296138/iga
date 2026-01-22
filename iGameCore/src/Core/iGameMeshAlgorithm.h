#ifndef iGameMeshAlgorithm_h
#define iGameMeshAlgorithm_h

#include "iGameAlgorithm.h"
#include "iGameMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameMeshAlgorithm : public iGameAlgorithm {
    iGameDefineNewObjectMacro(iGameMeshAlgorithm, iGameAlgorithm);
public:
    //static iGameMeshAlgorithm* New() { return new iGameMeshAlgorithm; }
    ~iGameMeshAlgorithm() {};

    bool ProcessRequest(iGameInformationMap* inInfo, iGameInformationMap* outInfo) override {
        this->ProcessBegin();
        if (!this->RequestData(inInfo, outInfo)) {
            return false;
        }
        this->ProcessEnd();
        return true;
    }

    virtual void InputData(iGameMesh* mesh) {
        this->Mesh = mesh;
    }
    
    virtual iGameMesh* GetOutput() const {
        return this->Mesh;
    }

protected:
    iGameMeshAlgorithm() { };

    virtual bool RequestData(iGameInformationMap* inInfo, iGameInformationMap* outInfo) = 0;

    iGameMesh* Mesh{ nullptr };
};
IGAME_NAMESPACE_END
#endif