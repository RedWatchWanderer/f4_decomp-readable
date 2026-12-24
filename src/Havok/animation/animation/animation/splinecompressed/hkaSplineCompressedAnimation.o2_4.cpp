// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ec4740
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSplineCompressedAnimation_sampleIndividualTransformTracks {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141ec4740); hkl_getFrameAndDelta ported from Havok 2014.1 hkaAnimation.inl:22-49 (HK_FORCE_INLINE at :22, free helper), hkl_getBlockAndTime from hkaSplineCompressedAnimation.inl:193-209 (HK_FORCE_INLINE at :193, free helper); PDB-named virtual declarations (hkaAnimation slots 4-9) added to the layout class for the getNumOriginalFrames call: HELD
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkaAnimatedReferenceFrame;
class hkaAnimation;
class hkaAnnotationTrack;
class hkaCompression;
class hkaSplineCompressedAnimation;
class hkaAnimation : public hkReferencedObject
{
public:
    enum AnimationType {};   // enumerators are not in the PDB facts
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const = 0;
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformOut) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int numTracks, float* out) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    hkEnum<hkaAnimation::AnimationType,int> m_type;   // 0x10
    float m_duration;   // 0x14
    int m_numberOfTransformTracks;   // 0x18
    int m_numberOfFloatTracks;   // 0x1c
    hkRefPtr<hkaAnimatedReferenceFrame const > m_extractedMotion;   // 0x20
    hkArray<hkaAnnotationTrack,hkContainerHeapAllocator> m_annotationTracks;   // 0x28
};
class hkaSplineCompressedAnimation : public hkaAnimation
{
public:
    virtual void sampleIndividualTransformTracks(float time, short const * tracks, unsigned int numTracks, hkQsTransformf * transformTracksOut) const;   // the target
private:
    template<int V0> void sampleTranslation(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkVector4f &) const;   // callee 0x141ec7620 (member template declaration)
    template<int V0> void sampleRotation(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkQuaternionf &) const;   // callee 0x141ec7510 (member template declaration)
    template<int V0> void sampleScale(float, unsigned char, unsigned char, unsigned char const * __restrict &, hkVector4f &) const;   // callee 0x141ec7560 (member template declaration)
public:
    int m_numFrames;   // 0x38
    int m_numBlocks;   // 0x3c
    int m_maxFramesPerBlock;   // 0x40
    int m_maskAndQuantizationSize;   // 0x44
    float m_blockDuration;   // 0x48
    float m_blockInverseDuration;   // 0x4c
    float m_frameDuration;   // 0x50
    hkArray<unsigned int,hkContainerHeapAllocator> m_blockOffsets;   // 0x58
    hkArray<unsigned int,hkContainerHeapAllocator> m_floatBlockOffsets;   // 0x68
    hkArray<unsigned int,hkContainerHeapAllocator> m_transformOffsets;   // 0x78
    hkArray<unsigned int,hkContainerHeapAllocator> m_floatOffsets;   // 0x88
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x98
    int m_endian;   // 0xa8
};
class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    enum hkaReferenceFrameTypeEnum {};   // enumerators are not in the PDB facts
    hkEnum<hkaAnimatedReferenceFrame::hkaReferenceFrameTypeEnum,signed char> m_frameType;   // 0x10
};
class hkaAnnotationTrack
{
public:
    struct Annotation;
    struct Annotation
    {
        float m_time;   // 0x0
        hkStringPtr m_text;   // 0x8
    };
    hkStringPtr m_trackName;   // 0x0
    hkArray<hkaAnnotationTrack::Annotation,hkContainerHeapAllocator> m_annotations;   // 0x8
};
class hkaCompression
{
public:
    static unsigned char const * computePackedNurbsOffsets(unsigned char const * base, unsigned int const * m_blockOffsets, unsigned int block, unsigned int maskAndQuantizationSize);   // callee 0x141fbeb60
};


// ported from Havok 2014.1 hkaAnimation.inl:22-49 (hkaAnimation::getFrameAndDelta, HK_FORCE_INLINE at :22), as a free helper
static __forceinline void hkl_getFrameAndDelta(const hkaAnimation* anim, hkReal time, hkUint32& frameOut, hkReal& deltaOut)
{
    const hkUint32 maxFrameIndex = anim->getNumOriginalFrames() - 1;
    const hkSimdReal t = hkSimdReal::fromFloat(time);
    hkSimdReal frameFloat;
    hkSimdReal d; d.load<1>(&anim->m_duration);
    frameFloat.setFromInt32((hkInt32)maxFrameIndex);
    frameFloat.mul(t / d);
    frameFloat.zeroIfFalse(d.greaterZero());
    hkSimdReal floorFrame;
    floorFrame.setFloor(frameFloat);
    floorFrame.storeSaturateInt32((hkInt32*)&frameOut);
    if (frameOut > maxFrameIndex - 1)
    {
        frameOut = maxFrameIndex - 1;
        deltaOut = hkReal(1);
        return;
    }
    hkSimdReal clampedDelta;
    clampedDelta.setClampedZeroOne(frameFloat - floorFrame);
    deltaOut = clampedDelta.getReal();
}

// ported from Havok 2014.1 hkaSplineCompressedAnimation.inl:193-209 (getBlockAndTime, HK_FORCE_INLINE at :193), as a free helper
static __forceinline void hkl_getBlockAndTime(const hkaSplineCompressedAnimation* anim, hkUint32 frame, hkReal delta, int& blockOut, hkReal& blockTimeOut, hkUint8& quantizedTimeOut)
{
    blockOut = frame / (anim->m_maxFramesPerBlock - 1);
    blockOut = hkMath::max2(blockOut, 0);
    blockOut = hkMath::min2(blockOut, anim->m_numBlocks - 1);
    const hkUint32 firstFrameOfBlock = blockOut * (anim->m_maxFramesPerBlock - 1);
    const hkReal realFrame = hkReal(frame - firstFrameOfBlock) + delta;
    blockTimeOut = realFrame * anim->m_frameDuration;
    quantizedTimeOut = static_cast<hkUint8>((blockTimeOut * anim->m_blockInverseDuration) * (anim->m_maxFramesPerBlock - 1));
}

void hkaSplineCompressedAnimation::sampleIndividualTransformTracks(float time, const short* tracks, unsigned int numTracks, hkQsTransformf* transformTracksOut) const
{
    hkUint32 frame;
    hkReal delta;
    hkl_getFrameAndDelta(this, time, frame, delta);
    int block;
    hkReal blockTime;
    hkUint8 quantizedTime;
    hkl_getBlockAndTime(this, frame, delta, block, blockTime, quantizedTime);

    for (hkUint32 i = 0; i < numTracks; i++)
    {
        const short track = tracks[i];
        if (track < 0 || track >= m_numberOfTransformTracks)
        {
            transformTracksOut[i].setZero();
            continue;
        }
        const hkUint8* data = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, m_transformOffsets[block * m_numberOfTransformTracks + track]);
        const hkUint8* masks = hkaCompression::computePackedNurbsOffsets(m_data.begin(), m_blockOffsets.begin(), block, track * 4);
        const hkUint8 packed = masks[0];
        int translationQ = (packed >> 0) & 0x03;
        int rotationQ = (packed >> 2) & 0x0F;
        int scaleQ = (packed >> 6) & 0x03;
        switch (translationQ)
        {
        case 0:
            sampleTranslation<0>(blockTime, quantizedTime, masks[1], data, transformTracksOut[i].m_translation);
            break;
        case 1:
            sampleTranslation<1>(blockTime, quantizedTime, masks[1], data, transformTracksOut[i].m_translation);
            break;
        }
        switch (rotationQ)
        {
        case 0:
            sampleRotation<0>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 1:
            sampleRotation<1>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 2:
            sampleRotation<2>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 3:
            sampleRotation<3>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 4:
            sampleRotation<4>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        case 5:
            sampleRotation<5>(blockTime, quantizedTime, masks[2], data, transformTracksOut[i].m_rotation);
            break;
        }
        switch (scaleQ)
        {
        case 0:
            sampleScale<0>(blockTime, quantizedTime, masks[3], data, transformTracksOut[i].m_scale);
            break;
        case 1:
            sampleScale<1>(blockTime, quantizedTime, masks[3], data, transformTracksOut[i].m_scale);
            break;
        }
    }
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleIndividualTransformTracks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ec5ad0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaSplineCompressedAnimation_evaluateSimple3 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaSplineCompressedAnimation {
    static void evaluateSimple3(float uR, int p, const float* __restrict U, const hkVector4f* __restrict P,
                                hkVector4f& out);
};

// src: PC_PDB_2019 0x141ec5ad0
void hkaSplineCompressedAnimation::evaluateSimple3(float uR, int p, const float* __restrict U,
                                                   const hkVector4f* __restrict P, hkVector4f& out) {
    hkSimdFloat32 u;
    u.setFromFloat(uR);
    hkVector4f first, last;
    first.load<4, HK_IO_SIMD_ALIGNED>(U);
    last.load<2, HK_IO_SIMD_ALIGNED>(U + 4);

    hkSimdFloat32 left[3], right[3];
    left[0] = u - first.getComponent<2>();
    right[0] = first.getComponent<3>() - u;
    hkSimdFloat32 temp, saved;
    hkSimdFloat32 basis[3];
    temp.setReciprocal(right[0] + left[0]);
    basis[0].setMul(right[0], temp);
    basis[1].setMul(left[0], temp);

    left[1] = u - first.getComponent<1>();
    right[1] = last.getComponent<0>() - u;
    temp.setDiv(basis[0], left[1] + right[0]);
    basis[0].setMul(right[0], temp);
    saved.setMul(left[1], temp);
    temp.setDiv(basis[1], left[0] + right[1]);
    basis[1].setAddMul(saved, right[1], temp);
    basis[2].setMul(left[0], temp);

    // Expand the quadratic basis into the four cubic weights.
    hkSimdFloat32 n0, n1, n2, n3;
    left[2] = u - first.getComponent<0>();
    right[2] = last.getComponent<1>() - u;
    temp.setDiv(basis[0], left[2] + right[0]);
    n0.setMul(right[0], temp);
    saved.setMul(left[2], temp);
    temp.setDiv(basis[1], left[1] + right[1]);
    n1.setAddMul(saved, right[1], temp);
    saved.setMul(left[1], temp);
    temp.setDiv(basis[2], left[0] + right[2]);
    n2.setAddMul(saved, right[2], temp);
    n3.setMul(left[0], temp);

    out.setMul(P[0], n0);
    out.addMul(P[1], n1);
    out.addMul(P[2], n2);
    out.addMul(P[3], n3);
}
}   // namespace ns_hkaSplineCompressedAnimation_evaluateSimple3
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
