// PathingRequestSafeStraightLine: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPathingGoal.h"
#include "layout/BSPathingLocation.h"
#include "layout/BSTSmartPointer_IValidateGoalFunctor.h"

class TESObjectREFR;

namespace layout {
struct PathingRequestSafeStraightLine
{
    char pad00[0x48];
    BSPathingGoal Goal;   // 0x48
    char pad98[0xa8];
    BSTSmartPointer_IValidateGoalFunctor spValidGoalFunc;   // 0x140
    BSPathingLocation MinDistLoc;   // 0x148
    float fMinDistance;   // 0x178
    float fMaxDistance;   // 0x17c
    char pad180[0x8];
    ::TESObjectREFR* pTarget;   // 0x188
};   // 0x190
}
