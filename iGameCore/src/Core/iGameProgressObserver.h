#ifndef iGameProgressObserver_h
#define iGameProgressObserver_h

#include "iGameObject.h"

IGAME_NAMESPACE_BEGIN
class iGameProgressObserver : public iGameObject {
	iGameDefineNewObjectMacro(iGameProgressObserver, iGameObject);
public:
	static iGameProgressObserver* New() { return new iGameProgressObserver; }
	~iGameProgressObserver() {};

	void SetDescription(const char* desc) {
		if (desc == nullptr)
		{
			return;
		}
		this->Description = desc;
	}

	void Begin() {
		//if (this->Description)
		//{
		//	this->InvokeEvent(iGameCommand::BeginEvent, (void*)this->Description);
		//}
		//else 
		//{
		//	this->InvokeEvent(iGameCommand::BeginEvent);
		//}
		this->InvokeEvent(iGameCommand::BeginEvent);
	}

	void End() 
	{
		this->Description = nullptr;
		this->InvokeEvent(iGameCommand::EndEvent);
	}

	void UpdateProgress(double amount) {
		this->Progress = amount;
		this->InvokeEvent(iGameCommand::ProgressEvent, static_cast<void*>(&amount));
	}

	double GetProgress() const { return this->Progress; }

protected:
	iGameProgressObserver() { };

	double Progress{ 0.0 };
	const char* Description{ nullptr };
};
IGAME_NAMESPACE_END
#endif