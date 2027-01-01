// Scaleform::GFx::CharacterHandle: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/ASString.h"

namespace layout {
struct DisplayObject;

struct CharacterHandle
{
    int RefCount;   // 0x00
    char pad04[0x4];
    DisplayObject* pCharacter;   // 0x08
    char pad10[0x10];
    ASString OriginalName;   // 0x20
};   // 0x28
}
