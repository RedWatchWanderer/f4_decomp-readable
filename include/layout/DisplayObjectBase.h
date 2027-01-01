// Scaleform::GFx::DisplayObjectBase: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/Ptr_TreeNode.h"

namespace layout {
struct DisplayObjectBase_IndirectTransformDataType;

struct DisplayObjectBase
{
    char pad00[0x8];
    int RefCount;   // 0x08
    char pad0c[0x3c];
    Ptr_TreeNode pRenNode;   // 0x48
    char pad50[0x10];
    DisplayObjectBase_IndirectTransformDataType* pIndXFormData;   // 0x60
    char pad68[0x4];
    unsigned char BlendMode;   // 0x6c
    char pad6d[0x3];
};   // 0x70
}
