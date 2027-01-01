// AttachDistant3DTask: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiNode.h"

class TESObjectREFR;

namespace layout {
struct AttachDistant3DTask
{
    char pad00[0x30];
    int iRefCount;   // 0x30
    char pad34[0xc];
    ::TESObjectREFR* pRef;   // 0x40
    NiPointer_NiNode spNode;   // 0x48
};   // 0x50
}
