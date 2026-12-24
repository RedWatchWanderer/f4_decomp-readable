// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1414e3ae0
namespace ns_hknpHeightFieldShapeCinfo_ctor {
extern __m128 g_vectorfConstants_3_m128_f32_0;

struct ConfigState
{
    uint32_t kind;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    __m128 data;
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    float factor;

    void initTail(__m128 values)
    {
        first = 2;
        second = 2;
        fourth = 0;
        data = values;
        factor = -1.0f;
        third = 2;
    }
};

ConfigState* hknpHeightFieldShapeCinfo_ctor(ConfigState* object)
{
    object->kind = 3;
    object->initTail(g_vectorfConstants_3_m128_f32_0);
    return object;
}
}   // namespace ns_hknpHeightFieldShapeCinfo_ctor

// @f4 0x1414e3d50
namespace ns_hknpHeightFieldShape_buildMinMaxTree {
extern const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0;  // HK_QUADREAL_1

class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkArray<hkUint32> m_minMaxData;
        hkUint16 m_xResolution;
        hkUint16 m_zResolution;
    };

    void init(int xResolution, int zResolution, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    __forceinline void setMinMax(int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight);
    void updateRegion(int minX, int minZ, int maxX, int maxZ, float* minHeight, float* maxHeight);

    hkArray<MinMaxLevel> m_levels;
    hkVector4f m_heightOffset;
    float m_heightScale;
    float m_inverseHeightScale;
};

class hknpHeightFieldShape
{
public:
    void buildMinMaxTree();

private:
    void hknpHeightFieldShape_getCellMinMax(int x, int z, int level, int stride, hkSimdFloat32& minHeight, hkSimdFloat32& maxHeight) const;

    unsigned char m_compositeShapeStorage[0x60];
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_xResolution;
    int m_zResolution;
    int m_xKeyBits;
    int m_zKeyBits;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
};

__forceinline void hknpMinMaxQuadTree::setMinMax(
    int x, int z, const hkSimdFloat32& minHeight, const hkSimdFloat32& maxHeight)
{
    MinMaxLevel& level = m_levels[0];
    const int index = 4 * (x / 2 * level.m_zResolution + z / 2);
    const int child = (x & 1) + 2 * (z & 1);
    const hkSimdFloat32 inverseScale = hkSimdFloat32::fromFloat(m_inverseHeightScale);
    const hkSimdFloat32 offset = m_heightOffset.getComponent<0>();
    const hkSimdFloat32 relativeMin = minHeight - offset;
    const hkSimdFloat32 relativeMax = maxHeight - offset;
    const hkSimdFloat32 scaledMin = relativeMin * inverseScale - g_vectorfConstants_3_m128_f32_0;
    const hkSimdFloat32 scaledMax = relativeMax * inverseScale + g_vectorfConstants_3_m128_f32_0;
    hkUint16 quantizedMin;
    hkUint16 quantizedMax;
    scaledMin.storeSaturateUint16(&quantizedMin);
    scaledMax.storeSaturateUint16(&quantizedMax);

    switch (child) {
    case 0:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffff0000u) | quantizedMax;
        break;
    case 1:
        level.m_minMaxData[index] = (level.m_minMaxData[index] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 2] = (level.m_minMaxData[index + 2] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 2:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffffu) | (hkUint32(quantizedMin) << 16);
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffffu) | (hkUint32(quantizedMax) << 16);
        break;
    case 3:
        level.m_minMaxData[index + 1] = (level.m_minMaxData[index + 1] & 0xffff0000u) | quantizedMin;
        level.m_minMaxData[index + 3] = (level.m_minMaxData[index + 3] & 0xffff0000u) | quantizedMax;
        break;
    }
}

// src: PC_PDB_2019 0x1414e3d50
void hknpHeightFieldShape::buildMinMaxTree()
{
    const int coarseness = m_minMaxTreeCoarseness;
    const int stride = 1 << coarseness;
    int xResolution = (m_xResolution - 1 + stride) / stride;
    int zResolution = (m_zResolution - 1 + stride) / stride;
    if (xResolution & 1) {
        ++xResolution;
    }
    if (zResolution & 1) {
        ++zResolution;
    }

    struct HeightRange
    {
        hkSimdFloat32 m_max;
        hkSimdFloat32 m_min;
    } heights;
    m_minMaxTreeCoarseness = 0xffff;
    hknpHeightFieldShape_getCellMinMax(0, 0, -1, 1, heights.m_min, heights.m_max);
    m_minMaxTreeCoarseness = coarseness;
    m_minMaxTree.init(xResolution, zResolution, heights.m_min, heights.m_max);

    for (int x = 0; x < xResolution; ++x) {
        for (int z = 0; z < zResolution; ++z) {
            hknpHeightFieldShape_getCellMinMax(x, z, m_minMaxTreeCoarseness, stride, heights.m_min, heights.m_max);
            m_minMaxTree.setMinMax(x, z, heights.m_min, heights.m_max);
        }
    }

    float minY;
    float maxY;
    m_minMaxTree.updateRegion(0, 0, m_minMaxTree.m_levels[0].m_xResolution - 1,
        m_minMaxTree.m_levels[0].m_zResolution - 1, &minY, &maxY);
    m_aabb.m_min.set(0.0f, minY, 0.0f, 0.0f);
    m_aabb.m_max.set(float(m_xResolution), maxY, float(m_zResolution), 0.0f);
    m_aabb.m_min.mul(m_scale);
    m_aabb.m_max.mul(m_scale);
}
}   // namespace ns_hknpHeightFieldShape_buildMinMaxTree
