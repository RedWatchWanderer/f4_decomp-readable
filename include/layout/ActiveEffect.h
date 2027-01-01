// ActiveEffect: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/NiPointer_NiNode.h"

namespace layout {
struct BSSimpleList_ReferenceEffect;

struct ActiveEffect
{
    char pad00[0x38];
    BSPointerHandle_Actor hCaster;   // 0x38
    char pad3c[0x4];
    NiPointer_NiNode spSourceNode;   // 0x40
    char pad48[0x20];
    BSSimpleList_ReferenceEffect* pHitEffects;   // 0x68
    char pad70[0x28];
};   // 0x98
}
