// Scaleform::GFx::MovieImpl::DragState: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct InteractiveObject;

struct MovieImpl_DragState
{
    InteractiveObject* pCharacter;   // 0x00
    InteractiveObject* pTopmostEntity;   // 0x08
    char pad10[0x1c];
    unsigned int MouseIndex;   // 0x2c
};   // 0x30
}
