// hkRefPtr<hkReferencedObject>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class hkReferencedObject;

namespace layout {
struct hkRefPtr_hkReferencedObject
{
    ::hkReferencedObject* m_pntr;   // 0x00
};   // 0x8
}
