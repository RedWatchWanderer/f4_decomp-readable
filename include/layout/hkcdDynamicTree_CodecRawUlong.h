// hkcdDynamicTree::CodecRawUlong: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkcdDynamicTree_CodecRawUlong
{
    char pad00[0x28];
    unsigned __int64 m_children[2];   // 0x28
    char pad38[0x8];
};   // 0x40
}
