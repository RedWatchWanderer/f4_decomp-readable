// Functions of gamebryo/corelibs/niparticle/BSPSysInheritVelocityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x141c5c6a0
namespace ns_BSPSysInheritVelocityModifier_CreateClone {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool alignmentRequired);

    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
protected:
    static void UpdateInitState(char*, unsigned int*);
};


extern __declspec(thread) unsigned int etMemContextS_2;
class NiCloningProcess;
class MemoryContext {
public:
    explicit MemoryContext(unsigned int current) : previous(etMemContextS_2) { etMemContextS_2 = current; }
    ~MemoryContext() { etMemContextS_2 = previous; }
private:
    unsigned int previous;
};

class NiObject {
public:
    virtual ~NiObject();
    unsigned int refCount;
};
class NiPSysModifier : public NiObject {
public:
    void CopyMembers(NiPSysModifier* clone, NiCloningProcess& process);
    unsigned char modifierState[32];
};
class NiAVObject;
class BSPSysInheritVelocityModifier : public NiPSysModifier {
public:
    BSPSysInheritVelocityModifier();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    NiAVObject* pEmitter;
    NiPoint3 PreviousPosition;
    NiPoint3 CurrentVelocity;
    float fPreviousUpdateTime;
    float fChanceToInherit;
    float fVelocityMultiplier;
    float fVelocityVariation;
};
static_assert(sizeof(BSPSysInheritVelocityModifier)==96,"modifier layout");
// src: PC_PDB_2019 0x141c5c6a0
NiObject* BSPSysInheritVelocityModifier::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3e);
    BSPSysInheritVelocityModifier* clone = new BSPSysInheritVelocityModifier;
    CopyMembers(clone, kCloning);
    clone->fChanceToInherit = fChanceToInherit;
    clone->fVelocityMultiplier = fVelocityMultiplier;
    clone->fVelocityVariation = fVelocityVariation;
    return clone;
}
}   // namespace ns_BSPSysInheritVelocityModifier_CreateClone

// @f4 0x141c5ca10
namespace ns_BSPSysInheritVelocityModifier_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
class NiObject {
};

// src: RTTI
class BSPSysInheritVelocityModifier : public NiObject {
public:
    // BSPSysInheritVelocityModifier::BSPSysInheritVelocityModifier  // src: modding community (Buffout 4 PDB)
    BSPSysInheritVelocityModifier* BSPSysInheritVelocityModifier_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* BSPSysInheritVelocityModifier::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().Allocate(0x60, 0, false);  // sizeof(BSPSysInheritVelocityModifier)
    if (memory) {
        return static_cast<BSPSysInheritVelocityModifier*>(memory)->BSPSysInheritVelocityModifier_ctor();
    }
    return 0;
}
}   // namespace ns_BSPSysInheritVelocityModifier_CreateObject
