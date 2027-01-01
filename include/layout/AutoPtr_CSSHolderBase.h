// Scaleform::AutoPtr<Scaleform::GFx::TextField::CSSHolderBase>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct TextField_CSSHolderBase;

struct AutoPtr_CSSHolderBase
{
    TextField_CSSHolderBase* pObject;   // 0x00
    bool Owner;   // 0x08
    char pad09[0x7];
};   // 0x10
}
