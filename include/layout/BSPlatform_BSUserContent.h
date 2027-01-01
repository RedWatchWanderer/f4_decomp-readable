// BSPlatform::BSUserContent: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSTArray_BNetImage.h"
#include "layout/BSTArray_ReleaseNote.h"

namespace layout {
struct BSPlatform_BSUserContent
{
    char pad00[0xc8];
    BSTArray_BNetImage DetailedImages;   // 0xc8
    char pade0[0x60];
    BSTArray_ReleaseNote ReleaseNotes;   // 0x140
};   // 0x158
}
