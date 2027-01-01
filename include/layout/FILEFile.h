// Scaleform::FILEFile: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

struct _iobuf;

namespace layout {
struct FILEFile
{
    char pad00[0x18];
    bool Opened;   // 0x18
    char pad19[0x7];
    ::_iobuf* fs;   // 0x20
    int OpenFlags;   // 0x28
    int ErrorCode;   // 0x2c
    int LastOp;   // 0x30
    char pad34[0x4];
};   // 0x38
}
