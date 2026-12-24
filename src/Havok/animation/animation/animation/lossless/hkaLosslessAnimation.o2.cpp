// Functions of Havok/animation/animation/animation/lossless/hkaLosslessAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fa2aa0
namespace ns_hkaLosslessCompressedAnimation_sampleTracks {
class hkQsTransformf;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void sampleTracks(float time, int numTransformTracks, hkQsTransformf* transformTracksOut, int numFloatTracks, float* floatTracksOut) const;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
    int pad4;
    int pad8;
    int pad10;
    int pad14;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
};

class hkaLosslessCompressedAnimation : public hkaAnimation
{
public:
    using hkaAnimation::sampleTracks;
    virtual void sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const;
};

// src: PC_PDB_2019 0x141fa2aa0
void hkaLosslessCompressedAnimation::sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    sampleTracks(time, m_numberOfTransformTracks, transformTracksOut, m_numberOfFloatTracks, floatTracksOut);
}
}   // namespace ns_hkaLosslessCompressedAnimation_sampleTracks

// @f4 0x141fa2ef0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaLosslessCompressedAnimation_sampleIndividualTransformTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128 two23_hkaLosslessAnimation;
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf*, unsigned, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    void getFrameAndDelta(float time, unsigned& frame, float& delta) const;
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks, m_numberOfFloatTracks;
    const class hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned& frame, float& delta) const
{
    unsigned maxFrameIndex = getNumOriginalFrames() - 1;
    hkSimdFloat32 sampleTime, duration, frameFloat;
    sampleTime.setFromFloat(time);
    duration.load<1>(&m_duration);
    frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
    frameFloat.mul(sampleTime / duration);
    frameFloat.zeroIfFalse(duration.greaterZero());
    hkSimdFloat32 floorFrame;
    const __m128 &input = frameFloat.m_real;
    const __m128 &wholeLimit = two23_hkaLosslessAnimation;
    __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
    __m128 nearest = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
    __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
    __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
    floorFrame.m_real = _mm_or_ps(_mm_and_ps(input, integral), _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
    int wholeFrame;
    floorFrame.storeSaturateInt32(&wholeFrame);
    frame = static_cast<unsigned>(wholeFrame);
    if (frame > maxFrameIndex - 1) {
        frame = maxFrameIndex - 1;
        delta = 1.0f;
    } else {
        hkSimdFloat32 value = frameFloat - floorFrame;
        value.setClampedZeroOne(value);
        delta = value.getReal();
    }
}

class hkaLosslessCompressedAnimation : public hkaAnimation {
public:
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const;
private:
    void getFrameTransform(int frame, int track, hkQsTransformf& transform) const;
};

// src: PC_PDB_2019 0x141fa2ef0
void hkaLosslessCompressedAnimation::sampleIndividualTransformTracks(
    float time, const short* tracks, unsigned numTracks, hkQsTransformf* transformTracksOut) const
{
    unsigned frame;
    float delta;
    getFrameAndDelta(time, frame, delta);
    hkSimdFloat32 fraction; fraction.setFromFloat(delta);
    for (unsigned i = 0; i < numTracks; ++i) {
        short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks) {
            hkQsTransformf prevTransform, nextTransform;
            getFrameTransform(frame, i, prevTransform);
            getFrameTransform(frame + 1, i, nextTransform);
            transformTracksOut[i].setInterpolate4(prevTransform, nextTransform, fraction);
        }
    }
}
}   // namespace ns_hkaLosslessCompressedAnimation_sampleIndividualTransformTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
