// Scaleform::GFx::AS3::Instances::fl_geom::Vector3D: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct fl_geom_Vector3D
{
    char pad00[0x20];
    unsigned long RefCount;   // 0x20
    char pad24[0x1c];
    double x;   // 0x40
    double y;   // 0x48
    double z;   // 0x50
    char pad58[0x8];
};   // 0x60
}
