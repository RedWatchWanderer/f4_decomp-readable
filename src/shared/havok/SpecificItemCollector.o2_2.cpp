// Functions of shared/havok/SpecificItemCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142b70570
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpecificItemCollector

// @f4 0x142b705d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector

// @f4 0x142b705e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_2

// @f4 0x142b705f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_SpecificItemCollector_3
