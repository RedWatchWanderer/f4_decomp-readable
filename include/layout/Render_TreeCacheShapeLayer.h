// Scaleform::Render::TreeCacheShapeLayer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Render_TreeCacheNode;
struct Render_TreeNode;

struct Render_TreeCacheShapeLayer
{
    char pad00[0x20];
    Render_TreeNode* pNode;   // 0x20
    char pad28[0x8];
    Render_TreeCacheNode* pParent;   // 0x30
    char pad38[0x98];
};   // 0xd0
}
