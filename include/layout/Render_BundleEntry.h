// Scaleform::Render::BundleEntry: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_Bundle.h"
#include "layout/Render_SortKey.h"

namespace layout {
struct Render_TreeCacheNode;

struct Render_BundleEntry
{
    Render_BundleEntry* pNextPattern;   // 0x00
    Render_BundleEntry* pChain;   // 0x08
    unsigned short ChainHeight;   // 0x10
    unsigned short IndexHint;   // 0x12
    char pad14[0x4];
    Render_SortKey Key;   // 0x18
    Ptr_Bundle pBundle;   // 0x28
    bool Removed;   // 0x30
    char pad31[0x7];
    Render_TreeCacheNode* pSourceNode;   // 0x38
};   // 0x40
}
