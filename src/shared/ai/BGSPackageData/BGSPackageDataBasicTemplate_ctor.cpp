#include "f4_common.h"

extern const void* const BGSNamedPackageData_IAITarget_vftable[];
extern const void* const BGSNamedPackageData_IAITarget_vftable_2[];
extern const void* const BGSPackageDataBasicTemplate_vftable_3[];
extern const void* const BGSPackageDataBasicTemplate_vftable_4[];

struct Part_1406ab0b0
{
    uint64_t initialized;
};

struct Object_1406ab0b0
{
    const void* const* primary;
    const void* const* secondary;
    Part_1406ab0b0 part;
    uint32_t state;
};

extern "C" void BSFixedString_ctor_void(void* part);

// src: PC_PDB_2019 0x1406ab0b0
// BGSPackageDataBasicTemplate<IAITarget, BSPointerHandle<TESObjectREFR>, kPackageDataRefTypeName, 0>
// constructor (Shared/AI/BGSPackageData.cpp)
template <class TTarget, class TRefHandle, class TName, int N>
struct BGSPackageDataBasicTemplate
{
    BGSPackageDataBasicTemplate();
};

template <class TTarget, class TRefHandle, class TName, int N>
BGSPackageDataBasicTemplate<TTarget, TRefHandle, TName, N>::BGSPackageDataBasicTemplate()
{
    Object_1406ab0b0* object = (Object_1406ab0b0*)this;
    const void* const* first = BGSNamedPackageData_IAITarget_vftable;
    uintptr_t baseAddr = (uintptr_t)object + 0x10;
    Part_1406ab0b0* base = (Part_1406ab0b0*)baseAddr;
    ((Object_1406ab0b0*)((uintptr_t)base - 0x10))->primary = first;
    base->initialized = 1;
    ((Object_1406ab0b0*)((uintptr_t)base - 0x10))->secondary = BGSNamedPackageData_IAITarget_vftable_2;
    void* pv = (void*)((char*)object + 0x10);
    if (pv)
        BSFixedString_ctor_void((Part_1406ab0b0*)pv);
    object->primary = BGSPackageDataBasicTemplate_vftable_3;
    (&object->secondary)[0] = BGSPackageDataBasicTemplate_vftable_4;
    object->state = 0;
}

template struct BGSPackageDataBasicTemplate<void, void, void, 0>;
