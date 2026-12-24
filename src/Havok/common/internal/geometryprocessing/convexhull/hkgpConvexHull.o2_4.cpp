// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x1418232f0
namespace ns_VertexInfo_tryMaximizeDeterminant_1 {
// src: PC_PDB_2019 0x1418232f0

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    const hkVector4f& getPlane(int planeIndex) const;
};

struct VertexInfo
{
    int m_vertex;                // 0x00
    int m_planeIndex[3];         // 0x04
    __m128 m_value;              // 0x10
    __m128 m_determinant;        // 0x20
};

void VertexInfo_tryMaximizeDeterminant_1(VertexInfo* self, const hkgpConvexHull* hull, int planeIndex)
{
    VertexInfo variantInfo = *self;

    const int index0 = variantInfo.m_planeIndex[0];
    const int index2 = variantInfo.m_planeIndex[2];

    const hkVector4f& planeNew = hull->getPlane(planeIndex);
    const hkVector4f& planeA = hull->getPlane(index0);

    const __m128 cross = _mm_sub_ps(
        _mm_mul_ps(_mm_shuffle_ps(planeNew.m_quad, planeNew.m_quad, _MM_SHUFFLE(3, 0, 2, 1)), planeA.m_quad),
        _mm_mul_ps(planeNew.m_quad, _mm_shuffle_ps(planeA.m_quad, planeA.m_quad, _MM_SHUFFLE(3, 0, 2, 1))));

    const hkVector4f& planeB = hull->getPlane(index2);

    const __m128 product = _mm_mul_ps(
        _mm_shuffle_ps(cross, cross, _MM_SHUFFLE(3, 0, 2, 1)), planeB.m_quad);
    const __m128 sum = _mm_add_ps(
        _mm_add_ps(_mm_shuffle_ps(product, product, _MM_SHUFFLE(0, 0, 0, 0)),
                   _mm_shuffle_ps(product, product, _MM_SHUFFLE(1, 1, 1, 1))),
        _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 2, 2, 2)));
    const __m128 absSum = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(sum), 1), 1));

    if (_mm_ucomigt_ss(absSum, self->m_determinant))
    {
        self->m_vertex = variantInfo.m_vertex;
        self->m_planeIndex[0] = variantInfo.m_planeIndex[0];
        self->m_planeIndex[1] = planeIndex;
        self->m_planeIndex[2] = variantInfo.m_planeIndex[2];
        self->m_value = sum;
        self->m_determinant = absSum;
    }
}
}   // namespace ns_VertexInfo_tryMaximizeDeterminant_1

// @f4 0x141823400
namespace ns_VertexInfo_tryMaximizeDeterminant_2 {
__declspec(align(16)) struct Vector4
{
    float components[4];
};

struct VertexInfo
{
    uint32_t planes[4];
    __m128 determinant;
    __m128 best;
};

extern const Vector4* hkgpConvexHull_getPlane(void* hull, int planeIndex);

// src: PC_PDB_2019 0x141823400
void VertexInfo_tryMaximizeDeterminant_2(VertexInfo* info, void* hull, int planeIndex)
{
    VertexInfo variantInfo = *info;

    __m128i planeBits = _mm_castps_si128(_mm_load_ps(reinterpret_cast<const float*>(variantInfo.planes)));
    __m128i shifted = _mm_srli_si128(planeBits, 8);
    int secondPlane = _mm_cvtsi128_si32(shifted);
    const Vector4* planeA = hkgpConvexHull_getPlane(hull, secondPlane);

    planeBits = _mm_srli_si128(planeBits, 4);
    int firstPlane = _mm_cvtsi128_si32(planeBits);
    const Vector4* planeB = hkgpConvexHull_getPlane(hull, firstPlane);

    __m128 a = _mm_load_ps(planeA->components);
    __m128 first = a;
    __m128 b = _mm_load_ps(planeB->components);
    first = _mm_shuffle_ps(first, a, 0xc9);
    first = _mm_mul_ps(first, b);
    b = _mm_shuffle_ps(b, b, 0xc9);
    b = _mm_mul_ps(b, a);
    __m128 cross = _mm_sub_ps(first, b);

    const Vector4* planeC = hkgpConvexHull_getPlane(hull, planeIndex);
    cross = _mm_shuffle_ps(cross, cross, 0xc9);
    cross = _mm_mul_ps(cross, _mm_load_ps(planeC->components));

    __m128 lane0 = _mm_shuffle_ps(cross, cross, 0x00);
    __m128 lane1 = _mm_shuffle_ps(cross, cross, 0x55);
    __m128 lane2 = _mm_shuffle_ps(cross, cross, 0xaa);
    __m128 determinant = _mm_add_ps(_mm_add_ps(lane1, lane0), lane2);

    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(determinant), 1), 1));

    if (_mm_ucomigt_ss(absolute, info->best)) {
        ((uint32_t*)info)[0] = variantInfo.planes[0];
        (&info->planes[0])[1] = (uint32_t)firstPlane;
        (&info->planes[0])[2] = (uint32_t)secondPlane;
        (&info->planes[0])[3] = (uint32_t)planeIndex;
        _mm_store_ps((float *)(&info->determinant), determinant);
        _mm_store_ps((float *)(&info->best), absolute);
    }
}
}   // namespace ns_VertexInfo_tryMaximizeDeterminant_2

// @f4 0x141823500
namespace ns_VertexInfo_tryMaximizeDeterminant_0 {
struct VertexInfo
{
    uint32_t first;
    uint32_t second;
    uint32_t third;
    uint32_t fourth;
    __m128 accumulated;
    __m128 checked;
};

extern "C" __m128* hkgpConvexHull_getPlane(void* hull, int planeIndex);

// src: PC_PDB_2019 0x141823500
void VertexInfo_tryMaximizeDeterminant_0(VertexInfo* self, void* hull, int planeIndex)
{
    VertexInfo variantInfo = *self;
    __m128 initial = _mm_load_ps((const float*)&variantInfo);
    uint32_t third = variantInfo.third;
    __m128* firstPlane = hkgpConvexHull_getPlane(hull, (int)third);
    __m128* secondPlane = hkgpConvexHull_getPlane(hull, planeIndex);
    hkVector4f cross;
    cross.setCross(*(const hkVector4f*)secondPlane, *(const hkVector4f*)firstPlane);
    uint32_t fourth = (uint32_t)_mm_cvtsi128_si32(_mm_srli_si128(_mm_castps_si128(initial), 12));
    __m128* thirdPlane = hkgpConvexHull_getPlane(hull, (int)fourth);
    __m128 summed = cross.dot<3>(*(const hkVector4f*)thirdPlane).m_real;
    __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(summed), 1), 1));
    if (_mm_ucomigt_ss(absolute, self->checked))
    {
        (&self->first)[0] = variantInfo.first;
        self->second = (uint32_t)planeIndex;
        self->third = third;
        (&self->fourth)[0] = fourth;
        self->accumulated = summed;
        self->checked = absolute;
    }
}
}   // namespace ns_VertexInfo_tryMaximizeDeterminant_0

// @f4 0x141823730
namespace ns_hkArray_int_hkContainerTempAllocator_ctor_int {
// The heap every buffer's block comes from.
class Allocator;

extern void* hkContainerTempAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_int_hkContainerTempAllocator_ctor(ItemArray* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray::Allocate(*reinterpret_cast<BufferHeap*>(reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_ctor_int

// @f4 0x1418238e0
namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element {
    char bytes[0x20];
};

struct Array {
    Element* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1418238e0 (hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>::hkArray<`anonymous namespace'::EdgeCollapseData,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_EdgeCollapseData_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element);
        data = (Element*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_EdgeCollapseData_hkContainerTempAllocator_ctor

// @f4 0x141823a20
namespace ns_hkArray_ctor_hkgpConvexHull {
class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template<typename T>
    T* _bufAlloc(int& reqNumInOut)
    {
        const int SIZE_ELEM = sizeof(T);
        int n = reqNumInOut * SIZE_ELEM;
        void* p = bufAlloc(n);
        reqNumInOut = n / SIZE_ELEM;
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    // (Havok declares these HK_FORCE_INLINE.)
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T;
    }

    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            new (reinterpret_cast<hkPlacementNewArg*>(t + i)) T(tcopy);
    }

    static __forceinline void constructWithCopyPod(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline hkArray() {}

    // Array of n default-constructed elements.
    // src: PC_PDB_2019 0x141823a20
    explicit hkArray(int n)
    {
        const int size = n;
        T* p = n ? Allocator::get(this).template _bufAlloc<T>(n) : 0;
        this->m_data = p;
        this->m_size = size;
        this->m_capacityAndFlags = n ? n : int(hkArrayBase<T>::DONT_DEALLOCATE_FLAG);
        hkArrayBase<T>::construct(p, size);
    }
};

template hkArray<hkArray<hkVector4f, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray(int n);
}   // namespace ns_hkArray_ctor_hkgpConvexHull

// @f4 0x141823ad0
namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_int_hkAabb {
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

struct hkArrayUtil
{
	template <class T> static void construct(T* t, int n, const T& tcopy)
	{
		for (int i = 0; i < n; ++i)
			::new (t + i) T(tcopy);
	}
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n, const T& t);

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141823ad0
template <>
hkArray<hkAabb, hkContainerTempAllocator>::hkArray(int n, const hkAabb& t)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	hkAabb* p = 0;
	if (n)
		p = hkContainerTempAllocator::get()._bufAlloc<hkAabb>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
	hkArrayUtil::construct(m_data, size, t);
}
}   // namespace ns_hkArray_hkAabb_hkContainerTempAllocator_ctor_int_hkAabb

// @f4 0x141823ba0
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerTempAllocator_s_alloc;
}

struct Element {
    char bytes[0x10];
};

struct Array {
    Element* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x141823ba0 (hkArray<hkSphere,hkContainerTempAllocator>::hkArray<hkSphere,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hkSphere_hkContainerTempAllocator_ctor(Array* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element);
        data = (Element*)getAllocator().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_ctor

// @f4 0x141823e10
namespace ns_hkLocalArray_VertexInfo_ctor {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator* allocator, int size);

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct hkLocalArray
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
    void* localMemory;          // 0x10
    int initialCapacity;        // 0x18

    hkLocalArray* hkLocalArray_VertexInfo_ctor(int n);
};

hkLocalArray* hkLocalArray::hkLocalArray_VertexInfo_ctor(int n)
{
    capacityAndFlags = DONT_DEALLOCATE_FLAG;
    initialCapacity = n;
    data = 0;
    size = 0;
    void* mem = 0;
    if (n != 0)
    {
        hkLifoAllocator* a = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (n * 48 + 127) & ~127;
        char* p = a->cur;
        char* next = p + bytes;
        if (bytes > a->slabSize || next > a->end)
            p = (char*)hkLifoAllocator_allocateFromNewSlab(a, bytes);
        else
            a->cur = next;
        mem = p;
    }
    data = mem;
    localMemory = mem;
    capacityAndFlags = n | DONT_DEALLOCATE_FLAG;
    return this;
}
}   // namespace ns_hkLocalArray_VertexInfo_ctor

// @f4 0x141823e90
namespace ns_hkLocalBuffer_hkMxVector_4_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

template <int M>
class hkMxVector {
    __m128 m_vec[M];
};

class hkLifoAllocator {
public:
    void* blockAlloc(int numBytes) {
        char* current = m_cur;
        const int alignedSize = (numBytes + 127) & ~127;
        char* next = current + alignedSize;
        if (alignedSize > m_slabSize || next > m_end) {
            return allocateFromNewSlab(alignedSize);
        }
        m_cur = next;
        return current;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char allocatorPrefix[0x10];
    int m_slabSize;
    char* m_cur;
    char* m_end;
};

template <class T>
class hkFixedArray {
protected:
    T* m_data;
    int m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what);
};

// src: PC_PDB_2019 0x141823e90
template <>
hkLocalBuffer<hkMxVector<4> >::hkLocalBuffer(int capacity, const char*) {
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    m_data = static_cast<hkMxVector<4>*>(allocator->blockAlloc(capacity * static_cast<int>(sizeof(hkMxVector<4>))));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkMxVector_4_ctor

// @f4 0x14182d050
namespace ns_hkPointerMap_remove_u_int64 {
void hkMapBase_remove_u_int64(void*, void*);

void* hkPointerMap_remove_u_int64(void* apArg1, void* apArg2)
{
    hkMapBase_remove_u_int64(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkPointerMap_remove_u_int64

// @f4 0x14182d140
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14182d140 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[1];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d140
template <>
hkResult hkArray<Elem, Alloc_14182d140>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d140::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_reserve

// @f4 0x14182d1a0
namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_reserve {
struct HashSlot_141826190;
struct HashTable_141826190;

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

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141826190*,void*,HashTable_141826190*,int,int);

HashSlot* hkArray_unsigned_int_hkContainerTempAllocator_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141826190*)slot, &hkContainerTempAllocator_s_alloc, (HashTable_141826190*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerTempAllocator_reserve

// @f4 0x14182d200
namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14182d200 {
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d200
template <>
hkResult hkArray<Elem, Alloc_14182d200>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d200::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkgpConvexHullImpl_Triangle_hkContainerHeapAllocator_reserve

// @f4 0x14182d260
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_reserve {
struct HashSlot_141826190;
struct HashTable_141826190;
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_14182d260
{
    uint32_t value;
};

struct HashTable_14182d260
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(HashSlot_141826190*, void*, HashTable_141826190*, int, int);

HashSlot_14182d260* hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_reserve(HashTable_14182d260* table, HashSlot_14182d260* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141826190*>((HashSlot_1414b1e40*)slot), reinterpret_cast<char*>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<HashTable_141826190*>((HashTable_1414b1e40*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_reserve

// @f4 0x14182d2c0
namespace ns_hkArray_EdgeData_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14182d2c0 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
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
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d2c0
template <>
hkResult hkArray<Elem, Alloc_14182d2c0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d2c0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_EdgeData_hkContainerTempAllocator_reserve

// @f4 0x14182d320
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_14182d320 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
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
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x14182d320
template <>
hkResult hkArray<Elem, Alloc_14182d320>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_14182d320::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_reserve

// @f4 0x14182d3b0
namespace ns_hkArray_reserveExactly_hkgpConvexHull {
struct HashSlot_141826190;
struct HashTable_141826190;

extern uint8_t hkContainerHeapAllocator_s_alloc[];

struct SourceObject {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    int length;
};
void hkArrayUtil_reserve(HashSlot_141826190*, void*, HashTable_141826190*, int, int);

int* hkArray_reserveExactly_hkgpConvexHull(SourceObject* source, int* out, int limit)
{
    int length = source->length & 0x3fffffff;
    if (length < limit) {
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141826190*>(out), reinterpret_cast<int*>(hkContainerHeapAllocator_s_alloc), reinterpret_cast<HashTable_141826190*>(source), limit, 0x18);
        return out;
    }
    *out = 0;
    return out;
}
}   // namespace ns_hkArray_reserveExactly_hkgpConvexHull

// @f4 0x14182d400
namespace ns_hkArray_reserveExactly_hkgpConvexHull_2 {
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

class hkgpConvexHullImpl { public: struct SortedTriangle; };
// src: PC_PDB_2019 0x14182d400
template <>
hkResult hkArray<hkgpConvexHullImpl::SortedTriangle, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if ((m_capacityAndFlags & 0x3fffffff) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, 16);
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_hkgpConvexHull_2

// @f4 0x14182d450
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull();
};

struct Object2
{
    uint8_t pad0[0x1008];
    Object3* m1008; // +0x1008
    void* m1010; // +0x1010
};

struct Object3
{
    int8_t pad0[0x1010];
    void* m1010; // +0x1010
};

struct Object4
{
    uint8_t pad0[0x1008];
    void* m1008; // +0x1008
    Object5* m1010; // +0x1010
};

struct Object5
{
    bool pad0[0x1008];
    void* m1008; // +0x1008
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

unsigned int Object::hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull()
{
    if ((&this->m0)[0] != 0)
    {
        do
        {
            Object4* value6;
            if (this->m0->m1008)
            {
                void* value = this->m0;
                this->m0->m1008->m1010 = this->m0->m1010;
                value6 = (Object4*)value;
            }
            else
            {
                void* value3 = this->m0;
                value6 = (Object4*)value3;
                this->m0 = (Object2*)this->m0->m1010;
            }
            if (value6->m1010 != 0)
            {
                value6->m1010->m1008 = value6->m1008;
            }
            ((Object6*)hkContainerHeapAllocator_s_alloc)->vf2(value6, 4128);
        } while (this->m0);
        this->m8 = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull

// @f4 0x14182d4e0
namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0;
    void* m8;
    int m10;
    int hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2();
};

struct Object2
{
    uint8_t pad0[0xa08];
    Object3* ma08;
    void* ma10;
};

struct Object3
{
    uint8_t pad0[0xa10];
    void* ma10;
};

struct Object4
{
    uint8_t pad0[0xa08];
    void* ma08;
    Object5* ma10;
};

struct Object5
{
    uint8_t pad0[0xa08];
    void* ma08;
};

struct Object6
{
    virtual void vf0() throw();
    virtual void vf1();
    virtual void vf2(void*, int32_t);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

int Object::hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2()
{
    if (this->m0)
    {
        do
        {
            Object4* value6;
            if (this->m0->ma08 != 0) {
                void* value = this->m0;
                value6 = (Object4*)value;
                this->m0->ma08->ma10 = this->m0->ma10;
            } else {
                void* value3 = this->m0;
                this->m0 = (Object2*)this->m0->ma10;
                value6 = (Object4*)value3;
            }
            if (0 != value6->ma10)
            {
                value6->ma10->ma08 = value6->ma08;
            }
            Object6* t1 = (Object6*)hkContainerHeapAllocator_s_alloc;
            t1->vf2(value6, 0xa20);
        } while ((&this->m0)[0]);
        (&this->m8)[0] = 0;
        this->m10 = 0;
        return 0;
    }
    this->m8 = 0;
    this->m10 = 0;
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2

// @f4 0x14182d570
namespace ns_hkgpAbstractMesh_reset_hkgpConvexHull {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x17];
    unsigned char m28; // +0x28
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(void*);

void hkgpAbstractMesh_reset_hkgpConvexHull(Object* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull_2(&apArg1->m10);
    hkgpAbstractMeshDefinitions_List_reset_hkgpConvexHull(&apArg1->m28);
}
}   // namespace ns_hkgpAbstractMesh_reset_hkgpConvexHull

// @f4 0x14182df20
namespace ns_hkMatrix4f_setMul {
// src: PC_PDB_2019 0x14182df20

void hkMatrix4f_setMul( hkMatrix4f* self, const hkMatrix4f& a, const hkMatrix4f& b )
{
	hkVector4f col0, col1, col2, col3;

	col0.setMul( b.getColumn<0>().getComponent<0>(), a.getColumn<0>() );
	col1.setMul( b.getColumn<1>().getComponent<0>(), a.getColumn<0>() );
	col2.setMul( b.getColumn<2>().getComponent<0>(), a.getColumn<0>() );
	col3.setMul( b.getColumn<3>().getComponent<0>(), a.getColumn<0>() );

	col0.addMul( b.getColumn<0>().getComponent<1>(), a.getColumn<1>() );
	col1.addMul( b.getColumn<1>().getComponent<1>(), a.getColumn<1>() );
	col2.addMul( b.getColumn<2>().getComponent<1>(), a.getColumn<1>() );
	col3.addMul( b.getColumn<3>().getComponent<1>(), a.getColumn<1>() );

	col0.addMul( b.getColumn<0>().getComponent<2>(), a.getColumn<2>() );
	col1.addMul( b.getColumn<1>().getComponent<2>(), a.getColumn<2>() );
	col2.addMul( b.getColumn<2>().getComponent<2>(), a.getColumn<2>() );
	col3.addMul( b.getColumn<3>().getComponent<2>(), a.getColumn<2>() );

	col0.addMul( b.getColumn<0>().getComponent<3>(), a.getColumn<3>() );
	col1.addMul( b.getColumn<1>().getComponent<3>(), a.getColumn<3>() );
	col2.addMul( b.getColumn<2>().getComponent<3>(), a.getColumn<3>() );
	col3.addMul( b.getColumn<3>().getComponent<3>(), a.getColumn<3>() );

	self->setColumn<0>( col0 );
	self->setColumn<1>( col1 );
	self->setColumn<2>( col2 );
	self->setColumn<3>( col3 );
}
}   // namespace ns_hkMatrix4f_setMul
