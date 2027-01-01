// hkbInternal::hks::CallStack: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct CallStack_ActivationRecord;
struct hkbInternal_hksInstruction;

struct hks_CallStack
{
    CallStack_ActivationRecord* m_records;   // 0x00
    CallStack_ActivationRecord* m_lastrecord;   // 0x08
    CallStack_ActivationRecord* m_current;   // 0x10
    const hkbInternal_hksInstruction* m_current_lua_pc;   // 0x18
    const hkbInternal_hksInstruction* m_hook_return_addr;   // 0x20
    int m_hook_level;   // 0x28
    char pad2c[0x4];
};   // 0x30
}
