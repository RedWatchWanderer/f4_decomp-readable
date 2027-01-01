// hkbInternal::hks::GarbageCollector: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hks_HksGcWeights.h"

namespace layout {
struct hks_GarbageCollector
{
    char pad00[0x4];
    int m_stepsLeft;   // 0x04
    char pad08[0x4];
    hks_HksGcWeights m_costs;   // 0x0c
    char pad3c[0x114];
};   // 0x150
}
