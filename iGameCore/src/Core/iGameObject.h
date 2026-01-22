/**
 * @class   iGameObject
 * @brief   所有类的基类
 */
#ifndef iGameObject_h
#define iGameObject_h

#include <array>
#include <vector>

#include <cassert>
#include <string>
#include <string.h>
#include <memory>
#include <functional>

#include "iGameMacro.h"
#include "iGameType.h"
#include "iGameCommand.h"
#include "iGameMessageAgency.h"


IGAME_NAMESPACE_BEGIN
class iGameObject {
public:
	virtual const char* GetClassName() const { return "iGameObject"; }
	static bool IsTypeOf(const char* name) {
		if (!strcmp("iGameObject", name))
		{
			return true;
		}
		return false;
	}

	virtual bool IsA(const char* name) {
		return IsTypeOf(name);
	}

	unsigned long AddObserver(unsigned long event, iGameCommand* cmd, float priority = 0.0f);
	unsigned long AddObserver(const char* event, iGameCommand* cmd, float priority = 0.0f);

	unsigned long AddObserver(unsigned long event, std::function<void()> callback, float priority = 0.0f);
	unsigned long AddObserver(unsigned long event, std::function<void(iGameObject*, unsigned long, void*)> callback, float priority = 0.0f);

	template <class T>
	unsigned long AddObserver(unsigned long event, void (T::* callback)(), T* instance, float priority = 0.0f)
	{
		auto func = std::bind(callback, instance);
		return this->AddObserver(event, func, priority);
	}
	template <class T>
	unsigned long AddObserver(unsigned long event, void (T::* callback)(iGameObject*, unsigned long, void*), T* instance, float priority = 0.0f)
	{
		auto func = std::bind(callback, instance);
		return this->AddObserver(event, func, priority);
	}

	void RemoveObserver(unsigned long tag);
	void RemoveObservers(unsigned long event);
	void RemoveObservers(const char* event);
	void RemoveAllObservers();
	bool HasObserver(unsigned long event);
	bool HasObserver(const char* event);

	iGameCommand* GetCommand(unsigned long tag);
	void RemoveObserver(iGameCommand* cmd);
	void RemoveObservers(unsigned long event, iGameCommand* cmd);
	void RemoveObservers(const char* event, iGameCommand* cmd);
	bool HasObserver(unsigned long event, iGameCommand* cmd);
	bool HasObserver(const char* event, iGameCommand* cmd);

	bool InvokeEvent(unsigned long event, void* callData);
	bool InvokeEvent(const char* event, void* callData);
	bool InvokeEvent(unsigned long event) { return this->InvokeEvent(event, nullptr); }
	bool InvokeEvent(const char* event) { return this->InvokeEvent(event, nullptr); }

protected:
	iGameObject() {}
	~iGameObject() {}

	iGameMessageAgency* Agency{ nullptr };

private:
	iGameObject(const iGameObject&) = delete;
	iGameObject& operator=(const iGameObject&) = delete;
};

IGAME_NAMESPACE_END
#endif