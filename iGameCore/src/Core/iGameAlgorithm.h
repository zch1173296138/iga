#ifndef iGameAlgorithm_h
#define iGameAlgorithm_h

#include "iGameObject.h"
#include "iGameProgressObserver.h"
#include "iGameInformationMap.h"
#include "iGameMesh.h"

IGAME_NAMESPACE_BEGIN
class iGameAlgorithm : public iGameObject {
	iGameDefineNewObjectMacro(iGameAlgorithm, iGameObject);
public:
    //static iGameAlgorithm* New() { return new iGameAlgorithm; }
	~iGameAlgorithm() {};

    void SetProgressObserver(iGameProgressObserver* observer) {
        this->ProgressObserver = observer;
    }

    void ProcessBegin() 
    {
        this->Progress = 0;

        if (this->ProgressObserver)
        {
            this->ProgressObserver->SetDescription(this->GetAlgorithmName());
            this->ProgressObserver->Begin();
        }
    }

    void ProcessEnd() 
    {
        this->Progress = 1;

        if (this->ProgressObserver)
        {
            this->ProgressObserver->End();
        }
    }

    void SetProgreeScale(double scale) 
    {
        if (scale > 1 - this->Progress)
        {
            return;
        }
        this->ProgressShift = this->Progress;
        this->ProgressScale = scale;
    }

    double GetProgress() { return  this->Progress; }
    void UpdateProgress(double amount) 
    {
        amount = this->ProgressShift + this->ProgressScale * amount;

        amount = std::min(1.0, amount);
        amount = std::max(0.0, amount);

        this->Progress = amount;
        if (this->ProgressObserver)
        {
            this->ProgressObserver->UpdateProgress(amount);
        }
    }

    void ResetProgressShiftScale() 
    {
        this->ProgressShift = this->Progress;
        this->ProgressScale = 1 - this->Progress;
    }

    virtual bool ProcessRequest(iGameInformationMap* inInfo, iGameInformationMap* outInfo) = 0;

    virtual const char* GetAlgorithmName() = 0;
protected:
    iGameAlgorithm() { };

    double Progress{ 0.0 };
    double ProgressShift{ 0.0 };
    double ProgressScale{ 1.0 };
    iGameProgressObserver* ProgressObserver{ nullptr };

};

IGAME_NAMESPACE_END
#endif