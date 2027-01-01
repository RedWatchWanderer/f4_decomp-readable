// Actor: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/BSTSmartPointer_MovementControllerNPC.h"
#include "layout/NiTFlags_unsigned_int.h"
#include "layout/OBJ_REFR.h"

class AIProcess;

namespace layout {
struct Actor
{
    char pad00[0x10];
    unsigned int iFormFlags;   // 0x10
    char pad14[0xac];
    OBJ_REFR data;   // 0xc0
    char padf0[0x10];
    BSTSmartPointer_ExtraDataList spExtraList;   // 0x100
    char pad108[0x1c8];
    NiTFlags_unsigned_int m_uFlags;   // 0x2d0
    char pad2d4[0x2c];
    ::AIProcess* pCurrentProcess;   // 0x300
    char pad308[0x10];
    BSTSmartPointer_MovementControllerNPC spMovementController;   // 0x318
    char pad320[0x170];
};   // 0x490
}
