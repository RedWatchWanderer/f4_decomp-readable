// Functions of gamebryo/corelibs/niparticle/NiPSysCylinderEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiRefObject.h"

// @f4 0x141c62190
namespace ns_NiPSysCylinderEmitter_CreateClone {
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
class NiPSysVolumeEmitter : public NiObject {
protected:
    NiPSysVolumeEmitter();
public:
    void CopyMembers(NiPSysVolumeEmitter* clone, NiCloningProcess& process);
    unsigned char volumeState[104];
};
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysCylinderEmitter() : m_fEmitterRadius(0), m_fEmitterHeight(0) {}
    virtual ~NiPSysCylinderEmitter();
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);
    static void* operator new(size_t n) { return MemoryManager::GetSingleton()->Allocate(n,0,false); }
    float m_fEmitterRadius;
    float m_fEmitterHeight;
};
static_assert(sizeof(NiPSysCylinderEmitter)==128,"emitter layout");
// src: PC_PDB_2019 0x141c62190
NiObject* NiPSysCylinderEmitter::CreateClone(NiCloningProcess& kCloning)
{
    MemoryContext context(0x3e);
    NiPSysCylinderEmitter* clone = new NiPSysCylinderEmitter;
    CopyMembers(clone,kCloning);
    clone->m_fEmitterRadius = m_fEmitterRadius;
    clone->m_fEmitterHeight = m_fEmitterHeight;
    return clone;
}
}   // namespace ns_NiPSysCylinderEmitter_CreateClone

// @f4 0x141c62400
namespace ns_NiPSysCylinderEmitter_CreateObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: PC_PDB_2019 0x141b0efd0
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

// The base of Gamebryo's streamable objects: a vtable and a reference count.  src: RTTI
class NiObject {
public:
    virtual ~NiObject();
protected:
    uint32_t refCount;
};

// src: RTTI
class NiPSysVolumeEmitter : public NiObject {
protected:
    // NiPSysVolumeEmitter::NiPSysVolumeEmitter  // src: PC_PDB_2019 0x141c7f930
    NiPSysVolumeEmitter();
    uint8_t pad010[0x68];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class NiPSysCylinderEmitter : public NiPSysVolumeEmitter {
public:
    NiPSysCylinderEmitter() : field078(0), field07c(0.0f) {}
    static NiObject* CreateObject();

    uint32_t field078;  // src: reasoned (+0x78)
    float field07c;  // src: reasoned (+0x7c)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c62400
NiObject* NiPSysCylinderEmitter::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().Allocate(sizeof(NiPSysCylinderEmitter), 0, false);
    if (memory) {
        return new (memory) NiPSysCylinderEmitter;
    }
    return 0;
}
}   // namespace ns_NiPSysCylinderEmitter_CreateObject
