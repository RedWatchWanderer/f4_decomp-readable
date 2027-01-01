// Functions of gamebryo/corelibs/nisystem/NiStaticDataManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "types/NiAllocator.h"
#include "MemoryManager.h"

// @f4 0x141b3fa00  gamebryo/corelibs/nisystem/NiStaticDataManager.cpp:37

enum MEM_CONTEXT { kNetImmerseContext = 0x3b };
extern __declspec(thread) MEM_CONTEXT etMemContextS;

class AutoMemContext {
    MEM_CONTEXT previous;

public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS)
    {
        etMemContextS = context;
    }
    ~AutoMemContext() { etMemContextS = previous; }
};

class NiInitOptions {
    NiAllocator* m_pkAllocator;
    bool m_bAllocatedInternally;

public:
    NiInitOptions();
};

class NiStaticDataManager {
public:
    static void Init(const NiInitOptions* options);
};

typedef void (*InitCallback)();
extern "C" InitCallback NiStaticDataManager_ms_pfnRootInitFunction;
extern "C" InitCallback NiStaticDataManager_ms_apfnInitFunctions[16];
extern "C" unsigned int NiStaticDataManager_ms_uiNumLibraries;
extern "C" bool NiStaticDataManager_ms_bAutoCreatedInitOptions;
extern "C" bool NiStaticDataManager_ms_bInitialized;
extern "C" const NiInitOptions* NiStaticDataManager_ms_pkInitOptions;
extern "C" void NiSystemSDM_Init(); // Initializes the core memory manager and system description.

// src: PC_PDB_2019 0x141b3fa00
void NiStaticDataManager::Init(const NiInitOptions* pkOptions)
{
    {
        AutoMemContext context(kNetImmerseContext);
        if (!pkOptions && !NiStaticDataManager_ms_pkInitOptions) {
            void* storage = MemoryManager::Instance().Allocate(sizeof(NiInitOptions), 0, false);
            pkOptions = storage ? new (storage) NiInitOptions : nullptr;
            NiStaticDataManager_ms_bAutoCreatedInitOptions = true;
        } else {
            if (NiStaticDataManager_ms_pkInitOptions)
                pkOptions = NiStaticDataManager_ms_pkInitOptions;
            NiStaticDataManager_ms_bAutoCreatedInitOptions = false;
        }
        NiStaticDataManager_ms_pkInitOptions = pkOptions;
        NiSystemSDM_Init();
        if (NiStaticDataManager_ms_pfnRootInitFunction)
            NiStaticDataManager_ms_pfnRootInitFunction();
        for (unsigned int ui = 0; ui < NiStaticDataManager_ms_uiNumLibraries; ++ui)
            NiStaticDataManager_ms_apfnInitFunctions[ui]();
    }
    NiStaticDataManager_ms_bInitialized = true;
}
