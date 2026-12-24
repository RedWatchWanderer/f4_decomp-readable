// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141dbb7c0
namespace ns_HavokThreadMemorySink_ctor {
// src: PDB 1.10.155 (function name; class, base, member, method and enumerator names, layouts)

// Private stand-ins until include/ has the types.

enum MEM_CONTEXT
{
    MC_HAVOK_SYSTEM = 0x32
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = etMemContextS_2;
        etMemContextS_2 = memContext;
    }
    void Leave() { etMemContextS_2 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

namespace BSThreadEvent
{
struct ThreadEvent
{
};
}

class BSEventNotifyControl;

// src: PDB 1.10.155 (the event sink)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

// BSThreadEvent::RegisterSink (src: PDB 1.10.155), which the shared map does not name, called through its placeholder
void BSThreadEvent_RegisterSink(BSTEventSink<BSThreadEvent::ThreadEvent>* apSink);

namespace
{
class HavokThreadMemorySink;
}

// the singleton's static instance pointer, BSTSingletonSDM's static the shared map does not name, read through its
// placeholder (the only instance of the template here)
extern HavokThreadMemorySink* BSTSingletonSDMBase_pinstanceS_354;

// src: PDB 1.10.155 (the singleton base: its constructor sets the static instance pointer through InitSDM)
template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { InitSDM(); }

    void InitSDM() { BSTSingletonSDMBase_pinstanceS_354 = static_cast<T*>(this); }
};

namespace
{
// src: PDB 1.10.155 (bases, the constructor, ProcessEvent)
class HavokThreadMemorySink : public BSTEventSink<BSThreadEvent::ThreadEvent>, public BSTSingletonSDM<HavokThreadMemorySink>
{
public:
    HavokThreadMemorySink();

    virtual int ProcessEvent(const BSThreadEvent::ThreadEvent& arEvent, void* apSource);
};

HavokThreadMemorySink::HavokThreadMemorySink()
{
    AutoMemContext memContext(MC_HAVOK_SYSTEM, false, __FILE__, __LINE__);
    BSThreadEvent_RegisterSink(BSTSingletonSDMBase_pinstanceS_354);
}
}
}   // namespace ns_HavokThreadMemorySink_ctor
