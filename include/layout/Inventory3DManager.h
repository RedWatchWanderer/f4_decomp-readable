// Inventory3DManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSInventoryItem.h"
#include "layout/BSTArray_LoadedInventoryModel.h"
#include "layout/NiPointer_NewInventoryMenuItemLoadTask.h"

class TESForm;

namespace layout {
struct Inventory3DManager
{
    char pad00[0x30];
    BSTArray_LoadedInventoryModel LoadedModelsA;   // 0x30
    char pad48[0x60];
    NiPointer_NewInventoryMenuItemLoadTask spLoadTask;   // 0xa8
    char padb0[0x18];
    BGSInventoryItem QueuedDisplayItem;   // 0xc8
    unsigned int uiItemExtraIndex;   // 0xd8
    char paddc[0x4];
    ::TESForm* pItemBase;   // 0xe0
    unsigned char DisableInputUserCount;   // 0xe8
    char pade9[0x4f];
    bool bQueueShowItem;   // 0x138
    bool bMouseRotation;   // 0x139
    char pad13a[0x6];
};   // 0x140
}
