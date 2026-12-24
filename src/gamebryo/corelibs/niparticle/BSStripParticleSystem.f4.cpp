// Functions of gamebryo/corelibs/niparticle/BSStripParticleSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "NiRefObject.h"

// @f4 0x141c628c0
namespace ns_BSStripParticleSystem_CreateClone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kParticle = 0x3e
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context)
        : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void operator delete(void* memory);
};

class NiCloningProcess;

class NiParticleSystem : public NiObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 16, true);
    }

    void CopyMembers(NiParticleSystem* clone, NiCloningProcess& kCloning);

protected:
    __declspec(nothrow) NiParticleSystem();

    unsigned char m_padding00_158[0x158 - 0x10];
};

class BSStripParticleSystem : public NiParticleSystem
{
public:
    __declspec(nothrow) BSStripParticleSystem()
        : NiParticleSystem()
    {
        m_mode = 2;
    }

    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

private:
    unsigned char m_mode;
    unsigned char m_padding159_1a0[0x1a0 - 0x159];
};

// src: PC_PDB_2019 0x141c628c0
NiObject* BSStripParticleSystem::CreateClone(NiCloningProcess& kCloning)
{
    AutoMemContext context(kParticle);
    BSStripParticleSystem* clone = new BSStripParticleSystem;
    NiParticleSystem::CopyMembers(clone, kCloning);
    return clone;
}
}   // namespace ns_BSStripParticleSystem_CreateClone

// @f4 0x141c62a00
namespace ns_BSStripParticleSystem_CreateObject {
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
class NiParticleSystem : public NiObject {
protected:
    // NiParticleSystem::NiParticleSystem  // src: PC_PDB_2019 0x141c57f20
    NiParticleSystem();
    uint8_t pad010[0x148];  // src: reasoned (the base's own fields, set by its constructor)
};

// src: RTTI
class BSStripParticleSystem : public NiParticleSystem {
public:
    BSStripParticleSystem() : field158(2) {}
    static NiObject* CreateObject();

    uint8_t field158;  // src: reasoned (+0x158)
    uint8_t unk159;  // src: reasoned (not set by the constructor)
    uint8_t unk15a;  // src: reasoned (not set by the constructor)
    uint8_t unk15b;  // src: reasoned (not set by the constructor)
    uint32_t unk15c;  // src: reasoned (not set by the constructor)
    uint64_t unk160;  // src: reasoned (not set by the constructor)
    uint64_t unk168;  // src: reasoned (not set by the constructor)
    uint64_t unk170;  // src: reasoned (not set by the constructor)
    uint64_t unk178;  // src: reasoned (not set by the constructor)
    uint64_t unk180;  // src: reasoned (not set by the constructor)
    uint64_t unk188;  // src: reasoned (not set by the constructor)
    uint64_t unk190;  // src: reasoned (not set by the constructor)
    uint64_t unk198;  // src: reasoned (not set by the constructor)
};

// Makes an empty object for the stream loader.  src: PC_PDB_2019 0x141c62a00
NiObject* BSStripParticleSystem::CreateObject()
{
    MemoryContextScope context(0x3E);
    void* memory = GetMemoryManager().Allocate(sizeof(BSStripParticleSystem), 0x10, true);
    if (memory) {
        return new (memory) BSStripParticleSystem;
    }
    return 0;
}
}   // namespace ns_BSStripParticleSystem_CreateObject
