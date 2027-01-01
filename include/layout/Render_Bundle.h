// Scaleform::Render::Bundle: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayLH_BundleEntry.h"

namespace layout {
struct Render_Bundle
{
    char pad00[0x8];
    int RefCount;   // 0x08
    char pad0c[0x4];
    ArrayLH_BundleEntry Entries;   // 0x10
    char pad28[0x8];
    bool NeedUpdate;   // 0x30
    char pad31[0x7];
};   // 0x38
}
