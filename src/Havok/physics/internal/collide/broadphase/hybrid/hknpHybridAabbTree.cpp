// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141916010
namespace ns_hkMath_min2_unsigned_short_unsigned_int {
int hkMath_min2_unsigned_short_unsigned_int(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_unsigned_short_unsigned_int

// @f4 0x141916030
namespace ns_hkMath_max2_unsigned_short_unsigned_short {
int hkMath_max2_unsigned_short_unsigned_short(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_unsigned_short_unsigned_short

// @f4 0x141916050
namespace ns_hkMath_min2_unsigned_short_unsigned_short {
int hkMath_min2_unsigned_short_unsigned_short(unsigned short apArg1, unsigned short apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_unsigned_short_unsigned_short

// @f4 0x141916060
namespace ns_hknpHybridAabbTreeUtil_combine_hkAabb16 {
// src: PC_PDB_2019 0x141916060

struct __declspec(align(16)) hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

class hknpHybridAabbTreeUtil
{
public:
    template <typename T>
    static void combine(const T& a, const T& b, T* __restrict c)
    {
        *c = a;
        c->m_max[0] = c->m_max[0] > b.m_max[0] ? c->m_max[0] : b.m_max[0];
        c->m_max[1] = c->m_max[1] > b.m_max[1] ? c->m_max[1] : b.m_max[1];
        c->m_max[2] = c->m_max[2] > b.m_max[2] ? c->m_max[2] : b.m_max[2];
        c->m_min[0] = c->m_min[0] < b.m_min[0] ? c->m_min[0] : b.m_min[0];
        c->m_min[1] = c->m_min[1] < b.m_min[1] ? c->m_min[1] : b.m_min[1];
        c->m_min[2] = c->m_min[2] < b.m_min[2] ? c->m_min[2] : b.m_min[2];
    }
};

template void hknpHybridAabbTreeUtil::combine<hkAabb16>(const hkAabb16& a, const hkAabb16& b, hkAabb16* __restrict c);
}   // namespace ns_hknpHybridAabbTreeUtil_combine_hkAabb16

// @f4 0x1419160e0
namespace ns_hkArrayUtil_construct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16 {
void hkArrayUtil_construct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16()
{
}
}   // namespace ns_hkArrayUtil_construct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16

// @f4 0x1419160f0
namespace ns_hkArrayUtil_construct_hknpHybridAabbTree {
void hkArrayUtil_construct_hknpHybridAabbTree()
{
}
}   // namespace ns_hkArrayUtil_construct_hknpHybridAabbTree

// @f4 0x141916100
namespace ns_hkArrayUtil_construct_hknpHybridAabbTree_2 {
void hkArrayUtil_construct_hknpHybridAabbTree_2()
{
}
}   // namespace ns_hkArrayUtil_construct_hknpHybridAabbTree_2

// @f4 0x141916110
namespace ns_hkArrayUtil_constructWithCopy_hknpHybridAabbTree {
// src: PC_PDB_2019 0x141916110
// hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkAabb16
{
};

template <typename T0, typename T1, typename T2>
class hknpHybridAabbTree
{
public:
	struct Node
	{
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const** t, int n, hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hknpHybridAabbTree

// @f4 0x141916140
namespace ns_hkArrayUtil_constructWithCopy_hknpHybridAabbTree_2 {
// src: PC_PDB_2019 0x141916140

namespace hkTrait
{
    template <int V>
    struct TraitBool
    {
    };
}

struct __declspec(align(16)) hkAabb16
{
    short m_min[3];
    short m_max[3];
};

template <typename A, typename B, typename C>
struct __declspec(align(16)) OptimizeStruct
{
    A m_a;
    B m_b;
    C m_c;
};

struct hkArrayUtil
{
    template <typename T>
    static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal);
};

// Copy the prototype into each constructed element, skipping a null destination.
template <typename T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<0> formal)
{
    for (int64_t i = 0; i < n; ++i)
    {
        if (t)
        {
            *t = tcopy;
        }
        ++t;
    }
}

template void hkArrayUtil::constructWithCopy<OptimizeStruct<unsigned int, unsigned int, hkAabb16> >(
    OptimizeStruct<unsigned int, unsigned int, hkAabb16>* t, int n,
    OptimizeStruct<unsigned int, unsigned int, hkAabb16> const& tcopy, hkTrait::TraitBool<0> formal);
}   // namespace ns_hkArrayUtil_constructWithCopy_hknpHybridAabbTree_2

// @f4 0x141916170
namespace ns_hkArrayUtil_destruct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16 {
void hkArrayUtil_destruct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16()
{
}
}   // namespace ns_hkArrayUtil_destruct_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16

// @f4 0x141916180
namespace ns_hkArrayUtil_destruct_hknpHybridAabbTree {
// src: PC_PDB_2019 (hkAabb16)
struct hkAabb16 {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hknpHybridAabbTree<Key,Value,Aabb>)
template <class Key, class Value, class Aabb>
class hknpHybridAabbTree {
public:
    // src: PC_PDB_2019 (hknpHybridAabbTree::LeafData)
    struct LeafData {
        uint8_t m_data[16];
    };

    // src: PC_PDB_2019 (hknpHybridAabbTree::PtrPair)
    struct PtrPair {
        uint8_t m_data[16];
    };
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141916180
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_hknpHybridAabbTree

// @f4 0x141916190
namespace ns_hkArrayUtil_destruct_hknpHybridAabbTree_2 {
// src: PC_PDB_2019 (hkAabb16)
struct hkAabb16 {
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hknpHybridAabbTree<Key,Value,Aabb>)
template <class Key, class Value, class Aabb>
class hknpHybridAabbTree {
public:
    // src: PC_PDB_2019 (hknpHybridAabbTree::LeafData)
    struct LeafData {
        uint8_t m_data[16];
    };

    // src: PC_PDB_2019 (hknpHybridAabbTree::PtrPair)
    struct PtrPair {
        uint8_t m_data[16];
    };
};

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141916190
template void hkArrayUtil::destruct<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair>(hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_hknpHybridAabbTree_2

// @f4 0x1419161a0
namespace ns_hkArrayUtil_destruct_hknpHybridAabbTree_3 {
void hkArrayUtil_destruct_hknpHybridAabbTree()
{
}
}   // namespace ns_hkArrayUtil_destruct_hknpHybridAabbTree_3

// @f4 0x1419161b0
namespace ns_hknpHybridAabbTreeUtil_distanceSquared2_hkAabb16 {
// src: PC_PDB_2019 0x1419161b0

struct hkAabb16
{
    uint16_t m_min[4];
    uint16_t m_max[4];
};

int32_t hknpHybridAabbTreeUtil_distanceSquared2_hkAabb16(const hkAabb16& aabb, const int* point)
{
    int c[3];
    c[0] = (aabb.m_max[0] >> 1) + (aabb.m_min[0] >> 1);
    c[1] = (aabb.m_max[1] >> 1) + (aabb.m_min[1] >> 1);
    c[2] = (aabb.m_max[2] >> 1) + (aabb.m_min[2] >> 1);
    const int dx = c[0] - point[0];
    const int dy = c[1] - point[1];
    const int dz = c[2] - point[2];
    return dx * dx + (dy * dy + dz * dz);
}
}   // namespace ns_hknpHybridAabbTreeUtil_distanceSquared2_hkAabb16

// @f4 0x141916200
namespace ns_hkAddByteOffsetConst_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16 {
// hkAddByteOffsetConst_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16(char* a, size_t b) {
    return a + b;
}
}   // namespace ns_hkAddByteOffsetConst_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16

// @f4 0x141916990
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_ctor {
template <class T>
struct hkArray
{
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkAabb16 { unsigned short m_data[8]; };

template <class Key, class Value, class Aabb>
class hknpHybridAabbTree
{
public:
    struct LeafData { char pad[4]; };
    struct NodeManager
    {
        hkArray<char> m_nodes;          // 0x00
        hkArray<char> m_freeNodes;      // 0x10
    };

    hknpHybridAabbTree(int numObjPerLeaf);
    void clear();

    NodeManager m_nodeManager;                  // 0x00
    unsigned int m_rootNodeIdx;                 // 0x20
    int m_numLeaves;                            // 0x24
    int m_numObjects;                           // 0x28
    char pad2c[4];
    hkArray<LeafData> m_leafDatas;              // 0x30
    hkArray<unsigned int> m_freeLeafDataIdx;    // 0x40
    int m_numObjPerLeaf;                        // 0x50
};

// src: PC_PDB_2019 0x141916990
template <class Key, class Value, class Aabb>
hknpHybridAabbTree<Key, Value, Aabb>::hknpHybridAabbTree(int numObjPerLeaf)
    : m_rootNodeIdx(0x7fffffff), m_numObjPerLeaf(numObjPerLeaf)
{
    clear();
}

template hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::hknpHybridAabbTree(int numObjPerLeaf);
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_ctor

// @f4 0x141916a60
namespace ns_hkArray_dtor_hknpHybridAabbTree {
// src: PC_PDB_2019 0x140060630 (twin 0x141916a60)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree

// @f4 0x141916ac0
namespace ns_hkArray_dtor_hknpHybridAabbTree_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916ac0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[64];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree_2

// @f4 0x141916b20
namespace ns_hkArray_dtor_hknpHybridAabbTree_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916b20)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree_3

// @f4 0x141916b80
namespace ns_hkArray_dtor_hknpHybridAabbTree_4 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916b80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_dtor_hknpHybridAabbTree_4

// @f4 0x141916c20
namespace ns_hkInplaceArray_dtor_hknpHybridAabbTree {
// src: PC_PDB_2019 0x141916c20

extern char hkContainerHeapAllocator_s_alloc[];

class GlobalAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class InplaceArray {
public:
    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkInplaceArray_dtor_hknpHybridAabbTree(InplaceArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        GlobalAllocator* allocator = reinterpret_cast<GlobalAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(void*)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkInplaceArray_dtor_hknpHybridAabbTree

// @f4 0x141916c80
namespace ns_hkInplaceArray_dtor_hknpHybridAabbTree_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141916c80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArray_dtor_hknpHybridAabbTree_2

// @f4 0x141916ce0
namespace ns_hkInplaceArrayAligned16_dtor_hknpHybridAabbTree {
// src: PC_PDB_2019 0x140060630 (twin 0x141916ce0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkInplaceArrayAligned16_dtor_hknpHybridAabbTree

// @f4 0x141916d40
namespace ns_hkLocalArray_hkAabb16_dtor {
// src: placeholder name for hkLocalArray destructor hkLocalArray_hkAabb16_dtor (hkLifoAllocator inline blockFree; shape from local disassembly)
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long index);
extern unsigned int hkMemoryRouter_s_memoryRouter;
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
class hkLifoAllocator {
public:
    void blockFree(void *p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char *)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void *p, int numBytes);
    char pad0[0x10];
    int m_slabSize; int pad1;
    void *m_cur; char pad2[8];
    void *m_firstNonLifoEnd;
};
struct hkLocalArrayStub {
    char *m_data; int m_size; int m_capacityAndFlags; char *m_localMemory; int m_initialCapacity;
    ~hkLocalArrayStub();
};
hkLocalArrayStub::~hkLocalArrayStub()
{
    if (m_localMemory == m_data) m_size = 0;
    int numBytes = (m_initialCapacity * (1 << 4) + 127) & ~127;
    ((hkLifoAllocator *)TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(m_localMemory, numBytes);
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (1 << 4));
    m_data = 0;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkLocalArray_hkAabb16_dtor

// @f4 0x141916ea0
namespace ns_hknpHybridAabbTree_NodeManager_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate()
    {
        int capacityAndFlags = m_capacityAndFlags;
        m_size = 0;
        if (capacityAndFlags >= 0)
        {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->bufFree(m_data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = nullptr;
        m_capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

struct hkAabb16
{
    uint8_t data[16];
};

struct hknpHybridAabbTree_Node
{
    uint8_t data[32];
};

struct hknpHybridAabbTree_NodeManager
{
    hkArray<hknpHybridAabbTree_Node> m_nodes;
    hkArray<unsigned int> m_freeList;
};

// src: PC_PDB_2019 0x141916ea0
void hknpHybridAabbTree_NodeManager_dtor(hknpHybridAabbTree_NodeManager* self)
{
    self->m_freeList.clearAndDeallocate();
    self->m_nodes.clearAndDeallocate();
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_dtor

// @f4 0x141916f50
namespace ns_hknpHybridAabbTree_PtrPair_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hknpHybridAabbTree_PtrPair_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hknpHybridAabbTree_PtrPair_operator_new

// @f4 0x141916fd0
namespace ns_hknpHybridAabbTree_PtrPair_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpHybridAabbTree_PtrPair_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hknpHybridAabbTree_PtrPair_operator_delete

// @f4 0x1419170a0
namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419170a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree

// @f4 0x141917100
namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_2 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141917100)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[64];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_2

// @f4 0x141917160
namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_3 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141917160)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_3

// @f4 0x1419171c0
namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_4 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419171c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpHybridAabbTree_4

// @f4 0x141917220
namespace ns_hkArrayBase_expandOne_hknpHybridAabbTree {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_expandOne_hknpHybridAabbTree(hkArrayBase* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_expandOne_hknpHybridAabbTree

// @f4 0x141917270
namespace ns_hkArrayBase_pushBack_hknpHybridAabbTree {
class hkMemoryAllocator;

struct hkAabb16;

// src: PC_PDB_2019 (hknpHybridAabbTree<KeyType, ValueType, AabbType>::Node)
template <class KeyType, class ValueType, class AabbType>
class hknpHybridAabbTree
{
public:
	struct Node;
};
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node hknpHybridAabbTreeNode;

// src: PC_PDB_2019 (hkArrayUtil::_reserveMore)
struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

// Copy-constructs n elements in place (Havok's hkArrayUtil::construct).
template <class T>
inline void hkConstructElements(T* p, int n, const T& t)
{
	for (int i = 0; i < n; ++i)
		p[i] = t;
}

// src: PC_PDB_2019 (hkArrayBase<T>: data, size, capacity and flags)
template <class T>
class hkArrayBase
{
public:
	enum { CAPACITY_MASK = 0x3fffffff };

	void _pushBack(hkMemoryAllocator& alloc, const T& e);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141917270
template <class T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& e)
{
	if (m_size == (m_capacityAndFlags & CAPACITY_MASK))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	hkConstructElements(m_data + m_size, 1, e);
	m_size++;
}

template void hkArrayBase<const hknpHybridAabbTreeNode*>::_pushBack(hkMemoryAllocator& alloc, const hknpHybridAabbTreeNode* const& e);
}   // namespace ns_hkArrayBase_pushBack_hknpHybridAabbTree

// @f4 0x1419172c0
namespace ns_hkArrayBase_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16_pushBack {
// addr: 0x1418a6030
// src: reasoned from the exported symbol name and instruction flow

class hkMemoryAllocator;

struct hkArrayUtilBase {};
struct hkArrayUtil : hkArrayUtilBase {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elemSize);
};

struct Entry
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t sizeAndFlags;
};

void hkArrayBase_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16_pushBack(EntryArray* array, hkMemoryAllocator& allocator, const Entry* entry)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(allocator, array, 0x20);

    Entry* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace ns_hkArrayBase_OptimizeStruct_unsigned_int_unsigned_int_hkAabb16_pushBack

// @f4 0x141917320
namespace ns_hkArrayBase_reserve_hknpHybridAabbTree {
struct HashSlot_141917320
{
    uint32_t value;
};

struct HashTable_141917320
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141917320* slot, void* key, HashTable_141917320* table, int capacity, int mode);

HashSlot_141917320* hkArrayBase_reserve_hknpHybridAabbTree(HashTable_141917320* table, HashSlot_141917320* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x200);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpHybridAabbTree

// @f4 0x141917370
namespace ns_hkArrayBase_reserve_hknpHybridAabbTree_2 {
struct HashSlot_141917320;
struct HashTable_141917320;

struct HashSlot_141917370
{
    uint32_t value;
};

struct HashTable_141917370
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141917320*,void*,HashTable_141917320*,int,int);

HashSlot_141917370* hkArrayBase_reserve_hknpHybridAabbTree_2(HashTable_141917370* table, HashSlot_141917370* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141917320*)slot, key, (HashTable_141917320*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hknpHybridAabbTree_2

// @f4 0x1419173c0
namespace ns_hkArrayBase_reserve_hknpHybridAabbTree_3 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419173c0
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_reserve_hknpHybridAabbTree_3

// @f4 0x141917410
namespace ns_hkArrayBase_setSize_hknpHybridAabbTree {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[512];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141917410
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hknpHybridAabbTree

// @f4 0x141917470
namespace ns_hkArrayBase_setSize_hknpHybridAabbTree_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141917470
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hknpHybridAabbTree_2

// @f4 0x1419174d0
namespace ns_hkArrayBase_setSize_hknpHybridAabbTree_3 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    void _setSize(hkMemoryAllocator& alloc, int n);
    void _reserveImpl(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            hkArrayUtil::_reserve(alloc, this, cc, sizeof(T));
        }
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkAabb16 { uint16_t m_min[4]; uint16_t m_max[4]; };
template <class A, class B, class C> class hknpHybridAabbTree { public: struct PtrPair { void* m_a; void* m_b; }; };
typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::PtrPair HPtrPair;

// src: PC_PDB_2019 0x1419174d0
template <>
void hkArrayBase<HPtrPair>::_setSize(hkMemoryAllocator& alloc, int n) {
    _reserveImpl(alloc, n);
    m_size = n;
}
}   // namespace ns_hkArrayBase_setSize_hknpHybridAabbTree_3
