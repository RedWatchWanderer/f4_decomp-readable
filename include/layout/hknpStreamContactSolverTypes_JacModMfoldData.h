// hknpStreamContactSolverTypes::JacModMfoldData: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"

namespace layout {
struct hknpStreamContactSolverTypes_JacModMfoldData
{
    unsigned int m_shapeKeyA;   // 0x00
    unsigned int m_shapeKeyB;   // 0x04
    char pad08[0x8];
};   // 0x10
}
