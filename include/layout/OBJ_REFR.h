// OBJ_REFR: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPoint3A.h"

class TESBoundObject;

namespace layout {
struct OBJ_REFR
{
    NiPoint3A Angle;   // 0x00
    NiPoint3A Location;   // 0x10
    ::TESBoundObject* pObjectReference;   // 0x20
    char pad28[0x8];
};   // 0x30
}
