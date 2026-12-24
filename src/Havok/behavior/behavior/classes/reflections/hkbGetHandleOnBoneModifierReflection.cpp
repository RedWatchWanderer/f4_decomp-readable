// Functions of Havok/behavior/behavior/classes/reflections/hkbGetHandleOnBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de41a0
namespace ns_hkbGetHandleOnBoneModifier_staticClass {
extern unsigned char hkbGetHandleOnBoneModifierClass[];

void* hkbGetHandleOnBoneModifier_staticClass()
{
    return hkbGetHandleOnBoneModifierClass;
}
}   // namespace ns_hkbGetHandleOnBoneModifier_staticClass

// @f4 0x141de41b0
namespace ns_finishLoadedObjecthkbGetHandleOnBoneModifier {
void hkbGetHandleOnBoneModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbGetHandleOnBoneModifier(void* object)
{
    if (object != 0)
        hkbGetHandleOnBoneModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbGetHandleOnBoneModifier

// @f4 0x141de41d0
namespace ns_cleanupLoadedObjecthkbGetHandleOnBoneModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbGetHandleOnBoneModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetHandleOnBoneModifier

// @f4 0x142afca00
namespace ns_init_hkbGetHandleOnBoneModifierClass {
extern unsigned char hkbGetHandleOnBoneModifierClass_Members[];
extern unsigned char hkbGetHandleOnBoneModifier_Default[];
extern unsigned char hkbGetHandleOnBoneModifierClass[];
extern unsigned char hkbModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbGetHandleOnBoneModifierClass()
{
    hkClass_ctor(hkbGetHandleOnBoneModifierClass, "hkbGetHandleOnBoneModifier", hkbModifierClass, 112, 0, 0, 0, 0, hkbGetHandleOnBoneModifierClass_Members, 4, hkbGetHandleOnBoneModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbGetHandleOnBoneModifierClass

// @f4 0x142afca70
namespace ns_init_hkbGetHandleOnBoneModifierTypeInfo {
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

extern hkTypeInfo hkbGetHandleOnBoneModifierTypeInfo;
const void* getVtablehkbGetHandleOnBoneModifier();
void finishLoadedObjecthkbGetHandleOnBoneModifier(void* object, int finishing);
void cleanupLoadedObjecthkbGetHandleOnBoneModifier(void* object);

// src: string ("hkbGetHandleOnBoneModifier" type info registration)
void InitTypeInfo_hkbGetHandleOnBoneModifier()
{
    const void* vtable = getVtablehkbGetHandleOnBoneModifier();
    hkbGetHandleOnBoneModifierTypeInfo.typeName = "hkbGetHandleOnBoneModifier";
    hkbGetHandleOnBoneModifierTypeInfo.scopedName = "!hkbGetHandleOnBoneModifier";
    hkbGetHandleOnBoneModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbGetHandleOnBoneModifier;
    hkbGetHandleOnBoneModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbGetHandleOnBoneModifier;
    hkbGetHandleOnBoneModifierTypeInfo.vtable = vtable;
    hkbGetHandleOnBoneModifierTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbGetHandleOnBoneModifierTypeInfo
