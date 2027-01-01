// NiPointer<NiLight>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class NiLight;

namespace layout {
struct NiPointer_NiLight
{
    ::NiLight* m_pObject;   // 0x00
};   // 0x8
}
