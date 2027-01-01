// EffectSetting: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/EffectSetting_EffectSettingData.h"

namespace layout {
struct EffectSetting
{
    char pad00[0x70];
    EffectSetting_EffectSettingData data;   // 0x70
    char pad170[0x40];
};   // 0x1b0
}
