// Functions of game/script/bindings/BGSTESWeatherBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x142bfb1f0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTESWeatherBindings {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSTESWeatherBindings

// @f4 0x142bfb270
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWeatherBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSTESWeatherBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWeatherBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSTESWeatherBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSTESWeatherBindings

// @f4 0x142bfb280
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWeatherBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSTESWeatherBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWeatherBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSTESWeatherBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSTESWeatherBindings

// @f4 0x142bfb290
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESWeatherBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSTESWeatherBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSTESWeatherBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSTESWeatherBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSTESWeatherBindings

// @f4 0x142bfb2a0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESWeatherBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSTESWeatherBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSTESWeatherBindings() { BSFixedString_dtor(&sStateVarNameC_BGSTESWeatherBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSTESWeatherBindings

// @f4 0x142bfb2b0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWeatherBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSTESWeatherBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWeatherBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSTESWeatherBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSTESWeatherBindings
