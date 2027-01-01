// Scaleform::Render::BundleEntryRange: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_BundleEntry;

struct Render_BundleEntryRange
{
    Render_BundleEntry* pFirst;   // 0x00
    Render_BundleEntry* pLast;   // 0x08
    unsigned long Length;   // 0x10
    char pad14[0x4];
};   // 0x18
}
