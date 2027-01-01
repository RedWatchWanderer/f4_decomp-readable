// BSPathingRequest: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPathingActorAttributes.h"
#include "layout/BSPathingGoal.h"
#include "layout/BSPathingStart.h"

namespace layout {
struct BSPathingRequest
{
    char pad00[0x10];
    BSPathingStart Start;   // 0x10
    BSPathingGoal Goal;   // 0x48
    char pad98[0x28];
    BSPathingActorAttributes ActorAttributes;   // 0xc0
    char pade0[0x60];
};   // 0x140
}
