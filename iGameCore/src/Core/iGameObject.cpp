#include "iGameObject.h"

IGAME_NAMESPACE_BEGIN

class iGameCallbackBase {
public:
    virtual bool operator()(iGameObject*, unsigned long, void*) = 0;
};

class iGameLambdaCallback : public iGameCallbackBase {
public:
    std::function<void()> Method1;
    std::function<void(iGameObject*, unsigned long, void*)> Method2;
    //std::function<bool(iGameObject*, unsigned long, void*)> Method3;

    iGameLambdaCallback(std::function<void()> method)
    {
        this->Method1 = method;
        this->Method2 = nullptr;
        //this->Method3 = nullptr;
    }

    iGameLambdaCallback(std::function<void(iGameObject*, unsigned long, void*)> method)
    {
        this->Method1 = nullptr;
        this->Method2 = method;
        //this->Method3 = nullptr;
    }

    //iGameLambdaCallback(std::function<bool(iGameObject*, unsigned long, void*)> method)
    //{
    //    this->Method1 = nullptr;
    //    this->Method2 = nullptr;
    //    this->Method3 = method;
    //}

    bool operator()(iGameObject* caller, unsigned long event, void* calldata) override
    {
        if (this->Method1)
        {
            Method1();
        }
        else if (this->Method2)
        {
            Method2(caller, event, calldata);
        }
        //else if (this->Method3)
        //{
        //    return Method3(caller, event, calldata);
        //}
        return false;
    }
};

class iGameLambdaCommand : public iGameCommand {
public:
    ~iGameLambdaCommand() {
        delete this->Callable;
    }

    virtual void Execute(iGameObject* caller, unsigned long eventId, void* callData) {
        if (this->Callable)
        {
            if ((*this->Callable)(caller, eventId, callData))
            {

            }
        }
    };

    void SetCallable(iGameCallbackBase* callable)
    {
        delete this->Callable;
        this->Callable = callable;
    }

private:
    iGameCallbackBase* Callable{ nullptr };
};

unsigned long iGameObject::AddObserver(unsigned long event, iGameCommand* cmd, float priority)
{
	if (!this->Agency)
	{
		this->Agency = new iGameMessageAgency;
	}
	return this->Agency->AddObserver(event, cmd, priority);
}

unsigned long iGameObject::AddObserver(const char* event, iGameCommand* cmd, float priority)
{
	return this->AddObserver(iGameCommand::GetEventIdFromString(event), cmd, priority);
}

unsigned long iGameObject::AddObserver(unsigned long event, std::function<void()> callback, float priority) 
{
    iGameLambdaCallback* callable = new iGameLambdaCallback(callback);
    iGameLambdaCommand* command = new iGameLambdaCommand;
    command->SetCallable(callable);
    return this->AddObserver(event, command, priority);
}

unsigned long iGameObject::AddObserver(unsigned long event, std::function<void(iGameObject*, unsigned long, void*)> callback, float priority)
{
    iGameLambdaCallback* callable = new iGameLambdaCallback(callback);
    iGameLambdaCommand* command = new iGameLambdaCommand;
    command->SetCallable(callable);
    return this->AddObserver(event, command, priority);
}

void iGameObject::RemoveObserver(unsigned long tag)
{
    if (this->Agency)
    {
        this->Agency->RemoveObserver(tag);
    }
}

void iGameObject::RemoveObservers(unsigned long event)
{
    if (this->Agency)
    {
        this->Agency->RemoveObserver(event);
    }
}

void iGameObject::RemoveObservers(const char* event)
{
    this->RemoveObservers(iGameCommand::GetEventIdFromString(event));
}

void iGameObject::RemoveAllObservers()
{
    if (this->Agency)
    {
        this->Agency->RemoveAllObservers();
    }
}

bool iGameObject::HasObserver(unsigned long event)
{
    if (this->Agency)
    {
        return this->Agency->HasObserver(event);
    }
    return false;
}

bool iGameObject::HasObserver(const char* event)
{
    return this->HasObserver(iGameCommand::GetEventIdFromString(event));
}

iGameCommand* iGameObject::GetCommand(unsigned long tag)
{
    if (this->Agency)
    {
        return this->Agency->GetCommand(tag);
    }
    return nullptr;
}

void iGameObject::RemoveObserver(iGameCommand* cmd)
{
    if (this->Agency)
    {
        unsigned long tag = this->Agency->GetTag(cmd);
        while (tag)
        {
            this->Agency->RemoveObserver(tag);
            tag = this->Agency->GetTag(cmd);
        }
    }
}

void iGameObject::RemoveObservers(unsigned long event, iGameCommand* cmd)
{
    if (this->Agency)
    {
        this->Agency->RemoveObservers(event, cmd);
    }
}

void iGameObject::RemoveObservers(const char* event, iGameCommand* cmd)
{
    this->RemoveObservers(iGameCommand::GetEventIdFromString(event), cmd);
}

bool iGameObject::HasObserver(unsigned long event, iGameCommand* cmd)
{
    if (this->Agency)
    {
        return this->Agency->HasObserver(event, cmd);
    }
    return false;
}

bool iGameObject::HasObserver(const char* event, iGameCommand* cmd)
{
    return this->HasObserver(iGameCommand::GetEventIdFromString(event), cmd);
}

bool iGameObject::InvokeEvent(unsigned long event, void* callData)
{
    if (this->Agency)
    {
        return this->Agency->InvokeEvent(event, callData, this);
    }
    return false;
}

bool iGameObject::InvokeEvent(const char* event, void* callData)
{
    return this->InvokeEvent(iGameCommand::GetEventIdFromString(event), callData);
}

IGAME_NAMESPACE_END