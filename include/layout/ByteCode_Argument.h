// BSScript::ByteCode::Argument: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct ByteCode_Argument
{
    int kType;   // 0x00
    char cValBuffer[8];   // 0x04
};   // 0xc
}
