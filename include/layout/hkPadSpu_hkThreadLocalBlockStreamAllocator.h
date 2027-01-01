// hkPadSpu<hkThreadLocalBlockStreamAllocator *>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class hkThreadLocalBlockStreamAllocator;

namespace layout {
struct hkPadSpu_hkThreadLocalBlockStreamAllocator
{
    ::hkThreadLocalBlockStreamAllocator* m_storage;   // 0x00
};   // 0x8
}
