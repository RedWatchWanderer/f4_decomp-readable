// hknpModifierManager::ModifierEntry: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpCollisionFlags.h"

namespace layout {
struct hknpModifierManager_ModifierEntry
{
    hknpCollisionFlags m_enablingFlags;   // 0x00
    char pad04[0xc];
};   // 0x10
}
