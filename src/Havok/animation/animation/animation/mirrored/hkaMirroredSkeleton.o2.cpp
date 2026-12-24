// Functions of Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141987280
namespace ns_hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQuaternionf_float_hkaPose {
void* hkaPose_getSyncedPoseModelSpace(void* arg);
void hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQuaternionf_float_hkQsTransformf(void* self, void* a, float b, void* c);

void hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQuaternionf_float_hkaPose(void* self, void* a, float b, void* c)
{
    void* result = hkaPose_getSyncedPoseModelSpace(c);
    hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQuaternionf_float_hkQsTransformf(self, a, b, *(void**)result);
}
}   // namespace ns_hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQuaternionf_float_hkaPose

// @f4 0x1419875e0
namespace ns_hkaMirroredSkeleton_getBoneInvariant {
struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* entries;
};

void* hkaMirroredSkeleton_getBoneInvariant(const Table* table, int index)
{
    return (uint8_t*)table->entries + (int64_t)(index + 1) * 16;
}
}   // namespace ns_hkaMirroredSkeleton_getBoneInvariant

// @f4 0x141987600
namespace ns_hkaMirroredSkeleton_setBoneInvariant {
// addr: 0x141987600
// src: reasoned name

struct hkQuaternionf
{
    __m128 m_quad;
};

struct hkaMirroredSkeleton
{
    char m_padding[0x38];
    __m128* m_boneInvariants;
};

void hkaMirroredSkeleton_setBoneInvariant(hkaMirroredSkeleton* self, int bone, const hkQuaternionf* axis)
{
    self->m_boneInvariants[bone + 1] = axis->m_quad;
}
}   // namespace ns_hkaMirroredSkeleton_setBoneInvariant

// @f4 0x141987620
namespace ns_hkaMirroredSkeleton_setPartitionPairMap {
struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* target;
};

void hkString_memCpy(void* target, int index, int count);

void hkaMirroredSkeleton_setPartitionPairMap(Holder* holder, int index, int count)
{
    return hkString_memCpy(holder->target, index, count + count);
}
}   // namespace ns_hkaMirroredSkeleton_setPartitionPairMap

// @f4 0x141987640
namespace ns_hkaMirroredSkeleton_getPartitionPair {
// src: PC_PDB_2019 0x141987640
unsigned int hkaMirroredSkeleton_getPartitionPair(void* self, short index) {
    if (index < 0) return 0xFFFFFFFF; unsigned short* table = *(unsigned short**)((char*)self + 0x18); return table[index];
}
}   // namespace ns_hkaMirroredSkeleton_getPartitionPair

// @f4 0x141987660
namespace ns_hkaMirroredSkeleton_setBonePair {
void hkaMirroredSkeleton_setBonePair(int64_t argument1,short argument2,short argument3)
{
  *(short *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument2 * 2) = argument3;
  *(short *)(*(int64_t *)(argument1 + 0x10) + (int64_t)argument3 * 2) = argument2;
  return;
}
}   // namespace ns_hkaMirroredSkeleton_setBonePair

// @f4 0x141987690
namespace ns_hkaMirroredSkeleton_setBonePairMap {
struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    void* ptr;
};

void hkString_memCpy(void* ptr, int index, int count);

void hkaMirroredSkeleton_setBonePairMap(Holder* holder, int index, int count)
{
    hkString_memCpy(holder->ptr, index, count + count);
}
}   // namespace ns_hkaMirroredSkeleton_setBonePairMap

// @f4 0x1419876b0
namespace ns_hkaMirroredSkeleton_getBonePair {
// src: PC_PDB_2019 0x1419876b0
unsigned int hkaMirroredSkeleton_getBonePair(void* self, short index) {
    if (index < 0) return 0xFFFFFFFF;
    unsigned short* table = *(unsigned short**)((char*)self + 0x10);
    return table[index];
}
}   // namespace ns_hkaMirroredSkeleton_getBonePair

// @f4 0x1419876d0
namespace ns_hkaMirroredSkeleton_setAnnotationPair {
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t, uint64_t, uint64_t);

void hkaMirroredSkeleton_setAnnotationPair(int64_t argument1,int64_t argument2,int64_t argument3)
{
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)(argument1 + 0x40), (uint64_t)(*(uint64_t *)(argument2 + 8) & 0xfffffffffffffffe), (uint64_t)(*(uint64_t *)(argument3 + 8) & 0xfffffffffffffffe));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)(argument1 + 0x40), (uint64_t)(*(uint64_t *)(argument3 + 8) & 0xfffffffffffffffe), (uint64_t)(*(uint64_t *)(argument2 + 8) & 0xfffffffffffffffe));
  return;
}
}   // namespace ns_hkaMirroredSkeleton_setAnnotationPair

// @f4 0x141987730
namespace ns_hkaMirroredSkeleton_setAnnotationNamePair {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void*, void*, void*);

void hkaMirroredSkeleton_setAnnotationNamePair(Object* apArg1, void* apArg2, void* apArg3)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&apArg1->m40, apArg2, apArg3);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(&apArg1->m40, apArg3, apArg2);
}
}   // namespace ns_hkaMirroredSkeleton_setAnnotationNamePair

// @f4 0x141987780
namespace ns_hkaMirroredSkeleton_getAnnotationNamePair {
struct hkStringMapOperations;

template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    hkResult get(hkUlong key, hkUlong* value) const;

private:
    struct Pair;
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hkaSkeleton;

class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    const char* getAnnotationNamePair(const char* name) const;

private:
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;
    const short* m_boneParents;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_annotationPairMap;
};

// src: PC_PDB_2019 0x141987780
const char* hkaMirroredSkeleton::getAnnotationNamePair(const char* name) const
{
    hkUlong pairedName;
    if (m_annotationPairMap.get(reinterpret_cast<hkUlong>(name), &pairedName) == HK_SUCCESS)
        return reinterpret_cast<const char*>(pairedName);
    return name;
}
}   // namespace ns_hkaMirroredSkeleton_getAnnotationNamePair

// @f4 0x141987c30
namespace ns_hkaMirroredSkeleton_getDataChunks {
class hkaAnimation {
public:
    struct DataChunk {
        void set(const void* data, unsigned int size) {
            m_data = reinterpret_cast<const unsigned char*>(data);
            m_size = size;
        }
        template <typename T>
        void setArray(const T* data, int count) {
            m_data = reinterpret_cast<const unsigned char*>(data);
            m_size = static_cast<unsigned int>(count * sizeof(T));
        }

        const unsigned char* m_data;
        unsigned int m_size;
    };
};

struct hkQuaternionf {
    uint8_t pad[16];
};

class hkaMirroredSkeleton {
public:
    void getDataChunks(hkaAnimation::DataChunk* dataOut) const;

    uint8_t base_pad[16];
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const void* m_skeleton;
    const short* m_parentIndices;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    uint8_t m_annotationNameMap[24];
    const uint8_t (*m_partitions)[16];
    short m_numPartitions;
};

int hkaMirroredSkeleton_numBones(const hkaMirroredSkeleton* self);

// src: PC_PDB_2019 0x141987c30
void hkaMirroredSkeleton::getDataChunks(hkaAnimation::DataChunk* dataOut) const {
    dataOut[0].set(this, sizeof(*this));
    dataOut[1].set(m_parentIndices, hkaMirroredSkeleton_numBones(this) * sizeof(short));
    dataOut[2].setArray(m_boneInvariants, hkaMirroredSkeleton_numBones(this) + 1);
    dataOut[3].set(m_bonePairMap, hkaMirroredSkeleton_numBones(this) * sizeof(short));
    dataOut[4].set(m_partitions, m_numPartitions * 16);
}
}   // namespace ns_hkaMirroredSkeleton_getDataChunks
