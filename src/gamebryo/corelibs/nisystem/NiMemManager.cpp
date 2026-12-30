// Functions of gamebryo/corelibs/nisystem/NiMemManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "types/NiAllocator.h"
#include "types/NiMemManager.h"

class NiMemManager;
class NiInitOptions;
// @f4 0x141b3f3e0
// Does nothing (an empty override or callback).
void NiMemManager_SDMShutdown()
{
}

// @f4 0x141b3f3f0


extern NiMemManager* NiMemManager_ms_pkMemManager;  // NiMemManager::ms_pkMemManager

// src: PDB 1.10.155
bool NiMemManager_VerifyAddress(const void* pvMemory)  // NiMemManager::VerifyAddress
{
    return NiMemManager_ms_pkMemManager->m_pkAllocator->VerifyAddress(pvMemory);
}

// @f4 0x141b3f410
void *NiMemManager_ctor(NiMemManager* object) {
  *reinterpret_cast<uint64_t *>(object) = 0;
  return object;
}

// @f4 0x141b3f420
extern void* NiStaticDataManager_ms_pkInitOptions;

void* NiStaticDataManager_GetInitOptions()
{
    return NiStaticDataManager_ms_pkInitOptions;
}
