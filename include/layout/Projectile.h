// Projectile: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_ActorCause.h"
#include "layout/NiPointer_NiLight.h"
#include "layout/NiPointer_bhkNPCollisionObject.h"
#include "layout/OBJ_REFR.h"

namespace layout {
struct Projectile
{
    char pad00[0xc0];
    OBJ_REFR data;   // 0xc0
    char padf0[0x80];
    NiPointer_bhkNPCollisionObject spCollisionObject;   // 0x170
    char pad178[0x20];
    NiPointer_NiLight spLight;   // 0x198
    NiPointer_ActorCause spActorCause;   // 0x1a0
    char pad1a8[0x70];
    float fPower;   // 0x218
    char pad21c[0x54];
};   // 0x270
}
