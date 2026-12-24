// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x141fab890
namespace ns_hkaQuantizedAnimation_sampleFullPose_hkQsTransformf_float_float_float_float_bool_float {
class hkQsTransformf;

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton
{
public:
    char pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;     // 0x38
    hkArray<float> m_referenceFloats;            // 0x48 (pointer field read at +0x48)
};

class hkaAnimation
{
public:
    virtual ~hkaAnimation();
    char pad08[0x30];
};

class hkaQuantizedAnimation : public hkaAnimation
{
public:
    static void sampleFullPose(const unsigned char* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* refPose, const float* refFloats, float time, bool useSlerp, float frameSteppingTolerance);
    void sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;

    hkArray<unsigned char> m_data;   // 0x38
    unsigned int m_endian;           // 0x48
    int pad4c;
    const hkaSkeleton* m_skeleton;   // 0x50
};

// src: PC_PDB_2019 0x141fab890
void hkaQuantizedAnimation::sampleFullPose(hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, *(const unsigned short*)(m_data.m_data + 2), *(const unsigned short*)(m_data.m_data + 4), bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, time, useSlerp, frameSteppingTolerance);
}
}   // namespace ns_hkaQuantizedAnimation_sampleFullPose_hkQsTransformf_float_float_float_float_bool_float

// @f4 0x141fab920
namespace ns_hkaQuantizedAnimation_sampleFullPose_int_int_hkQsTransformf_float_float_float_float_bool_float {
class hkQsTransformf;

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T* data() const { return m_data; }
    T* data() { return m_data; }
};

class hkaSkeleton {
public:
    char m_pad[0x38];
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
};

class hkaQuantizedAnimation {
public:
    char m_pad[0x38];
    hkArray<unsigned char> m_data;
    unsigned int m_endian;
    char m_pad2[4];
    const hkaSkeleton* m_skeleton;

    static void sampleFullPose(unsigned char const* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf const* referencePose, float const* referenceFloats, float time, bool useSlerp, float frameSteppingTolerance);

    // src: PC_PDB_2019 0x141fab920
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.data(), numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut, m_skeleton->m_referencePose.data(), m_skeleton->m_referenceFloats.data(), time, useSlerp, frameSteppingTolerance);
}
}   // namespace ns_hkaQuantizedAnimation_sampleFullPose_int_int_hkQsTransformf_float_float_float_float_bool_float

// @f4 0x141fab9a0
namespace ns_hkaQuantizedAnimation_sampleFullPose_hkaQuantizedAnimation {
// src: PC_PDB_2019 0x141fab9a0 (Havok/Animation/Animation/Animation/Quantized/hkaQuantizedAnimation.cpp)
// hkaQuantizedAnimation::sampleFullPose (member): forwards to the static sampler with this animation's data and the
// skeleton's reference pose.

typedef unsigned char hkUint8;
typedef float hkReal;

class hkQsTransformf;
class hkaAnnotationTrack;
class hkaAnimatedReferenceFrame;

// src: Havok SDK (hkArray)
template <class T>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok SDK (hkReferencedObject)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

// src: Havok SDK (hkaSkeleton, fields up to the reference floats)
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                          // +0x10
    hkArray<short> m_parentIndices;              // +0x18
    hkArray<void*> m_bones;                      // +0x28
    hkArray<hkQsTransformf> m_referencePose;     // +0x38
    hkArray<hkReal> m_referenceFloats;           // +0x48
};

// src: Havok SDK (hkaAnimation)
class hkaAnimation : public hkReferencedObject
{
public:
    int m_type;                                         // +0x10
    hkReal m_duration;                                  // +0x14
    int m_numberOfTransformTracks;                      // +0x18
    int m_numberOfFloatTracks;                          // +0x1c
    hkaAnimatedReferenceFrame* m_extractedMotion;       // +0x20
    hkArray<hkaAnnotationTrack> m_annotationTracks;     // +0x28
};

// src: PC_PDB_2019 (hkaQuantizedAnimation)
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut,
                        float* floatWeightsOut, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                        float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                        float frameSteppingTolerance) const;

    static void sampleFullPose(const hkUint8* data, int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                               float* boneWeightsOut, float* floatWeightsOut, const hkQsTransformf* referencePose,
                               const float* referenceFloats, hkQsTransformf* bonesScratch0, hkQsTransformf* bonesScratch1,
                               float* floatsScratch0, float* floatsScratch1, float time, bool useSlerp,
                               float frameSteppingTolerance);

    hkArray<hkUint8> m_data;            // +0x38
    unsigned int m_endian;              // +0x48
    const hkaSkeleton* m_skeleton;      // +0x50
};

void hkaQuantizedAnimation::sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut,
                                           float* boneWeightsOut, float* floatWeightsOut, hkQsTransformf* bonesScratch0,
                                           hkQsTransformf* bonesScratch1, float* floatsScratch0, float* floatsScratch1,
                                           float time, bool useSlerp, float frameSteppingTolerance) const
{
    sampleFullPose(m_data.m_data, numBones, numFloats, bonesOut, floatsOut, boneWeightsOut, floatWeightsOut,
                   m_skeleton->m_referencePose.m_data, m_skeleton->m_referenceFloats.m_data, bonesScratch0, bonesScratch1,
                   floatsScratch0, floatsScratch1, time, useSlerp, frameSteppingTolerance);
}
}   // namespace ns_hkaQuantizedAnimation_sampleFullPose_hkaQuantizedAnimation
