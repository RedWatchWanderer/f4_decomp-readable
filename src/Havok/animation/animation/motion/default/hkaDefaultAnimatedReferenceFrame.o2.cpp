// Functions of Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9f2c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkaDefaultAnimatedReferenceFrame_project {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    struct MotionExtractionOptions
    {
        const hkQsTransformf* m_referenceFrameTransforms;
        int m_numReferenceFrameTransforms;
        float m_referenceFrameDuration;
        int m_numSamples;
        hkBool m_allowUpDown;
        hkBool m_allowFrontBack;
        hkBool m_allowRightLeft;
        hkBool m_allowTurning;
        hkVector4f m_up;
        hkVector4f m_forward;
    };

    static void project(const MotionExtractionOptions& options, const hkQsTransformf& transform, const hkVector4f& previousProjection, hkVector4f& projectionOut);

    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_referenceFrameSamples;
};

// src: PC_PDB_2019 0x141f9f2c0
void hkaDefaultAnimatedReferenceFrame::project(const MotionExtractionOptions& options, const hkQsTransformf& transform, const hkVector4f& previousProjection, hkVector4f& projectionOut)
{
    const hkVector4f& forward = options.m_forward;
    const hkVector4f& up = options.m_up;
    const hkVector4f& pos = transform.getTranslation();

    hkVector4f upComponent;
    upComponent.setMul(pos.dot<3>(up), up);

    hkVector4f right;
    right.setCross(up, forward);

    hkVector4f rightComponent;
    rightComponent.setMul(pos.dot<3>(right), right);

    hkVector4f forwardComponent;
    forwardComponent.setMul(pos.dot<3>(forward), forward);

    projectionOut.setZero();

    if (options.m_allowFrontBack)
    {
        projectionOut.add(forwardComponent);
    }
    if (options.m_allowUpDown)
    {
        projectionOut.add(upComponent);
    }
    if (options.m_allowRightLeft)
    {
        projectionOut.add(rightComponent);
    }

    if (options.m_allowTurning)
    {
        hkQuaternionf rest;
        hkSimdFloat32 angle;
        transform.m_rotation.decomposeRestAxis(options.m_up, rest, angle);

        hkSimdFloat32 prevAngle = previousProjection.getComponent<3>();
        if (angle.isOk())
        {
            const hkSimdFloat32 pi = hkSimdFloat32::getConstant<HK_QUADREAL_PI>();
            const hkSimdFloat32 twoPi = hkSimdFloat32::getConstant<HK_QUADREAL_TWO_PI>();
            while ((angle - prevAngle) > pi)
            {
                angle = angle - twoPi;
            }
            while ((angle - prevAngle) < -pi)
            {
                angle = angle + twoPi;
            }
        }
        projectionOut.setComponent<3>(angle);
    }
    else
    {
        projectionOut.zeroComponent<3>();
    }
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_project
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
