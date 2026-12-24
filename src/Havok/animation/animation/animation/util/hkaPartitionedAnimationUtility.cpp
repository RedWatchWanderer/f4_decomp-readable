// Functions of Havok/animation/animation/animation/util/hkaPartitionedAnimationUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include "havok_base.h"

// @f4 0x141989030
namespace ns_hkaPartitionedAnimationUtility_createPartitionedAnimation {
class hkStringPtr;


struct hkaPartition {
    const char* m_name;
    short m_startBoneIndex;
    short m_numBones;
};

class hkaSkeleton {
public:
    uint8_t unk00[0x78];
    hkaPartition* m_partitions;   // +0x78
    int m_numPartitions;          // +0x80
};

class hkaSkeletonUtils {
public:
    static hkBool hasValidPartitions(const hkaSkeleton& skeleton);
};

class hkaPartitionedAnimationUtility {
public:
    struct Input {
        int m_numberOfTransformTracks;
        int m_numberOfPoses;
        const hkQsTransformf* m_animationData;
        const hkaSkeleton* m_skeleton;
        int m_numberOfPartitions;
        hkStringPtr* m_partitionNames;
    };

    struct Output {
        hkQsTransformf* m_transformsOut;
        short* m_partitionIndicesOut;
        int m_numTotalTranformsOut;
        int m_numTransformTracksOut;
    };

    static void getPartitionIndices(hkStringPtr* partitionNames, int numPartitions, const hkaSkeleton* skeleton, short* partitionIndicesOut);
    static void createPartitionedAnimation(const Input& input, Output& output);
};

// src: PC_PDB_2019 0x141989030
void hkaPartitionedAnimationUtility::createPartitionedAnimation(const Input& input, Output& output)
{
    if (!input.m_skeleton || !hkaSkeletonUtils::hasValidPartitions(*input.m_skeleton)) {
        return;
    }

    getPartitionIndices(input.m_partitionNames, input.m_numberOfPartitions, input.m_skeleton, output.m_partitionIndicesOut);

    output.m_numTransformTracksOut = 0;
    int numTotal = 0;
    for (int pose = 0; pose < input.m_numberOfPoses; pose++) {
        for (short track = 0; track < input.m_numberOfTransformTracks; track++) {
            for (short p = 0; p < input.m_numberOfPartitions; p++) {
                short partIdx = output.m_partitionIndicesOut[p];
                if (partIdx < 0 || partIdx >= input.m_skeleton->m_numPartitions) {
                    return;
                }
                const hkaPartition& part = input.m_skeleton->m_partitions[partIdx];
                const int t = track;
                const int first = part.m_startBoneIndex;
                const int last = part.m_startBoneIndex + part.m_numBones;
                if ((first <= t) & (t < last)) {
                    output.m_transformsOut[numTotal] = input.m_animationData[pose * input.m_numberOfTransformTracks + t];
                    numTotal++;
                    if (pose == 0) {
                        output.m_numTransformTracksOut++;
                    }
                }
            }
        }
    }
    output.m_numTotalTranformsOut = numTotal;
}
}   // namespace ns_hkaPartitionedAnimationUtility_createPartitionedAnimation

// @f4 0x1419894a0
namespace ns_hkaPartitionedAnimationUtility_setPartitionPoseToReference {
// src: PC_PDB_2019 0x1419894a0
// Havok/Animation/Animation/Animation/Util/hkaPartitionedAnimationUtility.cpp: fills the output pose with the
// skeleton's reference pose for each listed partition, packing the partitions one after another.

// src: PC_PDB_2019 (hkQsTransformf)
class hkQsTransformf
{
public:
    __m128 m_translation;   // 00
    __m128 m_rotation;      // 10
    __m128 m_scale;         // 20
};

// src: Havok (hkString::memCpy16)
class hkString
{
public:
    static void memCpy16(void* dst, const void* src, int numQuads)
    {
        const __m128* srcQuad = (const __m128*)src;
        __m128* dstQuad = (__m128*)dst;
        while (numQuads--)
        {
            *dstQuad++ = *srcQuad++;
        }
    }
};

// src: PC_PDB_2019 (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkaSkeleton)
class hkaSkeleton
{
public:
    // src: PC_PDB_2019 (hkaSkeleton::Partition)
    struct Partition
    {
        const char* m_name;         // 00 hkStringPtr
        short m_startBoneIndex;     // 08
        short m_numBones;           // 0a
    };

    void* m_vtable;                             // 00 hkReferencedObject
    int m_memSizeAndRefCount;                   // 08
    const char* m_name;                         // 10 hkStringPtr
    hkArray<short> m_parentIndices;             // 18
    hkArray<void*> m_bones;                     // 28 hkArray<hkaBone>
    hkArray<hkQsTransformf> m_referencePose;    // 38
    hkArray<float> m_referenceFloats;           // 48
    hkArray<const char*> m_floatSlots;          // 58 hkArray<hkStringPtr>
    hkArray<void*> m_localFrames;               // 68 hkArray<LocalFrameOnBone>
    hkArray<Partition> m_partitions;            // 78
};

// src: PC_PDB_2019 (hkaPartitionedAnimationUtility)
class hkaPartitionedAnimationUtility
{
public:
    static void setPartitionPoseToReference(const hkaSkeleton* skeleton, const short* partitionIndices, int numPartitionIndices, hkQsTransformf* transformsOut);
};

void hkaPartitionedAnimationUtility::setPartitionPoseToReference(const hkaSkeleton* skeleton, const short* partitionIndices, int numPartitionIndices, hkQsTransformf* transformsOut)
{
    int boneIndex = 0;
    for (int i = 0; i < numPartitionIndices; ++i)
    {
        const hkaSkeleton::Partition& partition = skeleton->m_partitions[partitionIndices[i]];
        hkString::memCpy16(transformsOut + boneIndex, &skeleton->m_referencePose[partition.m_startBoneIndex], partition.m_numBones * (sizeof(hkQsTransformf) / 16));
        boneIndex += partition.m_numBones;
    }
}
}   // namespace ns_hkaPartitionedAnimationUtility_setPartitionPoseToReference

// @f4 0x141989550
namespace ns_hkaPartitionedAnimationUtility_getNumberOfBonesInPartitions {
// src: PDB 1.10.155

// One 16-byte entry of a bone partition table.
struct hkaPartition
{
    uint8_t unk00[0x0a];
    int16_t numBones;
    uint8_t unk0c[0x04];
};

class hkaPartitionedAnimationUtility
{
public:
    hkaPartition* partitions;
    int32_t numPartitions;

    int16_t getNumberOfBonesInPartitions() const;
};

// src: PDB 1.10.155
int16_t hkaPartitionedAnimationUtility::getNumberOfBonesInPartitions() const
{
    int16_t numBones = 0;

    for (int32_t i = 0; i < numPartitions; ++i)
    {
        numBones = static_cast<int16_t>(numBones + partitions[i].numBones);
    }

    return numBones;
}
}   // namespace ns_hkaPartitionedAnimationUtility_getNumberOfBonesInPartitions

// @f4 0x141989580
namespace ns_hkaPartitionedAnimationUtility_getNumMappedPartitionBones {
struct Partition {
    char unk00[0xa];
    short m_numBones;  // 0a
    char unk0c[4];
};

struct Skeleton {
    char unk00[0x78];
    Partition* m_partitions;  // 78 (an hkArray)
};

// src: PC_PDB_2019 0x141989580 (hkaPartitionedAnimationUtility::getNumMappedPartitionBones)
// The total bone count of the skeleton B partitions that the given skeleton A partitions map to.
short hkaPartitionedAnimationUtility_getNumMappedPartitionBones(const short* aToBPartitionMap, const short* partitionIndicesSkeletonA, int numPartitionIndicesSkeletonA, const Skeleton* skelB)
{
    short numBones = 0;
    for (int i = 0; i < numPartitionIndicesSkeletonA; i++) {
        numBones += skelB->m_partitions[aToBPartitionMap[partitionIndicesSkeletonA[i]]].m_numBones;
    }
    return numBones;
}
}   // namespace ns_hkaPartitionedAnimationUtility_getNumMappedPartitionBones

// @f4 0x1419895e0
namespace ns_hkaPartitionedAnimationUtility_getMappedPartitionIndices {
void hkAlgorithm_insertionSort_short(short*, int);

class hkaSkeleton
{
public:
    uint8_t pad0[0x88];
};

// src: PC_PDB_2019 0x1419895e0
void hkaPartitionedAnimationUtility_getMappedPartitionIndices(short const* aToBPartitionMap, short const* partitionIndicesSkeletonA, int numPartitionIndicesSkeletonA, hkaSkeleton const* skelB, short* partitionIndicesBOut)
{
    __int64 count = numPartitionIndicesSkeletonA;
    short const* source = partitionIndicesSkeletonA;
    if (numPartitionIndicesSkeletonA > 0)
    {
        unsigned __int64 offset = 0;
        do
        {
            short index = *(short const*)((uint8_t*)source + offset);
            *(short*)((uint8_t*)partitionIndicesBOut + offset) = aToBPartitionMap[index];
            offset += 2;
        } while (--count != 0);
    }
    hkAlgorithm_insertionSort_short(partitionIndicesBOut, numPartitionIndicesSkeletonA);
}
}   // namespace ns_hkaPartitionedAnimationUtility_getMappedPartitionIndices

// @f4 0x141989700
namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose_hkArray_hkContainerHeapAllocator_short {
struct Source {
    void* data;
    uint32_t count;
};

void hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose(void* target, void* data, uint32_t count, void* arg4, uint32_t arg5, void* arg6);

void hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose_hkArray(void** targetPtr, Source* source, void* arg3, uint32_t arg4, void* arg5)
{
    void* target = *targetPtr;
    hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose(target, source->data, source->count, arg3, arg4, arg5);
}
}   // namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose_hkArray_hkContainerHeapAllocator_short

// @f4 0x141989730
namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose_short {
typedef int16_t hkInt16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

struct hkUint128
{
    hkUint128& operator=(const hkUint128& o)
    {
        m_quad = o.m_quad;
        return *this;
    }

    __m128 m_quad;
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memCpy16(void* dst, const void* src, int numQuads)
    {
        const hkUint128* __restrict src128 = reinterpret_cast<const hkUint128*>(src);
        hkUint128* __restrict dst128 = reinterpret_cast<hkUint128*>(dst);
        while (numQuads--)
        {
            dst128[0] = src128[0];
            dst128++;
            src128++;
        }
    }
}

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

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;
    };
};

class hkaPartitionedAnimationUtility
{
public:
    static void mapPartitionPoseToFullPose(const hkaSkeleton::Partition* partitions, const hkInt16* partitionIndices, int numPartitionIndices, const hkQsTransformf* transformsIn, int numTransformsIn, hkQsTransformf* transformsOut);
};

// Copies the packed transforms of the listed partitions to their bones' places in the full pose.
// src: PC_PDB_2019 0x141989730
void hkaPartitionedAnimationUtility::mapPartitionPoseToFullPose(const hkaSkeleton::Partition* partitions, const hkInt16* partitionIndices, int numPartitionIndices, const hkQsTransformf* transformsIn, int numTransformsIn, hkQsTransformf* transformsOut)
{
    int numCopied = 0;
    for (int i = 0; i < numPartitionIndices; i++)
    {
        const hkaSkeleton::Partition& partition = partitions[partitionIndices[i]];
        hkString::memCpy16(transformsOut + partition.m_startBoneIndex, transformsIn + numCopied,
                           partition.m_numBones * (sizeof(hkQsTransformf) / 16));
        numCopied += partition.m_numBones;
    }
}
}   // namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose_short

// @f4 0x1419897e0
namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose_hkArray {
typedef int16_t hkInt16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

struct hkUint128
{
    hkUint128& operator=(const hkUint128& o)
    {
        m_quad = o.m_quad;
        return *this;
    }

    __m128 m_quad;
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memCpy16(void* dst, const void* src, int numQuads)
    {
        const hkUint128* __restrict src128 = reinterpret_cast<const hkUint128*>(src);
        hkUint128* __restrict dst128 = reinterpret_cast<hkUint128*>(dst);
        while (numQuads--)
        {
            dst128[0] = src128[0];
            dst128++;
            src128++;
        }
    }
}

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

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;
    };
};

class hkaPartitionedAnimationUtility
{
public:
    static void mapPartitionPoseToFullPose(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& animPartitions, const hkQsTransformf* transformsIn, int numTransformsIn, hkQsTransformf* transformsOut);
};

// Copies the packed per-partition transforms to their bones' places in the full pose.
// src: PC_PDB_2019 0x1419897e0
void hkaPartitionedAnimationUtility::mapPartitionPoseToFullPose(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& animPartitions, const hkQsTransformf* transformsIn, int numTransformsIn, hkQsTransformf* transformsOut)
{
    int numCopied = 0;
    for (int i = 0; i < animPartitions.getSize(); i++)
    {
        const hkaSkeleton::Partition& partition = animPartitions[i];
        hkString::memCpy16(transformsOut + partition.m_startBoneIndex, transformsIn + numCopied,
                           partition.m_numBones * (sizeof(hkQsTransformf) / 16));
        numCopied += partition.m_numBones;
    }
}
}   // namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPose_hkArray

// @f4 0x141989880
namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_hkArray_hkContainerHeapAllocator_short {
struct Object {
    void* first;
    uint32_t second;
};

void hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights(void* a, void* b, uint32_t c, void* d, void* e, uint32_t f, void* g, void* h);

void hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_hkArray(void** handle, Object* pair, void* r8, void* r9,
                   uint32_t stack70, void* stack78, void* stack80)
{
    hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights(*handle, pair->first, pair->second, r8, r9, stack70, stack78, stack80);
}
}   // namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_hkArray_hkContainerHeapAllocator_short

// @f4 0x1419898d0
namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_short_uchar {
// The byte-copy wrapper forwards to memcpy with a 32-bit byte count.
extern void hkString_memCpy(void* destination, const void* source, int numBytes);

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };
};

class hkaPartitionedAnimationUtility
{
public:
    static void mapPartitionPoseToFullPoseWithWeights(const hkaSkeleton::Partition* partitions,
                                                      const short* partitionIndices, int numPartitionIndices,
                                                      const hkQsTransformf* transformsIn, const unsigned char* weightsIn,
                                                      int numTransformsIn, hkQsTransformf* transformsOut,
                                                      unsigned char* weightsOut);
};

// src: PC_PDB_2019 0x1419898d0
void hkaPartitionedAnimationUtility::mapPartitionPoseToFullPoseWithWeights(
    const hkaSkeleton::Partition* partitions, const short* partitionIndices, int numPartitionIndices,
    const hkQsTransformf* transformsIn, const unsigned char* weightsIn, int numTransformsIn,
    hkQsTransformf* transformsOut, unsigned char* weightsOut)
{
    int transformIndex = 0;
    for (int i = 0; i < numPartitionIndices; ++i) {
        const hkaSkeleton::Partition& partition = partitions[partitionIndices[i]];
        hkString::memCpy16(transformsOut + partition.m_startBoneIndex, transformsIn + transformIndex,
                           static_cast<int>(partition.m_numBones * (sizeof(hkQsTransformf) / sizeof(hkQuadFloat32))));
        hkString_memCpy(weightsOut + partition.m_startBoneIndex, weightsIn + transformIndex, partition.m_numBones);
        transformIndex += partition.m_numBones;
    }
}
}   // namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_short_uchar

// @f4 0x1419899e0
namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_float {
class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };
};

class hkaPartitionedAnimationUtility
{
public:
    static void mapPartitionPoseToFullPoseWithWeights(const hkaSkeleton::Partition* partitions,
                                                      const short* partitionIndices, int numPartitionIndices,
                                                      const hkQsTransformf* transformsIn, const float* weightsIn,
                                                      int numTransformsIn, hkQsTransformf* transformsOut,
                                                      float* weightsOut);
};

// src: PC_PDB_2019 0x1419899e0
void hkaPartitionedAnimationUtility::mapPartitionPoseToFullPoseWithWeights(
    const hkaSkeleton::Partition* partitions, const short* partitionIndices, int numPartitionIndices,
    const hkQsTransformf* transformsIn, const float* weightsIn, int numTransformsIn, hkQsTransformf* transformsOut,
    float* weightsOut)
{
    int transformIndex = 0;
    for (int i = 0; i < numPartitionIndices; ++i) {
        const hkaSkeleton::Partition& partition = partitions[partitionIndices[i]];
        hkString::memCpy16(transformsOut + partition.m_startBoneIndex, transformsIn + transformIndex,
                           static_cast<int>(partition.m_numBones * (sizeof(hkQsTransformf) / sizeof(hkQuadFloat32))));
        const hkLong numWeights = partition.m_numBones;
        const hkUint32* sourceWeights = reinterpret_cast<const hkUint32*>(weightsIn + transformIndex);
        hkUint32* destinationWeights = reinterpret_cast<hkUint32*>(weightsOut + partition.m_startBoneIndex);
        if (static_cast<int>(numWeights) > 0) {
            hkLong remaining = static_cast<hkUint32>(numWeights);
            do {
                *destinationWeights++ = *sourceWeights++;
            } while (--remaining);
        }
        transformIndex += partition.m_numBones;
    }
}
}   // namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_float

// @f4 0x141989af0
namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_hkArray_hkContainerHeapAllocator_uchar {
typedef int16_t hkInt16;

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T>
class hkArrayBase
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
};

struct hkUint128
{
    hkUint128& operator=(const hkUint128& o)
    {
        m_quad = o.m_quad;
        return *this;
    }

    __m128 m_quad;
};

namespace hkString
{
    // hkString::memCpy (the symbol map names this address memSet)
    void hkString_memCpy(void* dst, const void* src, int n);

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memCpy16(void* dst, const void* src, int numQuads)
    {
        const hkUint128* __restrict src128 = reinterpret_cast<const hkUint128*>(src);
        hkUint128* __restrict dst128 = reinterpret_cast<hkUint128*>(dst);
        while (numQuads--)
        {
            dst128[0] = src128[0];
            dst128++;
            src128++;
        }
    }
}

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

class hkQsTransformf
{
public:
    hkVector4f m_translation;
    hkQuaternionf m_rotation;
    hkVector4f m_scale;
};

class hkaSkeleton
{
public:
    struct Partition
    {
        hkStringPtr m_name;
        hkInt16 m_startBoneIndex;
        hkInt16 m_numBones;
    };
};

class hkaPartitionedAnimationUtility
{
public:
    static void mapPartitionPoseToFullPoseWithWeights(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& animPartitions, const hkQsTransformf* transformsIn, const unsigned char* weightsIn, int numTransformsIn, hkQsTransformf* transformsOut, unsigned char* weightsOut);
};

// Copies the packed per-partition transforms and bone weights to their bones' places in the full pose.
// src: PC_PDB_2019 0x141989af0
void hkaPartitionedAnimationUtility::mapPartitionPoseToFullPoseWithWeights(const hkArray<hkaSkeleton::Partition, hkContainerHeapAllocator>& animPartitions, const hkQsTransformf* transformsIn, const unsigned char* weightsIn, int numTransformsIn, hkQsTransformf* transformsOut, unsigned char* weightsOut)
{
    int numCopied = 0;
    for (int i = 0; i < animPartitions.getSize(); i++)
    {
        const hkaSkeleton::Partition& partition = animPartitions[i];
        hkString::memCpy16(transformsOut + partition.m_startBoneIndex, transformsIn + numCopied,
                           partition.m_numBones * (sizeof(hkQsTransformf) / 16));
        hkString::hkString_memCpy(weightsOut + partition.m_startBoneIndex, weightsIn + numCopied, partition.m_numBones);
        numCopied += partition.m_numBones;
    }
}
}   // namespace ns_hkaPartitionedAnimationUtility_mapPartitionPoseToFullPoseWithWeights_hkArray_hkContainerHeapAllocator_uchar

// @f4 0x141989be0
namespace ns_hkaPartitionedAnimationUtility_hasValidPartitions {
struct ShortArrayOwner
{
    char unk00[0x40];
    int16_t* items;
    int32_t count;
};

struct LimitOwner
{
    char unk00[0x80];
    int limit;
};

bool hkaPartitionedAnimationUtility_hasValidPartitions(ShortArrayOwner* owner, LimitOwner* limitOwner)
{
    int64_t count = owner->count;
    int limit = limitOwner->limit;
    int64_t index = 0;

    if (count <= 0)
        return true;

    int16_t* item = owner->items;
    do {
        int16_t value = *item;
        if (value < 0)
            return false;
        if ((int)value >= limit)
            return false;
        ++index;
        ++item;
    } while (index < count);

    return true;
}
}   // namespace ns_hkaPartitionedAnimationUtility_hasValidPartitions

// @f4 0x141989f10
namespace ns_hkArrayUtil_construct_hkStringPtr {
extern void hkStringPtr_ctor(uint64_t);

void hkArrayUtil_construct_hkStringPtr(int64_t argument1,uint32_t argument2)
{
  uint64_t value1;

  if (0 < (int)argument2) {
    value1 = (uint64_t)argument2;
    do {
      if (argument1 != 0) {
        hkStringPtr_ctor((uint64_t)(argument1));
      }
      argument1 = argument1 + 8;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_construct_hkStringPtr

// @f4 0x141989f50
namespace ns_hkAllocateStack_hkStringPtr {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141989f50)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkStringPtr(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkStringPtr

// @f4 0x141989fa0
namespace ns_hkDeallocateStack_hkStringPtr {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141989fa0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc* self, void* ptr, int size);

void hkDeallocateStack_hkStringPtr(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkStringPtr

// @f4 0x14198a010
namespace ns_hkAlgorithm_insertionSort_short {
void hkAlgorithm_insertionSort_short(int64_t argument1,int argument2)
{
  short value1;
  short value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int value6;

  value6 = 0;
  value4 = 0;
  if (0 < argument2) {
    do {
      value1 = *(short *)(argument1 + value4 * 2);
      value5 = value6;
      for (value3 = value4;
          (0 < value5 && (value2 = *(short *)(argument1 + -2 + value3 * 2), value1 < value2));
          value3 = value3 + -1) {
        value5 = value5 + -1;
        *(short *)(argument1 + value3 * 2) = value2;
      }
      value6 = value6 + 1;
      value4 = value4 + 1;
      *(short *)(argument1 + value3 * 2) = value1;
    } while (value6 < argument2);
  }
  return;
}
}   // namespace ns_hkAlgorithm_insertionSort_short

// @f4 0x14198a080
namespace ns_hkAlgorithm_insertionSort_short_hkAlgorithm_less_short {
void hkAlgorithm_insertionSort_short_hkAlgorithm_less_short(int64_t argument1,int argument2)
{
  short value1;
  short value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int value6;

  value6 = 0;
  value4 = 0;
  if (0 < argument2) {
    do {
      value1 = *(short *)(argument1 + value4 * 2);
      value5 = value6;
      for (value3 = value4;
          (0 < value5 && (value2 = *(short *)(argument1 + -2 + value3 * 2), value1 < value2));
          value3 = value3 + -1) {
        value5 = value5 + -1;
        *(short *)(argument1 + value3 * 2) = value2;
      }
      value6 = value6 + 1;
      value4 = value4 + 1;
      *(short *)(argument1 + value3 * 2) = value1;
    } while (value6 < argument2);
  }
  return;
}
}   // namespace ns_hkAlgorithm_insertionSort_short_hkAlgorithm_less_short

// @f4 0x14198a350
namespace ns_hkaSkeleton_getPartitionIndexFromName {
typedef int16_t hkInt16;

namespace hkString
{
    int strCmp(const char* string1, const char* string2);
}

class hkStringPtr
{
public:
    enum { OWNED_FLAG = 0x1 };

    const char* cString() const
    {
        return reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(m_stringAndFlag) & ~uintptr_t(OWNED_FLAG));
    }

    operator const char*() const { return cString(); }

    const char* m_stringAndFlag;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    uint32_t m_memSizeAndRefCount;
};

struct hkaBone;
struct hkQsTransformf;

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;

    struct Partition
    {
        hkStringPtr m_name;
        hkInt16     m_startBoneIndex;
        hkInt16     m_numBones;
    };

    hkInt16 getPartitionIndexFromName(const char* partitionName) const;

    hkStringPtr                                         m_name;
    hkArray<hkInt16, hkContainerHeapAllocator>          m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator>          m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator>   m_referencePose;
    hkArray<float, hkContainerHeapAllocator>            m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator>      m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator>        m_partitions;
};

// src: PC_PDB_2019 0x14198a350
hkInt16 hkaSkeleton::getPartitionIndexFromName(const char* partitionName) const
{
    const int numPartitions = m_partitions.getSize();
    for (hkInt16 i = 0; i < numPartitions; i++)
    {
        if (hkString::strCmp(partitionName, m_partitions[i].m_name) == 0)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkaSkeleton_getPartitionIndexFromName
