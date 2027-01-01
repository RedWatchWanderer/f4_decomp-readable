// BSScript::StackFrame: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSScript_Stack;

struct BSScript_StackFrame
{
    BSScript_Stack* rkParent;   // 0x00
    BSScript_StackFrame* pPreviousFrame;   // 0x08
    char pad10[0x28];
    unsigned int uiSize;   // 0x38
    char pad3c[0x4];
};   // 0x40
}
