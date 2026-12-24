// Functions of Havok/animation/animation/animation/lossless/hkaLosslessAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <new>

// @f4 0x141fa3170
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaLosslessCompressedAnimation_sampleIndividualFloatTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128 two23_hkaLosslessAnimation;

class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
  virtual void sampleTracks(float, hkQsTransformf *, float *) const = 0;
  virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned, float *) const;
  virtual void sampleIndividualTransformTracks(float, const short *, unsigned,
                                               hkQsTransformf *) const = 0;
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned, float *) const = 0;
  virtual int getSizeInBytes() const = 0;
  virtual int getNumOriginalFrames() const = 0;
  void getFrameAndDelta(float time, unsigned &frame, float &delta) const;
  int m_type;
  float m_duration;
  int m_numberOfTransformTracks, m_numberOfFloatTracks;
  const class hkaAnimatedReferenceFrame *m_extractedMotion;
  hkArray<hkaAnnotationTrack> m_annotationTracks;
};
__forceinline void hkaAnimation::getFrameAndDelta(float time, unsigned &frame, float &delta) const {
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
  __m128 magnitude =
      _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
  __m128 nearest = _mm_sub_ps(
      _mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
  __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
  __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
  floorFrame.m_real = _mm_or_ps(_mm_and_ps(input, integral),
                                _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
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
  virtual void sampleIndividualFloatTracks(float, const short *, unsigned, float *) const;
  hkArray<float> m_dynamicTranslations, m_staticTranslations;
  hkArray<hkUint64> m_translationTypeAndOffsets;
  hkArray<hkQuaternionf> m_dynamicRotations, m_staticRotations;
  hkArray<hkUint16> m_rotationTypeAndOffsets;
  hkArray<float> m_dynamicScales, m_staticScales;
  hkArray<hkUint64> m_scaleTypeAndOffsets;
  hkArray<float> m_floats;
  int m_numFrames;
};
// src: PC_PDB_2019 0x141fa3170
void hkaLosslessCompressedAnimation::sampleIndividualFloatTracks(float time, const short *tracks,
                                                                 unsigned numTracks,
                                                                 float *floatTracksOut) const {
  unsigned frame;
  float delta;
  getFrameAndDelta(time, frame, delta);
  const float weight = 1.0f - delta;
  for (unsigned i = 0; i < numTracks; ++i) {
    short track = tracks[i];
    if (track >= 0 && track < m_numberOfFloatTracks) {
      const float *samples = m_floats.begin() + frame * m_numberOfFloatTracks;
      const float *next = samples + m_numberOfFloatTracks;
      floatTracksOut[i] = weight * samples[track] + delta * next[track];
    }
  }
}
}   // namespace ns_hkaLosslessCompressedAnimation_sampleIndividualFloatTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa3480
namespace ns_hkaLosslessCompressedAnimation_getSizeInBytes {
// src: PC_PDB_2019 0x141fa3480 (declaration types; members are read and written at byte offsets)

int32_t hkaLosslessCompressedAnimation_getSizeInBytes(uint8_t* self)
{
    return (int32_t)(((uint64_t)*(uint32_t*)(self + 0x90) + (((uint64_t)((((*(uint32_t*)(self + 0xd0) + *(uint32_t*)(self + 0xb0)) + *(uint32_t*)(self + 0xa0)) + *(uint32_t*)(self + 0x50)) + *(uint32_t*)(self + 0x40)) + (((uint64_t)(*(uint32_t*)(self + 0xc0) + *(uint32_t*)(self + 0x60)) + (((uint64_t)(*(uint32_t*)(self + 0x80) + *(uint32_t*)(self + 0x70)) + (uint64_t)0xe) * (uint64_t)2)) * (uint64_t)2)) * (uint64_t)2)) + ((uint64_t)*(uint32_t*)(self + 0x90) + (((uint64_t)((((*(uint32_t*)(self + 0xd0) + *(uint32_t*)(self + 0xb0)) + *(uint32_t*)(self + 0xa0)) + *(uint32_t*)(self + 0x50)) + *(uint32_t*)(self + 0x40)) + (((uint64_t)(*(uint32_t*)(self + 0xc0) + *(uint32_t*)(self + 0x60)) + (((uint64_t)(*(uint32_t*)(self + 0x80) + *(uint32_t*)(self + 0x70)) + (uint64_t)0xe) * (uint64_t)2)) * (uint64_t)2)) * (uint64_t)2)));
}
}   // namespace ns_hkaLosslessCompressedAnimation_getSizeInBytes

// @f4 0x141fa34d0
namespace ns_hkaLosslessCompressedAnimation_getNumOriginalFrames {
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
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned __int64 unkc0;
    unsigned __int64 unkc8;
    unsigned __int64 unkd0;
    int value;
};
int hkaLosslessCompressedAnimation_getNumOriginalFrames(const Record* record)
{
    return record->value;
}
}   // namespace ns_hkaLosslessCompressedAnimation_getNumOriginalFrames

// @f4 0x141fa34e0
namespace ns_hkaLosslessCompressedAnimation_getFrameTransform {
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;

extern "C" {
int hkaLosslessCompressedAnimation_getType_unsigned_short(const void* self, const unsigned short* offsets, int track, unsigned char component);
int hkaLosslessCompressedAnimation_getType_unsigned_int64(const void* self, const unsigned __int64* offsets, int track, unsigned char component);
}

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
};

class hkVector4f
{
public:
    __m128 m_quad;

    __forceinline hkVector4f& operator=(const hkVector4f& other)
    {
        m_quad = other.m_quad;
        return *this;
    }

    __forceinline void setZero()
    {
        m_quad = _mm_setzero_ps();
    }

    __forceinline float& operator()(int i)
    {
        return ((float*)&m_quad)[i];
    }

    __forceinline const float& operator()(int i) const
    {
        return ((const float*)&m_quad)[i];
    }
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;

    __forceinline hkQuaternionf& operator=(const hkQuaternionf& other)
    {
        m_vec.m_quad = other.m_vec.m_quad;
        return *this;
    }

    __forceinline void setIdentity()
    {
        m_vec.m_quad = g_vectorfConstants_32_m128_f32_0;
    }
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;

    __forceinline void setIdentity()
    {
        m_translation.setZero();
        m_rotation.setIdentity();
        m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
    }
};

class hkaAnimation
{
public:
    char m_pad[56];
};

class hkaLosslessCompressedAnimation : public hkaAnimation
{
private:
    hkArray<float> m_dynamicTranslations;
    hkArray<float> m_staticTranslations;
    hkArray<unsigned __int64> m_translationTypeAndOffsets;
    hkArray<hkQuaternionf> m_dynamicRotations;
    hkArray<hkQuaternionf> m_staticRotations;
    hkArray<unsigned short> m_rotationTypeAndOffsets;
    hkArray<float> m_dynamicScales;
    hkArray<float> m_staticScales;
    hkArray<unsigned __int64> m_scaleTypeAndOffsets;
    hkArray<float> m_floats;
    int m_numFrames;

    template <typename T>
    unsigned short getOffset(const T* offsets, int track, unsigned char component) const;

    void getFrameTransform(int frame, int track, hkQsTransformf& outTransform) const;
};

// src: PC_PDB_2019 0x141fa34e0
void hkaLosslessCompressedAnimation::getFrameTransform(int frame, int track, hkQsTransformf& outTransform) const
{
    int numDynamicTranslations = m_dynamicTranslations.m_size / m_numFrames;
    int numDynamicRotations = m_dynamicRotations.m_size / m_numFrames;
    int numDynamicScales = m_dynamicScales.m_size / m_numFrames;

    outTransform.setIdentity();

    for (unsigned char i = 0; i < 3; ++i)
    {
        const unsigned __int64* offsets = m_translationTypeAndOffsets.m_data;
        int type = hkaLosslessCompressedAnimation_getType_unsigned_int64(this, offsets, track, i);
        if (type == 1)
        {
            int offset = getOffset(offsets, track, i);
            outTransform.m_translation(i) = m_staticTranslations.m_data[offset];
        }
        else if (type == 2)
        {
            size_t offset = getOffset(offsets, track, i);
            offset += (size_t)frame * numDynamicTranslations;
            outTransform.m_translation(i) = m_dynamicTranslations.m_data[offset];
        }
    }

    const unsigned short* rotOffsets = m_rotationTypeAndOffsets.m_data;
    int rotType = hkaLosslessCompressedAnimation_getType_unsigned_short(this, rotOffsets, track, 0);
    if (rotType == 1)
    {
        int offset = getOffset(rotOffsets, track, 0);
        outTransform.m_rotation = m_staticRotations.m_data[offset];
    }
    else if (rotType == 2)
    {
        size_t offset = getOffset(rotOffsets, track, 0);
        offset += (size_t)frame * numDynamicRotations;
        outTransform.m_rotation = m_dynamicRotations.m_data[offset];
    }

    for (unsigned char i = 0; i < 3; ++i)
    {
        const unsigned __int64* offsets = m_scaleTypeAndOffsets.m_data;
        int type = hkaLosslessCompressedAnimation_getType_unsigned_int64(this, offsets, track, i);
        if (type == 1)
        {
            int offset = getOffset(offsets, track, i);
            outTransform.m_scale(i) = m_staticScales.m_data[offset];
        }
        else if (type == 2)
        {
            size_t offset = getOffset(offsets, track, i);
            offset += (size_t)frame * numDynamicScales;
            outTransform.m_scale(i) = m_dynamicScales.m_data[offset];
        }
    }
}
}   // namespace ns_hkaLosslessCompressedAnimation_getFrameTransform

// @f4 0x141fa36f0
namespace ns_hkaLosslessCompressedAnimation_compare_hkVector4f_hkVector4f_hkVector4f_int_float {
class hkVector4f
{
public:
    const float& operator()(int i) const { return m_quad.m128_f32[i]; }

    __m128 m_quad;
};

namespace hkMath
{
    // Inline helper: |x - y| > tolerance, evaluated on SIMD scalars (force-inlined like the HK_FORCE_INLINE math it stands for).
    __forceinline bool notEqual(float x, float y, float tolerance)
    {
        __m128 d = _mm_sub_ss(_mm_load_ss(&x), _mm_load_ss(&y));
        d = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(d), 1), 1));
        return _mm_ucomigt_ss(d, _mm_load_ss(&tolerance)) ? true : false;
    }
}

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
};

class hkaLosslessCompressedAnimation : public hkaAnimation
{
public:
    enum LosslessTrackType
    {
        LOSSLESS_STATIC = 0,
        LOSSLESS_REFERENCE = 1,
        LOSSLESS_DYNAMIC = 2
    };

private:
    LosslessTrackType compare(const hkVector4f& firstFrame, const hkVector4f& currentFrame, const hkVector4f& referenceFrame, int comp, float tolerance);
};

// Classifies one component: equal to the reference within tolerance (static), equal to the first frame (reference)
// or varying (dynamic).
// src: PC_PDB_2019 0x141fa36f0
hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::compare(const hkVector4f& firstFrame, const hkVector4f& currentFrame, const hkVector4f& referenceFrame, int comp, float tolerance)
{
    if (!hkMath::notEqual(currentFrame(comp), referenceFrame(comp), tolerance))
        return LOSSLESS_STATIC;
    if (!hkMath::notEqual(currentFrame(comp), firstFrame(comp), tolerance))
        return LOSSLESS_REFERENCE;
    return LOSSLESS_DYNAMIC;
}
}   // namespace ns_hkaLosslessCompressedAnimation_compare_hkVector4f_hkVector4f_hkVector4f_int_float

// @f4 0x141fa3790
namespace ns_hkaLosslessCompressedAnimation_compare_hkQuaternionf_hkQuaternionf_hkQuaternionf_float {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkQuaternionf
{
    float unknown000[4];
};

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType compare(const hkQuaternionf& firstFrame, const hkQuaternionf& currentFrame, const hkQuaternionf& referenceFrame, float tolerance);
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation_compare(hkaLosslessCompressedAnimation* const this_ptr, const hkQuaternionf& firstFrame, const hkQuaternionf& currentFrame, const hkQuaternionf& referenceFrame, float tolerance)
{
    __m128 tolerance_vec = _mm_set1_ps(tolerance);
    __m128 current = _mm_load_ps((const float*)&currentFrame);
    __m128 diff = _mm_sub_ps(current, _mm_load_ps((const float*)&referenceFrame));
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    if (_mm_movemask_ps(_mm_cmple_ps(diff, tolerance_vec)) == 0xf)
        return (hkaLosslessCompressedAnimation::LosslessTrackType)0;

    __m128 first_diff = _mm_sub_ps(current, _mm_load_ps((const float*)&firstFrame));
    first_diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(first_diff), 1), 1));
    int mask = _mm_movemask_ps(_mm_cmple_ps(first_diff, tolerance_vec));
    return (hkaLosslessCompressedAnimation::LosslessTrackType)(1 + (mask != 0xf));
}
}   // namespace ns_hkaLosslessCompressedAnimation_compare_hkQuaternionf_hkQuaternionf_hkQuaternionf_float

// @f4 0x141fa37e0
namespace ns_hkArrayUtil_constructWithCopy_hkQuaternionf {
// src: PC_PDB_2019 0x141fa37e0
// hkArrayUtil::constructWithCopy<hkQuaternionf>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkQuaternionf
{
public:
	hkQuaternionf& operator=(const hkQuaternionf& q)
	{
		m_quad = q.m_quad;
		return *this;
	}

private:
	__m128 m_quad;
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkQuaternionf>(hkQuaternionf* t, int n, hkQuaternionf const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkQuaternionf

// @f4 0x141fa3810
namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_short {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    unsigned short getOffset(const unsigned short* typeAndOffset, int track, unsigned char component) const;
};

unsigned short hkaLosslessCompressedAnimation::getOffset(const unsigned short* typeAndOffset, int track, unsigned char component) const
{
    uint64_t value = typeAndOffset[track];
    return static_cast<unsigned short>((value >> (component <<= 4)) >> 2);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_short

// @f4 0x141fa3830
namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    uint16_t getOffset(const uint64_t* typeAndOffset, int track, uint8_t component) const;
};

uint16_t hkaLosslessCompressedAnimation::getOffset(const uint64_t* typeAndOffset, int track, uint8_t component) const
{
    uint64_t value = typeAndOffset[track];
    uint8_t shift = component * 16;
    return static_cast<uint16_t>((value >> shift >> 2) & 0x3fff);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getOffset_unsigned_int64

// @f4 0x141fa3850
namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_short {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType hkaLosslessCompressedAnimation_getType_unsigned_short(const uint16_t* typeAndOffset, int track, uint8_t component) const;
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation_getType_unsigned_short(const uint16_t* typeAndOffset, int track, uint8_t component) const
{
    uint64_t value = typeAndOffset[track];
    uint8_t shift = component * 16;
    return static_cast<LosslessTrackType>((value >> shift) & 3);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_short

// @f4 0x141fa3870
namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    LosslessTrackType hkaLosslessCompressedAnimation_getType_unsigned_int64(const uint64_t* typeAndOffset, int track, unsigned char component) const;
};

hkaLosslessCompressedAnimation::LosslessTrackType hkaLosslessCompressedAnimation::hkaLosslessCompressedAnimation_getType_unsigned_int64(const uint64_t* typeAndOffset, int track, unsigned char component) const
{
    return (LosslessTrackType)((typeAndOffset[track] >> (uint8_t)(component << 4)) & 3);
}
}   // namespace ns_hkaLosslessCompressedAnimation_getType_unsigned_int64

// @f4 0x141fa3890
namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_short {
class hkaLosslessCompressedAnimation
{
    template<class Offset>
    void setOffset(Offset* offsets, int trackIndex, unsigned char component, unsigned short offset);
};

// src: PC_PDB_2019 0x141fa3890
template<>
void hkaLosslessCompressedAnimation::setOffset<unsigned short>(unsigned short* offsets, int trackIndex,
                                                              unsigned char component, unsigned short offset)
{
    const unsigned int bitsPerComponent = 16;
    const unsigned int typeBits = 2;
    unsigned short& packed = offsets[trackIndex];
    const hkUlong shift = static_cast<hkUlong>(component) * bitsPerComponent;
    const unsigned short offsetMask = static_cast<unsigned short>(0xFFFCull << shift);
    const unsigned short shiftedOffset = static_cast<unsigned short>(static_cast<unsigned int>(offset) << (shift + typeBits));
    packed = static_cast<unsigned short>(shiftedOffset | (packed & ~offsetMask));
}
}   // namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_short

// @f4 0x141fa38d0
namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_int64 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkaLosslessCompressedAnimation
{
public:
    void setOffset(uint64_t* typeAndOffset, int track, uint8_t component, uint16_t offset);
};

void hkaLosslessCompressedAnimation::setOffset(uint64_t* typeAndOffset, int track, uint8_t component, uint16_t offset)
{
    uint64_t* entry = typeAndOffset + track;
    uint64_t value = (uint64_t)offset << ((uint64_t)component * 16 + 2);
    uint64_t mask = ~(0xfffcULL << ((uint64_t)component * 16));
    *entry = value | (*entry & mask);
}
}   // namespace ns_hkaLosslessCompressedAnimation_setOffset_unsigned_int64

// @f4 0x141fa3910
namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_short {
class hkaLosslessCompressedAnimation {
public:
    enum LosslessTrackType : int;

private:
    template <class T>
    void setType(T* typeAndOffset, int track, unsigned char component, LosslessTrackType type);
};

// src: PC_PDB_2019 0x141fa3910
template <>
void hkaLosslessCompressedAnimation::setType<unsigned short>(unsigned short* typeAndOffset, int track, unsigned char component, hkaLosslessCompressedAnimation::LosslessTrackType type)
{
    unsigned short* slot = &typeAndOffset[track];
    uint64_t shift = static_cast<uint64_t>(component) << 4;
    unsigned short bits = static_cast<unsigned short>(static_cast<unsigned short>(type) << shift);
    unsigned short mask = static_cast<unsigned short>(~(3ull << shift));
    *slot = static_cast<unsigned short>((*slot & mask) | bits);
}
}   // namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_short

// @f4 0x141fa3940
namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_int64 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkaLosslessCompressedAnimation
{
public:
    enum LosslessTrackType
    {
    };

    void setType(uint64_t* values, int index, uint8_t shift, LosslessTrackType type);
};

void hkaLosslessCompressedAnimation::setType(uint64_t* values, int index, uint8_t shift, LosslessTrackType type)
{
    uint64_t scaledShift = (uint64_t)shift * 16;
    uint64_t bits = (uint64_t)type << scaledShift;
    uint64_t mask = ~(3ULL << scaledShift);
    uint64_t* target = &values[index];
    *target = (*target & mask) | bits;
}
}   // namespace ns_hkaLosslessCompressedAnimation_setType_unsigned_int64

// @f4 0x141fa3970
namespace ns_hkArrayBase_hkQuaternionf_operator_index {
struct Table
{
    void* data;
};

void* hkArrayBase_hkQuaternionf_operator_index(Table* table, int32_t index)
{
    return (uint8_t*)table->data + (int64_t)index * 16;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_operator_index

// @f4 0x141fa3980
namespace ns_hkArrayBase_hkQuaternionf_pushBack {
struct Object;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkQuaternionf_pushBack(Object* apArg1, void* apArg2, __m128 aArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(apArg2, apArg1, 0x10);
    }
    void* value2 = (uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 16);
    _mm_store_ps((float*)value2, aArg3);
    apArg1->m8 = apArg1->m8 + 1;
}
}   // namespace ns_hkArrayBase_hkQuaternionf_pushBack

// @f4 0x141fa39e0
namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;
class hkContainerTempAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkQuaternionf
{
public:
    hkVector4f m_vec;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141fa39e0
template <>
void hkArray<hkQuaternionf, hkContainerHeapAllocator>::pushBack(const hkQuaternionf& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkQuaternionf));
    _mm_store_ps(reinterpret_cast<float*>(m_data + m_size), e.m_vec.m_quad);
    ++m_size;
}
}   // namespace ns_hkArray_hkQuaternionf_hkContainerHeapAllocator_pushBack
