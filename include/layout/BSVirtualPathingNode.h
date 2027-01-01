// BSVirtualPathingNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSPathingLocation.h"
#include "layout/BSTSmartPointer_MovementMessage.h"

namespace layout {
struct BSVirtualPathingNode
{
    BSPathingLocation Location;   // 0x00
    BSTSmartPointer_MovementMessage spActionAtNode;   // 0x30
};   // 0x38
}
