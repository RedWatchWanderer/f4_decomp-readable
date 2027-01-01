// hkbInternal::hks::DebugInstance: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkbInternal_hksInstruction;
struct hkbInternal_lua_State;
struct hks_Debugger;

struct hks_DebugInstance
{
    int m_savedObjects;   // 0x00
    int m_keepAliveObjects;   // 0x04
    hkbInternal_lua_State* m_activeState;   // 0x08
    hkbInternal_lua_State* m_mainState;   // 0x10
    hks_Debugger* m_owner;   // 0x18
    int m_DebuggerLevel;   // 0x20
    int stored_Hook_level;   // 0x24
    bool m_clearHook;   // 0x28
    char pad29[0x7];
    const hkbInternal_hksInstruction* stored_Hook_return_addr;   // 0x30
    char pad38[0x10];
    const hkbInternal_hksInstruction* m_activePC;   // 0x48
    char pad50[0x4b8];
};   // 0x508
}
