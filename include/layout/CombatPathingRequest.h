// CombatPathingRequest: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPathingActorAttributes.h"

namespace layout {
struct CombatPathingRequest
{
    char pad00[0x8];
    unsigned int uiRefCount;   // 0x08
    char pad0c[0xb4];
    BSPathingActorAttributes ActorAttributes;   // 0xc0
    char pade0[0x88];
};   // 0x168
}
