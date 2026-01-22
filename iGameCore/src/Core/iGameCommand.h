#ifndef iGameCommand_h
#define iGameCommand_h

#include "iGameMacro.h"
#include "iGameType.h"

IGAME_NAMESPACE_BEGIN

#define iGameAllEventsMacro() \
    add_event(BeginEvent)     \
    add_event(EndEvent)       \
    add_event(UpdateEvent)    \
    add_event(ProgressEvent)  \

class iGameObject;
class iGameCommand {
public:
    static iGameCommand* New() { return new iGameCommand; }
    ~iGameCommand() {};

#define add_event(Enum) Enum,
    enum EventIds
    {
        NoEvent = 0,
        iGameAllEventsMacro()
    };
#undef add_event

    virtual void Execute(iGameObject* caller, unsigned long eventId, void* callData) {

    };

    static const char* GetStringFromEventId(unsigned long event) 
    {
        switch (event)
        {
#define add_event(Enum) \
  case Enum:            \
    return #Enum;

            iGameAllEventsMacro()
#undef add_event
        default: break;
        }

        return "NoEvent";
    }

    static unsigned long GetEventIdFromString(const char* event) 
    {
        if (event)
        {
#define add_event(Enum)            \
if (strcmp(event, #Enum) == 0) { \
    return Enum;                   \
}
            iGameAllEventsMacro()
#undef add_event
        }

        return iGameCommand::NoEvent;
    }

protected:
    iGameCommand() { };
};

IGAME_NAMESPACE_END
#endif