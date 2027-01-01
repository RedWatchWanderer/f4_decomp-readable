// BSResource::ID: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSResource_ID
{
    unsigned int uiFile;   // 0x00
    unsigned int uiExt;   // 0x04
    unsigned int uiDir;   // 0x08
};   // 0xc
}
