// hkbInternal::hks::StructProto: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hks_StructSlot.h"

namespace layout {
struct hks_InternString;

struct hks_StructProto
{
    unsigned __int64 m_slotsSize;   // 0x00
    int m_hasMeta;   // 0x08
    int m_hasBacking;   // 0x0c
    char pad10[0x8];
    hks_InternString* m_name;   // 0x18
    hks_StructSlot m_slots[1];   // 0x20
};   // 0x38
}
