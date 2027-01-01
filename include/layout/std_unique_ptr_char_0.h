// std::unique_ptr<char [0],std::default_delete<char [0]> >: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct std_unique_ptr_char_0
{
    char* _Myptr;   // 0x00
};   // 0x8
}
