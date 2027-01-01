// hkbInternal::hks::InternString: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_InternString
{
    char pad00[0x8];
    unsigned __int64 m_lengthbits;   // 0x08
    unsigned int m_hash;   // 0x10
    char m_data[30];   // 0x14
    char pad32[0x6];
};   // 0x38
}
