#ifndef iGameMessageAgency_h
#define iGameMessageAgency_h

#include "iGameCommand.h"

IGAME_NAMESPACE_BEGIN

class iGameObserver {
public:
	iGameObserver() {}
	~iGameObserver() {
		delete this->Command;
	}

	iGameCommand* Command{ nullptr };
	unsigned long Event{ 0 };
	unsigned long Tag{ 0 };
	iGameObserver* Next{ nullptr };
	float Priority{ 0.0 };
};

class iGameMessageAgency  {
public:
    iGameMessageAgency() {}
	~iGameMessageAgency() { this->RemoveAllObservers(); }

	unsigned long AddObserver(unsigned long event, iGameCommand* cmd, float p) {
		iGameObserver* elem = new iGameObserver;
		elem->Priority = p;
		elem->Next = nullptr;
		elem->Event = event;
		elem->Command = cmd;
		elem->Tag = this->Count;
		this->Count++;


		if (!this->Start)
		{
			this->Start = elem;
		}
		else
		{
			// 插入排序，根据priority从高到低排序
			iGameObserver* prev = nullptr;
			iGameObserver* pos = this->Start;
			while (pos->Priority >= elem->Priority && pos->Next)
			{
				prev = pos;
				pos = pos->Next;
			}

			if (pos->Priority > elem->Priority)
			{
				pos->Next = elem;
			}
			else
			{
				if (prev)
				{
					prev->Next = elem;
				}
				elem->Next = pos;

				if (pos == this->Start)
				{
					this->Start = elem;
				}
			}
		}
		return elem->Tag;
	}

	void RemoveObserver(unsigned long tag) 
	{
		iGameObserver* elem;
		iGameObserver* prev;
		iGameObserver* next;

		elem = this->Start;
		prev = nullptr;
		while (elem)
		{
			if (elem->Tag == tag)
			{
				if (prev)
				{
					prev->Next = elem->Next;
					next = prev->Next;
				}
				else
				{
					this->Start = elem->Next;
					next = this->Start;
				}
				delete elem;
				elem = next;
			}
			else
			{
				prev = elem;
				elem = elem->Next;
			}
		}
	}
	void RemoveObservers(unsigned long event)
	{
		iGameObserver* elem;
		iGameObserver* prev;
		iGameObserver* next;

		elem = this->Start;
		prev = nullptr;
		while (elem)
		{
			if (elem->Event == event)
			{
				if (prev)
				{
					prev->Next = elem->Next;
					next = prev->Next;
				}
				else
				{
					this->Start = elem->Next;
					next = this->Start;
				}
				delete elem;
				elem = next;
			}
			else
			{
				prev = elem;
				elem = elem->Next;
			}
		}
	}
	void RemoveObservers(unsigned long event, iGameCommand* cmd)
	{
		iGameObserver* elem;
		iGameObserver* prev;
		iGameObserver* next;

		elem = this->Start;
		prev = nullptr;
		while (elem)
		{
			if (elem->Event == event && elem->Command == cmd)
			{
				if (prev)
				{
					prev->Next = elem->Next;
					next = prev->Next;
				}
				else
				{
					this->Start = elem->Next;
					next = this->Start;
				}
				delete elem;
				elem = next;
			}
			else
			{
				prev = elem;
				elem = elem->Next;
			}
		}
	}
	void RemoveAllObservers()
	{
		iGameObserver* elem = this->Start;
		iGameObserver* next;
		while (elem)
		{
			next = elem->Next;
			delete elem;
			elem = next;
		}
		this->Start = nullptr;
	}

	bool InvokeEvent(unsigned long event, void* callData, iGameObject* self) 
	{
		iGameObserver* elem = this->Start;
		iGameObserver* next;

		while (elem)
		{
			next = elem->Next;
			if (elem->Event == event && elem->Tag < this->Count)
			{
				iGameCommand* command = elem->Command;
				elem->Command->Execute(self, event, callData);
			}

			elem = next;
		}

		return 0;
	}

	iGameCommand* GetCommand(unsigned long tag) 
	{
		iGameObserver* elem = this->Start;
		while (elem)
		{
			if (elem->Tag == tag)
			{
				return elem->Command;
			}
			elem = elem->Next;
		}
		return nullptr;
	}

	unsigned long GetTag(iGameCommand* cmd) 
	{
		iGameObserver* elem = this->Start;
		while (elem)
		{
			if (elem->Command == cmd)
			{
				return elem->Tag;
			}
			elem = elem->Next;
		}
		return 0;
	}

	bool HasObserver(unsigned long event) 
	{
		iGameObserver* elem = this->Start;
		while (elem)
		{
			if (elem->Event == event)
			{
				return true;
			}
			elem = elem->Next;
		}
		return false;
	}

	bool HasObserver(unsigned long event, iGameCommand* cmd) {
		iGameObserver* elem = this->Start;
		while (elem)
		{
			if (elem->Event == event && elem->Command == cmd)
			{
				return true;
			}
			elem = elem->Next;
		}
		return false;
	}

protected:
    iGameObserver* Start{ nullptr };
    unsigned long Count{ 0 };
};
IGAME_NAMESPACE_END
#endif