// CombatBehaviorThread: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/CombatBehaviorStack.h"
#include "layout/CombatFlagsT_int.h"

class CombatBehaviorController;

namespace layout {
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;   // 0x00
    char pad10[0x110];
    unsigned int uiStackPosition;   // 0x120
    char pad124[0x24];
    int eStatus;   // 0x148
    char pad14c[0x4];
    CombatFlagsT_int Flags;   // 0x150
    char pad154[0x4];
    ::CombatBehaviorController* pController;   // 0x158
    char pad160[0x38];
};   // 0x198
}
