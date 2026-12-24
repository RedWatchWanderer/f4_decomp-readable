// Functions of Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>
#include <cstdint>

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

// @f4 0x141987280
namespace ns_hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkaPose {
void* hkaPose_getSyncedPoseModelSpace(void* arg);
void hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQsTransformf(void* self, void* a, float b, void* c);

void hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkaPose(void* self, void* a, float b, void* c)
{
    void* result = hkaPose_getSyncedPoseModelSpace(c);
    hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQsTransformf(self, a, b, *(void**)result);
}
}   // namespace ns_hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkaPose

// @f4 0x1419872d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQsTransformf {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

class hkaSkeleton;
class hkaMirroredSkeleton : public hkReferencedObject {
    short* m_bonePairMap;
    short* m_partitionPairMap;
    const hkaSkeleton* m_skeleton;

    void canonicalize(hkQuaternionf&, float, const hkQuaternionf[], int);
public:
    void setBoneInvariant(int, const hkQuaternionf&);
    short getBonePair(short) const;
    void setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf&, float, const hkQsTransformf*);
};
extern int hkaMirroredSkeleton_numBones(const hkaMirroredSkeleton*);

// src: PC_PDB_2019 0x1419872d0
void hkaMirroredSkeleton::setAllBoneInvariantsFromSymmetricPose(const hkQuaternionf& worldAxis, float tolerance,
        const hkQsTransformf* poseModelSpace) {
    setBoneInvariant(-1, worldAxis);
    const hkQuaternionf cardinals[] = {
        hkQuaternionf(1.0f, 0.0f, 0.0f, 0.0f),
        hkQuaternionf(0.0f, 1.0f, 0.0f, 0.0f),
        hkQuaternionf(0.0f, 0.0f, 1.0f, 0.0f),
        hkQuaternionf(0.0f, 0.0f, 0.0f, 1.0f),
        hkQuaternionf(0.707106769f, 0.707106769f, 0.0f, 0.0f),
        hkQuaternionf(0.707106769f, -0.707106769f, 0.0f, 0.0f),
        hkQuaternionf(0.0f, 0.707106769f, 0.707106769f, 0.0f),
        hkQuaternionf(0.0f, 0.707106769f, -0.707106769f, 0.0f),
        hkQuaternionf(0.0f, 0.0f, 0.707106769f, 0.707106769f),
        hkQuaternionf(0.0f, 0.0f, 0.707106769f, -0.707106769f),
        hkQuaternionf(0.707106769f, 0.0f, 0.707106769f, 0.0f),
        hkQuaternionf(0.707106769f, 0.0f, -0.707106769f, 0.0f),
        hkQuaternionf(0.0f, 0.707106769f, 0.0f, 0.707106769f),
        hkQuaternionf(0.0f, 0.707106769f, 0.0f, -0.707106769f),
        hkQuaternionf(0.707106769f, 0.0f, 0.0f, 0.707106769f),
        hkQuaternionf(0.707106769f, 0.0f, 0.0f, -0.707106769f),
        hkQuaternionf(0.5f, 0.5f, 0.5f, 0.5f),
        hkQuaternionf(0.5f, 0.5f, 0.5f, -0.5f),
        hkQuaternionf(0.5f, 0.5f, -0.5f, 0.5f),
        hkQuaternionf(0.5f, 0.5f, -0.5f, -0.5f),
        hkQuaternionf(0.5f, -0.5f, 0.5f, 0.5f),
        hkQuaternionf(0.5f, -0.5f, 0.5f, -0.5f),
        hkQuaternionf(0.5f, -0.5f, -0.5f, 0.5f),
        hkQuaternionf(0.5f, -0.5f, -0.5f, -0.5f)
    };
    for (int i = 0; i < hkaMirroredSkeleton_numBones(this); ++i) {
        hkQuaternionf relative, axis;
        relative.setInverseMul(poseModelSpace[i].m_rotation, worldAxis);
        axis.setMul(relative, poseModelSpace[getBonePair((short)i)].m_rotation);
        axis.normalize();
        canonicalize(axis, tolerance, cardinals, 24);
        setBoneInvariant(i, axis);
    }
}
}   // namespace ns_hkaMirroredSkeleton_setAllBoneInvariantsFromSymmetricPose_hkQsTransformf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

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

// @f4 0x1419877f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaMirroredSkeleton_computeBonePairingFromNames {
// src: layouts from PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout; function body rebuilt from the listing and PDB line map (hkaMirroredSkeleton.cpp lines 265-310)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

template<class T0, class T1> class hkStringMap;
template<class T0, class T1> class hkCachedHashMap;
class hkLocalFrame;
struct hkStringMapOperations;
class hkaBone;
class hkaMirroredSkeleton;
class hkaSkeleton;
struct hkStringMapOperations
{
};
template<> class hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
{
public:
    struct Elem;
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>::Elem* m_elem;   // 0x0
    int m_numElems;   // 0x8
    int m_hashMod;   // 0xc
    hkStringMapOperations m_ops;   // 0x10
};
template<> class hkStringMap<char const *,hkContainerHeapAllocator>
{
public:
    hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator> m_map;   // 0x0
};
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkaSkeleton();   // slot 0 (+0x0)
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
class hkaMirroredSkeleton : public hkReferencedObject
{
public:
    // virtual functions in vftable order (the overrides and new slots of this class)
    virtual ~hkaMirroredSkeleton();   // slot 0 (+0x0)
    static void computeBonePairingFromNames(hkArrayBase<hkStringPtr> const & ltag, hkArrayBase<hkStringPtr> const & rtag, hkaSkeleton const * skeleton, short * bonePairMap) throw();   // the target
    short* m_bonePairMap;   // 0x10
    short* m_partitionPairMap;   // 0x18
    const hkaSkeleton* m_skeleton;   // 0x20
    const short* m_parentIndices;   // 0x28
    int m_numBones;   // 0x30
    hkQuaternionf* m_boneInvariants;   // 0x38
    hkStringMap<char const *,hkContainerHeapAllocator> m_annotationNameMap;   // 0x40
    const hkaSkeleton::Partition* m_partitions;   // 0x58
    short m_numPartitions;   // 0x60
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};
extern "C" int hkStringBuf_compareTo(const hkStringBuf* self, char const * other);   // hkStringBuf::compareToIgnoreCase (its decorated name ?compareToIgnoreCase@hkStringBuf@@QEBAHPEBD@Z is not in the checker's symbol map, so the call binds by address)

typedef hkStringMap<char const *,hkContainerHeapAllocator> hkl_t5;


// src: rebuilt from the listing and PDB layouts (hkaMirroredSkeleton.cpp)
void hkaMirroredSkeleton::computeBonePairingFromNames(const hkArrayBase<hkStringPtr>& ltag, const hkArrayBase<hkStringPtr>& rtag, const hkaSkeleton* skeleton, short* bonePairMap) throw()
{
    const int numBones = skeleton->m_bones.getSize();
    for (short i = 0; i < numBones; i++)
    {
        short paired = i;
        for (int t = 0; t < ltag.getSize(); t++)
        {
            hkStringBuf name((const char*)skeleton->m_bones[i].m_name);
            const char unique[2] = { (char)0xff, 0 };
            name.replace(ltag[t], unique, hkStringBuf::REPLACE_ALL);
            name.replace(rtag[t], ltag[t], hkStringBuf::REPLACE_ALL);
            name.replace(unique, rtag[t], hkStringBuf::REPLACE_ALL);
            for (short j = 0; j < numBones; j++)
            {
                if (j != i && hkStringBuf_compareTo(&name, skeleton->m_bones[j].m_name) == 0) { paired = j; break; }
            }
            if (paired != i) break;
        }
        bonePairMap[i] = paired;
    }
}
}   // namespace ns_hkaMirroredSkeleton_computeBonePairingFromNames
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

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

// @f4 0x141987cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaMirroredSkeleton_mirrorBonesNormal {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 (class name and members)
class hkaMirroredSkeleton : public hkReferencedObject {
private:
    static void inplaceSwap(hkQsTransformf* qInOut, const hkInt16* bonePairMap, int numBones);
    static void mirrorBonesNormal(
        hkQsTransformf* qInOut,
        const hkInt16* parentIndices,
        const hkQuaternionf* qInvariants,
        const hkInt16* bonePairMap,
        int numBones);
};

// src: PC_PDB_2019 0x141987cc0
void hkaMirroredSkeleton::mirrorBonesNormal(
    hkQsTransformf* qInOut,
    const hkInt16* parentIndices,
    const hkQuaternionf* qInvariants,
    const hkInt16* bonePairMap,
    int numBones)
{
    if (numBones > 0) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(numBones); ++i, ++parentIndices) {
            int p = *parentIndices;
            hkQuaternionf qTmp;
            qTmp.setMulInverse(qInOut[i].m_rotation, qInvariants[i + 1]);
            qInOut[i].m_rotation.setMul(qInvariants[p + 1], qTmp);

            hkVector4f t = qInOut[i].m_translation;
            t._setRotatedDir(qInvariants[p + 1], t);
            qInOut[i].m_translation.setNeg<4>(t);
        }
    }
    inplaceSwap(qInOut, bonePairMap, numBones);
}
}   // namespace ns_hkaMirroredSkeleton_mirrorBonesNormal
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141987ea0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaMirroredSkeleton_mirrorBonesAdditive {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 (class name and members)
class hkaMirroredSkeleton : public hkReferencedObject {
private:
    static void inplaceSwap(hkQsTransformf* qInOut, const hkInt16* bonePairMap, int numBones);
    static void mirrorBonesAdditive(
        hkQsTransformf* qInOut,
        const hkInt16* parentIndices,
        const hkQuaternionf* qInvariants,
        const hkInt16* bonePairMap,
        int numBones);
};

// src: PC_PDB_2019 0x141987ea0
void hkaMirroredSkeleton::mirrorBonesAdditive(
    hkQsTransformf* qInOut,
    const hkInt16* parentIndices,
    const hkQuaternionf* qInvariants,
    const hkInt16* bonePairMap,
    int numBones)
{
    if (numBones > 0) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(numBones); ++i, ++parentIndices) {
            int p = *parentIndices;
            hkQuaternionf qTmp;
            qTmp.setMulInverse(qInOut[i].m_rotation, qInvariants[p + 1]);
            qInOut[i].m_rotation.setMul(qInvariants[p + 1], qTmp);

            hkVector4f t = qInOut[i].m_translation;
            t._setRotatedDir(qInvariants[p + 1], t);
            qInOut[i].m_translation.setNeg<4>(t);
        }
    }
    inplaceSwap(qInOut, bonePairMap, numBones);
}
}   // namespace ns_hkaMirroredSkeleton_mirrorBonesAdditive
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141988090
namespace ns_hkaMirroredSkeleton_getBoneParent {
// src: PC_PDB_2019 0x141988090

// A mirrored skeleton: the parent index of every bone is one table lookup.
class hkaMirroredSkeleton
{
public:
    uint8_t m_reserved[0x28];

private:
    const short* m_parentIndices;

    int getBoneParent(int bone) const;
};

// src: PC_PDB_2019 0x141988090
int hkaMirroredSkeleton::getBoneParent(int bone) const
{
    return m_parentIndices[bone];
}
}   // namespace ns_hkaMirroredSkeleton_getBoneParent

// @f4 0x1419880b0
namespace ns_hkaMirroredSkeleton_canonicalize {
// Havok's g_vectorfConstants[HK_QUADREAL_1] (the table itself is not in the shared symbol map).
extern const hkQuadFloat32 g_vectorfConstants_3_m128_f32_0;

// src: PC_PDB_2019 (class name and member)
class hkaMirroredSkeleton : public hkReferencedObject {
private:
    void canonicalize(hkQuaternionf& qInOut, float tolerance, const hkQuaternionf* const cardinals, int n);
};

// src: PC_PDB_2019 0x1419880b0
void hkaMirroredSkeleton::canonicalize(hkQuaternionf& qInOut, float tolerance, const hkQuaternionf* const cardinals, int n)
{
    hkSimdFloat32 tol;
    tol.setFromFloat(tolerance);
    for (int i = 0; i < n; i++) {
        hkSimdFloat32 dot;
        dot.setAbs(cardinals[i].m_vec.dot<4>(qInOut.m_vec));
        if (dot.isGreaterEqual(hkSimdFloat32::convert(g_vectorfConstants_3_m128_f32_0) - tol)) {
            qInOut = cardinals[i];
            return;
        }
    }
}
}   // namespace ns_hkaMirroredSkeleton_canonicalize

// @f4 0x141988130
namespace ns_hkaMirroredSkeleton_inplaceSwap {
struct hkQsTransformf
{
    __m128 m10;
    __m128 m0;
    __m128 m20;
    hkQsTransformf& operator=(const hkQsTransformf& rhs_) { m10 = rhs_.m10; m0 = rhs_.m0; m20 = rhs_.m20; return *this; }
};

void hkaMirroredSkeleton_inplaceSwap(hkQsTransformf* qInOut, const short* bonePairMap, int numBones)
{
    if (numBones > 0)
    {
        int i = 0;
        do
        {
            int j = bonePairMap[i];
            if (j >= 0 && j < i)
            {
                hkQsTransformf tmp = qInOut[i];
                qInOut[i] = qInOut[j];
                qInOut[j] = tmp;
            }
            ++i;
        } while (i < numBones);
    }
}
}   // namespace ns_hkaMirroredSkeleton_inplaceSwap

// @f4 0x1419881d0
namespace ns_hkaMirroredSkeleton_numBones {
// src: PC_PDB_2019 0x1419881d0
struct hkaMirroredSkeleton_numBones
{
    uint8_t pad0[0x30];   // 0x00
    int value;                // 0x30
    int get() const;
};

int hkaMirroredSkeleton_numBones::get() const
{
    return value;
}
}   // namespace ns_hkaMirroredSkeleton_numBones

// @f4 0x1419881e0
namespace ns_hkaAnimation_DataChunk_getPtr_hkaMirroredSkeleton {
// src: PC_PDB_2019 0x1419881e0  hkaMirroredSkeleton const* hkaAnimation::DataChunk::getPtr<hkaMirroredSkeleton>() const
struct hkaAnimation_DataChunk_getPtr_hkaMirroredSkeleton
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkaAnimation_DataChunk_getPtr_hkaMirroredSkeleton::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkaAnimation_DataChunk_getPtr_hkaMirroredSkeleton

// @f4 0x1419881f0
namespace ns_hkAlignedAllocate_short {
extern DWORD hkMemoryRouter_s_memoryRouter;

void hkMemoryRouter_alignedAlloc(void* target, int index, int value);

void hkAlignedAllocate_short(int value, int index)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedAlloc(*(void**)((char*)tls + 0x58), index * 2, value);
}
}   // namespace ns_hkAlignedAllocate_short

// @f4 0x141988230
namespace ns_hkAlignedAllocate_hkQuaternionf {
// hkAlignedAllocate_hkQuaternionf: hkAlignedAllocate<hkQuaternionf> — allocate storage for an array of quaternions.
extern "C"
{
    extern int hkMemoryRouter_s_memoryRouter;
    void* hkMemoryRouter_alignedAlloc(void* router, int size, int alignment);
}
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int index);

void* hkAlignedAllocate_hkQuaternionf(int alignment, int numberOfObjects, int cl)
{
    int index = hkMemoryRouter_s_memoryRouter;
    void* tls = TlsGetValue(index);
    void* router = *((void**)tls + 11);
    int size = numberOfObjects * 16;
    return hkMemoryRouter_alignedAlloc(router, size, alignment);
}
}   // namespace ns_hkAlignedAllocate_hkQuaternionf

// @f4 0x141988270
namespace ns_hkAlignedDeallocate_short {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_short(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkAlignedDeallocate_short

// @f4 0x1419882a0
namespace ns_hkAlignedDeallocate_hkQuaternionf {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_hkQuaternionf(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkAlignedDeallocate_hkQuaternionf

// @f4 0x141988340
namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkaMirroredSkeleton {
// src: PC_PDB_2019 0x141988340
// hkStringMap<char const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<char const*, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_ctor_hkaMirroredSkeleton

// @f4 0x141988360
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkaPose_ctor_hkaMirroredSkeleton {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Grows the buffer to exactly n elements if it is smaller.  src: reasoned
    HK_FORCE_INLINE void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n, sizeof(T));
        }
    }
    // Grows the buffer to at least n elements, doubling when it can.  src: reasoned
    HK_FORCE_INLINE void reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity = 2 * getCapacity();
            hkArrayUtil::_reserve(Allocator::get(), &m_data, n < capacity ? capacity : n, sizeof(T));
        }
    }
    // Resizes the array.  src: reasoned
    HK_FORCE_INLINE void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }
    // Resizes the array and sets the new elements to fill.  src: reasoned
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        reserve(n);
        const int numNew = n - m_size;
        T* p = m_data + m_size;
        for (int i = 0; i < numNew; i++) {
            p[i] = fill;
        }
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
// Havok's one-byte boolean.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};
// A transform stored as translation, rotation and scale.  src: modding community (Buffout 4 PDB)
class hkQsTransformf {
public:
    __m128 m_translation;
    __m128 m_rotation;
    __m128 m_scale;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    long m_memSizeAndRefCount;
};
// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    const char* m_stringAndFlag;
};
class hkaBone;

// The bones and float slots of a character.  src: PC_PDB_2019 (class name, field names and types of 0x141988360)
class hkaSkeleton : public hkReferencedObject {
public:
    struct LocalFrameOnBone;
    struct Partition;

    hkStringPtr m_name;                                  // +10
    hkArray<short> m_parentIndices;                      // +18
    hkArray<hkaBone> m_bones;                            // +28
    hkArray<hkQsTransformf> m_referencePose;             // +38
    hkArray<float> m_referenceFloats;                    // +48
    hkArray<hkStringPtr> m_floatSlots;                   // +58
    hkArray<LocalFrameOnBone> m_localFrames;             // +68
    hkArray<Partition> m_partitions;                     // +78
};

// A pose of a skeleton, in local and model space.  src: PC_PDB_2019 (class name, field names and types of 0x141988360)
class hkaPose {
public:
    hkaPose(const hkaSkeleton* skeleton);

    const hkaSkeleton* m_skeleton;                 // +00
    hkArray<hkQsTransformf> m_localPose;           // +08
    hkArray<hkQsTransformf> m_modelPose;           // +18
    hkArray<unsigned int> m_boneFlags;             // +28
    hkBool m_modelInSync;                          // +38
    hkBool m_localInSync;                          // +39
    hkArray<float> m_floatSlotValues;              // +40
};

// Makes room for every bone and float slot of the skeleton; the float values start at zero.
// src: PC_PDB_2019 0x141988360
hkaPose::hkaPose(const hkaSkeleton* skeleton) : m_skeleton(skeleton), m_modelInSync(false), m_localInSync(false)
{
    const int numBones = m_skeleton->m_bones.getSize();
    const int numBonesRoundedUp = (numBones + 3) & ~3;
    m_modelPose.reserveExactly(numBonesRoundedUp);
    m_localPose.reserveExactly(numBonesRoundedUp);
    m_boneFlags.reserveExactly(numBonesRoundedUp);
    m_modelPose.setSize(numBones);
    m_localPose.setSize(numBones);
    m_boneFlags.setSize(numBones);

    const int numFloatSlots = m_skeleton->m_floatSlots.getSize();
    m_floatSlotValues.reserveExactly((numFloatSlots + 3) & ~3);
    m_floatSlotValues.setSize(numFloatSlots, 0.0f);
}
}   // namespace ns_hkaPose_ctor_hkaMirroredSkeleton
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1419885c0
namespace ns_hkaMirroredSkeleton_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkaMirroredSkeleton_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkaMirroredSkeleton_operator_delete

// @f4 0x141988610
namespace ns_hkaMirroredSkeleton_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkaMirroredSkeleton_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkaMirroredSkeleton_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x68 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkaMirroredSkeleton_scalar_deleting_dtor

// @f4 0x141988670
namespace ns_hkArrayBase_unsigned_int_reserveExactly {
// src: placeholder name hkArrayBase_unsigned_int_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_unsigned_int_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_unsigned_int_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 4);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_unsigned_int_reserveExactly

// @f4 0x1419886c0
namespace ns_hkArrayBase_hkQsTransformf_reserveExactly {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkQsTransformf_reserveExactly(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        hkArrayUtil_reserve(slot, key, table, capacity, 0x30);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkQsTransformf_reserveExactly

// @f4 0x141988730
namespace ns_hkStringMap_char_hkContainerHeapAllocator_get {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

struct hkStringMapOperations
{
};

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    hkResult get(hkUlong key, hkUlong* out) const;

    void* m_elem;
    int   m_numElems;
    int   m_hashMod;
    OPS   m_ops;
};

template<typename V, typename Allocator>
class hkStringMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x141988730
    hkResult get(const char* key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

typedef const char* ConstCharPtr;

template hkResult hkStringMap<ConstCharPtr, hkContainerHeapAllocator>::get(const char* key, ConstCharPtr* out) const;
}   // namespace ns_hkStringMap_char_hkContainerHeapAllocator_get

// @f4 0x1419887a0
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

// src: PC_PDB_2019 0x1419887a0
template <>
hkResult hkArray<unsigned int, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(unsigned int));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_reserveExactly

// @f4 0x1419887f0
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_reserveExactly {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkContainerHeapAllocator {};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: hkVector4f m_vec; };
class hkQsTransformf { public: hkVector4f m_translation; hkQuaternionf m_rotation; hkVector4f m_scale; };
// src: PC_PDB_2019 0x1419887f0
template <>
hkResult hkArray<hkQsTransformf, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, sizeof(hkQsTransformf));
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_reserveExactly
