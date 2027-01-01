// hkIstream: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkRefPtr_hkStreamReader.h"

namespace layout {
struct hkIstream
{
    char pad00[0x10];
    hkRefPtr_hkStreamReader m_streamReader;   // 0x10
};   // 0x18
}
