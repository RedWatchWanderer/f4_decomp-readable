// Functions of Havok/geometry/collide/datastructures/planar/utils/hkcdPlanarGeometrySimplifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141ff0020
namespace ns_hkAllocateStack_hkcdPlanarGeometrySimplifier {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141ff0020)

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

void* hkAllocateStack_hkcdPlanarGeometrySimplifier(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0070
namespace ns_hkDeallocateStack_hkcdPlanarGeometrySimplifier {
// src: PC_PDB_2019 0x14159bc10 (twin 0x141ff0070)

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

void hkDeallocateStack_hkcdPlanarGeometrySimplifier(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0120
namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarGeometrySimplifier {
// src: PC_PDB_2019 0x141ff0120

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdVertexGeometry { struct EdgeIdDiscriminant {}; };
namespace hkndPlanarSimplificationImpl { struct EdgePolyPair { hkHandle<uint32_t, 4294967295U, hkcdVertexGeometry::EdgeIdDiscriminant> m_edgeId; uint32_t m_vPolyIdx; }; }
typedef bool (*CmpFn)(const hkndPlanarSimplificationImpl::EdgePolyPair&, const hkndPlanarSimplificationImpl::EdgePolyPair&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkndPlanarSimplificationImpl::EdgePolyPair, CmpFn>(hkndPlanarSimplificationImpl::EdgePolyPair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkndPlanarSimplificationImpl::EdgePolyPair str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkndPlanarSimplificationImpl::EdgePolyPair zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarGeometrySimplifier

// @f4 0x141ff02d0
namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarGeometrySimplifier_2 {
// src: PC_PDB_2019 0x141ff02d0

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdVertexGeometry { struct VPolygonCollectionBase { struct VPolygonIdDiscriminant {}; }; };
namespace hkndPlanarSimplificationImpl { struct PolyMtlPair { uint32_t m_materialId; hkHandle<uint32_t, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> m_vPolyId; }; }
typedef bool (*CmpFn)(const hkndPlanarSimplificationImpl::PolyMtlPair&, const hkndPlanarSimplificationImpl::PolyMtlPair&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkndPlanarSimplificationImpl::PolyMtlPair, CmpFn>(hkndPlanarSimplificationImpl::PolyMtlPair* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkndPlanarSimplificationImpl::PolyMtlPair str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkndPlanarSimplificationImpl::PolyMtlPair zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarGeometrySimplifier_2

// @f4 0x141ff0520
namespace ns_hkLocalArray_ctor_hkcdPlanarGeometrySimplifier {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray {
    uint32_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint32_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141ff0520
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint32_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint32_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint32_t*>(cur);
        } else {
            mem = static_cast<uint32_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_ctor_hkcdPlanarGeometrySimplifier

// @f4 0x141ff05d0
namespace ns_hkArray_dtor_hkcdPlanarGeometrySimplifier {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff05d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_dtor_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0630
namespace ns_hkArray_dtor_hkcdPlanarGeometrySimplifier_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0630)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_dtor_hkcdPlanarGeometrySimplifier_2

// @f4 0x141ff0770
namespace ns_hkcdConvexCellsTree_dtor_hkcdPlanarGeometrySimplifier {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};


extern unsigned char hkBaseObject_vftable[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkcdConvexCellsTree_dtor_hkcdPlanarGeometrySimplifier(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    (&apArg1->m20)[0] = 0;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    apArg1->m10 = 0;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkcdConvexCellsTree_dtor_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0870
namespace ns_hkndPlanarSimplificationImpl_Simplifier_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
    void* m20; // +0x20
    int m28; // +0x28
    int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
    uint8_t pad41[0x2f];
    unsigned char m70; // +0x70
    uint8_t pad71[0x2f];
    unsigned char ma0; // +0xa0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkcdPlanarGeometry_dtor(void*);
void* hkcdPlanarSolid_dtor(void*);
void* hkcdConvexCellsTree_dtor_hkcdPlanarGeometrySimplifier(void*);

void hkndPlanarSimplificationImpl_Simplifier_dtor(Object* apArg1)
{
    hkcdConvexCellsTree_dtor_hkcdPlanarGeometrySimplifier(&apArg1->ma0);
    hkcdPlanarSolid_dtor(&apArg1->m70);
    hkcdPlanarGeometry_dtor(&apArg1->m40);
    int value4 = apArg1->m3c;
    apArg1->m38 = 0;
    if (value4 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m30, (value4 & 0x3fffffff) * 4);
    }
    apArg1->m30 = 0;
    apArg1->m3c = 0x80000000;
    int value6 = (&apArg1->m2c)[0];
    apArg1->m28 = 0;
    if (value6 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m20, (value6 & 0x3fffffff) * 4);
    }
    apArg1->m20 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    int value8 = apArg1->m1c;
    apArg1->m18 = 0;
    if (value8 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value8 & 0x3fffffff) * 8);
    }
    apArg1->m1c = 0x80000000;
    (&apArg1->m10)[0] = 0;
}
}   // namespace ns_hkndPlanarSimplificationImpl_Simplifier_dtor

// @f4 0x141ff09e0
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_clearAndDeallocate

// @f4 0x141ff0a40
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_clearAndDeallocate

// @f4 0x141ff0aa0
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_expandOne {
// src: PC_PDB_2019 0x141ff0aa0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct EdgePolyPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0aa0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::EdgePolyPair>;
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_expandOne

// @f4 0x141ff0af0
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_expandOne {
// src: PC_PDB_2019 0x141ff0af0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkndPlanarSimplificationImpl
{
	struct PolyMtlPair
	{
		char m_pad[8];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141ff0af0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkndPlanarSimplificationImpl::PolyMtlPair>;
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_PolyMtlPair_expandOne

// @f4 0x141ff0b40
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_pushBack {
struct QwordArray_141ff0e30;

struct PtrArray {
    void** items;
    int32_t size;
    uint32_t sizeAndFlags;
};
void hkArrayUtil_reserveMore(void*,QwordArray_141ff0e30*,uint32_t);

void hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_pushBack(PtrArray* array, void* lock, void** value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (QwordArray_141ff0e30*)array, 8);

    void** slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_pushBack

// @f4 0x141ff0ba0
namespace ns_hkArrayBase_reserve_hkcdPlanarGeometrySimplifier {
namespace hkcdVertexGeometry {
class VPolygonCollectionBase {
public:
    struct VPolygonIdDiscriminant;
};
}

class hkMemoryAllocator;

struct hkResult {
    enum Enum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Enum m_enum;
    ~hkResult() {}
};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int capacity, int elementSize);
};

template <typename T, int N, typename D>
struct hkHandle;

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

template <>
// src: PC_PDB_2019 0x141ff0ba0
hkResult hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> >::_reserve(hkMemoryAllocator& alloc, int n)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < n) {
        int newCapacity = n;
        if (n < capacity * 2) {
            newCapacity = capacity * 2;
        }
        return hkArrayUtil::_reserve(alloc, this, newCapacity, 4);
    }
    hkResult result;
    result.m_enum = hkResult::HK_SUCCESS;
    return result;
}
}   // namespace ns_hkArrayBase_reserve_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0bf0
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_reserve {
struct HashSlot_141ff0bf0
{
    uint32_t value;
};

struct HashTable_141ff0bf0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ff0bf0* slot, void* key, HashTable_141ff0bf0* table, int capacity, int mode);

HashSlot_141ff0bf0* hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_reserve(HashTable_141ff0bf0* table, HashSlot_141ff0bf0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_reserve

// @f4 0x141ff0c40
namespace ns_hkArrayBase_setSize_hkcdPlanarGeometrySimplifier {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ff0c40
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
}   // namespace ns_hkArrayBase_setSize_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0ca0
namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ff0ca0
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
}   // namespace ns_hkArrayBase_hkndPlanarSimplificationImpl_EdgePolyPair_setSize

// @f4 0x141ff0d40
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometrySimplifier {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0d40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0da0
namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometrySimplifier_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141ff0da0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdPlanarGeometrySimplifier_2

// @f4 0x141ff0e10
namespace ns_hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess {
bool hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess(const unsigned* left, const unsigned* right)
{
    return (*left & ~(1u << 28)) < (*right & ~(1u << 28));
}
}   // namespace ns_hkndPlanarSimplificationImpl_EdgePolyPair_edgeLess

// @f4 0x141ff0e30
namespace ns_hkArray_expandOne_hkcdPlanarGeometrySimplifier {
struct QwordArray_141ff0e30 {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray_141ff0e30* array, uint32_t itemSize);

uint64_t* hkArray_expandOne_hkcdPlanarGeometrySimplifier(QwordArray_141ff0e30* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkcdPlanarGeometrySimplifier

// @f4 0x141ff0e80
namespace ns_hkArray_expandOne_hkcdPlanarGeometrySimplifier_2 {
struct QwordArray_141ff0e30;

struct QwordArray_141ff0e80 {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_141ff0e30*,uint32_t);

uint64_t* hkArray_expandOne_hkcdPlanarGeometrySimplifier_2(QwordArray_141ff0e80* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_141ff0e30*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkcdPlanarGeometrySimplifier_2

// @f4 0x141ff0f50
namespace ns_hkndPlanarSimplificationImpl_PolyMtlPair_less {
struct Entry { unsigned key, index; };

bool hkndPlanarSimplificationImpl_PolyMtlPair_less(const Entry* left, const Entry* right)
{
    return left->key < right->key || (left->key == right->key && left->index < right->index);
}
}   // namespace ns_hkndPlanarSimplificationImpl_PolyMtlPair_less

// @f4 0x141ff0f70
namespace ns_hkndPlanarSimplificationImpl_EdgePolyPair_polyLess {
struct Entry { unsigned char unknown[4]; unsigned key; };

bool hkndPlanarSimplificationImpl_EdgePolyPair_polyLess(const Entry* left, const Entry* right)
{
    return left->key < right->key;
}
}   // namespace ns_hkndPlanarSimplificationImpl_EdgePolyPair_polyLess

// @f4 0x141ff0f90
namespace ns_hkArray_pushBack_hkndPlanarSimplificationImpl_EdgePolyPair {
struct QwordArray_141ff0e30;

struct EntryArray {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray_141ff0e30*,uint32_t);

void hkArray_pushBack_hkndPlanarSimplificationImpl_EdgePolyPair(EntryArray* array, const uint64_t* value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray_141ff0e30*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace ns_hkArray_pushBack_hkndPlanarSimplificationImpl_EdgePolyPair

// @f4 0x141ff0ff0
namespace ns_hkArray_reserve_hkcdPlanarGeometrySimplifier {
struct HashSlot_141ff0bf0;
struct HashTable_141ff0bf0;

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
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141ff0bf0*,void*,HashTable_141ff0bf0*,int,int);

HashSlot* hkArray_reserve_hkcdPlanarGeometrySimplifier(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ff0bf0*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_141ff0bf0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkcdPlanarGeometrySimplifier

// @f4 0x141ff1050
namespace ns_hkArray_setSize_hkcdPlanarGeometrySimplifier {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141ff1050 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ff1050
template <>
void hkArray<Elem, Alloc_141ff1050>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ff1050::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkcdPlanarGeometrySimplifier

// @f4 0x141ff10b0
namespace ns_hkArray_setSize_hkcdPlanarGeometrySimplifier_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141ff10b0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141ff10b0
template <>
void hkArray<Elem, Alloc_141ff10b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ff10b0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkcdPlanarGeometrySimplifier_2
