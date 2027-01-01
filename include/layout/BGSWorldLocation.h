// BGSWorldLocation: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class TESForm;

namespace layout {
struct BGSWorldLocation
{
    ::NiPoint3 Point;   // 0x00
    char pad0c[0x4];
    ::TESForm* pSpace;   // 0x10
};   // 0x18
}
