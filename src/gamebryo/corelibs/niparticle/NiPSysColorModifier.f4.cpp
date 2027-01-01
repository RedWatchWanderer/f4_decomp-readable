// Functions of gamebryo/corelibs/niparticle/NiPSysColorModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiObject.h"
#include "types/NiColorData.h"

// @f4 0x141c6dc20  gamebryo/corelibs/niparticle/NiPSysColorModifier.cpp:113
namespace ns_NiPSysColorModifier_CreateObject {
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
class NiPSysModifier : public NiObject {
protected:
    // NiPSysModifier::NiPSysModifier  // src: PC_PDB_2019 0x141c65180
    NiPSysModifier();
    uint8_t pad010[0x20];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysColorModifier : public NiPSysModifier {
public:
    NiPSysColorModifier() : m_spColorData_m_pObject(0), m_fLoKeyTime(0), m_fHiKeyTime(0.0f) {}
    static NiObject* CreateObject();

    NiColorData* m_spColorData_m_pObject;  // src: reasoned (+0x30)
    uint32_t m_fLoKeyTime;  // src: reasoned (+0x38)
    float m_fHiKeyTime;  // src: reasoned (+0x3c)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c6dc20
NiObject* NiPSysColorModifier::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = MemoryManager::Instance().Allocate(sizeof(NiPSysColorModifier), 0, false);
    if (memory) {
        return new (memory) NiPSysColorModifier;
    }
    return 0;
}
}   // namespace ns_NiPSysColorModifier_CreateObject
