// Functions of Havok/common/base/types/geometry/intspaceutil/hkIntSpaceUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141699530  Havok/common/base/types/geometry/intspaceutil/hkIntSpaceUtil.cpp:20
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo


class hkIntSpaceUtil
{
public:
    void set(const hkAabb& aabb);

private:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: PC_PDB_2019 0x141699530
void hkIntSpaceUtil::set(const hkAabb& aabb)
{
    m_aabb = aabb;
    hkVector4f range;
    range.setSub(aabb.m_max, aabb.m_min);
    hkVector4f inverseRange;
    inverseRange.setReciprocal3(range);

    float cells = 0.00003051851f;
    hkVector4f cellSize;
    cellSize.setMul(hkSimdFloat32::fromFloat(cells), range);
    cells = 32767.0f;
    m_bitScale.setMul(hkSimdFloat32::fromFloat(cells), inverseRange);
    m_bitOffsetLow.setNeg<4>(aabb.m_min);
    m_bitOffsetHigh.setAdd(cellSize, m_bitOffsetLow);
    m_bitScale.zeroComponent<3>();
    m_bitOffsetLow.zeroComponent<3>();
    m_bitOffsetHigh.zeroComponent<3>();
    m_bitScaleInv.setReciprocal4(m_bitScale);
    m_bitScaleInv.zeroComponent<3>();
}
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
