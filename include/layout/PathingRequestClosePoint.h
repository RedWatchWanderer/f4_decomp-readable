// PathingRequestClosePoint: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPathingLocation.h"
#include "layout/BSTSmartPointer_IValidateGoalFunctor.h"

namespace layout {
struct PathingRequestClosePoint
{
    char pad00[0x140];
    BSTSmartPointer_IValidateGoalFunctor spValidGoalFunc;   // 0x140
    BSPathingLocation MinDistLoc;   // 0x148
    char pad178[0x10];
};   // 0x188
}
