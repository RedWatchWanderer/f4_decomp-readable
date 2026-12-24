// Functions of Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSet in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f7b310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_solveBendStiffnessBatch {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x141f7b310
class hclSimClothData
{
public:
    struct ParticleData
    {
        float m_mass;
        float m_invMass;
        float m_radius;
        float m_friction;
    };
};

// src: PC_PDB_2019 0x141f7b310
class hclBendStiffnessConstraintSet
{
public:
    // src: Reasoned from the four weighted positions and the per-link stiffness.
    struct Link
    {
        float m_weightA;
        float m_weightB;
        float m_weightC;
        float m_weightD;
        float m_stiffness;
        float m_restCurvature;
        hkUint16 m_particleA;
        hkUint16 m_particleB;
        hkUint16 m_particleC;
        hkUint16 m_particleD;
    };
};

// src: PC_PDB_2019 0x141f7b310
void solveBendStiffnessBatch(int batchSize, hkVector4f* positions,
                             hclSimClothData::ParticleData const* datas, void const* linkData,
                             hkSimdFloat32 const& constraintStiffness)
{
    typedef hclBendStiffnessConstraintSet::Link BendStiffnessLink;
    const BendStiffnessLink* links = static_cast<const BendStiffnessLink*>(linkData);
    for (int i = 0; i < batchSize; ++i)
    {
        const BendStiffnessLink& link = links[i];
        // Q14: Keep the particle and weight calculations in this order.
        const int a = link.m_particleA;
        const int b = link.m_particleB;
        const int c = link.m_particleC;
        const int d = link.m_particleD;

        hkVector4f* __restrict positionA = &positions[a];
        hkVector4f* __restrict positionB = &positions[b];
        hkVector4f* __restrict positionC = &positions[c];
        hkVector4f* __restrict positionD = &positions[d];

        const hkSimdFloat32 weightA = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightA));
        const hkSimdFloat32 weightB = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightB));
        const hkSimdFloat32 weightC = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightC));
        const hkSimdFloat32 weightD = hkSimdFloat32::convert(_mm_set1_ps(link.m_weightD));

        hkVector4f bend;
        bend.setMul(*positionA, weightA);
        bend.addMul(*positionB, weightB);
        bend.addMul(*positionC, weightC);
        bend.addMul(*positionD, weightD);

        hkSimdFloat32 stiffness;
        stiffness.m_real = _mm_set1_ps(link.m_stiffness);
        stiffness.mul(constraintStiffness);

        const hkSimdFloat32 scaleA = weightA * stiffness;
        const hkSimdFloat32 scaleB = weightB * stiffness;
        const hkSimdFloat32 scaleC = weightC * stiffness;
        const hkSimdFloat32 scaleD = weightD * stiffness;

        positionA->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[a].m_invMass)) * scaleA);
        positionB->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[b].m_invMass)) * scaleB);
        positionC->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[c].m_invMass)) * scaleC);
        positionD->addMul(bend, hkSimdFloat32::convert(_mm_set1_ps(datas[d].m_invMass)) * scaleD);
    }
}
}   // namespace ns_solveBendStiffnessBatch
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
