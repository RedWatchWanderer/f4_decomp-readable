// PipboyPrimitiveValue<unsigned int>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct PipboyPrimitiveValue_unsigned_int
{
    char pad00[0x18];
    unsigned int Value;   // 0x18
    char pad1c[0x4];
};   // 0x20
}
