// Functions of Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afcd40
namespace ns_init_hkbGetWorldFromModelModifierInternalStateClass {
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGetWorldFromModelModifierInternalStateClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierInternalStateClass, "hkbGetWorldFromModelModifierInternalState", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbGetWorldFromModelModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbGetWorldFromModelModifierInternalStateClass

// @f4 0x142afcdb0
namespace ns_init_hkbGetWorldFromModelModifierInternalStateTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbGetWorldFromModelModifierInternalStateTypeInfo;
void finishLoadedObjecthkbGetWorldFromModelModifierInternalState(void* object, int32_t finishing);
void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState(void* object);
const void* getVtablehkbGetWorldFromModelModifierInternalState();

void init_hkbGetWorldFromModelModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbGetWorldFromModelModifierInternalState();
    hkbGetWorldFromModelModifierInternalStateTypeInfo.name = "hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo.signature = "!hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbGetWorldFromModelModifierInternalState;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.vtable = vtable;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.objectSize = 0x30;
}
}   // namespace ns_init_hkbGetWorldFromModelModifierInternalStateTypeInfo
