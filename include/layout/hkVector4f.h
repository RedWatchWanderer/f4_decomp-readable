// hkVector4f: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkVector4f
{
    char pad00[0x10];
};   // 0x10
}
