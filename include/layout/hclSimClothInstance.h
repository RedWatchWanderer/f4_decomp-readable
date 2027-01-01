// hclSimClothInstance: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/hkArray_hkVector4f.h"

class hclSimClothData;

namespace layout {
struct hclSimClothData_OverridableSimulationInfo;

struct hclSimClothInstance
{
    char pad00[0x10];
    const ::hclSimClothData* m_simClothData;   // 0x10
    hkArray_hkVector4f m_particlePositions;   // 0x18
    hkArray_hkVector4f m_particlePositionsPrevious;   // 0x28
    char pad38[0x1a0];
    hclSimClothData_OverridableSimulationInfo* m_overriddenSimulationInfo;   // 0x1d8
};   // 0x1e0
}
