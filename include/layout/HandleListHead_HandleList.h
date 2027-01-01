// BSModelDB::HandleListHead::HandleList: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

namespace layout {
struct HandleListHead_HandleList
{
    BSResource_RHandleType_Entry_NiNode hHandle;   // 0x00
    char pad08[0x8];
};   // 0x10
}
