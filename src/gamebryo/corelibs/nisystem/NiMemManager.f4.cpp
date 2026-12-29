// Functions of gamebryo/corelibs/nisystem/NiMemManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141b3f360
namespace ns_NiMemManager_SDMInit {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* state);
    friend class NiMemManager;
};

extern char MemoryManager_Instance_cbuffer;              // cbuffer: the memory manager storage
extern uint32_t MemoryManager_Instance_uiinitFence;          // uiinitFence

class NiAllocator {
public:
    virtual void Slot0();
    virtual void Allocate();
    virtual void Deallocate();
    virtual void Reallocate();
    virtual void AllocateExternal();
    virtual void DeallocateExternal();
    virtual void ReallocateExternal();
    virtual void Initialize();
};

class NiInitOptions {
public:
    NiAllocator* GetAllocator() const;
};

class NiMemManager {
public:
    NiMemManager() : m_pkAllocator(0) {}
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void _SDMInit();

    NiAllocator* m_pkAllocator;
};

extern NiMemManager* NiMemManager_ms_pkMemManager;     // NiMemManager_ms_pkMemManager
extern NiInitOptions* NiStaticDataManager_ms_pkInitOptions;    // NiStaticDataManager_ms_pkInitOptions

// src: PC_PDB_2019 0x141b3f360
void NiMemManager::_SDMInit()
{
    NiMemManager_ms_pkMemManager = new NiMemManager;
    NiMemManager_ms_pkMemManager->m_pkAllocator = NiStaticDataManager_ms_pkInitOptions->GetAllocator();
    NiMemManager_ms_pkMemManager->m_pkAllocator->Initialize();
}
}   // namespace ns_NiMemManager_SDMInit
