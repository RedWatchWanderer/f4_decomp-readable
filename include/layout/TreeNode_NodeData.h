// Scaleform::Render::TreeNode::NodeData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Render_Cxform.h"
#include "layout/Render_Matrix3x4_float.h"
#include "layout/Render_Rect_float.h"
#include "layout/Render_StateBag.h"

namespace layout {
struct TreeNode_NodeData
{
    char pad00[0x8];
    unsigned short Type;   // 0x08
    unsigned short Flags;   // 0x0a
    char pad0c[0x4];
    Render_Matrix3x4_float M34;   // 0x10
    Render_StateBag States;   // 0x40
    Render_Cxform Cx;   // 0x50
    Render_Rect_float AproxLocalBounds;   // 0x70
    Render_Rect_float AproxParentBounds;   // 0x80
};   // 0x90
}
