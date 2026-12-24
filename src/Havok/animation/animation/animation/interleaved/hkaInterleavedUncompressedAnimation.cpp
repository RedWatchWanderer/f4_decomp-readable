// Functions of Havok/animation/animation/animation/interleaved/hkaInterleavedUncompressedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fa1390
namespace ns_hkaInterleavedUncompressedAnimation_sampleTracks {
struct Self {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Run(float time, uint32_t first, void* argument, uint32_t second, void* other);
};

// Calls the object's sixth virtual function with the time, its two values (+0x18, +0x1C) and the two arguments.
void hkaInterleavedUncompressedAnimation_sampleTracks(Self* object, float time, void* argument, void* other)
{
    const uint32_t* values = reinterpret_cast<const uint32_t*>(reinterpret_cast<char*>(object) + 0x18);
    object->Run(time, values[0], argument, values[1], other);
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_sampleTracks

// @f4 0x141fa13c0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaInterleavedUncompressedAnimation_samplePartialTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
class hkMonitorStream {
    struct TimerCommand {
        const char *m_command;
        unsigned m_time0, m_time1;
    };
    char *m_start, *m_end, *m_capacity, *m_capacityMinus16;
  public:
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end);
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

extern const __m128 two23_hkaInterleavedUncompressedAnimation;
inline __m128 sampleFloor(const __m128 &input) {
    const __m128 &wholeLimit = two23_hkaInterleavedUncompressedAnimation;
    __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
    __m128 nearest = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
    __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
    __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
    return _mm_or_ps(_mm_and_ps(integral, input), _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
}
class hkaAnnotationTrack;
class hkaAnimation : public hkReferencedObject {
public:
    virtual void sampleTracks(float, hkQsTransformf*, float*) const = 0;
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf*, unsigned, float*) const;
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const = 0;
    virtual void sampleIndividualFloatTracks(float, const short*, unsigned, float*) const = 0;
    virtual int getSizeInBytes() const = 0;
    virtual int getNumOriginalFrames() const = 0;
    struct DataChunk { const unsigned char *m_data; unsigned m_size; };
    virtual int getNumDataChunks(unsigned frame, float delta) const;
    virtual void getDataChunks(unsigned frame, float delta, DataChunk *chunks, int count) const;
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
    duration = hkSimdFloat32::fromFloat(m_duration);
    frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
    hkSimdFloat32 fraction; fraction.setDiv(sampleTime, duration);
    frameFloat.mul(fraction);
    frameFloat.zeroIfFalse(duration.greaterZero());
    hkSimdFloat32 floorFrame;
    floorFrame.m_real = sampleFloor(frameFloat.m_real);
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


class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    virtual void samplePartialTracks(float, unsigned, hkQsTransformf *, unsigned, float *) const;
    static void samplePartialWithDataChunks(unsigned, float, unsigned, hkQsTransformf *, unsigned, float *, const DataChunk *, int);
    hkArray<hkQsTransformf> m_transforms;
    hkArray<float> m_floats;
};

// src: PC_PDB_2019 0x141fa13c0
void hkaInterleavedUncompressedAnimation::samplePartialTracks(float time, unsigned maxNumTransformTracks,
        hkQsTransformf *transformTracksOut, unsigned maxNumFloatTracks, float *floatTracksOut) const {
    hkMonitorStream &stream = hkMonitorStream::getInstance();
    stream.timer("TtsamplePose");
    if (time >= m_duration) {
        for (unsigned i = 0; i < maxNumTransformTracks; ++i)
            transformTracksOut[i] = m_transforms[m_transforms.getSize() - m_numberOfTransformTracks + i];
        for (unsigned i = 0; i < maxNumFloatTracks; ++i)
            floatTracksOut[i] = m_floats[m_floats.getSize() - m_numberOfFloatTracks + i];
    } else {
        unsigned frame;
        float delta;
        getFrameAndDelta(time, frame, delta);
        DataChunk data[3];
        getDataChunks(frame, delta, data, 3);
        samplePartialWithDataChunks(frame, delta, maxNumTransformTracks, transformTracksOut, maxNumFloatTracks, floatTracksOut, data, 3);
    }
    stream.timer(string_92);
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_samplePartialTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa16f0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualTransformTracks {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

extern const __m128 two23_hkaInterleavedUncompressedAnimation;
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
    hkSimdFloat32 sampleTime, duration, frameFloat;
    unsigned maxFrameIndex = getNumOriginalFrames() - 1;
    sampleTime.setFromFloat(time);
    duration.load<1>(&m_duration);
    frameFloat.setFromInt32(static_cast<int>(maxFrameIndex));
    frameFloat.mul(sampleTime / duration);
    frameFloat.zeroIfFalse(duration.greaterZero());
    hkSimdFloat32 floorFrame;
    const __m128 input = frameFloat.m_real;
    const __m128 wholeLimit = two23_hkaInterleavedUncompressedAnimation;
    __m128 magnitude = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(input), 1), 1));
    __m128 nearest = _mm_sub_ps(_mm_add_ps(_mm_add_ps(_mm_sub_ps(input, wholeLimit), wholeLimit), wholeLimit), wholeLimit);
    __m128 correction = _mm_cvtepi32_ps(_mm_castps_si128(_mm_cmplt_ps(input, nearest)));
    __m128 integral = _mm_cmpgt_ps(magnitude, wholeLimit);
    floorFrame.m_real = _mm_or_ps(_mm_and_ps(integral, input), _mm_andnot_ps(integral, _mm_add_ps(nearest, correction)));
    int wholeFrame;
    floorFrame.storeSaturateInt32(&wholeFrame);
    frame = static_cast<uint32_t>(wholeFrame);
    if (frame > maxFrameIndex - 1) {
        frame = maxFrameIndex - 1;
        delta = 1.0f;
    } else {
        hkSimdFloat32 value = frameFloat - floorFrame;
        value.setClampedZeroOne(value);
        delta = value.getReal();
    }
}

class hkaInterleavedUncompressedAnimation : public hkaAnimation {
public:
    virtual void sampleIndividualTransformTracks(float, const short*, unsigned, hkQsTransformf*) const;
    hkArray<hkQsTransformf> m_transforms;
};

// src: PC_PDB_2019 0x141fa16f0
void hkaInterleavedUncompressedAnimation::sampleIndividualTransformTracks(
    float time, const short* tracks, unsigned numTracks, hkQsTransformf* transformTracksOut) const
{
    unsigned frame;
    float delta;
    getFrameAndDelta(time, frame, delta);
    hkSimdFloat32 fraction; (&fraction.m_real)[0] = _mm_set1_ps(delta);
    for (uint32_t i = 0; i < numTracks; ++i) {
        short track = tracks[i];
        if (track >= 0 && track < m_numberOfTransformTracks) {
            const int stride = m_numberOfTransformTracks;
            const hkQsTransformf* baseA = m_transforms.begin() + frame * stride;
            const hkQsTransformf a = baseA[track];
            const hkQsTransformf* baseB = baseA + stride;
            const hkQsTransformf b = baseB[track];
            transformTracksOut[i].setInterpolate4(a, b, fraction);
        }
    }
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_sampleIndividualTransformTracks
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141fa1c70
namespace ns_hkaInterleavedUncompressedAnimation_getSizeInBytes {
int64_t hkaInterleavedUncompressedAnimation_getSizeInBytes(int64_t argument1)
{
  return ((uint64_t)*(uint32_t *)(argument1 + 0x50) + (uint64_t)*(uint32_t *)(argument1 + 0x40) * 0xc) * 4 +
         0x58;
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_getSizeInBytes

// @f4 0x141fa1c90
namespace ns_hkaInterleavedUncompressedAnimation_getNumOriginalFrames {
// src: PC_PDB_2019 0x141fa1c90
int hkaInterleavedUncompressedAnimation_getNumOriginalFrames(void* self) {
    int divisor = *(int*)((char*)self + 0x18);
    if (divisor) return *(int*)((char*)self + 0x40) / divisor;
    return *(int*)((char*)self + 0x50) / *(int*)((char*)self + 0x1c);
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_getNumOriginalFrames

// @f4 0x141fa1cb0
namespace ns_hkaInterleavedUncompressedAnimation_getNumDataChunks {
int hkaInterleavedUncompressedAnimation_getNumDataChunks(int64_t argument1)
{
  int value1;

  value1 = 1;
  if (0 < *(int *)(argument1 + 0x18)) {
    value1 = 2;
  }
  if (0 < *(int *)(argument1 + 0x1c)) {
    value1 = value1 + 1;
  }
  return value1;
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_getNumDataChunks

// @f4 0x141fa1ce0
namespace ns_hkaInterleavedUncompressedAnimation_getDataChunks {
// src: PC_PDB_2019 0x141fa1ce0
// src: Havok Content Tools 2012.1.0 (type and field names)

struct hkQsTransformf
{
    float m_rotation[4];
    float m_translation[4];
    float m_scale[4];
};

template <typename T>
struct HkArray
{
    T* m_data;
    int m_size;
    int m_capacity;
};

class hkaAnimation
{
public:
    struct DataChunk
    {
        const unsigned char* m_data;
        unsigned int m_size;
    };

    virtual void hkAnimationVirtual() = 0;

    unsigned char m_reserved1[0x18 - 8];
    int m_numberOfTransformTracks;
    int m_numberOfFloatTracks;
    unsigned char m_reserved2[0x38 - 0x20];
};

class hkaInterleavedUncompressedAnimation : public hkaAnimation
{
public:
    HkArray<hkQsTransformf> m_transforms;
    HkArray<float> m_floats;

    virtual void getDataChunks(unsigned int frame, float delta, hkaAnimation::DataChunk* dataChunks, int numDataChunks) const;
};

void hkaInterleavedUncompressedAnimation::getDataChunks(unsigned int frame, float delta, hkaAnimation::DataChunk* dataChunks, int numDataChunks) const
{
    dataChunks[0].m_data = reinterpret_cast<const unsigned char*>(this);
    dataChunks[0].m_size = sizeof(hkaInterleavedUncompressedAnimation);

    int chunk = 1;
    if (m_numberOfTransformTracks > 0)
    {
        const int transformCount = m_numberOfTransformTracks * 2;
        dataChunks[chunk].m_data = reinterpret_cast<const unsigned char*>(m_transforms.m_data + frame * m_numberOfTransformTracks);
        dataChunks[chunk].m_size = transformCount * sizeof(hkQsTransformf);
        ++chunk;
    }
    if (m_numberOfFloatTracks > 0)
    {
        const int floatCount = m_numberOfFloatTracks * 2;
        dataChunks[chunk].m_data = reinterpret_cast<const unsigned char*>(m_floats.m_data + frame * m_numberOfFloatTracks);
        dataChunks[chunk].m_size = floatCount * sizeof(float);
        ++chunk;
    }
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_getDataChunks

// @f4 0x141fa1d60
namespace ns_hkaInterleavedUncompressedAnimation_getMaxSizeOfCombinedDataChunks {
int hkaInterleavedUncompressedAnimation_getMaxSizeOfCombinedDataChunks(int64_t argument1)
{
  return (*(int *)(argument1 + 0x1c) * 8 + 0x1fU & 0xfffffff0) + (*(int *)(argument1 + 0x18) + 1) * 0x60
  ;
}
}   // namespace ns_hkaInterleavedUncompressedAnimation_getMaxSizeOfCombinedDataChunks
