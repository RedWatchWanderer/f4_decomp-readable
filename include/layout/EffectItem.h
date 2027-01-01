// EffectItem: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/EffectItemData.h"
#include "layout/TESCondition.h"

namespace layout {
struct EffectSetting;

struct EffectItem
{
    EffectItemData data;   // 0x00
    char pad0c[0x4];
    EffectSetting* pEffectSetting;   // 0x10
    float fRawCost;   // 0x18
    char pad1c[0x4];
    TESCondition Conditions;   // 0x20
};   // 0x28
}
