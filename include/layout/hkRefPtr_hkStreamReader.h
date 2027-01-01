// hkRefPtr<hkStreamReader>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class hkStreamReader;

namespace layout {
struct hkRefPtr_hkStreamReader
{
    ::hkStreamReader* m_pntr;   // 0x00
};   // 0x8
}
