// BGSProcessContext: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BGSProcessParams;
class IProcedureTreeExecState;

namespace layout {
struct BGSProcessContext
{
    ::BGSProcessParams* rParams;   // 0x00
    ::IProcedureTreeExecState* rExecState;   // 0x08
    char pad10[0x8];
};   // 0x18
}
