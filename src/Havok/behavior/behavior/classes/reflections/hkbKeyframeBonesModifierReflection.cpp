// Functions of Havok/behavior/behavior/classes/reflections/hkbKeyframeBonesModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141de4c20
namespace ns_finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo() {
}
}   // namespace ns_finishLoadedObjecthkbKeyframeBonesModifierKeyframeInfo

// @f4 0x141de4c30
namespace ns_cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo() {
}
}   // namespace ns_cleanupLoadedObjecthkbKeyframeBonesModifierKeyframeInfo

// @f4 0x141de4c40
namespace ns_finishLoadedObjecthkbKeyframeBonesModifier {
void hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbKeyframeBonesModifier(void* object)
{
    if (object != 0)
        hkbKeyframeBonesModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbKeyframeBonesModifier

// @f4 0x141de4c60
namespace ns_cleanupLoadedObjecthkbKeyframeBonesModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbKeyframeBonesModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbKeyframeBonesModifier

// @f4 0x141de4c70
namespace ns_getVtablehkbKeyframeBonesModifier {
// src: PC_PDB_2019 0x141de4c70

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbKeyframeBonesModifier
{
public:
    hkbKeyframeBonesModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbKeyframeBonesModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbKeyframeBonesModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbKeyframeBonesModifier
