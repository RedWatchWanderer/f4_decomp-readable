// BIPOBJECT: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTSmartPointer_WeaponAnimationGraphManagerHolder.h"
#include "layout/NiPointer_NiAVObject.h"

class BGSObjectInstanceExtra;

namespace layout {
struct BIPOBJECT
{
    char pad00[0x10];
    ::BGSObjectInstanceExtra* pModExtra;   // 0x10
    char pad18[0x18];
    NiPointer_NiAVObject spPartClone;   // 0x30
    char pad38[0x8];
    BSTSmartPointer_WeaponAnimationGraphManagerHolder spObjectGraphManager;   // 0x40
    char pad48[0x10];
};   // 0x58
}
