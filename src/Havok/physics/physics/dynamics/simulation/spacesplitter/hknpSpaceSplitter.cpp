// Functions of Havok/physics/physics/dynamics/simulation/spacesplitter/hknpSpaceSplitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>
#include <new>

// @f4 0x141778230
namespace ns_hknpDynamicSpaceSplitter_updateCenters {
struct ClusterNode
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    int32_t counts[17];
    __m128 points[16];
};

extern "C" __m128 g_vectorfConstants_35_m128_f32_0;
extern "C" __m128 g_vectorfConstants_14_m128_f32_0;
extern "C" __m128 g_vectorfConstants_15_m128_f32_0;

void hknpDynamicSpaceSplitter_updateCenters(ClusterNode* node, int32_t count)
{
    int32_t minIndex = -1;
    int32_t total = 0;
    int32_t i = count - 1;
    int32_t maxCount = 0;
    int32_t positiveCount = 0;
    int32_t minCount = 0x7fffffff;
    int32_t maxIndex = minIndex;
    int32_t emptyIndex = minIndex;

    for (; i >= 0; --i)
    {
        int32_t value = node->counts[i];
        if (value > 0)
        {
            total += value;
            ++positiveCount;
            if (value > maxCount)
            {
                maxCount = value;
                maxIndex = i;
            }
            if (value <= minCount)
            {
                minCount = value;
                minIndex = i;
            }
        }
        else
        {
            emptyIndex = i;
        }
    }

    int32_t average = total >> 3;
    int32_t limit = 1;
    int32_t candidate = count;
    if (average < candidate)
        candidate = average;
    if (candidate > limit)
        limit = candidate;

    if (positiveCount > limit)
    {
        int32_t moved = node->counts[minIndex];
        node->counts[minIndex] = 0;
        node->counts[maxIndex] += moved;
    }
    else if (positiveCount < limit)
    {
        if (maxCount > 14)
        {
            __m128 color = _mm_mul_ps(g_vectorfConstants_35_m128_f32_0, g_vectorfConstants_14_m128_f32_0);
            color = _mm_add_ps(color, node->points[maxIndex]);
            node->points[emptyIndex] = color;
            int32_t halfCount = maxCount >> 1;
            node->counts[maxIndex] = halfCount;
            node->counts[emptyIndex] = halfCount;
        }
    }

    for (int32_t index = 0; index < count; ++index)
    {
        if (node->counts[index] == 0)
            node->points[index] = g_vectorfConstants_15_m128_f32_0;
    }
}
}   // namespace ns_hknpDynamicSpaceSplitter_updateCenters

// @f4 0x141778370
namespace ns_calc4DistsSquared {
// src: PC_PDB_2019 0x141778370
void calc4DistsSquared(const __m128& v, const __m128& a0, const __m128& a1, const __m128& a2, const __m128& a3, __m128& distOut)
{
    __m128 origin = v;
    __m128 d0 = _mm_sub_ps(a0, origin);
    __m128 d1 = _mm_sub_ps(a1, origin);
    __m128 d2 = _mm_sub_ps(a2, origin);
    __m128 d3 = _mm_sub_ps(a3, origin);

    d0 = _mm_mul_ps(d0, d0);
    d1 = _mm_mul_ps(d1, d1);
    d2 = _mm_mul_ps(d2, d2);
    d3 = _mm_mul_ps(d3, d3);

    __m128 lo01 = _mm_shuffle_ps(d0, d1, 0x44);
    __m128 hi01 = _mm_shuffle_ps(d0, d1, 0xee);
    __m128 lo23 = _mm_shuffle_ps(d2, d3, 0x44);
    __m128 hi23 = _mm_shuffle_ps(d2, d3, 0xee);

    __m128 xs = _mm_shuffle_ps(lo01, lo23, 0x88);
    __m128 ys = _mm_shuffle_ps(lo01, lo23, 0xdd);
    __m128 zs = _mm_shuffle_ps(hi01, hi23, 0x88);

    distOut = _mm_add_ps(zs, _mm_add_ps(ys, xs));
}
}   // namespace ns_calc4DistsSquared

// @f4 0x141778500
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

class hknpSpaceSplitter {
public:
    struct Link {
        uint16_t m_value;
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

// src: PC_PDB_2019 0x141778500
template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray() {
    this->_clearAndDeallocate(Allocator().get(this));
}

template hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_dtor

// @f4 0x141778570
namespace ns_hknpDynamicSpaceSplitter_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hknpSpaceSplitter_vftable[];
extern const void* const hkBaseObject_vftable[];

struct SplitterBuffer {
    const void* const* vtable;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hknpDynamicSpaceSplitter_dtor(SplitterBuffer* buffer)
{
    const void* const** vtableSlot = &buffer->vtable;
    *vtableSlot = hknpSpaceSplitter_vftable;
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpDynamicSpaceSplitter_dtor

// @f4 0x1417785e0
namespace ns_hknpGridSpaceSplitter_dtor {
struct hkMemoryAllocator;

struct hkMemoryAllocatorVtbl
{
    void* slots[4];
    void (*BufFree)(hkMemoryAllocator* self, void* memory, int bytes);   // 0x20
};

struct hkMemoryAllocator
{
    hkMemoryAllocatorVtbl* vtbl;
    void BufFree(void* memory, int bytes) { vtbl->BufFree(this, memory, bytes); }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

struct hkSplitArray
{
    void* data;                 // 0x08
    int size;                   // 0x10
    int capacityAndFlags;       // 0x14

    ~hkSplitArray() throw()
    {
        size = 0;
        if (capacityAndFlags >= 0)
            hkContainerHeapAllocator_s_alloc.BufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    virtual ~hknpSpaceSplitter() throw() {}
    hkSplitArray splits;  // 0x08
};

// src: PC_PDB_2019 0x1417785e0
class hknpGridSpaceSplitter : public hknpSpaceSplitter
{
public:
    virtual ~hknpGridSpaceSplitter() throw();
    char pad18[0x90 - 0x18];
};

hknpGridSpaceSplitter::~hknpGridSpaceSplitter() throw()
{
}
}   // namespace ns_hknpGridSpaceSplitter_dtor

// @f4 0x141778650
namespace ns_hknpSingleCellSpaceSplitter_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
extern const void* const hknpSpaceSplitter_vftable[];
extern const void* const hkBaseObject_vftable[];

struct SplitterBuffer {
    const void* const* vtable;
    void* data;
    uint32_t field10;
    int32_t count;
};

void hknpSingleCellSpaceSplitter_dtor(SplitterBuffer* buffer)
{
    const void* const** vtableSlot = &buffer->vtable;
    *vtableSlot = hknpSpaceSplitter_vftable;
    int32_t count = buffer->count;
    buffer->field10 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 2;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hknpSingleCellSpaceSplitter_dtor

// @f4 0x141778730
namespace ns_hknpDynamicSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    Object* allocator;
};

void hknpDynamicSpaceSplitter_operator_delete(void* object)
{
    if (object == 0)
        return;

    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    Object* allocator = context->allocator;
    allocator->unk10(object, 0x170);
}
}   // namespace ns_hknpDynamicSpaceSplitter_operator_delete

// @f4 0x141778770
namespace ns_hknpGridSpaceSplitter_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpGridSpaceSplitter_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return;
}
}   // namespace ns_hknpGridSpaceSplitter_operator_delete

// @f4 0x1417787b0
namespace ns_hknpSingleCellSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpSingleCellSpaceSplitter_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hknpSingleCellSpaceSplitter_operator_delete

// @f4 0x1417787f0
namespace ns_hknpSpaceSplitter_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpSpaceSplitter_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hknpSpaceSplitter_operator_delete

// @f4 0x141778840
namespace ns_hknpDynamicSpaceSplitter_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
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
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpDynamicSpaceSplitter_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x170);
    }
    return apArg1;
}
}   // namespace ns_hknpDynamicSpaceSplitter_scalar_deleting_dtor

// @f4 0x1417788e0
namespace ns_hknpGridSpaceSplitter_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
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
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpGridSpaceSplitter_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x90);
    }
    return apArg1;
}
}   // namespace ns_hknpGridSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778980
namespace ns_hknpSingleCellSpaceSplitter_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
    int m14; // +0x14
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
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
    virtual void vf2(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpSpaceSplitter_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpSingleCellSpaceSplitter_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hknpSpaceSplitter_vftable;
    int value = (&apArg1->m14)[0];
    apArg1->m10 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m8, (value & 0x3fffffff) + (value & 0x3fffffff));
    }
    apArg1->m8 = 0;
    apArg1->m14 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x28);
    }
    return apArg1;
}
}   // namespace ns_hknpSingleCellSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778a20
namespace ns_hknpSpaceSplitter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkMemoryAllocatorR
{
public:
    virtual ~hkMemoryAllocatorR();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocatorR& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocatorR* m_heap;          // 0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpSpaceSplitter : public hkBaseObject
{
public:
    struct Link { short pad; };

    virtual ~hknpSpaceSplitter() throw() {}

    static void operator delete(void* p, size_t nbytes)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, (int)nbytes);
    }

    void* hknpSpaceSplitter_scalar_deleting_dtor(uint32_t flags);

    hkArray<Link> m_linksSortedForMultithreadedSolving;     // 0x08
    unsigned int m_type;                                    // 0x18
    int m_numGridCells;                                     // 0x1c
    int m_numLinks;                                         // 0x20
};

// src: PC_PDB_2019 0x141778a20
void* hknpSpaceSplitter::hknpSpaceSplitter_scalar_deleting_dtor(uint32_t flags)
{
    this->hknpSpaceSplitter::~hknpSpaceSplitter();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}
}   // namespace ns_hknpSpaceSplitter_scalar_deleting_dtor

// @f4 0x141778ac0
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_clearAndDeallocate {
// src: PC_PDB_2019 0x141778ac0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141778ac0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_clearAndDeallocate

// @f4 0x141778b20
namespace ns_hkArrayBase_unsigned_char_pushBack_hknpSpaceSplitter {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141778b20
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned char>::_pushBack(hkMemoryAllocator& alloc, unsigned char const& t);
}   // namespace ns_hkArrayBase_unsigned_char_pushBack_hknpSpaceSplitter

// @f4 0x141778b70
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl
// src: PC_PDB_2019 0x1414e1240 (the real name: void hkArrayBase<struct hknpMotionPropertiesId>::_pushBack(class hkMemoryAllocator &,struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_pushBack (src: PC_PDB_2019 0x1414e1240); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

template void hkArrayBase<hknpMotionPropertiesId>::_pushBack(hkMemoryAllocator& alloc, const hknpMotionPropertiesId& t);
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_pushBack

// @f4 0x141778bd0
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_reserve {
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

HashSlot* hkArrayBase_hknpSpaceSplitter_Link_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_reserve

// @f4 0x141778c20
namespace ns_hkArrayBase_hknpSpaceSplitter_Link_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[2];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141778c20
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
}   // namespace ns_hkArrayBase_hknpSpaceSplitter_Link_setSize

// @f4 0x141778cd0
namespace ns_hkArray_clearAndDeallocate_hknpSpaceSplitter {
// src: PC_PDB_2019 0x141778cd0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hknpSpaceSplitter
{
	class Link;
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141778cd0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141778cd0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hknpSpaceSplitter::Link, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSpaceSplitter

// @f4 0x141778da0
namespace ns_hknpSingleCellSpaceSplitter_onShiftWorld {
// src: PC_PDB_2019 (hkVector4f), 16 bytes
class hkVector4f {
public:
    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

// src: PC_PDB_2019 (hknpSingleCellSpaceSplitter), 40 bytes
class hknpSingleCellSpaceSplitter {
public:
    virtual void onShiftWorld(const hkVector4f& offset);
};

// The single-cell splitter covers the whole world and never shifts.
// src: PC_PDB_2019 0x141778da0
void hknpSingleCellSpaceSplitter::onShiftWorld(const hkVector4f& offset)
{
}
}   // namespace ns_hknpSingleCellSpaceSplitter_onShiftWorld

// @f4 0x141778db0
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hknpSpaceSplitter {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141778db0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned char, hkContainerHeapAllocator>::pushBack(unsigned char const& e);
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_pushBack_hknpSpaceSplitter

// @f4 0x141778e00
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1414e27b0 (the real name: void hkArray<struct hknpMotionPropertiesId,struct hkContainerTempAllocator>::pushBack(struct hknpMotionPropertiesId const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

struct hknpMotionPropertiesId
{
    uint8_t unknown000[0x2];
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x1414e27b0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpMotionPropertiesId, hkContainerTempAllocator>::pushBack(const hknpMotionPropertiesId& e);
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_pushBack

// @f4 0x141778e60
namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141778e60 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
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

// src: PC_PDB_2019 0x141778e60
template <>
void hkArray<Elem, Alloc_141778e60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141778e60::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hknpSpaceSplitter_Link_hkContainerHeapAllocator_setSize
