// TESCondition: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class TESConditionItem;

namespace layout {
struct TESCondition
{
    ::TESConditionItem* pHead;   // 0x00
};   // 0x8
}
