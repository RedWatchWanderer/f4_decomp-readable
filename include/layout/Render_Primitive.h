// Scaleform::Render::Primitive: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayLH_MeshEntry.h"
#include "layout/List_PrimitiveBatch.h"
#include "layout/Ptr_PrimitiveFill.h"

namespace layout {
struct Render_HAL;

struct Render_Primitive
{
    char pad00[0x18];
    Render_HAL* pHAL;   // 0x18
    Ptr_PrimitiveFill pFill;   // 0x20
    List_PrimitiveBatch Batches;   // 0x28
    unsigned char MatricesPerMesh;   // 0x38
    char pad39[0x7];
    ArrayLH_MeshEntry Meshes;   // 0x40
    unsigned int ModifyIndex;   // 0x58
    char pad5c[0x4];
};   // 0x60
}
