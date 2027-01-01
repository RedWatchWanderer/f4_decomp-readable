// hknpBody: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hknpBodyId.h"
#include "layout/hknpCollisionFlags.h"
#include "layout/hknpMaterialId.h"

namespace layout {
struct hknpBody
{
    char pad00[0x40];
    hknpCollisionFlags m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    char pad48[0x18];
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    char pad68[0x8];
    hknpMaterialId m_materialId;   // 0x70
    char pad72[0x1e];
};   // 0x90
}
