// PowerUtils::GridAdjacencyMapNode: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSTSet_GridConnection;

struct PowerUtils_GridAdjacencyMapNode
{
    unsigned int uiFormID;   // 0x00
    char pad04[0x4];
    BSTSet_GridConnection* pConnectionSet;   // 0x08
};   // 0x10
}
