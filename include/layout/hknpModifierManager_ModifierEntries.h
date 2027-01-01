// hknpModifierManager::ModifierEntries: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpModifierManager_ModifierEntry.h"

namespace layout {
struct hknpModifierManager_ModifierEntries
{
    int m_allEnablingFlags;   // 0x00
    int m_numModifiers;   // 0x04
    hknpModifierManager_ModifierEntry m_entries[8];   // 0x08
};   // 0x88
}
