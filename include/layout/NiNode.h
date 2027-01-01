// NiNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiCollisionObject.h"
#include "layout/NiTObjectArray_NiAVObject.h"

namespace layout {
struct NiNode
{
    char pad00[0x100];
    NiPointer_NiCollisionObject m_spCollisionObject;   // 0x100
    char pad108[0x18];
    NiTObjectArray_NiAVObject m_kChildren;   // 0x120
    char pad138[0x8];
};   // 0x140
}
