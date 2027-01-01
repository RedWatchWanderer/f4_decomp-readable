// BSPSysHavokUpdateModifier: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiPSysRotationModifier.h"

namespace layout {
struct BSPSysHavokUpdateModifier_ICollisionObjectHandler;

struct BSPSysHavokUpdateModifier
{
    char pad00[0x48];
    BSPSysHavokUpdateModifier_ICollisionObjectHandler* pCollisionObjectHandler;   // 0x48
    NiPointer_NiPSysRotationModifier spRotationModifier;   // 0x50
};   // 0x58
}
