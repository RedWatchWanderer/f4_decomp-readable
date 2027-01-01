// BSTOptional<HUDNotificationDisplayData>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTOptional_HUDNotificationDisplayData
{
    char pad00[0x10];
    bool hasValue;   // 0x10
    char pad11[0x7];
};   // 0x18
}
