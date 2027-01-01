// hkbInternal::lua_State: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkbInternal_HksObject.h"
#include "layout/hks_ApiStack.h"
#include "layout/hks_CallStack.h"
#include "layout/hks_DebugHook.h"

namespace layout {
struct hks_CallSite;
struct hks_HksGlobal;
struct hks_InternString;
struct hks_UpValue;

struct hkbInternal_lua_State
{
    unsigned __int64 m_flags;   // 0x00
    char pad08[0x8];
    hks_HksGlobal* m_global;   // 0x10
    hks_CallStack m_callStack;   // 0x18
    hks_ApiStack m_apistack;   // 0x48
    hks_UpValue* pending;   // 0x68
    hkbInternal_HksObject globals;   // 0x70
    char pad80[0x10];
    hks_CallSite* m_callsites;   // 0x90
    int m_numberOfCCalls;   // 0x98
    char pad9c[0xc];
    hks_InternString* m_name;   // 0xa8
    hkbInternal_lua_State* m_next;   // 0xb0
    char padb8[0x10];
    hks_DebugHook m_debugHook;   // 0xc8
};   // 0xe8
}
