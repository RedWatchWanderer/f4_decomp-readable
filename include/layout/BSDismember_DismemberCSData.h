// BSDismember::DismemberCSData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/BSDismember_DismemberOutput.h"
#include "layout/NiPointer_BSSubIndexTriShape.h"

namespace layout {
struct BSGraphics_StructuredBuffer;

struct BSDismember_DismemberCSData
{
    char pad00[0x60];
    BSDismember_DismemberOutput DismembermentComputeOutput;   // 0x60
    char padd0[0x28];
    unsigned int NewVertexBufferSize;   // 0xf8
    char padfc[0x4];
    BSGraphics_StructuredBuffer* pOutputStructuredBuffer;   // 0x100
    char pad108[0xe8];
    NiPointer_BSSubIndexTriShape pOriginalTri;   // 0x1f0
    char pad1f8[0x8];
};   // 0x200
}
