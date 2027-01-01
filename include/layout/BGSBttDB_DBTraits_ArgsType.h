// BGSBttDB::DBTraits::ArgsType: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSTerrainNode;

namespace layout {
struct BGSBttDB_DBTraits_ArgsType
{
    ::BGSTerrainNode* pNode;   // 0x00
    unsigned int uiLevel;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
