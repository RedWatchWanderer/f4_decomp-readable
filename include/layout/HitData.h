// HitData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSTSmartPointer_VATSCommand.h"

namespace layout {
struct HitData
{
    char pad00[0x40];
    BSPointerHandle_Actor hAggressor;   // 0x40
    char pad44[0x34];
    BSTSmartPointer_VATSCommand spVATSCommand;   // 0x78
    char pad80[0x44];
    unsigned int uiFlags;   // 0xc4
    char padc8[0x18];
};   // 0xe0
}
