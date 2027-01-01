// TESObjectTREE: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BGSLocalizedString.h"
#include "layout/OBJ_TREE.h"

struct BaseTreeData;

namespace layout {
struct TESObjectTREE
{
    char pad00[0x1a];
    unsigned char cFormType;   // 0x1a
    char pad1b[0x95];
    BGSLocalizedString strFullName;   // 0xb0
    char padb8[0x20];
    OBJ_TREE Data;   // 0xd8
    ::BaseTreeData* pBaseData;   // 0x108
    int eType;   // 0x110
    char pad114[0x4];
};   // 0x118
}
