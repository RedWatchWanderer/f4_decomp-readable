// std::_Container_proxy: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct std_Container_base12;

struct std_Container_proxy
{
    const std_Container_base12* _Mycont;   // 0x00
    char pad08[0x8];
};   // 0x10
}
