// hkbInternal::hks::HksGcWeights: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hks_HksGcWeights
{
    int m_removeString;   // 0x00
    int m_finalizeUserdataNoMM;   // 0x04
    int m_finalizeUserdataGcMM;   // 0x08
    int m_cleanCoroutine;   // 0x0c
    int m_removeWeak;   // 0x10
    int m_markObject;   // 0x14
    int m_traverseString;   // 0x18
    int m_traverseUserdata;   // 0x1c
    int m_traverseCoroutine;   // 0x20
    int m_traverseWeakTable;   // 0x24
    int m_freeChunk;   // 0x28
    int m_sweepTraverse;   // 0x2c
};   // 0x30
}
