// Functions of Havok/behavior/behavior/classes/reflections/hkbGetHandleOnBoneModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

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
