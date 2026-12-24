// Functions of Havok/animation/animation/motion/parameterized/hkaDirectionalReferenceFrame in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f9f660
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaDirectionalReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame_MotionExtractionOptions {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum
    {
        REFERENCE_FRAME_DEFAULT = 1,
        REFERENCE_FRAME_PARAMETRIC = 2
    };

    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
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

    hkaDefaultAnimatedReferenceFrame(const MotionExtractionOptions& options, hkaReferenceFrameTypeEnum type);
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
protected:
    hkaParameterizedReferenceFrame(const MotionExtractionOptions& options, hkaReferenceFrameTypeEnum type)
        : hkaDefaultAnimatedReferenceFrame(options, type) {}
};

class hkaDirectionalReferenceFrame : public hkaParameterizedReferenceFrame
{
public:
    hkaDirectionalReferenceFrame(const MotionExtractionOptions& options);
    virtual ~hkaDirectionalReferenceFrame();
    hkVector4f m_movementDir;
};

class hkaParameterizeAnimationUtil
{
public:
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame*, const hkVector4f&, hkVector4f&);
};

// src: PC_PDB_2019 0x141f9f660
hkaDirectionalReferenceFrame::hkaDirectionalReferenceFrame(const MotionExtractionOptions& options)
    : hkaParameterizedReferenceFrame(options, REFERENCE_FRAME_PARAMETRIC)
{
    MotionExtractionOptions dirOptions = options;
    dirOptions.m_allowTurning = false;
    hkaDefaultAnimatedReferenceFrame* frame = new hkaDefaultAnimatedReferenceFrame(dirOptions, REFERENCE_FRAME_DEFAULT);
    hkaParameterizeAnimationUtil::computeMovementDisplacement(frame, dirOptions.m_up, m_movementDir);
    frame->removeReference();
}
}   // namespace ns_hkaDirectionalReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame_MotionExtractionOptions
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
