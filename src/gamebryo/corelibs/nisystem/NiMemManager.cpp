// Functions of gamebryo/corelibs/nisystem/NiMemManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x141b3f3e0
namespace ns_NiMemManager_SDMShutdown {
// Does nothing (an empty override or callback).
void NiMemManager_SDMShutdown()
{
}
}   // namespace ns_NiMemManager_SDMShutdown

// @f4 0x141b3f3f0
namespace ns_NiMemManager_VerifyAddress {
// src: PDB 1.10.155
class NiAllocator
{
public:
    virtual void Destructor();
    virtual void* Allocate(unsigned __int64* puiSize, unsigned __int64* puiAlignment,
                           int eEventType, bool bAssertOnFailure, const char* pcFile,
                           int iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, int eEventType, unsigned __int64 uiSize);
    virtual void* Reallocate(void* pvMemory, unsigned __int64* puiNewSize,
                             unsigned __int64* puiAlignment, int eEventType,
                             bool bAssertOnFailure, unsigned __int64 uiSize,
                             const char* pcFile, int iLine, const char* pcFunction);
    virtual void* AllocateExternal(unsigned __int64* puiSize, unsigned __int64* puiAlignment,
                                   int eEventType, bool bAssertOnFailure, const char* pcFile,
                                   int iLine, const char* pcFunction);
    virtual void DeallocateExternal(void* pvMemory, int eEventType, unsigned __int64 uiSize);
    virtual void* ReallocateExternal(void* pvMemory, unsigned __int64* puiNewSize,
                                     unsigned __int64* puiAlignment, int eEventType,
                                     bool bAssertOnFailure, unsigned __int64 uiSize,
                                     const char* pcFile, int iLine, const char* pcFunction);
    virtual void Initialize();
    virtual void Shutdown();
    virtual bool VerifyAddress(const void* pvMemory);  // vftable +0x48
};

// src: PDB 1.10.155
class NiMemManager
{
public:
    NiAllocator* m_pkAllocator;  // 0x00
};

extern NiMemManager* NiMemManager_ms_pkMemManager;  // NiMemManager::ms_pkMemManager

// src: PDB 1.10.155
bool NiMemManager_VerifyAddress(const void* pvMemory)  // NiMemManager::VerifyAddress
{
    return NiMemManager_ms_pkMemManager->m_pkAllocator->VerifyAddress(pvMemory);
}
}   // namespace ns_NiMemManager_VerifyAddress

// @f4 0x141b3f410
namespace ns_NiMemManager_ctor {
void *NiMemManager_ctor(void *object) {
  *reinterpret_cast<uint64_t *>(object) = 0;
  return object;
}
}   // namespace ns_NiMemManager_ctor

// @f4 0x141b3f420
namespace ns_NiStaticDataManager_GetInitOptions {
extern void* NiStaticDataManager_ms_pkInitOptions;

void* NiStaticDataManager_GetInitOptions()
{
    return NiStaticDataManager_ms_pkInitOptions;
}
}   // namespace ns_NiStaticDataManager_GetInitOptions
