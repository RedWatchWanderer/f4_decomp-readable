// bhkWorld: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkRefPtr_hclBSWorld.h"
#include "layout/hkRefPtr_hknpBSWorld.h"
#include "layout/hkVector4f.h"

namespace layout {
struct bhkWorld
{
    char pad00[0x50];
    hkVector4f Origin;   // 0x50
    hkRefPtr_hknpBSWorld spWorldNP;   // 0x60
    char pad68[0xe0];
    hkRefPtr_hclBSWorld spClothWorld;   // 0x148
    char pad150[0x30];
};   // 0x180
}
