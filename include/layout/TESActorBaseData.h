// TESActorBaseData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ACTOR_BASE_DATA.h"

class BGSVoiceType;

namespace layout {
struct TESActorBaseData
{
    char pad00[0x8];
    ACTOR_BASE_DATA actorData;   // 0x08
    char pad1c[0xc];
    ::BGSVoiceType* pVoiceType;   // 0x28
    char pad30[0x38];
};   // 0x68
}
