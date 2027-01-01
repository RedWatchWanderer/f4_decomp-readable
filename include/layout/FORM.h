// FORM: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct FORM
{
    unsigned int form;   // 0x00
    unsigned int length;   // 0x04
    char pad08[0x10];
};   // 0x18
}
