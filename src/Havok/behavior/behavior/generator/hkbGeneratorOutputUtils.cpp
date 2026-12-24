// Functions of Havok/behavior/behavior/generator/hkbGeneratorOutputUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14188a3b0
namespace ns_hkbGeneratorOutputUtils_zeroTracks {
extern hkVector4f xmm_7f7fffee7f7fffee7f7fffee7f7fffee;

// stand-in: hkbGeneratorOutput
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    signed char m_flags, m_type;
  };
  struct Tracks {
    int m_numBytes, m_numTracks;
    char masterAlignment[8];
    TrackHeader m_trackHeaders[1];
  } *m_tracks;
  bool m_deleteTracks;

  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  struct Track {
    TrackHeader *m_header;
    char *m_data;
    bool isSparse() const { return (m_header->m_flags & 4) != 0; }
    bool isPalette() const { return (m_header->m_flags & 8) != 0; }
  };
  Track accessTrack(int id) {
    TrackHeader *header = &(m_tracks->m_trackHeaders[id]);
    char *data = reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[id].m_dataOffset;
    Track t = {header, data};
    return t;
  }
};
class hkbGeneratorOutputUtils {
public:
  static void zeroTracks(hkbGeneratorOutput &output);
};

// src: PC_PDB_2019 0x14188a3b0
void hkbGeneratorOutputUtils::zeroTracks(hkbGeneratorOutput &output)
{
  const int numTracks = output.m_tracks->m_numTracks;
  for (int i = 3; i < numTracks; ++i) {
    if (output.hasTrack(i) && i != 3 && i != 4) {
      hkbGeneratorOutput::Track track = output.accessTrack(i);
      track.m_header->m_onFraction = 0.0f;
      if (track.isSparse() || track.isPalette()) {
        track.m_header->m_numData = 0;
      } else {
        const int numBytes = track.m_header->m_elementSizeBytes * track.m_header->m_capacity;
        if (numBytes > 0)
          hkString::memSet16(track.m_data, &xmm_7f7fffee7f7fffee7f7fffee7f7fffee, (numBytes + 15) >> 4);
      }
    }
  }
}
}   // namespace ns_hkbGeneratorOutputUtils_zeroTracks

// @f4 0x14188a960
namespace ns_hkbGeneratorOutputUtils_overlayPaletteTrack {
extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int);
extern float real_3f800000;

struct hkLifoAllocator;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator*, int);
extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator*, void*, int);

struct hkLifoAllocator
{
    uint8_t pad00[0x10];
    int m10;
    uint8_t pad14[4];
    char* m18;
    char* m20;
    void* m28;
};

struct hkbGeneratorOutput
{
    struct TrackHeader
    {
        short m00;
    };

    struct ConstTrack
    {
        TrackHeader* m_header;
        float* m_data;
    };

    struct Track : ConstTrack
    {
    };
};

extern "C" void hkbGeneratorOutputUtils_blendInPaletteTrack(const hkbGeneratorOutput::ConstTrack&, float, hkbGeneratorOutput::Track, float*, bool);

class hkbGeneratorOutputUtils
{
public:
    static void overlayPaletteTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkbGeneratorOutput::Track& trackInOut);
};

// src: PC_PDB_2019 0x14188a960
void hkbGeneratorOutputUtils::overlayPaletteTrack(const hkbGeneratorOutput::ConstTrack& trackIn, hkbGeneratorOutput::Track& trackInOut)
{
    hkbGeneratorOutput::TrackHeader* header = trackIn.m_header;
    int capacity = header->m00;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int rounded = (capacity * 4 + 0x7f) & 0xffffff80;
    char* block = allocator->m18;
    char* end = block + rounded;
    if (rounded > allocator->m10 || end > allocator->m20)
        block = (char*)hkLifoAllocator_allocateFromNewSlab(allocator, rounded);
    else
        allocator->m18 = end;

    hkbGeneratorOutputUtils_blendInPaletteTrack(trackIn, real_3f800000, trackInOut, (float*)block, true);

    allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (rounded + 0xf) & 0xfffffff0;
    if (rounded > allocator->m10 || block + aligned != allocator->m18 || allocator->m28 == block)
        hkLifoAllocator_slowBlockFree(allocator, block, aligned);
    else
        allocator->m18 = block;
}
}   // namespace ns_hkbGeneratorOutputUtils_overlayPaletteTrack

// @f4 0x14188aa40
namespace ns_hkbGeneratorOutputUtils_overlaySparseTrack {
extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
}

class hkbGeneratorOutput {
public:
    struct TrackHeader {
        hkInt16 m_capacity;
    };

    class ConstTrack {
    public:
        TrackHeader* m_header;
        float* m_data;
    };

    class Track : public ConstTrack {
    };
};

class hkbGeneratorOutputUtils {
public:
    static void overlaySparseTrack(
        const hkbGeneratorOutput::ConstTrack& trackIn,
        hkbGeneratorOutput::Track& trackInOut);

private:
    static void blendInSparseTrack(
        const hkbGeneratorOutput::ConstTrack& trackIn,
        float weight,
        hkbGeneratorOutput::Track trackInOut,
        float* weightsOut,
        bool overlay);
};

// src: PC_PDB_2019 0x14188aa40
void hkbGeneratorOutputUtils::overlaySparseTrack(
    const hkbGeneratorOutput::ConstTrack& trackIn,
    hkbGeneratorOutput::Track& trackInOut)
{
    int numData = trackIn.m_header->m_capacity;
    float* tempWeights = static_cast<float*>(
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->stack().fastBlockAlloc(
            (numData * static_cast<int>(sizeof(float)) + 127) & ~127));
    blendInSparseTrack(trackIn, 1.0f, trackInOut, tempWeights, true);
    static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->stack().fastBlockFree(
        tempWeights,
        (numData * static_cast<int>(sizeof(float)) + 127) & ~127);
}
}   // namespace ns_hkbGeneratorOutputUtils_overlaySparseTrack

// @f4 0x14188ace0
namespace ns_hkbGeneratorOutputUtils_scaleTracksOnFraction {
// Track headers follow the aligned master header in the same allocation.
class hkbGeneratorOutput
{
public:
    struct MasterHeader
    {
        int m_numBytes;
        int m_numTracks;
    };

    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSize;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
    };

    struct Tracks
    {
        __declspec(align(16)) MasterHeader m_masterHeader;

        TrackHeader* headers() { return reinterpret_cast<TrackHeader*>(this + 1); }
    };

    struct Track
    {
        TrackHeader* m_header;
        void* m_data;
    };

    Track getTrack(int trackId)
    {
        TrackHeader* header = &m_tracks->headers()[trackId];
        Track track = {header, reinterpret_cast<char*>(m_tracks) + header->m_dataOffset};
        return track;
    }

    Tracks* m_tracks;
    bool m_ownsTracks;
};

static_assert(sizeof(hkbGeneratorOutput) == 0x10, "Generator output size");
static_assert(sizeof(hkbGeneratorOutput::TrackHeader) == 0x10, "Generator track header size");
static_assert(sizeof(hkbGeneratorOutput::Tracks) == 0x10, "First track header offset");

class hkbGeneratorOutputUtils
{
public:
    static void scaleTracksOnFraction(float fraction, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188ace0
void hkbGeneratorOutputUtils::scaleTracksOnFraction(float fraction, hkbGeneratorOutput& output)
{
    const int firstTrackAfterPose = 3;
    const int lastUnscaledTrack = 4;
    for (int track = firstTrackAfterPose; track < output.m_tracks->m_masterHeader.m_numTracks; ++track)
    {
        if (track < firstTrackAfterPose || track > lastUnscaledTrack)
            output.getTrack(track).m_header->m_onFraction *= fraction;
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_scaleTracksOnFraction

// @f4 0x14188b200
namespace ns_hkbGeneratorOutputUtils_copyGeneratorOutput {
void hkbGeneratorOutputUtils_copyTrackData(void*, void*, unsigned char);

void hkbGeneratorOutputUtils_copyGeneratorOutput(void* apArg1, void* apArg2)
{
    hkbGeneratorOutputUtils_copyTrackData(apArg1, apArg2, 1);
}
}   // namespace ns_hkbGeneratorOutputUtils_copyGeneratorOutput

// @f4 0x14188b380
namespace ns_hkbGeneratorOutputUtils_initTrackInfos {
// src: PC_PDB_2019 0x14188b380 hkbGeneratorOutputUtils::initTrackInfos
struct hkBitField_x {
    unsigned int* words;
    int pad;
    int pad2;
    int numBits;
};

#pragma pack(push, 1)
struct TrackInfo {
    short m_capacity;
    short m_elementSizeBytes;
    signed char m_flags;
    signed char m_type;
};
#pragma pack(pop)

namespace hkString { void memCpy(void* dst, const void* value, int numBytes); }
extern char hkbGeneratorOutputUtils_m_defaultTrackInfos[];   // src: reasoned

void hkbGeneratorOutputUtils_initTrackInfos(int numBones, int numRagdollBones, int numAttributes, int numHands, int numFloatSlots, int numTracks, TrackInfo* trackInfos, const hkBitField_x& enabledTracks)
{
    hkString::memCpy(trackInfos, (const void*)hkbGeneratorOutputUtils_m_defaultTrackInfos, numTracks * 6);
    if (numTracks > 2) trackInfos[2].m_capacity = (short)numBones;
    if (numTracks > 5) trackInfos[5].m_capacity = (short)numFloatSlots;
    if (numTracks > 13) trackInfos[13].m_capacity = (short)numRagdollBones;
    if (numTracks > 15) trackInfos[15].m_capacity = (short)numRagdollBones;
    if (numTracks > 17) trackInfos[17].m_capacity = (short)numRagdollBones;
    if (numTracks > 18) trackInfos[18].m_capacity = (short)numRagdollBones;
    if (numTracks > 6) trackInfos[6].m_capacity = (short)numAttributes;
    if (numTracks > 3) trackInfos[3].m_capacity = (short)(numBones * 2);
    if (numTracks > 4) trackInfos[4].m_capacity = (short)numBones;
    if (enabledTracks.numBits != 0) {
        for (int i = 0; i < numTracks; ++i) {
            if (!((enabledTracks.words[(long long)i >> 5] >> (i & 0x1f)) & 1)) {
                trackInfos[i].m_flags |= 0x10;
                trackInfos[i].m_capacity = 0;
            }
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_initTrackInfos

// @f4 0x14188b4a0
namespace ns_hkbGeneratorOutputUtils_computeTrackBufferSizeBytes {
// hkbGeneratorOutputUtils::computeTrackBufferSizeBytes
// src: PC_PDB_2019 0x14188b4a0

class hkbGeneratorOutputUtils {
public:
    struct TrackInfo {
        hkInt16 m_capacity;          // 00
        hkInt16 m_elementSizeBytes;  // 02
        hkUint8 m_flags;             // 04
        hkUint8 m_type;              // 05
    };

    static int getSizeOfBoneWeightsBuffer(int numBones);
    static int getSizeOfPartitionInfoBuffer();
    static int computeTrackBufferSizeBytes(int numTracks, TrackInfo* trackInfo);
};

int hkbGeneratorOutputUtils::computeTrackBufferSizeBytes(int numTracks, TrackInfo* trackInfo)
{
    int sizeBytes = 0;
    for (int i = 0; i < numTracks; ++i) {
        const TrackInfo& info = trackInfo[i];
        sizeBytes += (info.m_elementSizeBytes * info.m_capacity + 15) & ~15;
        if (info.m_flags & 0xC) {
            sizeBytes += (info.m_capacity + 15) & ~15;
        }
    }
    if (numTracks > 2) {
        sizeBytes += getSizeOfBoneWeightsBuffer(trackInfo[2].m_capacity) + getSizeOfPartitionInfoBuffer();
    }
    return int(16 + numTracks * sizeof(hkUint64[2]) + sizeBytes);
}
}   // namespace ns_hkbGeneratorOutputUtils_computeTrackBufferSizeBytes

// @f4 0x14188b530
namespace ns_hkbGeneratorOutputUtils_adjustTrackBufferSizeBytes {
int hkbGeneratorOutputUtils_getSizeOfBoneWeightsBuffer(int numBones);

namespace hkbGeneratorOutputUtils
{
	// src: PC_PDB_2019 0x14188b530
	int adjustTrackBufferSizeBytes(int trackBufferSizeBytesIn, int numBonesIn, int numBonesOut)
	{
		int delta = numBonesIn - numBonesOut;
		int result = trackBufferSizeBytesIn;
		if (delta != 0)
		{
			result -= (delta * 48 + 15) & ~15;
			result -= hkbGeneratorOutputUtils_getSizeOfBoneWeightsBuffer(numBonesIn);
			result += hkbGeneratorOutputUtils_getSizeOfBoneWeightsBuffer(numBonesOut);
		}
		return result;
	}
}
}   // namespace ns_hkbGeneratorOutputUtils_adjustTrackBufferSizeBytes

// @f4 0x14188b5a0
namespace ns_hkbGeneratorOutputUtils_initTracks {
class hkbGeneratorOutput
{
public:
    struct TrackHeader
    {
        hkInt16 m_capacity;
        hkInt16 m_numData;
        hkInt16 m_dataOffset;
        hkInt16 m_elementSizeBytes;
        hkReal m_onFraction;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    struct Tracks
    {
        hkInt32 m_numBytes;
        hkInt32 m_numTracks;
        hkInt8 m_unused[8];
        TrackHeader m_trackHeaders[1u];
    };
};

class hkbGeneratorOutputUtils
{
public:
    struct TrackInfo
    {
        hkInt16 m_capacity;
        hkInt16 m_elementSizeBytes;
        hkInt8 m_flags;
        hkInt8 m_type;
    };

    static void initOffsets(hkbGeneratorOutput::Tracks* tracks) throw();
    static void initTracks(uint32_t numBytes, int32_t numTracks, const TrackInfo* trackInfos, hkbGeneratorOutput::Tracks* __restrict tracks) throw();
};

// src: PC_PDB_2019 0x14188b5a0
void hkbGeneratorOutputUtils::initTracks(uint32_t numBytes, int32_t numTracks, const TrackInfo* trackInfos, hkbGeneratorOutput::Tracks* tracks)
{
    (&tracks->m_numBytes)[0] = numBytes;
    tracks->m_numTracks = numTracks;

    for (int32_t i = 0; i < numTracks; i += 1u)
    {
        hkbGeneratorOutput::TrackHeader& header = *((&tracks->m_trackHeaders)[0] + i);
        const TrackInfo& info = *(trackInfos + i);
        (&header.m_capacity)[0] = (&info.m_capacity)[0];
        (&header.m_elementSizeBytes)[0] = (&info.m_elementSizeBytes)[0];
        (&header.m_flags)[0] = (&info.m_flags)[0];
        (&header.m_type)[0] = (&info.m_type)[0];
        (&header.m_onFraction)[0] = 0.0f;
        if (12 & header.m_flags) {
            (&header.m_numData)[0] = 0;
        } else {
            header.m_numData = (&header.m_capacity)[0];
        }
    }

    initOffsets(tracks);
}
}   // namespace ns_hkbGeneratorOutputUtils_initTracks

// @f4 0x14188b750
#pragma push_macro("HK_NEXT_MULTIPLE_OF")
namespace ns_hkbGeneratorOutputUtils_initOffsets {
// src: PC_PDB_2019 0x14188b750
class hkbGeneratorOutput
{
public:
    enum StandardTracks { TRACK_WORLD_FROM_MODEL, TRACK_EXTRACTED_MOTION, TRACK_POSE };
    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        unsigned char m_flags;
        unsigned char m_type;
        char pad0e[2];
    };
    struct TracksHeader
    {
        int m_capacity;
        int m_numTracks;
        char pad08[8];
    };
    struct Tracks
    {
        TracksHeader m_masterHeader;
        TrackHeader m_trackHeaders[1];
    };
};

#define HK_NEXT_MULTIPLE_OF(ALIGNMENT, VALUE) (((VALUE) + ((ALIGNMENT) - 1)) & (~((ALIGNMENT) - 1)))

class hkbGeneratorOutputUtils
{
public:
    static int getSizeOfBoneWeightsBuffer(int numBones);
    static int getSizeOfPartitionInfoBuffer();
    static void initOffsets(hkbGeneratorOutput::Tracks* tracks);
};

void hkbGeneratorOutputUtils::initOffsets(hkbGeneratorOutput::Tracks* tracks)
{
    int numTracks = tracks->m_masterHeader.m_numTracks;
    int offset = (numTracks + 1) * 16;
    for (__int64 i = 0; i < numTracks; i++)
    {
        hkbGeneratorOutput::TrackHeader& header = tracks->m_trackHeaders[i];
        header.m_dataOffset = (short)offset;
        offset += HK_NEXT_MULTIPLE_OF(16, header.m_capacity * header.m_elementSizeBytes);
        if (header.m_flags & 0xc)
            offset += HK_NEXT_MULTIPLE_OF(16, header.m_capacity);
        if (i == hkbGeneratorOutput::TRACK_POSE)
        {
            offset += getSizeOfPartitionInfoBuffer() + getSizeOfBoneWeightsBuffer(tracks->m_trackHeaders[hkbGeneratorOutput::TRACK_POSE].m_capacity);
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_initOffsets
#pragma pop_macro("HK_NEXT_MULTIPLE_OF")

// @f4 0x14188bcf0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbGeneratorOutputUtils_blendPose {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    hkBool32 hasPartition(short p) const {
        const int i = p;
        return ((m_partitionMask[i >> 5] >> (i & 31)) & 1) != 0;
    }
};
class hkbGeneratorOutputUtils {
public:
    static void blendPose(const hkaSkeleton*, const hkQsTransformf*, const float*,
        const hkbGeneratorPartitionInfo&, int, float, hkQsTransformf*, float*, const hkbGeneratorPartitionInfo&);
};

static __forceinline void accumulate(hkQsTransformf& pose, const hkQsTransformf& child, float t, float& boneWeight) {
    boneWeight += t;
    hkSimdFloat32 s;
    s.m_real = _mm_set1_ps(t);
    pose.m_translation.addMul(s, child.m_translation);
    pose.m_scale.addMul(s, child.m_scale);
    const hkVector4fComparison lessZero = child.m_rotation.m_vec.dot<4>(pose.m_rotation.m_vec).lessZero();
    hkVector4f signedChild;
    signedChild.setFlipSign(child.m_rotation.m_vec, lessZero);
    pose.m_rotation.m_vec.addMul(s, signedChild);
}

// src: PC_PDB_2019 0x14188bcf0
void hkbGeneratorOutputUtils::blendPose(const hkaSkeleton *skeleton, const hkQsTransformf *childPose,
    const float *childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
    int childNumPoseLocal, float weight, hkQsTransformf *poseOut, float *boneWeights,
    const hkbGeneratorPartitionInfo& partitionInfoOut)
{
    if (childPartitionInfo.m_numMaxPartitions > 0) {
        int outputStart = 0, childStart = 0;
        const int outputBones = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (partitionInfoOut.m_numMaxPartitions > 0 && !partitionInfoOut.hasPartition(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.m_numMaxPartitions <= 0 || childPartitionInfo.hasPartition(p)) {
                for (int bone = 0; bone < partition.m_numBones; ++bone) {
                    const int out = outputStart + bone, child = childStart + bone;
                    accumulate(poseOut[out], childPose[child], weight * childBoneWeights[child], boneWeights[out]);
                    if (out >= outputBones)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int i = 0; i < childNumPoseLocal; ++i)
            accumulate(poseOut[i], childPose[i], weight * childBoneWeights[i], boneWeights[i]);
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_blendPose
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14188bfe0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbGeneratorOutputUtils_blendAdditivePose {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    hkBool32 hasPartition(short p) const {
        const int i = p;
        return ((m_partitionMask[i >> 5] >> (i & 31)) & 1) != 0;
    }
};
class hkbGeneratorOutputUtils {
public:
    static void blendAdditivePose(const hkaSkeleton*, const hkQsTransformf*, const float*,
        const hkbGeneratorPartitionInfo&, int, float, signed char, hkQsTransformf*, const hkbGeneratorPartitionInfo&);
};
extern void hkaAdditiveAnimationUtility_applyAdditiveTransform(const hkQsTransformf& poseTransform, const hkQsTransformf& additiveTransform,
                          int blendHint, hkQsTransformf& resultOut);

// src: PC_PDB_2019 0x14188bfe0
void hkbGeneratorOutputUtils::blendAdditivePose(const hkaSkeleton *skeleton, const hkQsTransformf *childPose,
    const float *childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
    int childNumPoseLocal, float weight, signed char additiveFlag, hkQsTransformf *poseOut,
    const hkbGeneratorPartitionInfo& partitionInfoOut)
{
    const int hint = (additiveFlag & 1) ? 2 : 1;
    if (childPartitionInfo.m_numMaxPartitions > 0) {
        int outputStart = 0, childStart = 0;
        const int outputBones = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (partitionInfoOut.m_numMaxPartitions > 0 && !partitionInfoOut.hasPartition(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.m_numMaxPartitions <= 0 || childPartitionInfo.hasPartition(p)) {
                for (int bone = 0; bone < partition.m_numBones; ++bone) {
                    const int out = outputStart + bone, child = childStart + bone;
                    hkQsTransformf additiveResult;
                    hkaAdditiveAnimationUtility_applyAdditiveTransform(poseOut[out], childPose[child], hint, additiveResult);
                    hkSimdFloat32 t;
                    t.m_real = _mm_set1_ps(weight * childBoneWeights[child]);
                    hkQsTransformf& pose = poseOut[out];
                    const hkVector4f rotation = additiveResult.m_rotation.m_vec;
                    pose.m_scale.setInterpolate(pose.m_scale, additiveResult.m_scale, t);
                    pose.m_translation.setInterpolate(pose.m_translation, additiveResult.m_translation, t);
                    const hkSimdFloat32 oneMinusT = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - t;
                    const hkVector4fComparison lessZero = rotation.dot<4>(pose.m_rotation.m_vec).lessZero();
                    hkSimdFloat32 signedT;
                    signedT.setFlipSign(t, lessZero);
                    hkQuaternionf rot;
                    rot.m_vec.setMul(signedT, rotation);
                    rot.m_vec.addMul(oneMinusT, pose.m_rotation.m_vec);
                    rot.normalize();
                    pose.m_rotation = rot;
                    if (out >= outputBones)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int i = 0; i < childNumPoseLocal; ++i) {
            hkQsTransformf additiveResult;
            hkaAdditiveAnimationUtility_applyAdditiveTransform(poseOut[i], childPose[i], hint, additiveResult);
            hkSimdFloat32 t;
            t.m_real = _mm_set1_ps(weight * childBoneWeights[i]);
            poseOut[i].setInterpolate4(poseOut[i], additiveResult, t);
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_blendAdditivePose
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14188c3f0
namespace ns_hkbGeneratorOutputUtils_subtractPose {
class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    struct Partition {
        hkStringPtr m_name;
        short m_startBoneIndex, m_numBones;
    };
    struct LocalFrameOnBone;
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
    hkArray<float> m_referenceFloats;
    hkArray<hkStringPtr> m_floatSlots;
    hkArray<LocalFrameOnBone> m_localFrames;
    hkArray<Partition> m_partitions;
};
template <class Words>
struct hkBitFieldStorage {
    Words m_words;
    int m_numBits;
    hkBitFieldStorage(unsigned* data, int count)
        : m_words(data, (count + 31) / 32, (count + 31) / 32), m_numBits(count) {}
};

template <class Storage>
class hkBitFieldBase {
    Storage m_storage;
public:
    hkBitFieldBase(unsigned* data, int count) : m_storage(data, count) {}
    unsigned get(int bit) const { return (m_storage.m_words[bit >> 5] >> (bit & 31)) & 1; }
};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned, hkContainerHeapAllocator> > > {
public:
    hkBitField(unsigned* data, int count) : hkBitFieldBase(data, count) {}
};

class hkbGeneratorPartitionInfo {
public:
    unsigned m_boneMask[8], m_partitionMask[1];
    short m_numBones, m_numMaxPartitions;
    bool hasPartitions() const { return m_numMaxPartitions > 0; }
    bool hasPartitionIndex(short index) const {
        const hkBitField bits(const_cast<unsigned*>(m_partitionMask), 32);
        return !hasPartitions() || bits.get(index);
    }
};
class hkaAdditiveAnimationUtility {
public:
    static void computeDefaultAdditiveTransform(const hkQsTransformf& origTransform, const hkQsTransformf& baseTransform,
                          hkQsTransformf& resultOut);
};

class hkbGeneratorOutputUtils {
public:
    static void subtractPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose,
                             const float* childBoneWeights, const hkbGeneratorPartitionInfo& childPartitionInfo,
                             int childNumPoseLocal, float weight, hkQsTransformf* poseOut,
                             const hkbGeneratorPartitionInfo& partitionInfoOut);
};

// src: PC_PDB_2019 0x14188c3f0
void hkbGeneratorOutputUtils::subtractPose(const hkaSkeleton* skeleton, const hkQsTransformf* childPose,
                                           const float* childBoneWeights,
                                           const hkbGeneratorPartitionInfo& childPartitionInfo,
                                           int childNumPoseLocal, float weight, hkQsTransformf* poseOut,
                                           const hkbGeneratorPartitionInfo& partitionInfoOut) {
    if (childPartitionInfo.hasPartitions()) {
        int outputStart = 0, childStart = 0;
        const int boneLimit = partitionInfoOut.m_numBones;
        for (short p = 0; p < partitionInfoOut.m_numMaxPartitions; ++p) {
            if (!partitionInfoOut.hasPartitionIndex(p))
                continue;
            const hkaSkeleton::Partition& partition = skeleton->m_partitions[p];
            if (childPartitionInfo.hasPartitionIndex(p)) {
                for (int b = 0; b < partition.m_numBones; ++b) {
                    const int child = childStart + b, output = outputStart + b;
                    const hkSimdFloat32 t =
                        hkSimdFloat32::convert(_mm_set1_ps(weight * childBoneWeights[child]));
                    hkQsTransformf temp;
                    temp.setInterpolate4(poseOut[output], childPose[child], t);
                    hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform(poseOut[output], temp, poseOut[output]);
                    if (output >= boneLimit)
                        return;
                }
                childStart += partition.m_numBones;
            }
            outputStart += partition.m_numBones;
        }
    } else {
        for (int output = 0, b = 0; b < childNumPoseLocal; ++b, ++output) {
            const hkSimdFloat32 t = hkSimdFloat32::convert(_mm_set1_ps(weight * childBoneWeights[b]));
            hkQsTransformf temp;
            temp.setInterpolate4(poseOut[output], childPose[b], t);
            hkaAdditiveAnimationUtility::computeDefaultAdditiveTransform(poseOut[output], temp, poseOut[output]);
        }
    }
}
}   // namespace ns_hkbGeneratorOutputUtils_subtractPose

// @f4 0x14188cfa0
namespace ns_hkbGeneratorOutputUtils_computeNumSparseTrackWeights {
// The pose and property tracks a behavior generator writes (layout from the 2019 PC symbols and the Havok SDK).
class hkbGeneratorOutput
{
public:
    // Per-track flags: bit 2 and bit 3 mark the sparse track kinds, bit 4 a track that is not valid.
    enum TrackFlags
    {
        TRACK_FLAG_SPARSE_A = 0x4,
        TRACK_FLAG_SPARSE_B = 0x8,
        TRACK_FLAG_INVALID  = 0x10
    };

    struct TrackHeader
    {
        hkInt16 m_capacity;                         // 0x0
        hkInt16 m_numData;                          // 0x2
        hkInt16 m_dataOffset;                       // 0x4
        hkInt16 m_elementSizeBytes;                 // 0x6
        hkReal  m_onFraction;                       // 0x8
        hkFlags<TrackFlags, hkInt8> m_flags;        // 0xC
        hkInt8  m_type;                             // 0xD
    };

    struct TrackMasterHeader
    {
        hkInt32 m_numBytes;                         // 0x0
        hkInt32 m_numTracks;                        // 0x4
        hkInt8  m_unused[8];                        // 0x8
    };

    struct Tracks
    {
        TrackMasterHeader m_masterHeader;           // 0x00
        TrackHeader       m_trackHeaders[1];        // 0x10
    };

    // A read-only view of one track: its header and its data (the SDK hands tracks out this way). Building it is
    // what makes the compiler read the flags again after isValid.
    class ConstTrack
    {
    public:
        ConstTrack(const TrackHeader* header, const hkReal* data) : m_header(header), m_data(data) {}

        __forceinline bool hasSparseFlagA() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE_A) != 0; }
        __forceinline bool hasSparseFlagB() const { return m_header->m_flags.anyIsSet(TRACK_FLAG_SPARSE_B) != 0; }
        __forceinline int getCapacity() const { return m_header->m_capacity; }

        const TrackHeader* m_header;
        const hkReal* m_data;
    };

    __forceinline ConstTrack getTrack(int trackIndex) const
    {
        const TrackHeader* header = &m_tracks->m_trackHeaders[trackIndex];
        const hkReal* data = reinterpret_cast<const hkReal*>(hkAddByteOffsetConst(m_tracks, header->m_dataOffset));
        return ConstTrack(header, data);
    }

    __forceinline bool isValid(int trackIndex) const
    {
        return m_tracks->m_masterHeader.m_numTracks > trackIndex
            && m_tracks->m_trackHeaders[trackIndex].m_flags.noneIsSet(TRACK_FLAG_INVALID);
    }

    Tracks* m_tracks;                               // 0x0
    bool    m_deleteTracks;                         // 0x8
};

class hkbGeneratorOutputUtils
{
public:
    static int computeNumSparseTrackWeights(const hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 0x14188cfa0
int hkbGeneratorOutputUtils::computeNumSparseTrackWeights(const hkbGeneratorOutput& output)
{
    int numWeights = 0;
    const int numTracks = output.m_tracks->m_masterHeader.m_numTracks;
    for (int i = 0; i < numTracks; i++)
    {
        if (output.isValid(i))
        {
            hkbGeneratorOutput::ConstTrack track = output.getTrack(i);
            if (track.hasSparseFlagA() || track.hasSparseFlagB())
                numWeights += track.getCapacity();
        }
    }
    return numWeights;
}
}   // namespace ns_hkbGeneratorOutputUtils_computeNumSparseTrackWeights
