// ActorPackage: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"

namespace layout {
struct ActorPackage
{
    char pad00[0x18];
    BSPointerHandle_TESObjectREFR hTarget;   // 0x18
    char pad1c[0x14];
};   // 0x30
}
