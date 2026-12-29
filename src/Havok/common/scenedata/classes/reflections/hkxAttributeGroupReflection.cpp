// Functions of Havok/common/scenedata/classes/reflections/hkxAttributeGroupReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141a9b620
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkxAttributeGroup(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(object);
}

// @f4 0x141a9b640
void hkxAttributeGroup_dtor();

void cleanupLoadedObjecthkxAttributeGroup(void)
{
    hkxAttributeGroup_dtor();
    return;
}

// @f4 0x141a9b650
namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141a9b650  hkArrayBase<hkxAttribute>::hkArrayBase<hkxAttribute>(hkFinishLoadedObjectFlag f)
struct hkArray_hkxAttribute_hkContainerHeapAllocator_ctor
{
    hkArray_hkxAttribute_hkContainerHeapAllocator_ctor();
};

hkArray_hkxAttribute_hkContainerHeapAllocator_ctor::hkArray_hkxAttribute_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkxAttribute_hkContainerHeapAllocator_ctor

// @f4 0x141a9b660
namespace ns_hkArrayBase_hkxAttribute_ctor {
// src: PC_PDB_2019 0x141a9b660  hkArrayBase<hkxAttribute>::hkArrayBase<hkxAttribute>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkxAttribute_ctor
{
    hkArrayBase_hkxAttribute_ctor();
};

hkArrayBase_hkxAttribute_ctor::hkArrayBase_hkxAttribute_ctor()
{
}
}   // namespace ns_hkArrayBase_hkxAttribute_ctor

// @f4 0x141a9b670
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkxAttributeGroup_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}

// @f4 0x142aea170
extern unsigned char hkxAttributeGroupClass_Members[];
extern unsigned char hkxAttributeGroupClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxAttributeGroupClass()
{
    hkClass_ctor(hkxAttributeGroupClass, "hkxAttributeGroup", 0, 24, 0, 0, 0, 0, hkxAttributeGroupClass_Members, 2, 0, 0, 0, 0);
}
