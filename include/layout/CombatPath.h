// CombatPath: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AITimer.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/CombatFlagsT_int.h"
#include "layout/NiPointer_CombatPathController.h"

namespace layout {
struct CombatPath
{
    char pad00[0x8];
    unsigned int m_uiRefCount;   // 0x08
    char pad0c[0x4];
    BSPointerHandle_Actor hActor;   // 0x10
    char pad14[0xc];
    AITimer RetryTimer;   // 0x20
    AITimer WaitTimer;   // 0x28
    NiPointer_CombatPathController spPathController;   // 0x30
    CombatFlagsT_int Flags;   // 0x38
    char pad3c[0x4];
};   // 0x40
}
