// Functions of Havok/animation/animation/motion/parameterized/hkaAngularReferenceFrame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141f9dc90
namespace ns_hkaAngularReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame {
struct Object;

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    unsigned char m10;
    int8_t pad11[0x37];
    void* m48;
    uint32_t m50;
    unsigned int m54;
};

extern uint8_t hkaParameterizedReferenceFrame_vftable[];
extern unsigned char hkaAngularReferenceFrame_vftable[];
void hkaAngularReferenceFrame_initialize(Object*, void*);
void hkaDefaultAnimatedReferenceFrame_operator_assign(Object*, void*);

Object* hkaAngularReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 1;
    (&apArg1->m48)[0] = 0;
    (&apArg1->m50)[0] = 0;
    (&apArg1->m54)[0] = 0x80000000;
    void* vft = hkaParameterizedReferenceFrame_vftable;
    Object* self = apArg1;
    (&self->m0)[0] = vft;
    void* base;
    base = apArg2;
    hkaDefaultAnimatedReferenceFrame_operator_assign(self, base);
    self->m0 = hkaAngularReferenceFrame_vftable;
    self->m10 = 2;
    hkaAngularReferenceFrame_initialize(self, base);
    return self;
}
}   // namespace ns_hkaAngularReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame

// @f4 0x141f9dd00
namespace ns_hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkaAngularReferenceFrame_vftable[];

Object* hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m10 = 2;
    apArg1->m0 = hkaAngularReferenceFrame_vftable;
    return apArg1;
}
}   // namespace ns_hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f9dd20
namespace ns_hkaAngularReferenceFrame_getParameters {
class hkaAnimatedReferenceFrame:public hkReferencedObject {
public:
 enum hkaReferenceFrameTypeEnum {REFERENCE_FRAME_DEFAULT};hkEnum<hkaReferenceFrameTypeEnum,signed char> m_frameType;
 virtual void getReferenceFrame(float,hkQsTransformf&)const=0;
 virtual void getDeltaReferenceFrame(float,float,int,hkQsTransformf&,float,float)const=0;
 virtual float getDuration()const=0;
};
class hkaDefaultAnimatedReferenceFrame:public hkaAnimatedReferenceFrame {
 hkVector4f m_up,m_forward;float m_duration;hkArray<hkVector4f,hkContainerHeapAllocator> m_referenceFrameSamples;
public:virtual float getDuration()const;
};
class hkaParameterizedReferenceFrame:public hkaDefaultAnimatedReferenceFrame {};
class hkaAngularReferenceFrame:public hkaParameterizedReferenceFrame {
 float m_topAngle,m_radius;
public:virtual void getParameters(hkVector4f&)const;
};
// src: PC_PDB_2019 0x141f9dd20
void hkaAngularReferenceFrame::getParameters(hkVector4f& outParamVec)const {
 float durationValue=getDuration(); hkSimdFloat32 radius;radius.setFromFloat(m_radius); hkSimdFloat32 duration;duration.setFromFloat(durationValue); hkSimdFloat32 invDuration;invDuration.setReciprocal<HK_ACC_23_BIT,HK_DIV_IGNORE>(duration);
 hkSimdFloat32 angle;angle.setFromFloat(m_topAngle);
 hkSimdFloat32 absAngle;absAngle.setAbs(angle);
 if(absAngle.isGreaterEqual(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {absAngle.mul(radius);angle.mul(invDuration);absAngle.mul(invDuration);} else {absAngle=invDuration;angle.setZero();absAngle.mul(radius);} outParamVec.set(angle,absAngle,hkSimdFloat32::getConstant<HK_QUADREAL_0>(),hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}
}   // namespace ns_hkaAngularReferenceFrame_getParameters

// @f4 0x141f9ddc0
namespace ns_hkaAngularReferenceFrame_getDistanceCovered {
// src: PC_PDB_2019 0x141f9ddc0

extern "C" const __m128 g_vectorfConstants_3_m128_f32_0;

// Stand-in for hkaAngularReferenceFrame (112 bytes): only the two fields
// this function reads.
class hkaAngularReferenceFrame
{
public:
    virtual float getDistanceCovered() const;

    char m_lead[0x58];
    float m_topAngle;   // +0x60
    float m_radius;     // +0x64
};

float hkaAngularReferenceFrame::getDistanceCovered() const
{
    __m128 k = g_vectorfConstants_3_m128_f32_0;
    __m128 a = _mm_load_ss(&m_topAngle);
    __m128 r = _mm_load_ss(&m_radius);
    a = _mm_shuffle_ps(a, a, 0);
    r = _mm_shuffle_ps(r, r, 0);
    r = _mm_add_ps(r, k);
    a = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(a), 1), 1));
    a = _mm_add_ps(a, k);
    a = _mm_mul_ps(a, r);
    return _mm_cvtss_f32(a);
}
}   // namespace ns_hkaAngularReferenceFrame_getDistanceCovered

// @f4 0x141f9de00
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaAngularReferenceFrame_initialize {
// Bind the stock Havok square-root constants used in this unit.
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkaAnimatedReferenceFrame : public hkReferencedObject
{
public:
    virtual void getReferenceFrame(float time, hkQsTransformf& frame) const = 0;
    virtual void getDeltaReferenceFrame(float time, float nextTime, int loops, hkQsTransformf& delta,
                                        float cropStart, float cropEnd) const = 0;
    virtual float getDuration() const = 0;

protected:
    hkUint8 m_frameType;
};

class hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame
{
public:
    const hkVector4f& getUp() const { return m_up; }
    const hkVector4f& getForward() const { return m_forward; }
    int getNumSamples() const { return m_referenceFrameSamples.getSize(); }

protected:
    hkVector4f m_up;
    hkVector4f m_forward;
    float m_duration;
    hkArray<hkVector4f> m_referenceFrameSamples;
};

class hkaParameterizedReferenceFrame : public hkaDefaultAnimatedReferenceFrame
{
public:
    virtual void getParameters(hkVector4f& parameters) const = 0;
    virtual float getDistanceCovered() const = 0;
};

class hkaAngularReferenceFrame : public hkaParameterizedReferenceFrame
{
    void initialize(const hkaDefaultAnimatedReferenceFrame* frame);

    float m_angle;
    float m_radius;
};

class hkaParameterizeAnimationUtil
{
public:
    static hkBool computeTurnParameters(const hkaAnimatedReferenceFrame* frame, float sampleInterval,
                                        const hkVector4f& right, const hkVector4f& forward,
                                        const hkVector4f& up, float& angle, float& radius,
                                        hkVector4f& turnCenter);
    static void computeMovementDisplacement(const hkaAnimatedReferenceFrame* frame,
                                            const hkVector4f& up, hkVector4f& displacement);
};

extern "C" const float real_3db2b8c3;

// src: PC_PDB_2019 0x141f9de00
void hkaAngularReferenceFrame::initialize(const hkaDefaultAnimatedReferenceFrame* frame)
{
    const int sampleCount = frame->getNumSamples();
    const float sampleInterval = frame->getDuration() / static_cast<float>(sampleCount);
    const hkVector4f& forward = frame->getForward();
    const hkVector4f& up = frame->getUp();
    hkVector4f right;
    const __m128 forwardDirection = forward.getQuad();
    const __m128 upDirection = up.getQuad();
    const int cycle = _MM_SHUFFLE(3, 0, 2, 1);
    const __m128 crossA = _mm_mul_ps(_mm_shuffle_ps(upDirection, upDirection, cycle), forwardDirection);
    const __m128 crossB = _mm_mul_ps(_mm_shuffle_ps(forwardDirection, forwardDirection, cycle), upDirection);
    const __m128 difference = _mm_sub_ps(crossA, crossB);
    right.m_quad = _mm_shuffle_ps(difference, difference, cycle);
    hkVector4f turnCenter;
    const hkBool turning = hkaParameterizeAnimationUtil::computeTurnParameters(
        frame, sampleInterval, right, forward, up, m_angle, m_radius, turnCenter);
    if (turning && hkMath::fabs(m_angle) >= real_3db2b8c3)
        return;

    hkVector4f displacement;
    hkaParameterizeAnimationUtil::computeMovementDisplacement(frame, up, displacement);
    displacement.length<3>().store<1>(&m_radius);
    m_angle = 0.0f;
}
}   // namespace ns_hkaAngularReferenceFrame_initialize
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f9dfa0
namespace ns_hkaParameterizedReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame_MotionExtractionOptions {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaParameterizedReferenceFrame_vftable[];
void hkaDefaultAnimatedReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame(void*, void*, int);

void* hkaParameterizedReferenceFrame_ctor(Object* apArg1, void* apArg2)
{
    hkaDefaultAnimatedReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame(apArg1, apArg2, 2);
    apArg1->m0 = hkaParameterizedReferenceFrame_vftable;
    return apArg1;
}
}   // namespace ns_hkaParameterizedReferenceFrame_ctor_hkaDefaultAnimatedReferenceFrame_MotionExtractionOptions
