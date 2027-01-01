// hknpBodyManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkArray_hknpBody.h"
#include "layout/hknpBodyId.h"

namespace layout {
struct hknpBodyManager
{
    char pad00[0x10];
    hkArray_hknpBody m_bodies;   // 0x10
    char pad20[0x4];
    hknpBodyId m_firstFreeBodyId;   // 0x24
    char pad28[0xa0];
};   // 0xc8
}
