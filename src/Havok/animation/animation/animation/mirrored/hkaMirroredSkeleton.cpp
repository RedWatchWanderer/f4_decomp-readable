// Functions of Havok/animation/animation/animation/mirrored/hkaMirroredSkeleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <cstdint>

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
namespace ns_hkaPose_ctor_hkaSkeleton {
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
}   // namespace ns_hkaPose_ctor_hkaSkeleton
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
