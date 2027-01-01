// hknpConstraintManager: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkHandle_unsigned_int_hknpConstraintIdDiscriminant.h"

class hknpConstraint;

namespace layout {
struct hknpConstraintManager
{
    char pad00[0x8];
    ::hknpConstraint* m_constraintBuffer;   // 0x08
    char pad10[0xc];
    hkHandle_unsigned_int_hknpConstraintIdDiscriminant m_firstFreeConstraintId;   // 0x1c
    char pad20[0x8];
    hkHandle_unsigned_int_hknpConstraintIdDiscriminant m_peakConstraintId;   // 0x28
    char pad2c[0x4];
};   // 0x30
}
