// Scaleform::Render::TreeCacheNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_TreeCacheRoot;
struct Render_TreeNode;

struct Render_TreeCacheNode
{
    char pad00[0x18];
    Render_TreeCacheRoot* pRoot;   // 0x18
    Render_TreeNode* pNode;   // 0x20
    char pad28[0x8];
    Render_TreeCacheNode* pParent;   // 0x30
    char pad38[0x8];
    Render_TreeCacheNode* pMask;   // 0x40
    unsigned short Depth;   // 0x48
    unsigned short Flags;   // 0x4a
    char pad4c[0x24];
};   // 0x70
}
