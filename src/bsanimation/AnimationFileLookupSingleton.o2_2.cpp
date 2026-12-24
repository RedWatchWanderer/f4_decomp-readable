// Functions of bsanimation/AnimationFileLookupSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc6f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton

// @f4 0x142bfc700
namespace ns_atexit_EmptyAS {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);

extern "C" void* EmptyAS;
extern "C" uint32_t EmptyAS_iSize;

extern "C" void atexit_EmptyAS()
{
    void* data = EmptyAS;
    if (data != nullptr) {
        uint32_t size = EmptyAS_iSize;
        if (size != 0) {
            uint8_t* p = static_cast<uint8_t*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                BSFixedString_dtor(p);
                p += 8;
            }
        }
        reinterpret_cast<BSTArrayHeapAllocator*>(&EmptyAS)->Deallocate();
        EmptyAS_iSize = 0;
    }
    BSTArrayBase_dtor(&EmptyAS_iSize);
    BSTArrayHeapAllocator_dtor(&EmptyAS);
}
}   // namespace ns_atexit_EmptyAS

// @f4 0x142bfc770
namespace ns_atexit_ProjectFileInfoRootPathSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ProjectFileInfoRootPathSC;
void BSFixedString_dtor(void *object);

void atexit_ProjectFileInfoRootPathSC() { BSFixedString_dtor(&ProjectFileInfoRootPathSC); }
}   // namespace ns_atexit_ProjectFileInfoRootPathSC
