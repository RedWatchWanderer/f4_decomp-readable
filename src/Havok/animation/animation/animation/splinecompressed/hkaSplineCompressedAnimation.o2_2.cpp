// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ec7080
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_4 {
typedef unsigned char hkUint8;

// src: Havok SDK (hkVector4f: one SSE quad)
class hkVector4f
{
public:
    __m128 m_vec;
};

// src: PC_PDB_2019 (hkQuaternionf)
class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

// src: PC_PDB_2019 (hkaSignedQuaternion)
class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion16(const hkUint8* data, hkQuaternionf* out);
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const;
};

// src: PC_PDB_2019 0x141ec7080
template <int N>
void hkaSplineCompressedAnimation::readPackedQuaternions(const hkUint8*& dataInOut, int n, int p, int span, hkQuaternionf* P) const
{
    const int size = 2;

    // 16-bit quaternions are 2-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 1) & ~(size_t)1);

    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion16(dataInOut + (span - p + i) * size, &P[i]);

    dataInOut += size * (n + 1);
}

template void hkaSplineCompressedAnimation::readPackedQuaternions<4>(const hkUint8*&, int, int, int, hkQuaternionf*) const;
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_4

// @f4 0x141ec7120
namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_5 {
// src: PC_PDB_2019 0x141ec7120
class hkQuaternionf { public: float m_vec[4]; };

class hkaSignedQuaternion
{
public:
    static void unpackSignedQuaternion128(const unsigned char* data, hkQuaternionf* out);
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int TYPE> void readPackedQuaternions(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const;
};

template <>
void hkaSplineCompressedAnimation::readPackedQuaternions<5>(const unsigned char* __restrict& dataInOut, int n, int p, int span, hkQuaternionf* __restrict P) const
{
    const int size = 16;
    dataInOut = (const unsigned char*)(((unsigned __int64)dataInOut + 3) & ~(unsigned __int64)3);
    for (int i = 0; i <= p; i++)
        hkaSignedQuaternion::unpackSignedQuaternion128(dataInOut + (span - p + i) * size, &P[i]);
    dataInOut += size * (n + 1);
}
}   // namespace ns_hkaSplineCompressedAnimation_readPackedQuaternions_5

// @f4 0x141ec7260
namespace ns_hkaSplineCompressedAnimation_sampleFloat_1 {
typedef float hkReal;
typedef unsigned char hkUint8;

// src: Havok SDK (hkVector4f: one SSE quad)
class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }
    hkReal getComponent0() const { return _mm_cvtss_f32(m_quad); }

    __m128 m_quad;
};

// src: PC_PDB_2019 (hkaSplineCompressedAnimation, reduced to what sampleFloat needs)
class hkaSplineCompressedAnimation
{
public:
    template <int N>
    void sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const;

private:
    template <int N>
    void readNURBSCurve(const hkUint8* __restrict& dataInOut, hkUint8 quantizedTime, hkReal frameDuration, hkReal u,
                        hkUint8 mask, const hkVector4f& I, hkVector4f& valOut) const;

    char m_animationData[0x50];
    hkReal m_frameDuration;   // 50
};

// src: PC_PDB_2019 0x141ec7260
template <int N>
void hkaSplineCompressedAnimation::sampleFloat(hkReal time, hkUint8 quantizedTime, hkUint8 mask, const hkUint8*& dataInOut, hkReal& out) const
{
    if (mask == 0)
    {
        out = 0.0f;
    }
    else
    {
        hkVector4f I;
        I.setZero();
        hkVector4f value;
        value.setZero();
        readNURBSCurve<N>(dataInOut, quantizedTime, m_frameDuration, time, mask, I, value);
        out = value.getComponent0();
    }

    // float tracks are 4-byte aligned
    dataInOut = (const hkUint8*)(((size_t)dataInOut + 3) & ~(size_t)3);
}

template void hkaSplineCompressedAnimation::sampleFloat<1>(hkReal, hkUint8, hkUint8, const hkUint8*&, hkReal&) const;
}   // namespace ns_hkaSplineCompressedAnimation_sampleFloat_1

// @f4 0x141ec7380
namespace ns_hkaSplineCompressedAnimation_sampleRotation_1 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7380
template <>
void hkaSplineCompressedAnimation::sampleRotation<1>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_1

// @f4 0x141ec73d0
namespace ns_hkaSplineCompressedAnimation_sampleRotation_2 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec73d0
template <>
void hkaSplineCompressedAnimation::sampleRotation<2>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<2>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_2

// @f4 0x141ec7420
namespace ns_hkaSplineCompressedAnimation_sampleRotation_3 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7420
template <>
void hkaSplineCompressedAnimation::sampleRotation<3>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<3>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_3

// @f4 0x141ec7470
namespace ns_hkaSplineCompressedAnimation_sampleRotation_4 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec7470
template <>
void hkaSplineCompressedAnimation::sampleRotation<4>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<4>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_4

// @f4 0x141ec74c0
namespace ns_hkaSplineCompressedAnimation_sampleRotation_5 {
class hkQuaternionf;
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;
class hkContainerHeapAllocator;

template <class Element, class Allocator>
class hkArray
{
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

private:
    unsigned int m_memSizeAndRefCount;
};

class hkaAnimation : public hkReferencedObject
{
    int m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkaAnimatedReferenceFrame* m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

class hkaSplineCompressedAnimation : public hkaAnimation
{
    template <int Degree>
    void sampleRotation(float time, unsigned char quantizedTime, unsigned char mask,
                        const unsigned char* __restrict& dataInOut, hkQuaternionf& out) const;

    template <int Degree>
    void readNURBSQuaternion(const unsigned char* __restrict& dataInOut, unsigned char quantizedTime,
                             float frameDuration, float time, unsigned char mask, hkQuaternionf& out) const;

    int m_numFrames;
    int m_numBlocks;
    int m_maxFramesPerBlock;
    int m_maskAndQuantizationSize;
    float m_blockDuration;
    float m_blockInverseDuration;
    float m_frameDuration;
};

// src: PC_PDB_2019 0x141ec74c0
template <>
void hkaSplineCompressedAnimation::sampleRotation<5>(float time, unsigned char quantizedTime,
                                                      unsigned char mask,
                                                      const unsigned char* __restrict& dataInOut,
                                                      hkQuaternionf& out) const
{
    readNURBSQuaternion<5>(dataInOut, quantizedTime, m_frameDuration, time, mask, out);
    const uintptr_t alignmentMask = 3;
    const uintptr_t address = reinterpret_cast<uintptr_t>(dataInOut);
    dataInOut = reinterpret_cast<const unsigned char*>((address + alignmentMask) & ~alignmentMask);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleRotation_5

// @f4 0x141ec7560
namespace ns_hkaSplineCompressedAnimation_sampleScale_1 {
// src: PC_PDB_2019 0x141ec7560
// Samples a compressed scale track using readNURBSCurve<1> or defaults to (1,1,1,1), then aligns dataInOut to 4 bytes.

class hkVector4f
{
public:
    __m128 m_quad;
};

extern const hkVector4f g_vectorfConstants_3_m128_f32_0;

class hkaSplineCompressedAnimation
{
public:
    uint8_t pad00[0x50];
    float m_frameDuration;

private:
    template <int N>
    void readNURBSCurve(
        const unsigned char* __restrict& dataInOut,
        unsigned char quantizedTime,
        float frameDuration,
        float time,
        unsigned char mask,
        const hkVector4f& defaultVal,
        hkVector4f& out) const;

    template <int N>
    void sampleScale(
        float time,
        unsigned char quantizedTime,
        unsigned char mask,
        const unsigned char* __restrict& dataInOut,
        hkVector4f& out) const;
};

template <>
void hkaSplineCompressedAnimation::sampleScale<1>(
    float time,
    unsigned char quantizedTime,
    unsigned char mask,
    const unsigned char* __restrict& dataInOut,
    hkVector4f& out) const
{
    if (mask == 0)
    {
        out.m_quad = g_vectorfConstants_3_m128_f32_0.m_quad;
    }
    else
    {
        readNURBSCurve<1>(dataInOut, quantizedTime, m_frameDuration, time, mask, g_vectorfConstants_3_m128_f32_0, out);
    }
    dataInOut = reinterpret_cast<const unsigned char*>((reinterpret_cast<uintptr_t>(dataInOut) + 3) & ~static_cast<uintptr_t>(3));
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleScale_1

// @f4 0x141ec7620
namespace ns_hkaSplineCompressedAnimation_sampleTranslation_1 {
// src: PC_PDB_2019 0x141ec7620 (declaration types; members are read and written at byte offsets)

void hkaSplineCompressedAnimation_readNURBSCurve_1(uint8_t*, uint8_t*, uint8_t, float, float, uint8_t, uint8_t*, uint8_t*);

void hkaSplineCompressedAnimation_sampleTranslation_1(uint8_t* self, float a1, uint8_t a2, uint8_t a3, uint8_t* a4, uint8_t* a5)
{
    __m128 l18;
    float t0;
    if ((a3 == (uint8_t)0x0)) {
        *(__m128*)((uint8_t*)(uint8_t*)a5) = _mm_setzero_ps();
    } else {
        t0 = *(float*)(self + 0x50);
        l18 = _mm_setzero_ps();
        hkaSplineCompressedAnimation_readNURBSCurve_1(self, (uint8_t*)a4, a2, t0, a1, a3, (uint8_t*)(uint8_t*)&l18, (uint8_t*)a5);
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a4) = ((*(uint64_t*)((uint8_t*)(uint8_t*)a4) + (uint64_t)3) & 0xfffffffffffffffcull);
}
}   // namespace ns_hkaSplineCompressedAnimation_sampleTranslation_1

// @f4 0x141ec78e0
namespace ns_hkaAnimation_getFrameAndDelta {
class hkaAnimatedReferenceFrame;
class hkaAnnotationTrack;

// src: PC_PDB_2019 0x141ec78e0
class hkaAnimation : public hkReferencedObject
{
public:
    virtual ~hkaAnimation();
    virtual void sampleTracks(float time, hkQsTransformf* transforms, float* floats) const = 0;
    virtual void samplePartialTracks(float time, unsigned int transformCount, hkQsTransformf* transforms,
                                     unsigned int floatCount, float* floats) const;
    virtual void sampleIndividualTransformTracks(float time, const short* tracks, unsigned int trackCount,
                                                 hkQsTransformf* transforms) const = 0;
    virtual void sampleIndividualFloatTracks(float time, const short* tracks, unsigned int trackCount,
                                             float* floats) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;

    void getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const;

protected:
    enum AnimationType : int;

    hkEnum<AnimationType, int> m_type;
    float m_duration;
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    hkRefPtr<const hkaAnimatedReferenceFrame> m_extractedMotion;
    hkArray<hkaAnnotationTrack, hkContainerHeapAllocator> m_annotationTracks;
};

// src: PC_PDB_2019 0x141ec78e0
void hkaAnimation::getFrameAndDelta(float time, unsigned int& frameOut, float& deltaOut) const
{
    const int lastFrame = getNumOriginalFrames() - 1;

    const hkSimdFloat32 sampleTime = hkSimdFloat32::fromFloat(time);
    const hkSimdFloat32 duration = hkSimdFloat32::fromFloat(m_duration);
    hkSimdFloat32 frame;
    frame.setFromInt32(lastFrame);
    frame.mul(sampleTime / duration);
    frame.zeroIfFalse(duration.greaterZero());

    hkSimdFloat32 wholeFrame = frame;
    wholeFrame.setFloor(wholeFrame);
    wholeFrame.storeSaturateInt32(reinterpret_cast<int*>(&frameOut));

    const unsigned int lastInterval = lastFrame - 1;
    if (frameOut > lastInterval) {
        frameOut = lastInterval;
        deltaOut = 1.0f;
    } else {
        hkSimdFloat32 delta;
        delta.setClampedZeroOne(frame - wholeFrame);
        deltaOut = delta.getReal();
    }
}
}   // namespace ns_hkaAnimation_getFrameAndDelta
