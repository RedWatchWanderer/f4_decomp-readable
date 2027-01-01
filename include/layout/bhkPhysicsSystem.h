// bhkPhysicsSystem: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkRefPtr_hknpPhysicsSystem.h"
#include "layout/hkRefPtr_hknpPhysicsSystemData.h"

namespace layout {
struct bhkPhysicsSystem
{
    char pad00[0x10];
    hkRefPtr_hknpPhysicsSystemData spSystemData;   // 0x10
    hkRefPtr_hknpPhysicsSystem spSystemInstance;   // 0x18
    char pad20[0x8];
};   // 0x28
}
