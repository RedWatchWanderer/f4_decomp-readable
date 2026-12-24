// Functions of Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141986bf0
namespace ns_hkaMirroredSkeleton_ctor {
struct hkStringMapOperations {};

template <typename Ops, typename Alloc>
class hkCachedHashMap {
public:
    hkCachedHashMap(Ops ops) throw();
    char m_storage[24];
};

template <typename T>
struct hkaArrayView {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getSize() const { return m_size; }
    const T* begin() const { return m_data; }
};

class hkaSkeleton : public hkReferencedObject {
public:
    char m_name[8];
    hkaArrayView<short> m_parentIndices;
    hkaArrayView<char> m_bones;
    char m_pad[0x78 - 0x38 - 8 + 8];
    hkaArrayView<char> m_partitions;
};

class hkaMirroredSkeleton : public hkReferencedObject {
public:
    hkaMirroredSkeleton(const hkaSkeleton* skeleton) throw();

    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;
    const short* m_parentIndices;
    int m_numBones;
    hkQuaternionf* m_boneInvariants;
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_annotationNameMap;
    const void* m_partitions;
    short m_numPartitions;
};

extern const hkQuaternionf g_vectorfConstants_32_m128_f32_0;

template <typename T>
static __forceinline T* hkAllocateChunk(int numElements)
{
    return (T*)hkMemoryRouter::alignedAlloc(hkMemoryRouter::getInstance().heap(), numElements * (int)sizeof(T), 16);
}

// src: PC_PDB_2019 0x141986bf0
hkaMirroredSkeleton::hkaMirroredSkeleton(const hkaSkeleton* skeleton) throw()
    : m_skeleton(skeleton),
      m_parentIndices(skeleton->m_parentIndices.begin()),
      m_annotationNameMap(hkStringMapOperations())
{
    m_numPartitions = (short)(signed char)skeleton->m_partitions.getSize();
    m_partitions = skeleton->m_partitions.begin();
    m_partitionPairMap = hkAllocateChunk<short>(m_numPartitions);
    for (signed char p = 0; p < m_numPartitions; p++)
        m_partitionPairMap[p] = p;

    int numBones = skeleton->m_bones.getSize();
    m_numBones = numBones;
    m_bonePairMap = hkAllocateChunk<short>(numBones);
    m_boneInvariants = hkAllocateChunk<hkQuaternionf>(m_numBones + 1);
    for (short i = 0; i < m_numBones; i++) {
        m_bonePairMap[i] = i;
        m_boneInvariants[i] = g_vectorfConstants_32_m128_f32_0;
    }
    m_boneInvariants[m_numBones] = g_vectorfConstants_32_m128_f32_0;
}
}   // namespace ns_hkaMirroredSkeleton_ctor

// @f4 0x141986d50
namespace ns_hkaMirroredSkeleton_dtor {
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkaMirroredSkeleton_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(uint64_t);

void hkaMirroredSkeleton_dtor(uint64_t *argument1)
{
  uint64_t value1;
  int64_t value2;

  value1 = argument1[3];
  *argument1 = reinterpret_cast<uint64_t>(hkaMirroredSkeleton_vftable);
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  value1 = argument1[2];
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  value1 = argument1[7];
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(value1));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor((uint64_t)(argument1 + 8));
  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}
}   // namespace ns_hkaMirroredSkeleton_dtor

// @f4 0x141986e20
namespace ns_hkaMirroredSkeleton_mirrorExtractedMotion {
void hkaMirroredSkeleton_mirrorPairedBone(void*, void*, int, unsigned char);

void hkaMirroredSkeleton_mirrorExtractedMotion(void* apArg1, void* apArg2)
{
    hkaMirroredSkeleton_mirrorPairedBone(apArg1, apArg2, 0, 1);
}
}   // namespace ns_hkaMirroredSkeleton_mirrorExtractedMotion
