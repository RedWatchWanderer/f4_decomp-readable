// Scaleform::GFx::AS3::Tracer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ArrayDH_Catch.h"
#include "layout/ArrayDH_POD_Recalculate.h"
#include "layout/ArrayDH_POD_unsigned_int64.h"
#include "layout/ArrayDH_State.h"
#include "layout/List_Block.h"

namespace layout {
struct AS3_MethodInfo;

struct AS3_Tracer
{
    char pad00[0x20];
    const void* CF;   // 0x20
    AS3_MethodInfo* MI;   // 0x28
    char pad30[0x18];
    const unsigned char* pCode;   // 0x48
    unsigned __int64 CodeEnd;   // 0x50
    char pad58[0x10];
    ArrayDH_POD_unsigned_int64 OrigOpcodePos;   // 0x68
    ArrayDH_POD_unsigned_int64 NewOpcodePos;   // 0x88
    ArrayDH_POD_Recalculate PosToRecalculate;   // 0xa8
    ArrayDH_POD_unsigned_int64 Orig2newPosMap;   // 0xc8
    ArrayDH_State States;   // 0xe8
    List_Block Blocks;   // 0x108
    ArrayDH_Catch CatchTraits;   // 0x118
};   // 0x138
}
