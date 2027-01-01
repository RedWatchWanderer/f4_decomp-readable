// Functions of gamebryo/corelibs/nimain/NiFogProperty in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <new>
#include <stddef.h>
#include "NiObject.h"
#include "MemoryManager.h"

// @f4 0x141bd1fa0  gamebryo/corelibs/nimain/NiFogProperty.cpp:64

// Its init state (2 when ready).  src: reasoned

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};


// src: RTTI
class NiFogProperty : public NiObject {
public:
    // NiFogProperty::NiFogProperty  // src: modding community (Buffout 4 PDB)
    NiFogProperty* NiFogProperty_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiFogProperty::CreateObject()
{
    MemoryContextScope context(59);
    void* memory = MemoryManager::Instance().Allocate(0x48, 0, false);  // sizeof(NiFogProperty)
    if (memory) {
        return static_cast<NiFogProperty*>(memory)->NiFogProperty_ctor();
    }
    return 0;
}
