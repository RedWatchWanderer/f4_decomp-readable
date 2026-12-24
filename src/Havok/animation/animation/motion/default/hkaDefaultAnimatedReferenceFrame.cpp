// Functions of Havok/animation/animation/motion/default/hkaDefaultAnimatedReferenceFrame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9ea30
namespace ns_hkaDefaultAnimatedReferenceFrame_getReferenceFrame {
class hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    enum hkaReferenceFrameTypeEnum { REFERENCE_FRAME_DEFAULT = 1, REFERENCE_FRAME_PARAMETRIC = 2 };
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkEnum<hkaReferenceFrameTypeEnum, hkUint8> m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const;
    virtual float getDuration() const;

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern const hkVector4f hkMath_hkSse_floatTwo;

static hkSimdFloat32 SampleReciprocal(hkSimdFloat32 value)
{
    const __m128 estimate = _mm_rcp_ps(value.m_real);
    const __m128 error = _mm_sub_ps(hkMath_hkSse_floatTwo.getQuad(), _mm_mul_ps(value.m_real, estimate));
    return hkSimdFloat32::convert(_mm_mul_ps(error, estimate));
}

// src: PDB 1.10.155
void hkaDefaultAnimatedReferenceFrame::getReferenceFrame(float time, hkQsTransformf& frame) const
{
    const hkSimdFloat32 timestamp = hkSimdFloat32::fromFloat(time);
    const int count = m_referenceFrameSamples.getSize();
    const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
    const hkSimdFloat32 interval = SampleReciprocal(hkSimdFloat32::fromInt32(count - 1)) * duration;

    hkVector4f sample;
    if (timestamp.isGreaterEqual(duration)) {
        sample = m_referenceFrameSamples[count - 1];
    } else if (timestamp.isLessZero()) {
        sample = m_referenceFrameSamples[0];
    } else {
        const hkSimdFloat32 sampleIndex = SampleReciprocal(interval) * timestamp;
        int index;
        sampleIndex.storeSaturateInt32(&index);
        hkSimdFloat32 fraction = sampleIndex - hkSimdFloat32::fromInt32(index);
        if (index > count - 2) {
            index = count - 2;
            fraction = sampleIndex - hkSimdFloat32::fromInt32(index);
        }
        sample.setInterpolate(m_referenceFrameSamples[index], m_referenceFrameSamples[index + 1], fraction);
    }
    frame.setTranslation(sample);
    frame.m_rotation.setAxisAngle(m_up, sample.getComponent<3>());
    frame.setScale(g_vectorfConstants_3_m128_f32_0);
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_getReferenceFrame

// @f4 0x141f9f2b0
namespace ns_hkaDefaultAnimatedReferenceFrame_getDuration {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    float value;
};
float hkaDefaultAnimatedReferenceFrame_getDuration(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_getDuration
