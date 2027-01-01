// PlayerRadiationDamageData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_ActiveEffect.h"

namespace layout {
struct PlayerRadiationDamageData
{
    BSTSmartPointer_ActiveEffect spEffect;   // 0x00
};   // 0x8
}
