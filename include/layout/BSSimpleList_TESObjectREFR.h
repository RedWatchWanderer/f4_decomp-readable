// BSSimpleList<TESObjectREFR *>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class TESObjectREFR;

namespace layout {
struct BSSimpleList_TESObjectREFR
{
    ::TESObjectREFR* m_item;   // 0x00
    BSSimpleList_TESObjectREFR* m_pkNext;   // 0x08
};   // 0x10
}
