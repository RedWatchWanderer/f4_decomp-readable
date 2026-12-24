// Functions of Havok/behavior/behavior/generator/hkbGeneratorOutputUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14188b1d0
namespace ns_hkbGeneratorOutputUtils_normalizeTracksOnFraction {
extern const float real_3f800000;   // 1.0f
class hkbGeneratorOutput;
class hkbGeneratorOutputUtils {
public:
    static void scaleTracksOnFraction(float scale, hkbGeneratorOutput& output);
    static void normalizeTracksOnFraction(float weightSum, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188b1d0
void hkbGeneratorOutputUtils::normalizeTracksOnFraction(float weightSum, hkbGeneratorOutput& output) {
    if (weightSum != 0.0f)
        scaleTracksOnFraction(real_3f800000 / weightSum, output);
}
}   // namespace ns_hkbGeneratorOutputUtils_normalizeTracksOnFraction

// @f4 0x14188b800
namespace ns_hkbGeneratorOutputUtils_isOutputPoseDense {
bool hkbGeneratorOutputUtils_isOutputPoseDense(float* output, int count)
{
    for (int index = 0; index < count; ++index)
    {
        if (output[index] == 0.0f)
            return false;
    }
    return true;
}
}   // namespace ns_hkbGeneratorOutputUtils_isOutputPoseDense

// @f4 0x14188b830
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbGeneratorOutputUtils_fillInMissingBones {
#define g_vectorfConstants g_vectorfConstants_2

class hkbGeneratorOutputUtils {
public:
  static void fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                 const float *boneWeights, const hkQsTransformf *referencePose);
};

// src: PC_PDB_2019 0x14188b830
void hkbGeneratorOutputUtils::fillInMissingBones(int numPoseLocal, hkQsTransformf *poseLocal,
                                                 const float *boneWeights,
                                                 const hkQsTransformf *referencePose) {
  if (boneWeights[numPoseLocal] != 0.0f)
    return;
  if (!referencePose) {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i].setIdentity();
    }
  } else {
    for (long long i = 0; i < numPoseLocal; ++i) {
      if (boneWeights[i] == 0.0f)
        poseLocal[i] = referencePose[i];
    }
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_fillInMissingBones
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14188bad0
namespace ns_hkbGeneratorOutputUtils_forceDensePose {
class hkbGeneratorOutput
{
public:
    struct TrackMasterHeader
    {
        int m_numBytes;
        int m_numTracks;
        int m_unused0;
        int m_unused1;
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        float m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbGeneratorOutputUtils
{
public:
    static void fillInMissingBones(int numPoseLocal, hkQsTransformf* poseLocal, const float* boneWeights, const hkQsTransformf* referencePose);
    static void forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose);
};

// src: PC_PDB_2019 0x14188bad0
void hkbGeneratorOutputUtils::forceDensePose(hkbGeneratorOutput& inOut, const hkQsTransformf* referencePose)
{
    hkbGeneratorOutput::Tracks* tracks = inOut.m_tracks;
    if (tracks->m_masterHeader.m_numTracks > 2 && !(tracks->m_trackHeaders[2].m_flags & 0x10))
    {
        int numData = tracks->m_trackHeaders[2].m_numData;
        hkQsTransformf* pose = (hkQsTransformf*)((char*)tracks + tracks->m_trackHeaders[2].m_dataOffset);
        float* weights = (float*)((char*)tracks + (tracks->m_trackHeaders[2].m_numData * sizeof(hkQsTransformf) + tracks->m_trackHeaders[2].m_dataOffset));

        fillInMissingBones(numData, pose, weights, referencePose);

        hkbGeneratorOutput::Tracks* t2 = inOut.m_tracks;
        int numWeights = (t2->m_masterHeader.m_numTracks > 2 && !(t2->m_trackHeaders[2].m_flags & 0x10)) ? t2->m_trackHeaders[2].m_numData + 1 : 0;

        if (weights[numData] == 0.0f)
        {
            for (int i = 0; i < numWeights; ++i) weights[i] = 1.0f;
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_forceDensePose

// @f4 0x14188bb80
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbGeneratorOutputUtils_blendPoses {
#define g_vectorfConstants g_vectorfConstants_2

class hkaSkeleton;
class hkbGeneratorPartitionInfo;
class hkbGeneratorOutputUtils {
public:
  static void blendPose(const hkaSkeleton *, const hkQsTransformf *, const float *,
                        const hkbGeneratorPartitionInfo &, int, float, hkQsTransformf *, float *,
                        const hkbGeneratorPartitionInfo &);
  static void blendPoses(const hkaSkeleton *skeleton, const hkQsTransformf *poseA,
                         const float *boneWeightsA, const hkbGeneratorPartitionInfo &partitionInfoA,
                         const int numPoseLocalA, const hkQsTransformf *poseB,
                         const float *boneWeightsB, const hkbGeneratorPartitionInfo &partitionInfoB,
                         const int numPoseLocalB, float weightB, hkQsTransformf *poseOut,
                         float *boneWeights, const hkbGeneratorPartitionInfo &outputPartitionInfo,
                         const int numPoseLocal);
};

// src: PC_PDB_2019 0x14188bb80
void hkbGeneratorOutputUtils::blendPoses(
    const hkaSkeleton *skeleton, const hkQsTransformf *poseA, const float *boneWeightsA,
    const hkbGeneratorPartitionInfo &partitionInfoA, const int numPoseLocalA,
    const hkQsTransformf *poseB, const float *boneWeightsB,
    const hkbGeneratorPartitionInfo &partitionInfoB, const int numPoseLocalB, float weightB,
    hkQsTransformf *poseOut, float *boneWeights,
    const hkbGeneratorPartitionInfo &outputPartitionInfo, const int numPoseLocal) {
  if (numPoseLocal <= 0)
    return;
  hkString::memSet16(poseOut, &hkVector4f::getConstant<HK_QUADREAL_0>(), (numPoseLocal * sizeof(hkQsTransformf)) / 16);
  hkString::memSet4(boneWeights, 0, (numPoseLocal * sizeof(float) + 1) / 4);
  blendPose(skeleton, poseA, boneWeightsA, partitionInfoA, numPoseLocalA, 1.0f - weightB, poseOut,
            boneWeights, outputPartitionInfo);
  blendPose(skeleton, poseB, boneWeightsB, partitionInfoB, numPoseLocalB, weightB, poseOut,
            boneWeights, outputPartitionInfo);
  bool dense = true;
  for (long long i = 0; i < numPoseLocal; ++i) {
    if (boneWeights[i] == 0.0f) {
      dense = false;
      break;
    }
  }
  boneWeights[numPoseLocal] = static_cast<float>(dense);
}
}   // namespace ns_hkbGeneratorOutputUtils_blendPoses
#pragma pop_macro("g_vectorfConstants")
