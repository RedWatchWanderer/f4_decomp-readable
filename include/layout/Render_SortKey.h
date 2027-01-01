// Scaleform::Render::SortKey: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_SortKeyInterface;

struct Render_SortKey
{
    Render_SortKeyInterface* pImpl;   // 0x00
    void* Data;   // 0x08
};   // 0x10
}
