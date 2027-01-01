// GameScript::RefrOrInventoryObj: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class TESObjectREFR;

namespace layout {
struct GameScript_RefrOrInventoryObj
{
    ::TESObjectREFR* pRef;   // 0x00
    ::TESObjectREFR* pContainer;   // 0x08
    unsigned short usUniqueID;   // 0x10
    char pad12[0x6];
};   // 0x18
}
