// hkbInternal::LuaPlus::LuaObject: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct LuaPlus_LuaState;

struct LuaPlus_LuaObject
{
    LuaPlus_LuaState* m_state;   // 0x00
    char pad08[0x10];
    LuaPlus_LuaObject* m_next;   // 0x18
    LuaPlus_LuaObject* m_prev;   // 0x20
};   // 0x28
}
