// Functions of Havok/animation/animation/rig/hkaPoseMatchingUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418a53b0
namespace ns_hkaPoseMatchingUtility_ctor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    __m128 m10; // +0x10
    unsigned short m20; // +0x20
    unsigned short m22; // +0x22
    unsigned short m24; // +0x24
};

struct Object2
{
    __m128 m0; // +0x0
};

Object* hkaPoseMatchingUtility_ctor(Object* apArg1, unsigned short apArg2, unsigned short apArg3, unsigned short apArg4, Object2* apArg5)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    (&apArg1->m20)[0] = apArg2;
    (&apArg1->m8)[0] = 0;
    apArg1->m22 = apArg3;
    (&apArg1->m24)[0] = apArg4;
    (&apArg1->m10)[0] = (&apArg5->m0)[0];
    return apArg1;
}
}   // namespace ns_hkaPoseMatchingUtility_ctor

// @f4 0x1418a5980
namespace ns_hkaPoseMatchingUtility_computeReferenceFrame {
class hkaPoseMatchingUtility {
    char pad_00[0x10];
    hkVector4f m_upAxis;
    hkInt16 m_rootBone;

    void computeOrientation(const hkQsTransformf* pose, hkQuaternionf& qOut) const;
public:
    void computeAlignment(const hkQsTransformf* poseA, const hkQsTransformf* poseB, hkQsTransformf& alignAxisOut, hkQsTransformf& alignFullOut) const;
};

void hkaPoseMatchingUtility::computeAlignment(const hkQsTransformf* poseA, const hkQsTransformf* poseB, hkQsTransformf& alignAxisOut, hkQsTransformf& alignFullOut) const {
    hkQuaternionf qA;
    hkQuaternionf qB;
    computeOrientation(poseA, qA);
    computeOrientation(poseB, qB);
    alignFullOut.setIdentity();
    const hkQsTransformf& rootB = poseB[m_rootBone];
    const hkQsTransformf& rootA = poseA[m_rootBone];
    alignFullOut.m_translation = rootB.m_translation;
    alignFullOut.m_rotation.setMulInverse(qB, qA);
    hkVector4f rotatedA;
    rotatedA._setRotatedDir(alignFullOut.m_rotation, rootA.m_translation);
    alignFullOut.m_translation.sub(rotatedA);
    alignAxisOut.setIdentity();
    alignAxisOut = alignFullOut;
    hkQuaternionf rest;
    hkSimdFloat32 angle;
    alignAxisOut.m_rotation.decomposeRestAxis(m_upAxis, rest, angle);
    alignAxisOut.m_rotation.setAxisAngle(m_upAxis, angle);
}
}   // namespace ns_hkaPoseMatchingUtility_computeReferenceFrame

// @f4 0x1418a5b60
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaPoseMatchingUtility_computeOrientation {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkaPoseMatchingUtility {
    struct CandidatePoseInfo;
    hkArray<CandidatePoseInfo> m_candidatePoses;
    hkVector4f m_rotationAxis;
    short m_rootBoneIdx, m_otherBoneIdx, m_anotherBoneIdx;
    void computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const;
};

// src: PC_PDB_2019 0x1418a5b60
void hkaPoseMatchingUtility::computeOrientation(const hkQsTransformf* poseModelSpace, hkQuaternionf& frameOut) const
{
    const hkVector4f& root = poseModelSpace[m_rootBoneIdx].m_translation;
    hkVector4f axis, side, normal;
    axis.setSub(poseModelSpace[m_otherBoneIdx].m_translation, root);
    side = poseModelSpace[m_anotherBoneIdx].m_translation;
    axis.normalize<3>();
    side.sub(root);
    side.normalize<3>();
    normal.setCross(side, axis);
    normal.normalize<3>();
    side.setCross(normal, axis);
    side.normalize<3>();
    hkRotationf r;
    r.setColumn<0>(side);
    normal.setCross(axis, side);
    r.setColumn<1>(normal);
    r.setColumn<2>(axis);
    frameOut.set(r);
}
}   // namespace ns_hkaPoseMatchingUtility_computeOrientation
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
