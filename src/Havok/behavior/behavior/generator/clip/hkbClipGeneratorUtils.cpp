// Functions of Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419ae160
namespace ns_hkbClipGeneratorUtils_decompressAnimation {
class hkQsTransformf;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void sampleTracks(float time, int numTransformTracks, hkQsTransformf* transformTracks, int numFloatTracks, float* floatTracks) const;
};

class hkaAnimationBinding
{
public:
    char pad[0x18];
    hkaAnimation* m_animation;
};

class hkbClipGenerator
{
public:
    char pad[0xe8];
    hkaAnimationBinding* m_binding;
};

class hkbClipGeneratorUtils
{
public:
    static void decompressAnimation(const hkbClipGenerator& clip, int echoIndex, float localTime, const hkQsTransformf* referencePose, const float* referenceFloats, int numTransformTracks, int numFloatTracks, hkQsTransformf* transformTracks, float* floatTracks);
};

// src: PC_PDB_2019 0x1419ae160
void hkbClipGeneratorUtils::decompressAnimation(const hkbClipGenerator& clip, int echoIndex, float localTime, const hkQsTransformf* referencePose, const float* referenceFloats, int numTransformTracks, int numFloatTracks, hkQsTransformf* transformTracks, float* floatTracks)
{
    clip.m_binding->m_animation->sampleTracks(localTime, numTransformTracks, transformTracks, numFloatTracks, floatTracks);
}
}   // namespace ns_hkbClipGeneratorUtils_decompressAnimation

// @f4 0x1419ae1a0
namespace ns_hkbClipGeneratorUtils_applyUserPartitions {

template <typename Storage>
class hkBitFieldBase {
public:
    static int countOnes(const unsigned int* words, int numBits);
};

template <typename ArrayType>
struct hkBitFieldStorage {
    ArrayType m_words;
    int m_numBits;
};

class hkbLodUtils {
public:
    static void fillWeights(int numWeights, float* weightsOut);
};

class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
        int m_pad;
    };

    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<void*, hkContainerHeapAllocator> m_bones;
    hkArray<void*, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<void*, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

struct hkbLodBoneInfo {
    unsigned int m_words[9];
    short m_pad24;
    short m_lodLevel;

    short mapBoneIndex(short boneIndex) const {
        if (boneIndex == 0) {
            return 0;
        }
        if (m_lodLevel > 0) {
            return static_cast<short>(
                hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::countOnes(
                    m_words, boneIndex));
        }
        return boneIndex;
    }
};

class hkbClipGenerator {
public:
    uint8_t m_pad00[0x50];
    hkbLodBoneInfo m_lodInfo;
    uint8_t m_pad78[0x28];
    unsigned int m_userPartitionMask;
};

class hkbGeneratorOutput {
public:
    struct TrackHeader {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        uint8_t m_flags;
        uint8_t m_type;
        short m_pad0e;
    };

    struct Tracks {
        int m_capacity;
        int m_numTracks;
        uint8_t m_pad08[8];
        TrackHeader m_trackHeaders[3];
    };

    bool isValid(int id) const {
        return (m_tracks->m_numTracks > id) && ((m_tracks->m_trackHeaders[id].m_flags & 0x10) == 0);
    }

    int getTrackNumData(int id) const {
        return m_tracks->m_trackHeaders[id].m_numData;
    }

    Tracks* m_tracks;
    bool m_deleteTracks;
};

class hkbClipGeneratorUtils {
public:
    static void applyUserPartitions(
        const hkbClipGenerator& clip,
        const hkaSkeleton* animationSkeleton,
        hkbGeneratorOutput& output);
};


// src: reasoned name (the pose track view of hkbGeneratorOutput: header + data, bone weights after the pose)
struct PoseTrack {
    PoseTrack(hkbGeneratorOutput::TrackHeader* h, float* d) : m_header(h), m_data(d) {}
    int getNumData() const { return m_header->m_numData; }
    hkQsTransformf* getDataQsTransform() const { return reinterpret_cast<hkQsTransformf*>(m_data); }
    float* getBoneWeights() const { return reinterpret_cast<float*>(getDataQsTransform() + m_header->m_numData); }
    hkbGeneratorOutput::TrackHeader* m_header;
    float* m_data;
};
inline PoseTrack getPoseTrack(hkbGeneratorOutput& o) { return PoseTrack(&o.m_tracks->m_trackHeaders[2], reinterpret_cast<float*>(reinterpret_cast<char*>(o.m_tracks) + o.m_tracks->m_trackHeaders[2].m_dataOffset)); }

// src: PC_PDB_2019 0x1419ae1a0
void hkbClipGeneratorUtils::applyUserPartitions(const hkbClipGenerator& clip, const hkaSkeleton* animationSkeleton, hkbGeneratorOutput& output)
{
    if (output.isValid(2)) {
        PoseTrack track = getPoseTrack(output);
        float* weights = track.getBoneWeights();
        const int numPose = track.getNumData();
        const hkbLodBoneInfo& lodInfo = clip.m_lodInfo;
        // Q14: the pose count plus the trailing weight, bound to a reference so the loop bound is not folded
        const int& numWeights = numPose + 1;
        hkString::memSet4(weights, 0, numWeights);

        short numBonesFilled = 0;
        unsigned int userPartitionMask = clip.m_userPartitionMask;
        short partitionIdx = 0;
        for (; partitionIdx < animationSkeleton->m_partitions.getSize() && numBonesFilled < numPose; ++partitionIdx) {
            if ((userPartitionMask & 1) != 0) {
                const hkaSkeleton::Partition& partition = animationSkeleton->m_partitions[partitionIdx];
                short remaining = static_cast<short>(numPose - numBonesFilled);
                short numBones = (remaining < partition.m_numBones) ? remaining : partition.m_numBones;
                short startBoneIndex = lodInfo.mapBoneIndex(partition.m_startBoneIndex);
                hkbLodUtils::fillWeights(numBones, weights + startBoneIndex);
                numBonesFilled = static_cast<short>(numBonesFilled + numBones);
            }
            userPartitionMask >>= 1;
        }
        weights[numPose] = (numBonesFilled == numPose) ? 1.0f : 0.0f;
    }
}

}   // namespace ns_hkbClipGeneratorUtils_applyUserPartitions

// @f4 0x1419ae390
namespace ns_hkbClipGenerator_offsetLocalTime {
class hkaAnimation {
public:
  void *m_vtable;
  int m_pad0[2];
  float m_pad1;
  float m_duration;
};

class hkaAnimationBinding {
public:
  char m_pad[0x18];
  hkaAnimation *m_animation;
};

class hkaDefaultAnimationControl {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void getFutureTime(float time, float &localTimeOut, int &loopsOut) const;
  char m_pad[0x38 - 8];
  hkaAnimationBinding *m_binding;
  char m_pad2[0x5c - 0x40];
  float m_playbackSpeed;
  char m_pad3[0x9c - 0x60];
  float m_cropStartAmountLocalTime;
};

class hkbClipGenerator {
public:
  float offsetLocalTime(float localTimeOffset) const;
  char m_pad[0xbe];
  char m_mode;
  char m_pad2[0xd0 - 0xbf];
  hkaDefaultAnimationControl *m_animationControl;
};

// src: PC_PDB_2019 0x1419ae390
float hkbClipGenerator::offsetLocalTime(float localTimeOffset) const {
  float localTime;
  int loops;
  {
    float oldPlaybackSpeed = m_animationControl->m_playbackSpeed;
    m_animationControl->m_playbackSpeed = 1.0f;
    m_animationControl->getFutureTime(localTimeOffset, localTime, loops);
    m_animationControl->m_playbackSpeed = oldPlaybackSpeed;
  }
  if ((m_mode == 0) && loops) {
    localTime = m_animationControl->m_binding->m_animation->m_duration +
                m_animationControl->m_cropStartAmountLocalTime;
  }
  return localTime;
}
}   // namespace ns_hkbClipGenerator_offsetLocalTime
