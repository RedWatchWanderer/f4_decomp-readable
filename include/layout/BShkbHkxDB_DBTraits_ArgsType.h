// BShkbHkxDB::DBTraits::ArgsType: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSFixedString.h"

namespace layout {
struct BShkbHkxDB_DBTraits_ArgsType
{
    bool* pLoadedToken;   // 0x00
    BSFixedString DBDataType;   // 0x08
};   // 0x10
}
