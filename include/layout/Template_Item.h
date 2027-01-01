// BGSMod::Template::Item: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct Template_Items;

struct Template_Item
{
    char pad00[0x10];
    char* pBuffer;   // 0x10
    unsigned int uiSize;   // 0x18
    char pad1c[0x4];
    Template_Items* pParentTemplate;   // 0x20
    char pad28[0x8];
    unsigned short usParent;   // 0x30
    char pad32[0x2];
    unsigned char cKeywords;   // 0x34
    char pad35[0x3];
};   // 0x38
}
