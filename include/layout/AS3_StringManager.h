// Scaleform::GFx::AS3::StringManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ASStringManager;

struct AS3_StringManager
{
    char pad00[0x208];
    ASStringManager* pStringManager;   // 0x208
    char pad210[0x8];
};   // 0x218
}
