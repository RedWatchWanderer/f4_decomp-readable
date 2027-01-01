// NiPointer<BSSkin::Instance>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct BSSkin_Instance;

struct NiPointer_Instance
{
    BSSkin_Instance* m_pObject;   // 0x00
};   // 0x8
}
