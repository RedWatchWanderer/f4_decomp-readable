// Functions of Havok/animation/animation/animation/quantized/hkaQuantizedAnimation in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "types/hkLocalFrame.h"
#include "types/hkaAnimatedReferenceFrame.h"
#include "types/hkaAnimation.h"

// @f4 0x141faba60  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:524
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaQuantizedAnimation_sampleTracks {
// src: rebuilt from the listing and PDB layouts (no SDK .cpp for this function); QuantizedAnimationHeader field offsets from Havok 2014 SDK hkaQuantizedAnimation.h:244-254
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkaAnnotationTrack;
class hkaBone;
class hkaQuantizedAnimation;
class hkaSkeleton;
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    // virtual list not emitted: base hkaAnimation: slot 4 (+0x20) holds _purecall, not a hkaAnimation member (folded code or pure virtual)
    virtual void sampleTracks(float time, hkQsTransformf * transformTracksOut, float * floatTracksOut) const;   // the target
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf * bonesOut, float * floatsOut, float * boneWeightsOut, float * floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;   // callee 0x141fab920
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton* m_skeleton;   // 0x50
};
class hkaSkeleton;

void hkaQuantizedAnimation::sampleTracks(float time, hkQsTransformf* transformTracksOut, float* floatTracksOut) const
{
    const hkUint16* header = (const hkUint16*)m_data.begin();
    const int numBones = header[1];
    const int numFloats = header[2];
    const unsigned bonesAligned = (numBones + 3) & ~3;
    const unsigned floatsAligned = (numFloats + 3) & ~3;
    hkArray<hkQsTransformf>::Temp bonesOut((int)bonesAligned);
    hkArray<float>::Temp boneWeights((int)bonesAligned);
    hkArray<float>::Temp floatsOut((int)floatsAligned);
    hkArray<float>::Temp floatWeights((int)floatsAligned);
    sampleFullPose(numBones, numFloats, bonesOut.begin(), floatsOut.begin(), boneWeights.begin(), floatWeights.begin(), time, false, 1.0e-3f);
    for (unsigned i = 0; i < (unsigned)numBones; i++)
    {
        if (boneWeights[i] > 0.0f)
        {
            *transformTracksOut++ = bonesOut[i];
        }
    }
    for (unsigned i = 0; i < (unsigned)numFloats; i++)
    {
        if (floatWeights[i] > 0.0f)
        {
            *floatTracksOut++ = floatsOut[i];
        }
    }
}
}   // namespace ns_hkaQuantizedAnimation_sampleTracks
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141fabf00  Havok/animation/animation/animation/quantized/hkaQuantizedAnimation.cpp:569
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
// src: rebuilt from the listing and PDB layouts (no SDK .cpp for this function; params from PC_PDB_2019);
// QuantizedAnimationHeader field offsets from Havok 2014 SDK hkaQuantizedAnimation.h:244-254;
// shape follows our verified hkaQuantizedAnimation::sampleTracks (0x141faba60) from the same unit.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkaAnnotationTrack;
class hkaSkeleton;
class hkaQuantizedAnimation : public hkaAnimation
{
public:
    virtual void samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const;   // the target
    void sampleFullPose(int numBones, int numFloats, hkQsTransformf* bonesOut, float* floatsOut, float* boneWeightsOut, float* floatWeightsOut, float time, bool useSlerp, float frameSteppingTolerance) const;   // callee 0x141fab920
    hkArray<unsigned char,hkContainerHeapAllocator> m_data;   // 0x38
    unsigned int m_endian;   // 0x48
    const hkaSkeleton* m_skeleton;   // 0x50
};

void hkaQuantizedAnimation::samplePartialTracks(float time, unsigned int maxNumTransformTracks, hkQsTransformf* transformTracksOut, unsigned int maxNumFloatTracks, float* floatTracksOut) const
{
    const hkUint16* header = (const hkUint16*)m_data.begin();
    const unsigned numBones = header[1];
    const unsigned numFloats = header[2];
    const unsigned bonesAligned = (numBones + 3) & ~3;
    const unsigned floatsAligned = (numFloats + 3) & ~3;
    hkArray<hkQsTransformf>::Temp bonesOut((int)bonesAligned);
    hkArray<float>::Temp boneWeights((int)bonesAligned);
    hkArray<float>::Temp floatsOut((int)floatsAligned);
    hkArray<float>::Temp floatWeights((int)floatsAligned);
    sampleFullPose((int)numBones, (int)numFloats, bonesOut.begin(), floatsOut.begin(), boneWeights.begin(), floatWeights.begin(), time, false, 1.0e-3f);
    for (unsigned i = 0, numOut = 0; i < numBones && numOut < maxNumTransformTracks; i++)
    {
        if (boneWeights[i] > 0.0f)
        {
            *transformTracksOut++ = bonesOut[i];
            numOut++;
        }
    }
    for (unsigned i = 0, numOut = 0; i < numFloats && numOut < maxNumFloatTracks; i++)
    {
        if (floatWeights[i] > 0.0f)
        {
            *floatTracksOut++ = floatsOut[i];
            numOut++;
        }
    }
}
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
