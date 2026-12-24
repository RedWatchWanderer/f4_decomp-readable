// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1415355a0
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape {
// A per-lane comparison result (all bits set where true).
struct LaneMask {
    __m128 mask;

    void SetLessEqual(const __m128& a_left, const __m128& a_right) { mask = _mm_cmple_ps(a_left, a_right); }
    void SetAnd(const LaneMask& a_left, const LaneMask& a_right) { mask = _mm_and_ps(a_left.mask, a_right.mask); }
    int AllXYZ() const { return (_mm_movemask_ps(mask) & 7) == 7; }
};

// A SIMD vector (x, y, z, unused).
struct Vector {
    __m128 quad;

    void SetMin(const Vector& a_left, const Vector& a_right) { quad = _mm_min_ps(a_left.quad, a_right.quad); }
    void SetMax(const Vector& a_left, const Vector& a_right) { quad = _mm_max_ps(a_left.quad, a_right.quad); }
    void SetSelect(const LaneMask& a_mask, const Vector& a_true, const Vector& a_false)
    {
        quad = _mm_or_ps(_mm_and_ps(a_mask.mask, a_true.quad), _mm_andnot_ps(a_mask.mask, a_false.quad));
    }
};

// Two corners of a box.
struct BoxCorners {
    Vector lower;
    Vector upper;
};

// A pair of boxes: a reference box (+0x10, +0x20) and bounds that are clipped against it (+0x30, +0x40).
struct BoxClip {
    Vector unk00;
    Vector referenceLower;
    Vector referenceUpper;
    Vector clipUpper;
    Vector clipLower;

    int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape(const BoxCorners& a_box);
};

// Per axis: where the reference box does not reach a_box, the clip bounds are widened to a_box's corner; true when the
// boxes overlap on x, y and z.
int BoxClip::hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape(const BoxCorners& a_box)
{
    LaneMask upperInside;
    upperInside.SetLessEqual(referenceLower.quad, a_box.upper.quad);
    LaneMask lowerInside;
    lowerInside.SetLessEqual(a_box.lower.quad, referenceUpper.quad);
    Vector widenedUpper;
    widenedUpper.SetMax(clipUpper, a_box.upper);
    Vector widenedLower;
    widenedLower.SetMin(clipLower, a_box.lower);
    clipUpper.SetSelect(upperInside, clipUpper, widenedUpper);
    clipLower.SetSelect(lowerInside, clipLower, widenedLower);
    LaneMask overlap;
    overlap.SetAnd(upperInside, lowerInside);
    return overlap.AllXYZ();
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape

// @f4 0x141535610
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape_2 {
// A per-lane comparison result (all bits set where true).
struct LaneMask {
    __m128 mask;

    void SetLessEqual(const __m128& a_left, const __m128& a_right) { mask = _mm_cmple_ps(a_left, a_right); }
    void SetAnd(const LaneMask& a_left, const LaneMask& a_right) { mask = _mm_and_ps(a_left.mask, a_right.mask); }
    int AllXYZ() const { return (_mm_movemask_ps(mask) & 7) == 7; }
};

// A SIMD vector (x, y, z, unused).
struct Vector {
    __m128 quad;

    void SetMin(const Vector& a_left, const Vector& a_right) { quad = _mm_min_ps(a_left.quad, a_right.quad); }
    void SetMax(const Vector& a_left, const Vector& a_right) { quad = _mm_max_ps(a_left.quad, a_right.quad); }
    void SetSelect(const LaneMask& a_mask, const Vector& a_true, const Vector& a_false)
    {
        quad = _mm_or_ps(_mm_and_ps(a_mask.mask, a_true.quad), _mm_andnot_ps(a_mask.mask, a_false.quad));
    }
};

// Two corners of a box.
struct BoxCorners {
    Vector lower;
    Vector upper;
};

// A pair of boxes: a reference box (+0x10, +0x20) and bounds that are clipped against it (+0x30, +0x40).
struct BoxClip {
    Vector unk00;
    Vector referenceLower;
    Vector referenceUpper;
    Vector clipUpper;
    Vector clipLower;

    int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape_2(const BoxCorners& a_box);
};

// Per axis: where the reference box does not reach a_box, the clip bounds are widened to a_box's corner; true when the
// boxes overlap on x, y and z.
int BoxClip::hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape_2(const BoxCorners& a_box)
{
    LaneMask upperInside;
    upperInside.SetLessEqual(referenceLower.quad, a_box.upper.quad);
    LaneMask lowerInside;
    lowerInside.SetLessEqual(a_box.lower.quad, referenceUpper.quad);
    Vector widenedUpper;
    widenedUpper.SetMax(clipUpper, a_box.upper);
    Vector widenedLower;
    widenedLower.SetMin(clipLower, a_box.lower);
    clipUpper.SetSelect(upperInside, clipUpper, widenedUpper);
    clipLower.SetSelect(lowerInside, clipLower, widenedLower);
    LaneMask overlap;
    overlap.SetAnd(upperInside, lowerInside);
    return overlap.AllXYZ();
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpDynamicCompoundShape_2

// @f4 0x141535c00
namespace ns_hkcdTreeQueries_rayCastExternal_hknpDynamicCompoundShape {
struct hkMemoryAllocator {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkContainerHeapAllocator_s_alloc[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);
void __fastcall hkLifoAllocator_slowBlockFree(void* lifo, void* ptr, int32_t numBytes);
void __fastcall hkcdTreeQueries_unary_hknpDynamicCompoundShape_13(const void* tree, void* stack, void* wrapper);
}

struct Elem {
    uint8_t raw[2];
};

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem))) + 0x7f) & ~0x7f;
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            hkLifoAllocator_slowBlockFree(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem)));
        }
    }
};

struct Ray {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper {
    void* collector;
    uint64_t pad08;
    Ray ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141535c00
void hkcdTreeQueries_rayCast(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray stack(0x40);
    hkcdTreeQueries_unary_hknpDynamicCompoundShape_13(tree, &stack, &w);
}
}   // namespace ns_hkcdTreeQueries_rayCastExternal_hknpDynamicCompoundShape

// @f4 0x14153b030
namespace ns_hkArray_dtor_hknpDynamicCompoundShape {
// Empties an hkArray of 48-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element48
{
    unsigned char unknown000[0x30];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_dtor_hknpDynamicCompoundShape();

    Element48* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_dtor_hknpDynamicCompoundShape()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element48));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_dtor_hknpDynamicCompoundShape

// @f4 0x14153b090
namespace ns_hkArray_dtor_hknpDynamicCompoundShape_2 {
// Container heap allocator singleton. Its vtable's fifth entry releases a block. // src: PDB 1.10.155
struct AllocatorVTable {
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
    AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// One SAHBin owns a small array of 16-bit node indices. // src: PDB 1.10.155
struct SAHBin {
    void* m_data;            // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    __int64 unk38;
};

struct SAHBinArray {
    SAHBin* m_data;            // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0c
};

// Destroys an array of SAHBin, freeing each bin's node array and then the array itself.
// src: PDB 1.10.155 (hkArray<hkcdDynamicTree::Tree<DynamicStorage16>::SAHBin,hkContainerHeapAllocator>::~hkArray)
void hkArray_dtor_hknpDynamicCompoundShape_2(SAHBinArray* array)
{
    SAHBin* bins = array->m_data;
    int last = array->m_size - 1;
    __int64 index = last;
    if (last >= 0)
    {
        do
        {
            SAHBin* bin = &bins[index];
            int capacity = bin->m_capacityAndFlags;
            bin->m_size = 0;
            if (capacity >= 0)
            {
                hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, bin->m_data, 2 * (capacity & 0x3fffffff));
            }
            bin->m_data = nullptr;
            bin->m_capacityAndFlags = 0x80000000;
            --index;
        } while (index >= 0);
    }

    uint32_t outerCapacity = array->m_capacityAndFlags;
    array->m_size = 0;
    if ((int)outerCapacity >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, array->m_data, (outerCapacity & 0x3fffffff) * 64);
    }
    array->m_data = nullptr;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hknpDynamicCompoundShape_2

// @f4 0x14153b150
namespace ns_hkArray_dtor_hknpDynamicCompoundShape_3 {
class hkMemoryAllocator {
public:
    virtual void f0() throw();
    virtual void f1() throw();
    virtual void f2() throw();
    virtual void f3() throw();
    virtual void bufFree(void* p, int32_t numBytes) throw();
};
struct hkContainerHeapAllocator;
extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
static inline hkMemoryAllocator& ContainerHeap() throw() {
    return *(hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc;
}

template <class T>
class hkArray {
public:
    T* data;
    int32_t size;
    int32_t capacityAndFlags;

    hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    ~hkArray() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
        if (capacityAndFlags >= 0) {
            ContainerHeap().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
    void clear() throw() {
        for (int32_t i = size - 1; i >= 0; --i) {
            data[i].~T();
        }
        size = 0;
    }
};

struct Entry24 {
    hkArray<uint16_t> items;
    uint32_t extra0;
    uint32_t extra1;
};

void hkArray_dtor_hknpDynamicCompoundShape_3(hkArray<Entry24>* array) throw()
{
    Entry24* base = array->data;
    for (int32_t i = array->size - 1; i >= 0; --i) {
        base[i].~Entry24();
    }
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        ContainerHeap().bufFree(array->data, (array->capacityAndFlags & 0x3fffffff) * sizeof(Entry24));
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hknpDynamicCompoundShape_3

// @f4 0x14153b250
namespace ns_hkInplaceArray_unsigned_short_64_hkContainerHeapAllocator_dtor {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkInplaceArray_unsigned_short_64_hkContainerHeapAllocator_dtor(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkInplaceArray_unsigned_short_64_hkContainerHeapAllocator_dtor

// @f4 0x14153b2b0
namespace ns_hkInplaceArray_dtor_hknpDynamicCompoundShape {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkInplaceArray_dtor_hknpDynamicCompoundShape(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 0x30);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkInplaceArray_dtor_hknpDynamicCompoundShape

// @f4 0x14153b310
namespace ns_hkLocalArray_unsigned_short_dtor {
// hkLocalArray_unsigned_short_dtor: releases a temporary buffer allocated from the Havok
// per-thread stack allocator, then releases the heap block of a two-byte
// element array.  src: reasoned name (Havok allocator idioms).

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkThreadMemory thread-local index

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkThreadMemory;

void hkLifoAllocator_slowBlockFree(hkThreadMemory* memory, void* p, int numBytes);

struct hkThreadMemory
{
    void* m_allocator;    // 0x00
    void* m_allocator2;   // 0x08
    int m_stackSize;      // 0x10
    char* m_stack;        // 0x18
    void* m_unknown;      // 0x20
    char* m_stackBase;    // 0x28

    void deallocate(void* p, int numBytes)
    {
        int aligned = (numBytes + 0xf) & ~0xf;
        if (numBytes <= m_stackSize
            && (char*)p + aligned == m_stack
            && m_stackBase != p)
        {
            m_stack = (char*)p;
        }
        else
        {
            hkLifoAllocator_slowBlockFree(this, p, aligned);
        }
    }
};

struct hkMemoryAllocator
{
    virtual void blockAlloc();             // 0x00
    virtual void blockFree();              // 0x08
    virtual void bufAlloc();               // 0x10
    virtual void bufFree();                // 0x18
    virtual void freeBlock(void* p, int numBytes);  // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::Allocator

struct hkArrayBase
{
    uint16_t* m_data;            // 0x00
    int m_size;                  // 0x08
    int m_capacityAndFlags;      // 0x0c

    void deallocate()
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        if (!(m_capacityAndFlags & 0x80000000))
        {
            allocator->freeBlock(m_data, (m_capacityAndFlags & 0x3fffffff) * 2);
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    void clearAndDeallocate()
    {
        m_size = 0;
        deallocate();
    }
};

struct hkTempArray
{
    hkArrayBase m_array;      // 0x00
    void* m_temp;             // 0x10
    int m_tempCount;          // 0x18
};

void hkLocalArray_unsigned_short_dtor(hkTempArray* self)
{
    void* temp = self->m_temp;

    if (temp == self->m_array.m_data)
    {
        self->m_array.m_size = 0;
    }

    int count = self->m_tempCount;
    int numBytes = (count * 2 + 0x7f) & ~0x7f;
    hkThreadMemory* memory = (hkThreadMemory*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    memory->deallocate(temp, numBytes);

    self->m_array.clearAndDeallocate();
}
}   // namespace ns_hkLocalArray_unsigned_short_dtor

// @f4 0x14153b3d0
namespace ns_hkcdDynamicTree_DefaultTree32Storage_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DefaultTree32Storage_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkcdDynamicTree_DefaultTree32Storage_dtor

// @f4 0x14153b430
namespace ns_hkcdDynamicTree_DynamicStorage16_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DynamicStorage16_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage16_dtor

// @f4 0x14153b490
namespace ns_hkcdDynamicTree_Tree_SAHBin_dtor_hknpDynamicCompoundShape {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkcdDynamicTree_Tree_SAHBin_dtor_hknpDynamicCompoundShape(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_dtor_hknpDynamicCompoundShape

// @f4 0x14153b4f0
namespace ns_hkcdDynamicTree_Tree_SAHTask_dtor_hknpDynamicCompoundShape {
struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkcdDynamicTree_Tree_SAHTask_dtor_hknpDynamicCompoundShape(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 2);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_dtor_hknpDynamicCompoundShape

// @f4 0x14153b5c0
namespace ns_hknpDynamicCompoundShapeTree_dtor {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Element
{
    char data[0x20];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

void hknpDynamicCompoundShapeTree_dtor(hkArray<Element>* array)
{
    array->clearAndDeallocate();
}
}   // namespace ns_hknpDynamicCompoundShapeTree_dtor

// @f4 0x14153b620
namespace ns_hknpDynamicCompoundShapeData_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpDynamicCompoundShapeData_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpDynamicCompoundShapeData_operator_new

// @f4 0x14153b650
namespace ns_hkcdDynamicTree_Tree_SAHBin_operator_delete_hknpDynamicCompoundShape {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkcdDynamicTree_Tree_SAHBin_operator_delete_hknpDynamicCompoundShape(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_operator_delete_hknpDynamicCompoundShape

// @f4 0x14153b690
namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_delete_hknpDynamicCompoundShape {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkcdDynamicTree_Tree_SAHTask_operator_delete_hknpDynamicCompoundShape(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_delete_hknpDynamicCompoundShape

// @f4 0x14153b6d0
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_operator_delete_hknpDynamicCompoundShape {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpCompoundShapeInternals_ScaleAndTransformCollector_operator_delete_hknpDynamicCompoundShape(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x50);
    }
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_operator_delete_hknpDynamicCompoundShape

// @f4 0x14153b710
namespace ns_hknpDynamicCompoundShapeData_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpDynamicCompoundShapeData_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpDynamicCompoundShapeData_operator_delete

// @f4 0x14153b790
namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_assign_hknpDynamicCompoundShape {
struct Allocator;struct Vtable {void* slots[3];void* (*Allocate)(Allocator*,int&);void (*Free)(Allocator*,void*,int);};struct Allocator{Vtable* vtable;void* Allocate(int& n){return vtable->Allocate(this,n);}void Free(void* p,int n){vtable->Free(this,p,n);}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array{unsigned short* data;int count,capacity;unsigned short tag;unsigned short unk12;unsigned value;Array& hkcdDynamicTree_Tree_SAHTask_operator_assign_hknpDynamicCompoundShape(const Array&);};
Array& Array::hkcdDynamicTree_Tree_SAHTask_operator_assign_hknpDynamicCompoundShape(const Array& other){
 int cap=capacity&0x3fffffff;
 if(cap<other.count){if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,cap*2);int bytes=other.count*2;data=(unsigned short*)hkContainerHeapAllocator_s_alloc.Allocate(bytes);capacity=bytes/2;}
 int n=other.count;count=n;
 unsigned short* destination=data;const unsigned short* source=other.data;
 for(int i=0;i<n;++i)destination[i]=source[i];
 tag=other.tag;value=other.value;return *this;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_operator_assign_hknpDynamicCompoundShape

// @f4 0x14153b9a0
namespace ns_hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpDynamicCompoundShape {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpDynamicCompoundShape_Struct
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpDynamicCompoundShape_Struct* hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpDynamicCompoundShape(hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpDynamicCompoundShape_Struct* self, uint32_t flags)
{
    uint32_t unk0c = self->unk0c;
    self->unk08 = 0;
    if ((int32_t)unk0c >= 0) {
        void* data = self->unk00;
        void** vtable = *(void***)&hkContainerHeapAllocator_s_alloc;
        uint32_t count = (unk0c & 0x3fffffff) * 2;
        typedef void (*FUN_VTBL)(void*, void*, uint32_t);
        FUN_VTBL func = reinterpret_cast<FUN_VTBL>(vtable[4]);
        func(&hkContainerHeapAllocator_s_alloc, data, count);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
    if (flags & 1) {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* obj = *(void**)((uint8_t*)tls + 0x58);
        void** vtable = *(void***)obj;
        typedef void (*FUN_VTBL2)(void*, void*, uint32_t);
        FUN_VTBL2 func = reinterpret_cast<FUN_VTBL2>(vtable[2]);
        func(obj, self, 0x40);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHBin_scalar_deleting_dtor_hknpDynamicCompoundShape

// @f4 0x14153ba20
namespace ns_hkcdDynamicTree_Tree_SAHTask_scalar_deleting_dtor_hknpDynamicCompoundShape {
extern "C" void* imp_TlsGetValue;
extern "C" void* hkContainerHeapAllocator_s_alloc;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t flags;
};

extern "C" Cls* hkcdDynamicTree_Tree_SAHTask_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    uint32_t r8d = self->flags;
    self->unk08 = 0;
    if (static_cast<int32_t>(r8d) >= 0) {
        void* data = self->data;
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        r8d &= 0x3FFFFFFF;
        r8d += r8d;
        reinterpret_cast<void(__fastcall*)(void*, void*, uint32_t)>(vtbl[4])(&hkContainerHeapAllocator_s_alloc, data, r8d);
    }
    self->data = nullptr;
    self->flags = 0x80000000;
    if (flags & 1) {
        void* tls = reinterpret_cast<void*(__stdcall*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<void(__fastcall*)(void*, Cls*, uint32_t)>(vtbl[2])(obj, self, 0x18);
    }
    return self;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_scalar_deleting_dtor_hknpDynamicCompoundShape

// @f4 0x14153baa0
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_scalar_deleting_dtor_hknpDynamicCompoundShape {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HknpCompoundShapeInternalsHknpDynamicCompoundShapeInternalsScaleAndTransformCollector; REASONED destroys the object and conditionally releases its storage.
void* DeleteHknpCompoundShapeInternalsHknpDynamicCompoundShapeInternalsScaleAndTransformCollector(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        const uint32_t size = 80;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_scalar_deleting_dtor_hknpDynamicCompoundShape

// @f4 0x14153bae0
namespace ns_hknpDynamicCompoundShapeData_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hknpDynamicCompoundShapeData_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x38;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace ns_hknpDynamicCompoundShapeData_scalar_deleting_dtor

// @f4 0x14153bbc0
namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_clearAndDeallocate {
struct Element { const char* name; int type; const char* valueClass; int flags; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkcdDynamicTree_Codec32_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkcdDynamicTree_Codec32_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_clearAndDeallocate

// @f4 0x14153bc20
namespace ns_hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape(MemoryInterface& memory);
};
void Buffer::hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*48);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape

// @f4 0x14153bc70
namespace ns_hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape_2 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x14153bc70
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    template<typename DynamicStorage16AGE>
    struct Tree : public DynamicStorage16AGE
    {
        typedef typename DynamicStorage16AGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape_2

// @f4 0x14153bd40
namespace ns_hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape_3 {
// Vtable of a memory allocator; the fifth entry releases a block. // src: PDB 1.10.155
struct AllocatorVTable
{
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

// An allocator object: its first member is the vtable pointer. // src: PDB 1.10.155
struct HeapAllocator
{
    AllocatorVTable* vtable;
};

// Container heap allocator singleton. // src: PDB 1.10.155
extern HeapAllocator hkContainerHeapAllocator_s_alloc;

// One work item: an array of pending nodes followed by bookkeeping. // src: PDB 1.10.155
struct SAHTask
{
    void* m_data;                // 0x0
    int m_size;                  // 0x8
    int m_capacityAndFlags;      // 0xc
    __int64 m_unused0;           // 0x10
};

// Header of the work-item array. // src: PDB 1.10.155
struct TaskArray
{
    SAHTask* m_data;             // 0x0
    int m_size;                  // 0x8
    int m_capacityAndFlags;      // 0xc
};

// hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHTask>::_clearAndDeallocate // src: PDB 1.10.155
void hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape_2(TaskArray* array, HeapAllocator* alloc)
{
    SAHTask* tasks = array->m_data;
    int remaining = array->m_size - 1;
    __int64 index = remaining;
    if (remaining >= 0)
    {
        do
        {
            SAHTask* task = &tasks[index];
            int capacity = task->m_capacityAndFlags;
            task->m_size = 0;
            if (capacity >= 0)
                hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, task->m_data, 2 * (capacity & 0x3fffffff));
            task->m_data = nullptr;
            task->m_capacityAndFlags = 0x80000000;
            --index;
        } while (index >= 0);
    }

    int capacityAndFlags = array->m_capacityAndFlags;
    array->m_size = 0;
    if (capacityAndFlags >= 0)
        alloc->vtable->bufFree(alloc, array->m_data, 24u * (capacityAndFlags & 0x3fffffff));
    array->m_data = nullptr;
    array->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpDynamicCompoundShape_3

// @f4 0x14153be10
namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_expandBy {
// src: reasoned name
struct Element20 {
    char unknown00[0x20];
};

// A growable array: data, size, then capacity with two flag bits on top.  src: modding community (Scaleform ArrayData)
struct ArrayData20 {
    Element20* data;
    int size;
    int capacity;

    Element20* hkArrayBase_hkcdDynamicTree_Codec32_expandBy(void* heap, int count);
};

// The array's allocation policy (stateless).  src: reasoned name
struct ArrayAllocator {
    void hkArrayUtil_reserve(void* heap, void* array, int capacity, int elementSize);
};

// Appends `count` uninitialised elements and returns the first of them.
Element20* ArrayData20::hkArrayBase_hkcdDynamicTree_Codec32_expandBy(void* heap, int count)
{
    int oldSize = size;
    int needed = oldSize + count;
    int cap = capacity & 0x3fffffff;
    if (cap < needed) {
        int grown = cap * 2;
        if (needed < grown)
            needed = grown;
        ArrayAllocator allocator;
        allocator.hkArrayUtil_reserve(heap, this, needed, sizeof(Element20));
    }
    size += count;
    return data + oldSize;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_expandBy

// @f4 0x14153be80
namespace ns_hkArrayBase_expandBy_hknpDynamicCompoundShape {
// src: Havok (hkArrayBase<T>::_expandBy for a 48-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x30];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase14153be80
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase14153be80<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

template class hkArrayBase14153be80<Element>;
}   // namespace ns_hkArrayBase_expandBy_hknpDynamicCompoundShape

// @f4 0x14153bef0
namespace ns_hkArrayBase_unsigned_short_expandOne {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Adds one item at the end (growing the block when full) and returns it.  src: modding community (Buffout 4 PDB)
template <>
uint16_t& hkArrayBase<uint16_t>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(allocator, this, sizeof(uint16_t));
    }
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_unsigned_short_expandOne

// @f4 0x14153bf40
namespace ns_hkArrayBase_expandOne_hknpDynamicCompoundShape {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArrayBase_expandOne_hknpDynamicCompoundShape(Array* array, void* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(source, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_expandOne_hknpDynamicCompoundShape

// @f4 0x14153bf90
namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkcdDynamicTree_Codec32_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x20);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_Codec32_reserve

// @f4 0x14153bfe0
namespace ns_hkArrayBase_reserve_hknpDynamicCompoundShape {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hknpDynamicCompoundShape(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x30);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hknpDynamicCompoundShape
