// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkcdDynamicTree_CodecRawUlong;

struct Tree_NodeContext
{
    char pad00[0x20];
    const hkcdDynamicTree_CodecRawUlong* m_node;   // 0x20
    char pad28[0x8];
};   // 0x30
}
