// ButtonEvent: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ButtonEvent
{
    char pad00[0x8];
    int eDevice;   // 0x08
    char pad0c[0x4];
    int eEventType;   // 0x10
    char pad14[0x10];
    int eHandled;   // 0x24
    char pad28[0x8];
    int iIDCode;   // 0x30
    char pad34[0x4];
    float fValue;   // 0x38
    float fHeldDownSecs;   // 0x3c
};   // 0x40
}
