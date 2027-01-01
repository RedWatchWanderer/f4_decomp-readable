// Scaleform::GFx::AS3::Instances::fl::Domain: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AS3_SPtr_VMAppDomain.h"

namespace layout {
struct fl_Domain
{
    char pad00[0x20];
    unsigned long RefCount;   // 0x20
    char pad24[0x1c];
    AS3_SPtr_VMAppDomain VMDomain;   // 0x40
    char pad48[0x20];
};   // 0x68
}
