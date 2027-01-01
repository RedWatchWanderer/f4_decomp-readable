// BSSystemFileStreamer::ControlRequestTree::Node: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSSystemFileStreamer_ControlRequest;

struct ControlRequestTree_Node
{
    BSSystemFileStreamer_ControlRequest* pLeft;   // 0x00
    BSSystemFileStreamer_ControlRequest* pRight;   // 0x08
    char pad10[0x8];
    unsigned __int64 ParentAndBlack;   // 0x18
};   // 0x20
}
