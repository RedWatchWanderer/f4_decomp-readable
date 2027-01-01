// hknpSimulationThreadContext: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkPadSpu_hkThreadLocalBlockStreamAllocator.h"
#include "layout/hkPadSpu_hknpModifierManager.h"
#include "layout/hkPadSpu_hknpWorld.h"

namespace layout {
struct hknpSimulationThreadContext
{
    hkPadSpu_hknpWorld m_world;   // 0x00
    char pad08[0x28];
    hkPadSpu_hknpModifierManager m_modifierManager;   // 0x30
    char pad38[0x240];
    hkPadSpu_hkThreadLocalBlockStreamAllocator m_heapAllocator;   // 0x278
    hkPadSpu_hkThreadLocalBlockStreamAllocator m_jacobianAllocator;   // 0x280
    char pad288[0x158];
};   // 0x3e0
}
