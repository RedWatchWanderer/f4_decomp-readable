// hknpModifierManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpCollisionFlags.h"
#include "layout/hknpModifierManager_ModifierEntries.h"

namespace layout {
struct hknpModifierManager
{
    hknpModifierManager_ModifierEntries m_modifiersPerFunction[10];   // 0x00
    char pad550[0xa0];
    hknpCollisionFlags m_globalBodyFlags;   // 0x5f0
    char pad5f4[0x24];
};   // 0x618
}
