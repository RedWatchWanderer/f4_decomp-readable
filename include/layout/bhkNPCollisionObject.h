// bhkNPCollisionObject: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_bhkPhysicsSystem.h"
#include "layout/NiTFlags_unsigned_short_bhkNPCollisionObjectBase.h"

namespace layout {
struct bhkNPCollisionObject
{
    char pad00[0x18];
    NiTFlags_unsigned_short_bhkNPCollisionObjectBase m_uFlags;   // 0x18
    char pad1a[0x6];
    NiPointer_bhkPhysicsSystem spSystem;   // 0x20
    unsigned int uiSystemBodyIdx;   // 0x28
    char pad2c[0x4];
};   // 0x30
}
