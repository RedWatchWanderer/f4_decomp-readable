// Functions of Havok/behavior/behavior/modifier/ragdoll/hkbKeyframeBonesModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141ee8e70
namespace ns_hkbKeyframeBonesModifier_collectBindables {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x68];
    Object3* m68; // +0x68
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbKeyframeBonesModifier_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m68 != 0)
    {
        apArg1->m68->vf4(apArg2);
    }
}
}   // namespace ns_hkbKeyframeBonesModifier_collectBindables

// @f4 0x141ee8eb0
namespace ns_hkbKeyframeBonesModifier_activate {
struct Object
{
    uint8_t unk00[0x22];
    uint8_t flag;
    uint8_t unk23[0x30 - 0x23];
};

struct Owner
{
    uint8_t unk00[0x58];
    Object* items;
    int count;
};

void hkbKeyframeBonesModifier_activate(Owner* owner)
{
    for (int i = 0; i < owner->count; ++i)
        owner->items[i].flag = 0;
}
}   // namespace ns_hkbKeyframeBonesModifier_activate
