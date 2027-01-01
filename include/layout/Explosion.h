// Explosion: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_ActorCause.h"
#include "layout/OBJ_REFR.h"

namespace layout {
struct Explosion
{
    char pad00[0xc0];
    OBJ_REFR data;   // 0xc0
    char padf0[0x44c];
    float fOuterRadius;   // 0x53c
    char pad540[0x60];
    BSTSmartPointer_ActorCause spActorCause;   // 0x5a0
    char pad5a8[0x50];
    unsigned int uiFlags;   // 0x5f8
    char pad5fc[0x4];
};   // 0x600
}
