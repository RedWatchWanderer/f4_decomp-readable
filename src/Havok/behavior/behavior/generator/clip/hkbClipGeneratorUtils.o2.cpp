// Functions of Havok/behavior/behavior/generator/clip/hkbClipGeneratorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419ac9f0
namespace ns_hkbClipGeneratorUtils_convertTrackPoseToBonePose {
class hkaDefaultAnimationControlMapperData;

class hkaMirroredSkeleton
{
public:
    hkInt16 getBonePair(hkInt16 boneIndex) const;
    void mirrorPairedBone(hkQsTransformf& transform, int boneIndex, bool additive) const;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;
    };

    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<struct hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<hkReal> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<struct LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};

template <typename Array>
struct hkBitFieldStorage;

template <typename Storage>
class hkBitFieldBase
{
public:
    static int countOnes(const hkUint32* words, int numBits);
};

class hkbGeneratorPartitionInfo
{
public:
    hkInt16 getTrackIndexFromBoneIndex(hkInt16 boneIndex) const
    {
        if (boneIndex == 0) {
            return 0;
        }
        if (m_numPartitions <= 0) {
            return boneIndex;
        }
        typedef hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > BitField;
        return static_cast<hkInt16>(BitField::countOnes(m_boneMask, boneIndex));
    }

    bool hasMaskedBone(hkInt16 boneIndex) const
    {
        const hkLong index = boneIndex;
        return ((m_boneMask[index >> 5] >> (static_cast<int>(index) & 31)) & 1) != 0;
    }

    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    hkInt16 m_numBones;
    hkInt16 m_numPartitions;
};

class hkbGeneratorOutput
{
public:
    enum { TRACK_POSE = 2, FLAG_DISABLED = 0x10 };

    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSize;
        hkReal m_onFraction;
        hkUint8 m_flags;
        hkUint8 m_type;
    };

    struct Tracks
    {
        int m_numBytes;
        int m_numTracks;
        int m_reserved[2];
        TrackHeader m_trackHeaders[TRACK_POSE + 1];
    };

    Tracks* m_tracks;
};

class hkbClipGeneratorUtils
{
public:
    static void convertTrackPoseToBonePose(int numTracks, hkQsTransformf* trackPose, hkbGeneratorOutput& output,
        const hkArray<hkInt16>& trackToBoneIndices, const hkInt16* partitionIndices, hkInt16 numPartitions,
        const hkaDefaultAnimationControlMapperData* mapperData, const hkQsTransformf* referencePose, bool additive,
        const hkaSkeleton* skeleton, const hkaMirroredSkeleton* mirroredSkeleton,
        const hkbGeneratorPartitionInfo& partitionInfo, bool mirrorTransforms);
};

// src: PC_PDB_2019 0x1419ac9f0
void hkbClipGeneratorUtils::convertTrackPoseToBonePose(int numTracks, hkQsTransformf* trackPose,
    hkbGeneratorOutput& output, const hkArray<hkInt16>& trackToBoneIndices, const hkInt16* partitionIndices,
    hkInt16 numPartitions, const hkaDefaultAnimationControlMapperData*, const hkQsTransformf*, bool additive,
    const hkaSkeleton* skeleton, const hkaMirroredSkeleton* mirroredSkeleton,
    const hkbGeneratorPartitionInfo& partitionInfo, bool mirrorTransforms)
{
    hkbGeneratorOutput::Tracks* tracks = output.m_tracks;
    const hkbGeneratorOutput::TrackHeader& poseHeader = tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE];
    if (tracks->m_numTracks <= hkbGeneratorOutput::TRACK_POSE ||
        (poseHeader.m_flags & hkbGeneratorOutput::FLAG_DISABLED) != 0) {
        return;
    }

    const hkLong poseOffset = poseHeader.m_dataOffset;
    hkQsTransformf* pose = reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(tracks) + poseOffset);
    hkReal* boneWeights = reinterpret_cast<hkReal*>(
        reinterpret_cast<char*>(tracks) + (poseOffset + static_cast<hkLong>(poseHeader.m_numData) * sizeof(hkQsTransformf)));
    const int numPoseBones = poseHeader.m_numData;
    const bool mirror = mirroredSkeleton != 0;
    const bool identityMapping = trackToBoneIndices.isEmpty();
    int bonesWritten = 0;

    if (numPartitions > 0) {
        hkInt16 firstTrack = 0;
        hkInt16 partitionTrack = 0;
        for (int partitionIndex = 0; partitionIndex < numPartitions; ++partitionIndex) {
            if (bonesWritten >= numPoseBones) {
                break;
            }
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[partitionIndices[partitionIndex]];
            if (partitionTrack < partition.m_numBones) {
                hkInt16 trackIndex = firstTrack;
                const hkInt16 trackOffset = static_cast<hkInt16>(-firstTrack);
                do {
                    hkInt16 poseIndex;
                    if (bonesWritten >= numPoseBones || (poseIndex = trackIndex) >= numTracks) {
                        break;
                    }
                    hkQsTransformf& transform = trackPose[trackIndex];
                    if (mirror) {
                        const hkInt16 boneIndex = mirroredSkeleton->getBonePair(
                            static_cast<hkInt16>(partition.m_startBoneIndex + trackOffset + trackIndex));
                        poseIndex = partitionInfo.getTrackIndexFromBoneIndex(boneIndex);
                        if (poseIndex >= numPoseBones ||
                            (partitionInfo.m_numPartitions > 0 && !partitionInfo.hasMaskedBone(boneIndex))) {
                            continue;
                        }
                        if (mirrorTransforms) {
                            mirroredSkeleton->mirrorPairedBone(transform, boneIndex, additive);
                        }
                    }
                    if (poseIndex < numPoseBones) {
                        pose[poseIndex] = transform;
                        ++bonesWritten;
                        boneWeights[poseIndex] = 1.0f;
                    }
                } while ((partitionTrack = static_cast<hkInt16>(trackOffset + ++trackIndex)) < partition.m_numBones);
            }
            partitionTrack = 0;
            firstTrack += partition.m_numBones;
        }
    } else {
        for (hkInt16 trackIndex = 0; trackIndex < static_cast<hkInt16>(numTracks); ++trackIndex) {
            hkInt16 boneIndex = identityMapping ? trackIndex : trackToBoneIndices[trackIndex];
            hkQsTransformf& transform = trackPose[trackIndex];
            if (boneIndex == -1) {
                continue;
            }
            if (mirror) {
                boneIndex = mirroredSkeleton->getBonePair(boneIndex);
                if (boneIndex >= numPoseBones) {
                    continue;
                }
                if (mirrorTransforms) {
                    mirroredSkeleton->mirrorPairedBone(transform, boneIndex, additive);
                }
            }
            if (boneIndex < numPoseBones) {
                pose[boneIndex] = transform;
                ++bonesWritten;
                boneWeights[boneIndex] = 1.0f;
            }
        }
    }
    boneWeights[numPoseBones] = static_cast<hkReal>(bonesWritten == numPoseBones);
}
}   // namespace ns_hkbClipGeneratorUtils_convertTrackPoseToBonePose

// @f4 0x1419acdf0
namespace ns_hkbClipGeneratorUtils_generateWeightedFloatSlots {
// src: PC_PDB_2019 0x1419acdf0
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];

class hkContainerHeapAllocator {};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaAnimationBinding {
public:
    unsigned char m_f00[0x30];
    hkArray<short> m_floatTrackToFloatSlotIndices;
};

class hkbClipGeneratorUtils {
public:
    static void generateWeightedFloatSlots(int numFloatSlots, float* floatSlotValues, int numCharacterFloatSlots, const hkaAnimationBinding& binding, float weight, float* characterFloatSlotValues);
};

void hkbClipGeneratorUtils::generateWeightedFloatSlots(int numFloatSlots, float* floatSlotValues, int numCharacterFloatSlots, const hkaAnimationBinding& binding, float weight, float* characterFloatSlotValues) {
    bool useIdentity = (binding.m_floatTrackToFloatSlotIndices.m_size == 0);
    for (int i = 0; i < numFloatSlots; ++i) {
        int slotIdx = useIdentity ? i : binding.m_floatTrackToFloatSlotIndices.m_data[i];
        if (slotIdx < numCharacterFloatSlots) {
            characterFloatSlotValues[slotIdx] = weight * floatSlotValues[i];
        }
    }
}
}   // namespace ns_hkbClipGeneratorUtils_generateWeightedFloatSlots
