// NiAVObject: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiCollisionObject.h"
#include "layout/NiTFlags_unsigned_int64.h"
#include "layout/NiTransform.h"

class NiNode;

namespace layout {
struct NiAVObject
{
    char pad00[0x28];
    ::NiNode* m_pkParent;   // 0x28
    char pad30[0x40];
    NiTransform m_kWorld;   // 0x70
    char padb0[0x50];
    NiPointer_NiCollisionObject m_spCollisionObject;   // 0x100
    NiTFlags_unsigned_int64 m_uFlags;   // 0x108
    char pad110[0x10];
};   // 0x120
}
