// PACKAGE_DATA: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct PACKAGE_DATA
{
    char pad00[0x4];
    char cPackType;   // 0x04
    char pad05[0x1];
    unsigned char ucMaxSpeed;   // 0x06
    char pad07[0x1];
    unsigned short iFOBehaviorFlags;   // 0x08
    char pad0a[0x2];
};   // 0xc
}
