// ActorMovementData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/MovementData.h"
#include "layout/MovementTweenerOutputData.h"

namespace layout {
struct ActorMovementData
{
    MovementData HandlerData;   // 0x00
    MovementTweenerOutputData TweenerData;   // 0x30
    char pad48[0x8];
};   // 0x50
}
