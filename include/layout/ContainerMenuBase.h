// ContainerMenuBase: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/DisableHeavyItemsFunc.h"
#include "layout/InventoryUserUIInterface.h"
#include "layout/std_unique_ptr_BSGFxShaderFXTarget.h"

namespace layout {
struct ContainerMenuBase
{
    char pad00[0x178];
    std_unique_ptr_BSGFxShaderFXTarget pContainerList_mc;   // 0x178
    char pad180[0x20];
    InventoryUserUIInterface PlayerInv;   // 0x1a0
    InventoryUserUIInterface ContainerInv;   // 0x220
    char pad2a0[0x170];
    int eMode;   // 0x410
    char pad414[0x4];
    DisableHeavyItemsFunc DisableHeavyFunc;   // 0x418
    BSPointerHandle_TESObjectREFR hContainerRef;   // 0x428
    char pad42c[0x4];
};   // 0x430
}
