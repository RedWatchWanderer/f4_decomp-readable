// ContainerObject: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class TESBoundObject;

namespace layout {
struct ContainerObject
{
    int i_count;   // 0x00
    char pad04[0x4];
    ::TESBoundObject* pObj;   // 0x08
    char pad10[0x8];
};   // 0x18
}
