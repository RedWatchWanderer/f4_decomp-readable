// TESObjectWEAP: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/TESObjectWEAP_Data.h"

namespace layout {
struct TESObjectWEAP
{
    char pad00[0x198];
    TESObjectWEAP_Data WeaponData;   // 0x198
    char pad2d0[0x30];
};   // 0x300
}
