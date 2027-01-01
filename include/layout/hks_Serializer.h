// hkbInternal::hks::Serializer: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hkbInternal_lua_State;

struct hks_Serializer
{
    hkbInternal_lua_State* m_state;   // 0x00
    char pad08[0x10];
    void* m_readerData;   // 0x18
    void* m_writerData;   // 0x20
    char pad28[0x8];
    const char* m_buffer;   // 0x30
    char pad38[0x8];
    unsigned __int64 m_bufferPos;   // 0x40
};   // 0x48
}
