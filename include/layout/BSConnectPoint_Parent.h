// BSConnectPoint::Parent: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"

namespace layout {
struct BSConnectPoint_Parent
{
    unsigned int uiRefCount;   // 0x00
    char pad04[0x4];
    BSFixedString ParentName;   // 0x08
    BSFixedString Name;   // 0x10
    char pad18[0x20];
};   // 0x38
}
