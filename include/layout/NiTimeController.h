// NiTimeController: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiTimeController.h"
#include "layout/NiTFlags_unsigned_short_NiTimeController.h"

class NiObjectNET;

namespace layout {
struct NiTimeController
{
    char pad00[0x10];
    NiTFlags_unsigned_short_NiTimeController m_uFlags;   // 0x10
    char pad12[0x26];
    ::NiObjectNET* m_pkTarget;   // 0x38
    NiPointer_NiTimeController m_spNext;   // 0x40
};   // 0x48
}
