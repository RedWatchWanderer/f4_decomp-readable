// Functions of gamebryo/corelibs/nisystem/NiMemManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "types/NiAllocator.h"
#include "types/NiInitOptions.h"
#include "MemoryManager.h"

// @f4 0x141b3f360  gamebryo/corelibs/nisystem/NiMemManager.cpp:30

class NiMemManager {
public:
    NiMemManager() : m_pkAllocator(0) {}
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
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
