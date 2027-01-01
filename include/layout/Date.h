// Date: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Date
{
    unsigned short sDate;   // 0x00
    unsigned short sYear;   // 0x02
};   // 0x4
}
