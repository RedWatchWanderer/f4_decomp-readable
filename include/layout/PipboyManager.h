// PipboyManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"

class TESBoundObject;

namespace layout {
struct PipboyManager
{
    char pad00[0x190];
    BSFixedString strMenuToOpen;   // 0x190
    BSFixedString strOpenAnimEvent;   // 0x198
    char pad1a0[0x10];
    ::TESBoundObject* pItemAnimOnClose;   // 0x1b0
    char pad1b8[0xe];
    bool bPipboyOpening;   // 0x1c6
    char pad1c7[0x29];
};   // 0x1f0
}
