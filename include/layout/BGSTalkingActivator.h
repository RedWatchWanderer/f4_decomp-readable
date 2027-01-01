// BGSTalkingActivator: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSVoiceType;
class TESObjectREFR;

namespace layout {
struct BGSTalkingActivator
{
    char pad00[0x148];
    ::TESObjectREFR* pTempRef;   // 0x148
    ::BGSVoiceType* pVoiceType;   // 0x150
};   // 0x158
}
