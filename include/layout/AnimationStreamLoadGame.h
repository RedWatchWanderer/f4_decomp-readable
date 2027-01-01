// AnimationStreamLoadGame: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;

namespace layout {
struct AnimationStreamLoadGame
{
    char pad00[0x8];
    ::BGSLoadGameBuffer* apLoadGameBuffer;   // 0x08
};   // 0x10
}
