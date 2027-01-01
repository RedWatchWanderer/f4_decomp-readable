// NiPointer<BSGeometrySegmentData>: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

class BSGeometrySegmentData;

namespace layout {
struct NiPointer_BSGeometrySegmentData
{
    ::BSGeometrySegmentData* m_pObject;   // 0x00
};   // 0x8
}
