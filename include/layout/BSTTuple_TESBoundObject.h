// BSTTuple<TESBoundObject *,unsigned int>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class TESBoundObject;

namespace layout {
struct BSTTuple_TESBoundObject
{
    ::TESBoundObject* First;   // 0x00
    unsigned int Second;   // 0x08
    char pad0c[0x4];
};   // 0x10
}
