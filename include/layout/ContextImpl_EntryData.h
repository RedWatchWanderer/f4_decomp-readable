// Scaleform::Render::ContextImpl::EntryData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ContextImpl_EntryData
{
    char pad00[0xa];
    unsigned short Flags;   // 0x0a
    char pad0c[0x4];
};   // 0x10
}
