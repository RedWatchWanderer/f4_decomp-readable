// hknpThreadSafetyCheck: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hknpThreadSafetyCheck
{
    char pad00[0x38];
};   // 0x38
}
