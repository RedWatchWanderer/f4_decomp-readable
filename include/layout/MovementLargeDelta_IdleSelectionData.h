// MovementLargeDelta::IdleSelectionData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/MovementLargeDelta_CurrentState.h"
#include "layout/MovementLargeDelta_DesiredState.h"

namespace layout {
struct MovementLargeDelta_IdleSelectionData
{
    MovementLargeDelta_CurrentState FromState;   // 0x00
    MovementLargeDelta_DesiredState ToState;   // 0x08
};   // 0x10
}
