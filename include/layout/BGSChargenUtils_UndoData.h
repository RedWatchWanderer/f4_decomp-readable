// BGSChargenUtils::UndoData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BGSChargenUtils_UndoData
{
    int eType;   // 0x00
    unsigned int uiTargetID;   // 0x04
    float fFeatureModifier;   // 0x08
    char pad0c[0x64];
};   // 0x70
}
