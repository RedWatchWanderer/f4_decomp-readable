// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMx in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <math.h>

// @f4 0x142011350
namespace ns_hclVolumeConstraintMx_calculateSinglesFramePosition {
// void hclVolumeConstraintMx::_calculateSinglesFramePosition(hkTransformf& instanceTransform, hkVector4f const* positionsIn) const
// src: PC_PDB_2019 0x142011350
struct hkVector4f_142011350
{
    __m128 m_quad;
};

// hclVolumeConstraintMx::FrameSingleData
struct FrameData
{
    hkVector4f_142011350 m_frameVector;
    unsigned short m_particleIndex;
    float m_weight;
    char pad[8];
};

struct hkTransformf_142011350
{
    hkVector4f_142011350 m_rotation[3];
    hkVector4f_142011350 m_translation;
};

struct hclVolumeConstraint
{
    char pad[0x30];
    FrameData* m_frameDatas;
    int m_frameDatasSize;
    int m_frameDatasCapacity;
    void hclVolumeConstraintMx_calculateSinglesFramePosition(hkTransformf_142011350& instanceTransform, const hkVector4f_142011350* positionsIn) const;
};

void hclVolumeConstraint::hclVolumeConstraintMx_calculateSinglesFramePosition(hkTransformf_142011350& instanceTransform, const hkVector4f_142011350* positionsIn) const
{
    const int numFrames = m_frameDatasSize;
    const FrameData* fd = m_frameDatas;
    __m128 pos = _mm_setzero_ps();
    for (int i = 0; i < numFrames; i++, fd++)
    {
        pos = _mm_add_ps(pos, _mm_mul_ps(_mm_set1_ps(fd->m_weight), positionsIn[fd->m_particleIndex].m_quad));
    }
    instanceTransform.m_translation.m_quad = _mm_add_ps(instanceTransform.m_translation.m_quad, pos);
}
}   // namespace ns_hclVolumeConstraintMx_calculateSinglesFramePosition

// @f4 0x142011510
namespace ns_hclVolumeConstraintMx_applySinglesForces {
class hclConstraintSet {
public:
    void* m_vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0C;
    const char* m_name;
    uint64_t m_constraintId;
};

class hclVolumeConstraintMx : public hclConstraintSet {
public:
    struct ApplySingleData {
        hkVector4f m_localPos;
        uint16_t m_particleIndex;
        float m_stiffness;
    };

    hkArray<int, hkContainerHeapAllocator> m_frameBatchDatas;
    hkArray<int, hkContainerHeapAllocator> m_frameSingleDatas;
    hkArray<int, hkContainerHeapAllocator> m_applyBatchDatas;
    hkArray<ApplySingleData, hkContainerHeapAllocator> m_applySingleDatas;

protected:
    void _applySinglesForces(hkTransformf const& instanceTransform, hkVector4f* positionsInOut, hkSimdFloat32 const& constraintStiffness) const;
};

// src: PC_PDB_2019 0x142011510
void hclVolumeConstraintMx::_applySinglesForces(hkTransformf const& instanceTransform, hkVector4f* positionsInOut, hkSimdFloat32 const& constraintStiffness) const {
    const int numSingles = m_applySingleDatas.getSize();
    const ApplySingleData* singleData = m_applySingleDatas.begin();
    hkVector4f targetPos;
    for (int i = 0; i < numSingles; ++i, ++singleData) {
        targetPos.setTransformedPos(instanceTransform, singleData->m_localPos);
        const uint16_t particleIndex = singleData->m_particleIndex;
        hkSimdFloat32 stiffness(constraintStiffness.getReal() * singleData->m_stiffness);
        hkVector4f delta;
        delta.setSub(targetPos, positionsInOut[particleIndex]);
        positionsInOut[particleIndex].addMul(stiffness, delta);
    }
}
}   // namespace ns_hclVolumeConstraintMx_applySinglesForces
