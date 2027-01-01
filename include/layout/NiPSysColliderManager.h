// NiPSysColliderManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/NiPointer_NiPSysCollider.h"

namespace layout {
struct NiPSysColliderManager
{
    char pad00[0x30];
    NiPointer_NiPSysCollider m_spColliders;   // 0x30
};   // 0x38
}
