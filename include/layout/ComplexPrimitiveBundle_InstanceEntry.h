// Scaleform::Render::ComplexPrimitiveBundle::InstanceEntry: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/MatrixPoolImpl_HMatrix.h"
#include "layout/Ptr_ComplexMesh.h"

namespace layout {
struct ComplexPrimitiveBundle_InstanceEntry
{
    MatrixPoolImpl_HMatrix M;   // 0x00
    Ptr_ComplexMesh pMesh;   // 0x08
};   // 0x10
}
