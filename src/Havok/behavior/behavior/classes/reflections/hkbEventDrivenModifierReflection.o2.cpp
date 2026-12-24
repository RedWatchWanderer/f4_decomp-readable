// Functions of Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afbad0
namespace ns_init_hkbEventDrivenModifierClass {
extern unsigned char hkbEventDrivenModifier_Members[];
extern unsigned char hkbEventDrivenModifier_Default[];
extern unsigned char hkbEventDrivenModifierClass[];
extern unsigned char hkbModifierWrapperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventDrivenModifierClass()
{
    hkClass_ctor(hkbEventDrivenModifierClass, "hkbEventDrivenModifier", hkbModifierWrapperClass, 112, 0, 0, 0, 0, hkbEventDrivenModifier_Members, 4, hkbEventDrivenModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbEventDrivenModifierClass

// @f4 0x142afbb40
namespace ns_init_hkbEventDrivenModifierTypeInfo {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbEventDrivenModifierTypeInfo;
const void* getVtablehkbEventDrivenModifier();
void finishLoadedObjecthkbEventDrivenModifier(void* object, int finishing);
void cleanupLoadedObjecthkbEventDrivenModifier(void* object);

// src: string ("hkbEventDrivenModifier" type info registration)
void InitTypeInfo_hkbEventDrivenModifier()
{
    const void* vtable = getVtablehkbEventDrivenModifier();
    hkbEventDrivenModifierTypeInfo.typeName = "hkbEventDrivenModifier";
    hkbEventDrivenModifierTypeInfo.scopedName = "!hkbEventDrivenModifier";
    hkbEventDrivenModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbEventDrivenModifier;
    hkbEventDrivenModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbEventDrivenModifier;
    hkbEventDrivenModifierTypeInfo.vtable = vtable;
    hkbEventDrivenModifierTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbEventDrivenModifierTypeInfo
