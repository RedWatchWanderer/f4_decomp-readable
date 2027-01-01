// hkbInternal::hks::ApiStack: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkbInternal_HksObject;

struct hks_ApiStack
{
    hkbInternal_HksObject* top;   // 0x00
    hkbInternal_HksObject* base;   // 0x08
    char pad10[0x8];
    hkbInternal_HksObject* bottom;   // 0x18
};   // 0x20
}
