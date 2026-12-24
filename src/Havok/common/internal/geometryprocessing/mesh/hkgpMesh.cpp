// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141959c60
namespace ns_hkArrayUtil_destruct_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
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
namespace hkTrait { template <int N> struct TraitBool {}; }
struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
struct hkArrayUtil {
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x141959c60
template <>
void hkArrayUtil::destruct<EdgeArray>(EdgeArray* t, int n, hkTrait::TraitBool<0>) {
    for (int64_t i = n - 1; i >= 0; --i)
        t[i].~EdgeArray();
}
}   // namespace ns_hkArrayUtil_destruct_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator

// @f4 0x141959ce0
namespace ns_hkArrayUtil_destruct_hkgpMesh {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ItemList {
    Item* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Object* GlobalAllocator()
{
    return reinterpret_cast<Object*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayUtil_destruct_hkgpMesh(ItemList* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->unk20(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkgpMesh

// @f4 0x141959d60
namespace ns_hkArrayUtil_destruct_hkgpMesh_2 {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_destruct_hkgpMesh_2(ItemList* lists, uint32_t count)
{
    Object* allocator = reinterpret_cast<Object*>(hkContainerHeapAllocator_s_alloc);
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            allocator->unk20(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkgpMesh_2

// @f4 0x141959de0
namespace ns_hkArrayUtil_destruct_hkgpMesh_3 {
// src: PC_PDB_2019 0x141959de0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct VertexPointer
{
	char m_pad[16];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141959de0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<VertexPointer, hkContainerHeapAllocator> >(
	hkArray<VertexPointer, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkgpMesh_3

// @f4 0x1419602b0
namespace ns_hkLocalArray_ctor_hkgpMesh {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArraySlotPair;
};

struct SlotPair { float a, b, c, d; };

struct hkLocalArraySlotPair
{
    hkLocalArraySlotPair(int capacity);

    SlotPair* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    SlotPair* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x1419602b0
hkLocalArraySlotPair::hkLocalArraySlotPair(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(SlotPair) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (SlotPair*)memory;
    m_localMemory = (SlotPair*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_ctor_hkgpMesh

// @f4 0x141960400
namespace ns_hkgpTriangulatorType_ctor {
// src: PC_PDB_2019 0x141960400 (declaration types; members are read and written at byte offsets)

extern __m128 xmm_00000000000000003f8000003f800000;
extern __m128 xmm_0000000000000000bf800000bf800000;
extern uint8_t hkgpAbstractMesh_vftable_4[];
extern uint8_t hkgpTriangulatorType_vftable[];
void hkgpTriangulatorType_setDomain(uint8_t*, uint8_t*, uint8_t*, float, bool);

uint64_t hkgpTriangulatorType_ctor(uint8_t* a0)
{
    __m128 l28;
    __m128 l18;
    __m128 t0;
    __m128 t1;
    t0 = xmm_0000000000000000bf800000bf800000;
    t1 = xmm_00000000000000003f8000003f800000;
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)hkgpTriangulatorType_vftable;
    ((uint32_t*)(a0 + 0x18))[0] = 0xffff0001u;
    l18 = t0;
    l28 = t1;
    *(uint64_t*)(a0 + 0x10) = (uint64_t)hkgpAbstractMesh_vftable_4;
    *(uint64_t*)(a0 + 0x20) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x28) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x30) = 0;
    *(uint64_t*)(a0 + 0x38) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x40) = (uint64_t)0;
    *(uint32_t*)(a0 + 0x48) = 0;
    *(uint32_t*)(a0 + 0x58) = 0;
    ((uint64_t*)(a0 + 0x50))[0] = (uint64_t)(a0 + 0x60);
    ((uint32_t*)(a0 + 0x5c))[0] = 0x80000040u;
    *(uint64_t*)(a0 + 0x460) = (uint64_t)0;
    *(uint64_t*)(a0 + 0x468) = (uint64_t)0;
    *(uint8_t*)(a0 + 0xc74) = (uint8_t)0x0;
    hkgpTriangulatorType_setDomain(a0, (uint8_t*)&l18, (uint8_t*)&l28, 0.0f, true);
    return (uint64_t)a0;
}
}   // namespace ns_hkgpTriangulatorType_ctor

// @f4 0x141960bc0
namespace ns_hkgpTriangulatorBase_DefaultEdgeData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141960bc0)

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
}   // namespace ns_hkgpTriangulatorBase_DefaultEdgeData_hkContainerHeapAllocator_dtor

// @f4 0x141960c20
namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hkgpMesh {
// src: placeholder name for hkLocalArray destructor hkcdTreeQueriesStacks_Dynamic_dtor_hkgpMesh (hkLifoAllocator inline blockFree; shape from local disassembly)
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
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hkgpMesh

// @f4 0x141960ce0
namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor_hkgpMesh(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh

// @f4 0x141960da0
namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh_2 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x141960da0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 40);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh_2

// @f4 0x141960e60
namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh_3 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkGeometryProcessing_HashTable_dtor_hkgpMesh_2(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkGeometryProcessing_HashTable_dtor_hkgpMesh_3

// @f4 0x141960f20
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh

// @f4 0x141960f40
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_2 {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_3(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_2(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_2(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_3(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_2

// @f4 0x141960f60
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_3 {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_3(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_3

// @f4 0x141960f80
namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_4 {
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_5(void*);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(void*);

void hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_4(void* apArg1)
{
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_4(apArg1);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_5(apArg1);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_dtor_hkgpMesh_4

// @f4 0x141960fa0
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh {
// src: PC_PDB_2019 0x141960fa0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool
{
public:
	PoolBlock* m_pFreeList;

	~Pool();
};

// src: PC_PDB_2019 0x141960fa0
Pool::~Pool()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh

// @f4 0x141961080
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_3 {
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
namespace hkgpMeshBase { struct Triangle; }
namespace hkGeometryProcessing {
template <class T, int N, class Allocator>
class PoolAllocator {
public:
    struct Block {
        uint8_t m_storage[0x1008];
        Block* m_prev;        // 1008
        Block* m_next;        // 1010
        uint64_t m_numUsed;   // 1018
    };
    ~PoolAllocator();
    void releaseBlock(Block* b) {
        if (b->m_prev)
            b->m_prev->m_next = b->m_next;
        else
            m_firstBlock = b->m_next;
        if (b->m_next)
            b->m_next->m_prev = b->m_prev;
        Allocator::get().blockFree(b, sizeof(Block));
    }
    Block* m_firstBlock;
};
}
typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> VertexPool;

// src: PC_PDB_2019 0x141961080
template <>
VertexPool::~PoolAllocator() {
    while (m_firstBlock)
        releaseBlock(m_firstBlock);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_3

// @f4 0x1419610f0
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4 {
// src: PC_PDB_2019 0x1419610f0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0x608];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class Pool
{
public:
	PoolBlock* m_pFreeList;

	~Pool();
};

// src: PC_PDB_2019 0x1419610f0
Pool::~Pool()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4

// @f4 0x141961160
namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_5 {
// src: PC_PDB_2019 0x141961160
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolBlock
{
	char m_data[0xe08];
	PoolBlock* m_pPrev;
	PoolBlock* m_pNext;
	char m_tail[8];
};

class PoolD
{
public:
	PoolBlock* m_pFreeList;

	~PoolD();
};

// src: PC_PDB_2019 0x141961160
PoolD::~PoolD()
{
	while (m_pFreeList)
	{
		PoolBlock* p = m_pFreeList;
		if (p->m_pPrev)
			p->m_pPrev->m_pNext = p->m_pNext;
		else
			m_pFreeList = p->m_pNext;
		if (p->m_pNext)
			p->m_pNext->m_pPrev = p->m_pPrev;
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(p, sizeof(PoolBlock));
	}
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_5

// @f4 0x1419611d0
namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh(uint64_t);
extern void hkGeometryProcessing_HashTable_scalar_deleting_dtor(uint64_t, uint64_t);

void hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor(int64_t *argument1)
{
  if (*argument1 != 0) {
    hkGeometryProcessing_HashTable_scalar_deleting_dtor((uint64_t)(*argument1), (uint64_t)(0));
    ((Callback3V)(*(uint64_t *)(hkContainerHeapAllocator_s_alloc + 0x10)))((uint64_t)(&hkContainerHeapAllocator_s_alloc), (uint64_t)(*argument1), (uint64_t)(0x18));
    *argument1 = 0;
  }
  hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh((uint64_t)(argument1 + 1));
  return;
}
}   // namespace ns_hkgpTriangulatorBase_SparseEdgeDataPolicy_dtor

// @f4 0x141961220
namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961220)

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
}   // namespace ns_hkArray_unsigned_int64_2_hkContainerHeapAllocator_dtor

// @f4 0x141961280
namespace ns_hkArray_hkgpMeshInternals_ConcaveEdgeJob_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961280)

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
}   // namespace ns_hkArray_hkgpMeshInternals_ConcaveEdgeJob_hkContainerHeapAllocator_dtor

// @f4 0x1419612e0
namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419612e0)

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
}   // namespace ns_hkArray_hkgpMeshBase_Triangle_hkContainerHeapAllocator_dtor

// @f4 0x141961340
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961340)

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
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_dtor

// @f4 0x1419613a0
namespace ns_hkArray_dtor_hkgpMesh {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

struct hkgpMeshBase {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
typedef hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator> EdgeArray;

// src: PC_PDB_2019 0x1419613a0
template <>
hkArray<EdgeArray*, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_dtor_hkgpMesh

// @f4 0x141961400
namespace ns_hkArray_dtor_hkgpMesh_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961400)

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
}   // namespace ns_hkArray_dtor_hkgpMesh_2

// @f4 0x141961460
namespace ns_hkArray_dtor_hkgpMesh_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961460)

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
}   // namespace ns_hkArray_dtor_hkgpMesh_3

// @f4 0x1419614c0
namespace ns_hkArray_dtor_hkgpMesh_4 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct hkContainerHeapAllocatorTag;
template <class A, class V, class T, class E, class P, int I, int J, int K, int L>
struct hkgpTriangulatorType {
    struct Edge {
        uint64_t m_triangle;
        uint64_t m_index;
    };
};
namespace hkgpTriangulatorBase {
struct VertexBase;
struct TriangleBase;
template <class A> struct DefaultEdgeData;
template <class D, class A> struct SparseEdgeDataPolicy;
}
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase, hkgpTriangulatorBase::TriangleBase, hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkgpTriangulatorBase::SparseEdgeDataPolicy<hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator>, hkContainerHeapAllocator>, -1, 4, 15, 0>::Edge TriEdge;

// src: PC_PDB_2019 0x1419614c0
template <>
hkArray<TriEdge, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_dtor_hkgpMesh_4

// @f4 0x141961520
namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961520)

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
}   // namespace ns_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_dtor

// @f4 0x141961580
namespace ns_hkArray_dtor_hkgpMesh_5 {
// src: PC_PDB_2019 0x140060630 (twin 0x141961580)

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
}   // namespace ns_hkArray_dtor_hkgpMesh_5

// @f4 0x1419615e0
namespace ns_hkArray_hkgpMeshInternals_Ring_Segment_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1419615e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_hkgpMeshInternals_Ring_Segment_hkContainerHeapAllocator_dtor

// @f4 0x141961640
namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141961640)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[18];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_hkgpMeshInternals_Segment_hkContainerHeapAllocator_dtor

// @f4 0x1419616a0
namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419616a0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[5];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_dtor

// @f4 0x141961700
namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961700)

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
}   // namespace ns_hkArray_hkgpMesh_TrianglePair_hkContainerHeapAllocator_dtor

// @f4 0x141961760
namespace ns_hkArray_hkgpMeshInternals_VertexPointer_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961760)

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
}   // namespace ns_hkArray_hkgpMeshInternals_VertexPointer_hkContainerHeapAllocator_dtor

// @f4 0x1419617c0
namespace ns_hkArray_dtor_hkgpMesh_6 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpMesh(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpMesh_6

// @f4 0x141961880
namespace ns_hkArray_dtor_hkgpMesh_7 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpMesh_2(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 32);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpMesh_7

// @f4 0x141961940
namespace ns_hkArray_dtor_hkgpMesh_8 {
// src: PC_PDB_2019 0x141961940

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
    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

class hkgpMesh {
public:
    struct SingleEdge {
        uint8_t data[40];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        for (int i = m_size - 1; i >= 0; --i) {
            m_data[i].~T();
        }
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
};

template <>
inline hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>::~hkArray() {
    this->_clearAndDeallocate(hkContainerHeapAllocator::get(this));
}

template <>
hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray() {
    hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>* data = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>& elem = data[i];
        elem.m_size = 0;
        if ((elem.m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            hkContainerHeapAllocator::get(&elem).bufFree(
                elem.m_data,
                (elem.m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkgpMesh::SingleEdge)));
        }
        elem.m_data = 0;
        elem.m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
    }
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        hkContainerHeapAllocator::get(this).bufFree(
            m_data,
            (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>)));
    }
    m_data = 0;
    m_capacityAndFlags = static_cast<int>(DONT_DEALLOCATE_FLAG);
}
}   // namespace ns_hkArray_dtor_hkgpMesh_8

// @f4 0x141961a00
namespace ns_hkArray_dtor_hkgpMesh_9 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_dtor_hkgpMesh_3(ListArray* array)
{
    ItemList* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& entry = items[index];
        uint32_t capacity = entry.capacity;
        entry.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.data, (capacity & 0x3fffffff) * 16);
        entry.data = 0;
        entry.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hkgpMesh_9

// @f4 0x141961bf0
namespace ns_hkInplaceArray_int_8_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_int_8_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_int_8_hkContainerHeapAllocator_dtor

// @f4 0x141961c50
namespace ns_hkInplaceArray_dtor_hkgpMesh {
// src: PC_PDB_2019 0x140060630 (twin 0x141961c50)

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
}   // namespace ns_hkInplaceArray_dtor_hkgpMesh

// @f4 0x141961cb0
namespace ns_hkInplaceArray_hkgpMeshBase_Edge_16_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961cb0)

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
}   // namespace ns_hkInplaceArray_hkgpMeshBase_Edge_16_hkContainerHeapAllocator_dtor

// @f4 0x141961d10
namespace ns_hkInplaceArray_hkVector4f_32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d10)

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
}   // namespace ns_hkInplaceArray_hkVector4f_32_hkContainerHeapAllocator_dtor

// @f4 0x141961d70
namespace ns_hkInplaceArray_unsigned_int64_2_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141961d70)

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
}   // namespace ns_hkInplaceArray_unsigned_int64_2_hkContainerHeapAllocator_dtor

// @f4 0x141961e90
namespace ns_hkLocalArray_dtor_hkgpMesh {
// src: placeholder name for hkLocalArray destructor hkLocalArray_dtor_hkgpMesh (hkLifoAllocator inline blockFree; shape from local disassembly)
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
}   // namespace ns_hkLocalArray_dtor_hkgpMesh

// @f4 0x141961f50
namespace ns_hkPointerMap_dtor_hkgpMesh {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkgpMesh(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpMesh

// @f4 0x141961f80
namespace ns_hkPointerMap_hkgpMeshBase_Vertex_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hkgpMeshBase_Vertex_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hkgpMeshBase_Vertex_int_hkContainerHeapAllocator_dtor

// @f4 0x141961fb0
namespace ns_hkPointerMap_dtor_hkgpMesh_2 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_dtor_hkgpMesh_2(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkgpMesh_2

// @f4 0x141961fe0
namespace ns_hkgpAbstractMesh_dtor_hkgpMesh {
extern void* hkgpAbstractMesh_vftable_4;
extern void* hkBaseObject_vftable;

struct MeshPartA
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct MeshPartB
{
    uint64_t unk00;
};

struct MeshObject
{
    void** vtable;
    uint64_t unk08;
    MeshPartA partA;
    MeshPartB partB;
};

void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(MeshPartB* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(MeshPartB* part);
void hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(MeshPartA* part);
void hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(MeshPartA* part);

void hkgpAbstractMesh_dtor_hkgpMesh(MeshObject* self)
{
    self->vtable = &hkgpAbstractMesh_vftable_4;
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh(&self->partB);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_2(&self->partB);
    hkgpAbstractMeshDefinitions_List_reset_hkgpMesh_3(&self->partA);
    hkGeometryProcessing_PoolAllocator_dtor_hkgpMesh_4(&self->partA);
    self->vtable = &hkBaseObject_vftable;
}
}   // namespace ns_hkgpAbstractMesh_dtor_hkgpMesh

// @f4 0x141964030
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_clearAndDeallocate

// @f4 0x141964090
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkgpMesh(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkgpMesh(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh

// @f4 0x1419640f0
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_2 {
struct Allocator
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void Free(void* block, int32_t size); // slot 4
};

// An array of pointers.
struct Array
{
    void hkArrayBase_clearAndDeallocate_hkgpMesh_2(Allocator& allocator);

    void*   data;             // 0x00
    int32_t size;             // 0x08
    int32_t capacityAndFlags; // 0x0C, negative when the storage is not owned
};

// Empties the array and returns its storage to the allocator.
void Array::hkArrayBase_clearAndDeallocate_hkgpMesh_2(Allocator& allocator)
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        allocator.Free(data, (capacityAndFlags & 0x3FFFFFFF) * 8);
    }
    data = NULL;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_2

// @f4 0x141964150
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_3 {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_hkgpMesh_3(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_hkgpMesh_3(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_3

// @f4 0x1419641b0
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_4 {
struct Element { void* agent; void* collidable; };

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
    void hkArrayBase_clearAndDeallocate_hkgpMesh_4(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hkgpMesh_4(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_4

// @f4 0x141964210
namespace ns_hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate {
struct Element { void* agent; void* collidable; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_clearAndDeallocate

// @f4 0x141964270
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_5 {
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
    void hkArrayBase_clearAndDeallocate_hkgpMesh_5(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_clearAndDeallocate_hkgpMesh_5(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_5

// @f4 0x1419642d0
namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_clearAndDeallocate

// @f4 0x141964330
namespace ns_hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate {
// Clears the count and returns owned storage through the allocator.
struct MemoryInterface {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
 virtual void returnStorage(void*, int);
};
struct Buffer {
 void* storage; int used; int capacityFlags;
 void hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate(MemoryInterface& memory);
};
void Buffer::hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate(MemoryInterface& memory) {
 used=0;
 if((capacityFlags&0x80000000)==0) memory.returnStorage(storage,(capacityFlags&0x3fffffff)*144);
 storage=0; capacityFlags=0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Segment_clearAndDeallocate

// @f4 0x141964380
namespace ns_hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate {
struct Element { unsigned int values[10]; };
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
    void hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate(Allocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMesh_SingleEdge_clearAndDeallocate

// @f4 0x1419643d0
namespace ns_hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

// hkArray<Element16> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element16Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// Empties the array and frees its buffer unless the buffer is not owned.
void Element16Array::hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element16));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkgpMesh_TrianglePair_clearAndDeallocate

// @f4 0x141964430
namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate {
struct Element { void* agent; void* collidable; };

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
    void hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_clearAndDeallocate

// @f4 0x141964490
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_6 {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList {
    Item* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpMesh_6(ListArray* array, Allocator* allocator)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_6

// @f4 0x141964560
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_7 {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ItemList {
    Item* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpMesh_7(ListArray* array, Allocator* allocator)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 32);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_7

// @f4 0x141964630
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_8 {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct ItemList {
    Item* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpMesh_8(ListArray* array, Allocator* allocator)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 40);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_8

// @f4 0x141964700
namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_9 {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct Item {
    uint64_t unk00;
    uint64_t unk08;
};

struct ItemList {
    Item* data;   // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

struct ListArray {
    ItemList* data;   // 0x00
    uint32_t size;              // 0x08
    uint32_t capacity;          // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArrayBase_clearAndDeallocate_hkgpMesh_9(ListArray* array, Allocator* allocator)
{
    ItemList* lists = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        allocator->Free(array->data, (capacity & 0x3fffffff) * 16);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkgpMesh_9

// @f4 0x1419647d0
namespace ns_hkArrayBase_hkgpMesh_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkgpMesh_expandBy(Buffer* object, void* source, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, source, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkgpMesh_expandBy

// @f4 0x141964840
namespace ns_hkArrayBase_unsigned_int64_2_expandOne {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_unsigned_int64_2_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_unsigned_int64_2_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_unsigned_int64_2_expandOne

// @f4 0x141964890
namespace ns_hkArrayBase_expandOne_hkgpMesh {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_expandOne_hkgpMesh(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_expandOne_hkgpMesh(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_expandOne_hkgpMesh

// @f4 0x1419648e0
namespace ns_hkArrayBase_expandOne_hkgpMesh_2 {
// src: Havok (hkArrayBase<T>::_expandOne(alloc): grows the array when full (hkArrayUtil::_reserveMore, hkArrayUtil_reserveMore),
// default-constructs the new last element and returns it.

class hkMemoryAllocator;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

struct Element
{
    Element()
    {
        third = 0;
        first = 0;
        firstData = 0;
    }

    void* firstData;   // 00
    void* first;       // 08
    void* unk10;       // 10
    void* third;       // 18
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase1419648e0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        ::new ((void*)(m_data + m_size)) T();
        return m_data[m_size++];
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

template class hkArrayBase1419648e0<Element>;
}   // namespace ns_hkArrayBase_expandOne_hkgpMesh_2

// @f4 0x141964940
namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Ring_Segment_expandOne

// @f4 0x141964990
namespace ns_hkArrayBase_hkgpMeshInternals_Segment_expandOne {
// Stand-in for the 144-byte element type stored in the array; only its stride
// matters to this routine.  Fields are named at their byte offsets.
struct PushElement {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

// A growable array: element pointer, current count and a capacity word whose
// upper bits are flags.
struct PushArray {
    PushElement* data;   // +0x00
    int32_t size;        // +0x08
    uint32_t capacity;   // +0x0C
};

// Grows the backing block of the array.  src: callee 0x1414d7200
void hkArrayUtil_reserveMore(void* allocator, PushArray* array, uint32_t itemSize);

// Reserves the next element slot, growing the array when it is full.
void* hkArrayBase_hkgpMeshInternals_Segment_expandOne(PushArray* self, void* allocator) {
    if (self->size == (int32_t)(self->capacity & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, self, 0x90);
    }
    return &self->data[self->size++];
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Segment_expandOne

// @f4 0x1419649e0
namespace ns_hkArrayBase_hkgpMesh_SingleEdge_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h
// src: PC_PDB_2019 0x1419649e0 (the real name: struct hkgpMesh::SingleEdge & hkArrayBase<struct hkgpMesh::SingleEdge>::_expandOne(class hkMemoryAllocator &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

// src: PDB 1.10.155 (the members of hkgpMesh::SingleEdge and hkgpMeshBase::Edge)
class hkgpMeshBase
{
public:
    struct Vertex;
    struct Triangle;

    struct Edge
    {
        Edge() : m_triangle(0), m_index(0) {}

        Triangle* m_triangle;
        unsigned int m_index;
    };
};

class hkgpMesh
{
public:
    struct SingleEdge
    {
        SingleEdge() : m_a(0), m_b(0), m_refs(0) {}

        const hkgpMeshBase::Vertex* m_a;
        const hkgpMeshBase::Vertex* m_b;
        hkgpMeshBase::Edge m_e;
        int m_refs;
    };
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
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkArrayBase<T>::_expandOne (src: PC_PDB_2019 0x1419649e0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

template hkgpMesh::SingleEdge& hkArrayBase<hkgpMesh::SingleEdge>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkgpMesh_SingleEdge_expandOne

// @f4 0x141964a50
namespace ns_hkArrayBase_hkgpMesh_TrianglePair_expandOne {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_hkgpMesh_TrianglePair_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_hkgpMesh_TrianglePair_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkgpMesh_TrianglePair_expandOne

// @f4 0x141964aa0
namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne {
struct Element { void* object; void* context; };
struct Allocator;
struct Array;
void hkArrayUtil_reserveMore(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_VertexPointer_expandOne

// @f4 0x141964af0
namespace ns_hkArrayBase_hkAabb_expandOne {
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

// class key unknown (no RTTI)
struct hkAabb {
    uint8_t data[0x20];  // src: reasoned (the size the code uses)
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
hkAabb& hkArrayBase<hkAabb>::_expandOne(hkMemoryAllocator& allocator)
{
    if (m_size == getCapacity()) {
        hkArrayUtil::hkArrayUtil_reserveMore(allocator, this, sizeof(hkAabb));
    }
    return m_data[m_size++];
}
}   // namespace ns_hkArrayBase_hkAabb_expandOne

// @f4 0x141964b40
namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_ConcaveEdgeJob_pushBack

// @f4 0x141964b90
namespace ns_hkArrayBase_hkgpMeshBase_Triangle_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkgpMeshBase_Triangle_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkgpMeshBase_Triangle_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Triangle_pushBack

// @f4 0x141964be0
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkgpMeshBase_Vertex_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkgpMeshBase_Vertex_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_pushBack

// @f4 0x141964c30
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141964c80
namespace ns_hkArrayBase_pushBack_hkgpMesh {
extern "C" void hkArrayUtil_reserveMore(void* self, void* param_rdx, uint32_t param_r8);

struct hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_pushBack_hkgpMesh(hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct* self, void* param_rdx, uint64_t* param_r8)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        hkArrayUtil_reserveMore(param_rdx, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = param_r8[0];
        slot[1] = param_r8[1];
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_pushBack_hkgpMesh

// @f4 0x141964ce0
namespace ns_hkArrayBase_hkgpMeshBase_Edge_pushBack {
extern "C" void hkArrayUtil_reserveMore(void* self, void* param_rdx, uint32_t param_r8);

struct hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct
{
    uint64_t* data;
    uint32_t size;
    uint32_t unk0c;
};

extern "C" void hkArrayBase_hkgpMeshBase_Edge_pushBack(hkArrayBase_hkbUtils_NodeBehaviorPair_pushBack_Struct* self, void* param_rdx, uint64_t* param_r8)
{
    uint32_t capacity = self->unk0c & 0x3FFFFFFF;
    if (self->size == capacity) {
        hkArrayUtil_reserveMore(param_rdx, self, 0x10);
    }
    int64_t index = static_cast<int64_t>(static_cast<int32_t>(self->size));
    uint64_t* slot = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(self->data) + index * 16);
    if (slot != nullptr) {
        slot[0] = param_r8[0];
        slot[1] = param_r8[1];
    }
    ++self->size;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_pushBack

// @f4 0x141964d40
namespace ns_hkArrayBase_hkgpMeshInternals_Segment_pushBack {
struct Allocator;struct Element{__m128 field0;__m128 field10;__m128 field20;__m128 field30;__m128 field40;__m128 field50;__m128 field60;__m128 field70;__m128 field80;Element(const Element& e){field0=e.field0;field10=e.field10;field20=e.field20;field30=e.field30;field40=e.field40;field50=e.field50;field60=e.field60;field70=e.field70;field80=e.field80;}};struct Array;void hkArrayUtil_reserveMore(Allocator*,Array*,int);struct Array{Element* data;int count,capacity;void hkArrayBase_hkgpMeshInternals_Segment_pushBack(Allocator&,const Element&);};void Array::hkArrayBase_hkgpMeshInternals_Segment_pushBack(Allocator& alloc,const Element& e){if(count==(capacity&0x3fffffff))hkArrayUtil_reserveMore(&alloc,this,144);new(data+count)Element(e);++count;}
}   // namespace ns_hkArrayBase_hkgpMeshInternals_Segment_pushBack

// @f4 0x141964de0
namespace ns_hkArrayBase_unsigned_int64_2_reserve {
struct hkArray
{
    void* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

void hkArrayUtil_reserve(int* result, void* allocator, hkArray* array, int newCapacity, int elemSize);

int* hkArrayBase_unsigned_int64_2_reserve(hkArray* array, int* result, void* allocator, int n)
{
    int cap = array->capacityAndFlags & 0x3fffffff;
    if (cap < n)
    {
        int doubled = cap * 2;
        int newCap = n < doubled ? doubled : n;
        hkArrayUtil_reserve(result, allocator, array, newCap, 16);
    }
    else
    {
        *result = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_unsigned_int64_2_reserve

// @f4 0x141964e30
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_reserve {
struct HavokAllocator;

struct HavokResult
{
    enum Code { Success, Failure };
    Code code;
};

struct HavokPointerArray
{
    void** data;
    int32_t size;
    int32_t capacityAndFlags;

    HavokResult* hkArrayBase_hkgpMeshBase_Vertex_reserve(HavokResult* result, HavokAllocator* allocator, int32_t required);
};

void hkArrayUtil_reserve(HavokResult* result, HavokAllocator* allocator, HavokPointerArray* array, int32_t capacity, int32_t elementSize);

HavokResult* HavokPointerArray::hkArrayBase_hkgpMeshBase_Vertex_reserve(HavokResult* result, HavokAllocator* allocator, int32_t required)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < required)
    {
        const int32_t doubled = capacity * 2;
        hkArrayUtil_reserve(result, allocator, this, required < doubled ? doubled : required, sizeof(*data));
    }
    else
    {
        result->code = HavokResult::Success;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_reserve

// @f4 0x141964e80
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_hkgpMesh {
struct ArrayAllocator;
struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
    PointerArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_hkgpMesh(PointerArray* array, ReserveResult* result,
    ArrayAllocator* allocator, int32_t requestedCapacity)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < requestedCapacity)
    {
        const int32_t doubledCapacity = capacity * 2;
        hkArrayUtil_reserve(result, allocator, array,
            requestedCapacity < doubledCapacity ? doubledCapacity : requestedCapacity,
            sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_hkgpMesh

// @f4 0x141964ed0
namespace ns_hkArrayBase_reserve_hkgpMesh {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hkgpMesh(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hkgpMesh

// @f4 0x141964f20
namespace ns_hkArrayBase_hkgpMesh_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkgpMesh_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkgpMesh_reserve

// @f4 0x141964f70
namespace ns_hkArrayBase_reserve_hkgpMesh_2 {
class hkMemoryAllocator;

// Havok operation result (hkResult).
struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    hkResult(Enum value) : m_enum(value) {}

    Enum m_enum;
};

struct hkArrayBase16;

hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, hkArrayBase16* array, int numElements, int elementSize);

// hkArray of 16-byte elements (hkArrayBase layout).
struct hkArrayBase16
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    void* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult hkArrayBase_reserve_hkgpMesh_2(hkMemoryAllocator& allocator, int n);
};

// Makes room for at least n elements, at least doubling the capacity when it grows.
hkResult hkArrayBase16::hkArrayBase_reserve_hkgpMesh_2(hkMemoryAllocator& allocator, int n)
{
    const int capacity = getCapacity();
    if (capacity < n)
    {
        int doubled = 2 * capacity;
        int newSize = (n < doubled) ? doubled : n;
        return hkArrayUtil_reserve(allocator, this, newSize, 16);
    }
    return hkResult::HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_reserve_hkgpMesh_2

// @f4 0x141964fc0
namespace ns_hkArrayBase_hkgpMeshBase_Edge_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkgpMeshBase_Edge_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Edge_reserve

// @f4 0x141965010
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_hkgpMesh_2 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_hkgpMesh_2(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_reserve_hkgpMesh_2

// @f4 0x141965060
namespace ns_hkArrayBase_reserve_hkgpMesh_3 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hkgpMesh_3(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hkgpMesh_3

// @f4 0x1419650b0
namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_reserve {
// Storage of a dynamic array as this function sees it: the element block pointer, the element count and the
// allocated capacity, whose top two bits hold flags.
struct BSTArrayStorage {
    void* items;
    uint32_t count;
    uint32_t capacity;
};

void hkArrayUtil_reserve(uint32_t* result, void* allocator, BSTArrayStorage* storage, int32_t newCapacity,
                   int32_t alignment);

// Makes room for at least `count` elements, growing to at least twice the current capacity.
uint32_t* hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_reserve(BSTArrayStorage* storage, uint32_t* result, void* allocator, int32_t count) {
    int32_t capacity = storage->capacity & 0x3fffffff;
    if (capacity < count) {
        capacity = capacity + capacity;
        if (count < capacity) {
            count = capacity;
        }
        hkArrayUtil_reserve(result, allocator, storage, count, 16);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_reserve

// @f4 0x141965100
namespace ns_hkArrayBase_reserve_hkgpMesh_4 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve_hkgpMesh_4(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_reserve_hkgpMesh_4

// @f4 0x141965150
namespace ns_hkArrayBase_hkgpMeshBase_Triangle_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_hkgpMeshBase_Triangle_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Triangle_reserveExactly

// @f4 0x1419651a0
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize_hkMemoryAllocator_int {
class hkMemoryAllocator;

struct hkResult {
    int value;
};

struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize_hkMemoryAllocator_int

// @f4 0x141965200
namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize_hkMemoryAllocator_int_hkgpMeshBase_Vertex {
struct ArrayAllocator;

struct PointerArray
{
    void** entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator, PointerArray* array,
                   int32_t capacity, int32_t elementSize);

void hkArrayBase_hkgpMeshBase_Vertex_setSize(PointerArray* array, ArrayAllocator* allocator, int32_t size, void* const& fill)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t doubled = capacity * 2;
        const int32_t requested = size < doubled ? doubled : size;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array, requested, sizeof(*array->entries));
    }

    const int32_t appendedCount = size - array->size;
    void** appended = array->entries + array->size;
    for (int64_t index = 0; index < appendedCount; ++index)
        appended[index] = fill;
    array->size = size;
}
}   // namespace ns_hkArrayBase_hkgpMeshBase_Vertex_setSize_hkMemoryAllocator_int_hkgpMeshBase_Vertex

// @f4 0x141965290
namespace ns_hkArrayBase_setSize_hkgpMesh {
class hkMemoryAllocator;

struct hkResult {
    int value;
};

struct HavokPointerArray {
    void** data;
    int size;
    int capacityAndFlags;
};

hkResult* hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator* allocator, HavokPointerArray* array,
                      int capacity, int elementSize);

// src: reasoned name from growing the Havok array and setting its logical size.
void ResizeHavokPointerArray(HavokPointerArray* array, hkMemoryAllocator* allocator, int size)
{
    const int capacityMask = 0x3fffffff;
    const int capacity = array->capacityAndFlags & capacityMask;
    if (capacity < size) {
        const int doubledCapacity = capacity * 2;
        const int newCapacity = size < doubledCapacity ? doubledCapacity : size;
        hkResult result;
        hkArrayUtil_reserve(&result, allocator, array, newCapacity, sizeof(*array->data));
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_setSize_hkgpMesh

// @f4 0x1419652f0
namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419652f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize(alloc, n);
}
}   // namespace ns_hkArrayBase_hkArray_hkgpMeshBase_Edge_hkContainerHeapAllocator_setSize

// @f4 0x1419653f0
namespace ns_hkArrayBase_setSize_hkgpMesh_2 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419653f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 32);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_hkgpMesh(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_setSize_hkgpMesh(alloc, n);
}
}   // namespace ns_hkArrayBase_setSize_hkgpMesh_2

// @f4 0x1419654f0
namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_setSize {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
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

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1419654f0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArrayBase<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkArray_hkgpMesh_SingleEdge_hkContainerHeapAllocator_setSize

// @f4 0x1419655f0
namespace ns_hkArrayBase_setSize_hkgpMesh_3 {
// src: PC_PDB_2019 0x1417607b0 (twin 0x1419655f0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct CellData {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    CellData() : m_data(nullptr), m_size(0), m_capacityAndFlags(0x80000000) {}
    ~CellData() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 16);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkResult {
    int m_enum;
};

extern "C" void hkArrayUtil_reserve(hkResult* out, hkMemoryAllocator& alloc, void* arr, int reqCap, int elemSize);

struct hkArrayBase {
    CellData* m_data;
    int m_size;
    int m_capacityAndFlags;

    void hkArrayBase_setSize_hkgpMesh_2(hkMemoryAllocator& alloc, int n) {
        int cap = m_capacityAndFlags & 0x3FFFFFFF;
        if (cap < n) {
            int cap2 = cap * 2;
            hkResult res;
            hkArrayUtil_reserve(&res, alloc, this, (n < cap2) ? cap2 : n, sizeof(CellData));
        }
        int numDestruct = m_size - n;
        CellData* p = m_data + n;
        for (int i = numDestruct - 1; i >= 0; --i) {
            p[i].~CellData();
        }
        int numConstruct = n - m_size;
        CellData* q = m_data + m_size;
        for (int i = 0; i < numConstruct; ++i) {
            ::new (static_cast<void*>(q + i)) CellData();
        }
        m_size = n;
    }
};

void call(hkArrayBase* a, hkMemoryAllocator& alloc, int n) {
    a->hkArrayBase_setSize_hkgpMesh_2(alloc, n);
}
}   // namespace ns_hkArrayBase_setSize_hkgpMesh_3

// @f4 0x1419656f0
namespace ns_IConvexOverlapImpl_ShapeInterface_unpackCache {
struct __declspec(align(16)) Temp {
    uint32_t v[4];
};

extern Temp g_vectorfConstants_29_m128_f32_0;

struct Sink {
    virtual void a0();
    virtual void a1();
    virtual void Put(const Temp *t, void *p);
};

void IConvexOverlapImpl_ShapeInterface_unpackCache(void *, void *, Sink *first, Sink *second,
                   int *flagA, void *pA, int *flagB, void *pB)
{
    Temp t = g_vectorfConstants_29_m128_f32_0;
    *flagA = 1;
    *flagB = 1;
    first->Put(&t, pA);
    second->Put(&t, pB);
}
}   // namespace ns_IConvexOverlapImpl_ShapeInterface_unpackCache

// @f4 0x141965750
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh {
struct MeshTriangleBlock;
struct MeshTriangleSlot {
  MeshTriangleSlot *next;
  MeshTriangleSlot *previous;
  uint8_t geometry[80 - 2 * sizeof(void *)];
  MeshTriangleBlock *block;
  uint8_t slotTail[96 - 80 - sizeof(void *)];
};
struct MeshTriangleBlock {
  MeshTriangleSlot slots[32];
  MeshTriangleSlot *freeList;
  MeshTriangleBlock *previous;
  MeshTriangleBlock *next;
  int used;
};
struct MeshTrianglePool {
  MeshTriangleBlock *firstBlock;
  MeshTriangleSlot *first;
  int count;
};
static_assert(sizeof(MeshTriangleSlot) == 96, "Mesh pool slot stride");
MeshTriangleBlock *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(MeshTrianglePool *pool);

// src: the triangulator takes a triangle slot from the free list and links it
// into the active list.
MeshTriangleSlot *AcquireMeshTriangle(MeshTrianglePool *pool) {
  MeshTriangleBlock *block = pool->firstBlock;
  if (!block || !block->freeList)
    block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(pool);
  if (block) {
    MeshTriangleSlot *slot = block->freeList;
    block->freeList = slot->next;
    slot->block = block;
    ++block->used;
    slot->previous = 0;
    slot->next = pool->first;
    if (pool->first)
      pool->first->previous = slot;
    ++pool->count;
    pool->first = slot;
    return slot;
  }
  return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh

// @f4 0x1419657d0
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle {
struct NodeColor
{
    float r;
    float g;
    float b;
    float a;

    NodeColor& operator=(const NodeColor& other)
    {
        _mm_storeu_ps(&r, _mm_load_ps(&other.r));
        return *this;
    }
};

struct NodePayload
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NodeColor color;
    float unk40;
    float unk44;
    float unk48;
    void* unk50;
    void* unk58;
};

struct PoolBlock;

struct PoolNode
{
    PoolNode* next;
    PoolNode* prev;
    NodePayload payload;
    PoolBlock* block;
};

struct PoolBlock
{
    uint8_t storage[0x1000];
    PoolNode* freeList;
    uint8_t unk1008[0x10];
    uint32_t usedCount;
};

struct PooledList
{
    PoolBlock* block;
    PoolNode* head;
    uint32_t count;

    PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3();
    PoolNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle(const PoolNode& source);
};

PoolNode* PooledList::hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle(const PoolNode& source)
{
    PoolBlock* current = block;
    if (!current || !current->freeList)
        current = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3();
    if (current)
    {
        PoolNode* node = current->freeList;
        current->freeList = node->next;
        node->block = current;
        ++current->usedCount;
        node->payload = source.payload;
        node->prev = 0;
        node->next = head;
        if (head)
            head->prev = node;
        ++count;
        head = node;
        return node;
    }
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Triangle

// @f4 0x1419658c0
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2 {
// src: PC_PDB_2019 0x1419658c0
// Take a node off the allocator's free list (or ask the allocator for a new
// pool), splice it in at the tail of the list and return it.

namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_pPrev;          // +0x00, also the free-list link
        Triangle* m_pNext;          // +0x08
        uint8_t   m_pad10[0x60];    // +0x10
        void*     m_pPool;          // +0x70
    };
}

struct hkContainerHeapAllocator
{
};

struct MeshList;

namespace hkGeometryProcessing
{
    template <class T, int N, class TAllocator>
    struct PoolAllocator
    {
        struct Pool
        {
            uint8_t m_pad0000[0x1000];  // +0x0000
            T*      m_pFreeList;        // +0x1000
            uint8_t m_pad1008[0x10];    // +0x1008
            int     m_nUsed;            // +0x1018
        };

        Pool* m_pPool;                  // +0x0000

    private:
        Pool* allocateNewPool();

        friend struct MeshList;
    };
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> TrianglePoolAllocator;

struct MeshList : TrianglePoolAllocator
{
    hkgpMeshBase::Triangle* m_pTail;    // +0x08
    int                     m_nCount;   // +0x10

    hkgpMeshBase::Triangle* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2();
};

hkgpMeshBase::Triangle* MeshList::hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2()
{
    typedef TrianglePoolAllocator::Pool Pool;

    Pool* pool = this->m_pPool;
    if (pool == 0 || pool->m_pFreeList == 0)
        pool = this->allocateNewPool();

    if (pool != 0)
    {
        hkgpMeshBase::Triangle* item = pool->m_pFreeList;
        pool->m_pFreeList = item->m_pPrev;
        item->m_pPool = pool;
        ++pool->m_nUsed;
        item->m_pNext = 0;
        item->m_pPrev = this->m_pTail;
        if (this->m_pTail != 0)
            this->m_pTail->m_pNext = item;
        ++this->m_nCount;
        this->m_pTail = item;
        return item;
    }
    return 0;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_2

// @f4 0x141965940
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_3 {
struct NodeBlock;
struct PooledNode
{
    PooledNode* next;
    PooledNode* previous;
    void* payload;
    void* payloadContext;
    NodeBlock* block;
    uint64_t payloadState;
};

struct NodeBlock
{
    PooledNode nodes[32];
    PooledNode* freeHead;
    NodeBlock* previous;
    NodeBlock* next;
    uint32_t liveCount;
};

struct NodePool
{
    NodeBlock* block;
    PooledNode* activeHead;
    uint32_t activeCount;
};

NodeBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_4(NodePool* pool);

PooledNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_3(NodePool* pool)
{
    NodeBlock* block = pool->block;
    if (!block || !block->freeHead)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_4(pool);

    PooledNode* result = 0;
    if (block)
    {
        PooledNode* node = block->freeHead;
        block->freeHead = node->next;
        node->block = block;
        ++block->liveCount;

        node->previous = 0;
        node->next = pool->activeHead;
        if (pool->activeHead)
            pool->activeHead->previous = node;
        ++pool->activeCount;
        pool->activeHead = node;
        result = node;
    }
    return result;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_3

// @f4 0x1419659c0
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Vertex {
struct __declspec(align(16)) hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkContainerHeapAllocator
{
};

namespace hkgpMeshBase
{
struct Vertex
{
    Vertex* m_next;
    Vertex* volatile m_prev;
    hkVector4f m_source;
    hkVector4f m_position;
    hkVector4f m_normal;
    hkVector4f m_data;
    int m_refs;
    int m_tag;
    char m_padding[8];
};
}

struct VertexList;

hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Vertex(VertexList* self, const hkgpMeshBase::Vertex& value);

namespace hkGeometryProcessing
{
template <typename T, int Capacity, typename Allocator>
struct PoolAllocator
{
    struct Pool
    {
        char m_items[0xe00];
        T* m_free;
        char m_padding[0x10];
        int m_used;
    };

private:
    Pool* allocateNewPool();
    friend hkgpMeshBase::Vertex* ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Vertex::hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Vertex(VertexList*, const hkgpMeshBase::Vertex&);

public:
    Pool* m_pool;
};
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexAllocator;

struct VertexList
{
    VertexAllocator m_allocator;
    hkgpMeshBase::Vertex* m_used;
    int m_numUsed;
    unsigned int m_uid;
};

// src: PC_PDB_2019 0x1419659c0
hkgpMeshBase::Vertex* hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Vertex(VertexList* self, const hkgpMeshBase::Vertex& value)
{
    VertexAllocator::Pool* result = self->m_allocator.m_pool;
    if (result == nullptr || result->m_free == nullptr)
        result = self->m_allocator.allocateNewPool();

    if (result != nullptr)
    {
        hkgpMeshBase::Vertex* vertex = result->m_free;
        result->m_free = vertex->m_next;
        vertex[1].m_next = reinterpret_cast<hkgpMeshBase::Vertex*>(result);
        ++result->m_used;

        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_source), _mm_load_ps(reinterpret_cast<const float*>(&value.m_source)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_position), _mm_load_ps(reinterpret_cast<const float*>(&value.m_position)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_normal), _mm_load_ps(reinterpret_cast<const float*>(&value.m_normal)));
        _mm_storeu_ps(reinterpret_cast<float*>(&vertex->m_data), _mm_load_ps(reinterpret_cast<const float*>(&value.m_data)));
        vertex->m_refs = value.m_refs;
        vertex->m_tag = value.m_tag;
        vertex->m_prev = nullptr;
        vertex->m_next = self->m_used;
        hkgpMeshBase::Vertex* used = self->m_used;
        if (used != nullptr)
            used->m_prev = vertex;
        ++self->m_numUsed;
        self->m_used = vertex;
        return vertex;
    }
    return reinterpret_cast<hkgpMeshBase::Vertex*>(result);
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMeshBase_Vertex

// @f4 0x141965a70
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_4 {
struct NodePool;

struct PooledNode {
    PooledNode* next;
    PooledNode* previous;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int64_t id;
    uint64_t unk58;
    NodePool* pool;
};

struct NodePool;
inline PooledNode*& FreeList(NodePool* pool) {
    return *reinterpret_cast<PooledNode**>(reinterpret_cast<char*>(pool) + 0xE00);
}
inline uint32_t& UsedCount(NodePool* pool) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(pool) + 0xE18);
}

struct NodeList {
    NodePool* pool;
    PooledNode* head;
    uint32_t count;
};

NodePool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(NodeList* list);

// Takes a node from the list's pool (growing it when empty) and pushes it at the front.
PooledNode* hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_4(NodeList* list) {
    NodePool* pool = list->pool;
    if (!pool || !FreeList(pool)) {
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(list);
    }
    PooledNode* node = 0;
    if (pool) {
    node = FreeList(pool);
    FreeList(pool) = node->next;
    node->pool = pool;
    ++UsedCount(pool);
    node->id = -1;
    node->previous = 0;
    node->next = list->head;
    if (list->head) {
        list->head->previous = node;
    }
    ++list->count;
    list->head = node;
    }
    return node;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpMesh_4

// @f4 0x141965af0
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh();

int64_t * hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh(int64_t *argument1)

{

  int64_t *destination1;

  int64_t value2;

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0x600) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh();

  }

  if (value2 != 0) {

    destination1 = *(int64_t **)(value2 + 0x600);

    *(int64_t *)(value2 + 0x600) = *destination1;

    destination1[4] = value2;

    *(int *)(value2 + 0x618) = *(int *)(value2 + 0x618) + 1;

    *(uint32_t *)(destination1 + 1) = 0;

    *(uint32_t *)((int64_t)destination1 + 0xc) = 0x80000002;

    *destination1 = (int64_t)(destination1 + 2);

    return destination1;

  }

  return (int64_t *)0x0;

}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh

// @f4 0x141965b50
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_2 {
struct PoolBlock;

// Pooled item: free-list link, payload, and the block that owns it.
struct PoolItem
{
    PoolItem* nextFree;
    uint8_t itemData[0x48];
    PoolBlock* block;  // 0x50
};

// Block of pooled items with its free list and use count.
struct PoolBlock
{
    uint8_t items[0xc00];
    PoolItem* freeList;  // 0xc00
    uint8_t padc08[0x10];
    uint32_t usedCount;  // 0xc18
};

// Item pool: the block currently handing out items.
struct ItemPool
{
    PoolBlock* current;
};

PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(ItemPool* pool);

// Takes a free item from the current block, getting a block with room first when needed.
PoolItem* hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_2(ItemPool* pool)
{
    PoolBlock* block = pool->current;
    if (!block || !block->freeList)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(pool);
    if (block)
    {
        PoolItem* item = block->freeList;
        block->freeList = item->nextFree;
        item->block = block;
        ++block->usedCount;
        return item;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_2

// @f4 0x141965ba0
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Triangle {
struct hkContainerHeapAllocator;

namespace hkgpMeshBase
{
    struct Triangle;
}

namespace hkGeometryProcessing
{

template <typename T, int N, typename Allocator>
struct PoolAllocator
{
    struct Pool;

    struct __declspec(align(16)) Item
    {
        unsigned char m_data[sizeof(T)];
        Pool* m_pool;
    };

    struct Pool
    {
        Item m_items[N];
        Item* m_free;
        Pool* m_links[2];
        int m_used;
    };

    T* allocate(const T& value);

    Item* allocateItem()
    {
        Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3(this);
        if (pool)
        {
            Item* item = pool->m_free;
            pool->m_free = *(Item**)item;
            item->m_pool = pool;
            ++pool->m_used;
            return item;
        }
        return 0;
    }

private:
    Pool* m_firstPool;
};

}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator> Allocator_141965ba0;
Allocator_141965ba0::Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3(Allocator_141965ba0* allocator);

struct ListItem
{
    ListItem() {}
    ListItem(const ListItem&) {}
    void* m_next;
    void* m_prev;
};

namespace hkgpMeshBase
{

struct Triangle : ListItem
{
    void* m_vertices[3];
    unsigned __int64 m_links[3];
    float m_plane[4];
    int m_partId;
    int m_planeId;
    int m_material;
    unsigned __int64 m_tag;
    unsigned __int64 m_leafIdx;

    Triangle() {}
    Triangle(const Triangle& other)
    {
        m_vertices[0] = other.m_vertices[0];
        m_vertices[1] = other.m_vertices[1];
        m_vertices[2] = other.m_vertices[2];
        m_links[0] = other.m_links[0];
        m_links[1] = other.m_links[1];
        m_links[2] = other.m_links[2];
        _mm_storeu_ps(m_plane, _mm_load_ps(other.m_plane));
        m_partId = other.m_partId;
        m_planeId = other.m_planeId;
        m_material = other.m_material;
        m_tag = other.m_tag;
        m_leafIdx = other.m_leafIdx;
    }
};

}

hkgpMeshBase::Triangle* hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle,32,hkContainerHeapAllocator>::allocate(const hkgpMeshBase::Triangle& value) // src: PC_PDB_2019 0x141965ba0
{
    return new (allocateItem()) hkgpMeshBase::Triangle(value);
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Triangle

// @f4 0x141965c50
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_3 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3();

Link* hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_3(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_3

// @f4 0x141965ca0
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_4 {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_4();

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_4(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_4();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_4

// @f4 0x141965cf0
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex {
struct Entry;

struct State
{
    uint8_t unk000[0xe00];
    Entry* freeEntry;
    uint8_t unke08[0x10];
    uint32_t count;
};

struct Holder
{
    State* state;
};

struct Source
{
    void* unk00;
    uint64_t unk08;
    __m128 data10;
    __m128 data20;
    __m128 data30;
    __m128 data40;
    uint32_t data50;
    uint32_t data54;
};

struct Entry
{
    Entry* next;
    uint64_t unk08;
    uint8_t data10[0x10];
    uint8_t data20[0x10];
    uint8_t data30[0x10];
    uint8_t data40[0x10];
    uint32_t data50;
    uint32_t data54;
    uint64_t unk58;
    void* owner;
};

State* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(Holder* holder, Source* source);

Entry* hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex(Holder* holder, Source* source)
{
    State* state = holder->state;
    if (state == 0 || state->freeEntry == 0)
        state = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(holder, source);

    if (state != 0)
    {
        Entry* entry = state->freeEntry;
        state->freeEntry = entry->next;
        entry->owner = state;
        ++state->count;

        __m128 value;
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data10));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data10), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data20));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data20), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data30));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data30), value);
        value = _mm_load_ps(reinterpret_cast<const float*>(&source->data40));
        _mm_storeu_ps(reinterpret_cast<float*>(entry->data40), value);
        entry->data50 = source->data50;
        entry->data54 = source->data54;
        return entry;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMeshBase_Vertex

// @f4 0x141965d70
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_5 {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5();

uint64_t * hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_5(int64_t *argument1)

{

  uint64_t *value1;

  int64_t value2;

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    value1[10] = 0xffffffffffffffff;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpMesh_5

// @f4 0x141965dd0
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh {
struct Node;

struct List
{
    uint8_t unknown000[0x600];
    Node* firstNode;
    uint8_t unknown608[0x10];
    uint32_t count;
};

struct Node
{
    Node* next;
    uint8_t unknown008[0x18];
    List* list;
};

struct Owner
{
    List* list;
};

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh();

Node* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh();
    if (list != NULL)
    {
        Node* node = list->firstNode;
        list->firstNode = node->next;
        node->list = list;
        list->count++;
        return node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh

// @f4 0x141965e20
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_2 {
// Creates or returns the object pool.  src: traced callee
extern "C" void* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(void* owner);

// The node pool; the free-list head and the live count are at +0xc00 / +0xc18.
// src: reasoned name
struct NodePool {
    uint8_t m_pad000[0xc00];
    void* m_pFreeList;  // +0xc00
    uint8_t m_padC08[0x10];
    int32_t m_iCount;   // +0xc18
};

// One node; the next link is at +0 and the owning pool at +0x50.
// src: reasoned name
struct Node {
    Node* m_pNext;       // +0x00
    uint8_t m_pad08[0x48];
    NodePool* m_pPool50; // +0x50
};

// The owner object: only the pool pointer is read.  src: reasoned name
struct Owner {
    NodePool* m_pPool;  // +0x00
};

// src: reasoned name — takes one node from the pool's free list.
Node* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_2(Owner* self)
{
    NodePool* pool = self->m_pPool;
    if (pool == NULL || pool->m_pFreeList == NULL)
        pool = (NodePool*)hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_2(self);

    if (pool != NULL) {
        Node* node = (Node*)pool->m_pFreeList;
        pool->m_pFreeList = node->m_pNext;
        node->m_pPool50 = pool;
        ++pool->m_iCount;
        return node;
    }

    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_2

// @f4 0x141965e70
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_3 {
struct Node;

struct Link
{
    Link* next;
    uint8_t unknown008[0x68];
    Node* node;
};

struct Node
{
    uint8_t unknown000[0x1000];
    Link* link;
    uint8_t unknown1008[0x10];
    uint32_t count;
};

struct Wrapper
{
    Node* node;
};

extern Node* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3();

Link* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_3(Wrapper* wrapper)
{
    Node* node = wrapper->node;
    if (node == NULL || node->link == NULL)
        node = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3();
    if (node != NULL)
    {
        Link* link = node->link;
        node->link = link->next;
        link->node = node;
        node->count++;
        return link;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_3

// @f4 0x141965ec0
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_4 {
// src: reasoned name. A pool of fixed-size 0x30-byte elements kept in blocks of 32 (block layout from
// hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_4, which carves a new 0x620-byte block into a free list and links it at the head).
struct PoolBlock;

struct PoolElement
{
    PoolElement* nextFree;  // 00 (while free)
    char         data[0x18];
    PoolBlock*   block;     // 20 owning block (while allocated)
    char         tail[0x8];
};

struct PoolBlock
{
    PoolElement  elements[32];  // 000
    PoolElement* freeList;      // 600
    PoolBlock*   prev;          // 608
    PoolBlock*   next;          // 610
    int          numAllocated;  // 618
};

struct BlockPool;
PoolBlock* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_4(BlockPool* pool);

struct BlockPool
{
    PoolElement* Allocate();

    PoolBlock* head;  // 00
};

// src: reasoned name (takes the first free element of the head block, adding a block when it is full)
PoolElement* BlockPool::Allocate()
{
    PoolBlock* block = head;
    if (!block || !block->freeList)
        block = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_4(this);
    if (block)
    {
        PoolElement* element = block->freeList;
        block->freeList = element->nextFree;
        element->block = block;
        ++block->numAllocated;
        return element;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_4

// @f4 0x141965f10
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_5 {
uint64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5();

uint64_t * hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_4(int64_t *argument1)

{

  uint64_t *value1;

  int64_t value2;

  value2 = *argument1;

  if ((value2 == 0) || (*(int64_t *)(value2 + 0xe00) == 0)) {

    value2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5();

  }

  if (value2 != 0) {

    value1 = *(uint64_t **)(value2 + 0xe00);

    *(uint64_t *)(value2 + 0xe00) = *value1;

    value1[0xc] = value2;

    *(int *)(value2 + 0xe18) = *(int *)(value2 + 0xe18) + 1;

    return value1;

  }

  return (uint64_t *)0x0;

}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpMesh_5

// @f4 0x141965f60
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh {
// Heap allocator singleton and its vtable.  // src: PDB 1.10.155
struct AllocatorVTable
{
    void* destructor;
    void* (*blockAlloc)(void* self, unsigned __int64 size);
};

struct AllocatorSingleton
{
    AllocatorVTable* vtable;
};

extern AllocatorSingleton hkContainerHeapAllocator_s_alloc; // src: PDB 1.10.155

// Free-list item and pool of the edge-data pool allocator.  // src: PDB 1.10.155
struct __declspec(align(16)) Item
{
    unsigned char m_data[32];
    void* m_pool;
};

struct Pool
{
    Item m_items[32];
    Item* m_free;
    Pool* m_links[2];
    int m_used;
};

struct PoolAllocator
{
    Pool* m_firstPool;

    // hkGeometryProcessing::PoolAllocator<DefaultEdgeData, 32>::allocateNewPool  // src: PDB 1.10.155
    Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh();
};

Pool* PoolAllocator::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh()
{
    Item* prev = nullptr;
    Pool* pool = (Pool*)hkContainerHeapAllocator_s_alloc.vtable->blockAlloc(&hkContainerHeapAllocator_s_alloc, sizeof(Pool));
    if (pool != nullptr)
    {
        for (int64_t i = 31; i >= 0; --i)
        {
            Item** current = (Item**)&pool->m_items[i];
            *current = prev;
            prev = (Item*)current;
        }
        pool->m_used = 0;
        pool->m_free = prev;
        pool->m_links[0] = nullptr;
        pool->m_links[1] = m_firstPool;
        m_firstPool = pool;
        if (pool->m_links[1] != nullptr)
            pool->m_links[1]->m_links[0] = pool;
    }
    return pool;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh

// @f4 0x14196c370
namespace ns_hkgpMesh_ExternShape_getBoundingBox {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
};

void hkAabbUtil_calcAabb_hkAabbUtil(void*, int, void*);

void* hkgpMesh_ExternShape_getBoundingBox(Object* apArg1, void* apArg2)
{
    hkAabbUtil_calcAabb_hkAabbUtil(apArg1->m8, apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpMesh_ExternShape_getBoundingBox

// @f4 0x14196c3a0
namespace ns_hkgpMesh_TriangleShape_getBoundingBox {
class hkVector4f { public: __m128 m_quad; };
class hkAabb { public: hkVector4f m_min; hkVector4f m_max; };

namespace hkAabbUtil { void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabbOut); }

struct Vertex { char pad[0x20]; hkVector4f pos; };
struct Triangle { char pad[0x10]; Vertex* v0; Vertex* v1; Vertex* v2; };

namespace hkgpMesh {
struct IConvexOverlap {
    struct IConvexShape {
        virtual void slot0();
        virtual void slot1();
        virtual void slot2();
        virtual hkAabb getBoundingBox() const = 0;
    };
};

struct TriangleShape : public IConvexOverlap::IConvexShape {
    virtual hkAabb getBoundingBox() const;
    Triangle* m_triangle;
};

// src: PC_PDB_2019 0x14196c3a0
hkAabb TriangleShape::getBoundingBox() const
{
    hkVector4f x[3];
    x[0] = m_triangle->v0->pos;
    x[1] = m_triangle->v1->pos;
    x[2] = m_triangle->v2->pos;
    hkAabb aabb;
    hkAabbUtil::calcAabb(x, 3, aabb);
    return aabb;
}
}
}   // namespace ns_hkgpMesh_TriangleShape_getBoundingBox

// @f4 0x14196c540
namespace ns_hkgpMesh_getCentroid {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    Object4* m18; // +0x18
    Object3* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f(void*, void*, void*, void*);

void* hkgpMesh_getCentroid(void* apArg1, Object* apArg2)
{
    hkGeometryProcessing_computeMedian_hkVector4f_hkVector4f_hkVector4f(apArg1, &apArg2->m10->m20, &apArg2->m18->m20, &apArg2->m20->m20);
    return apArg1;
}
}   // namespace ns_hkgpMesh_getCentroid

// @f4 0x141977540
namespace ns_hkgpTriangulatorType_setEdgeData {
struct Object;

struct Object
{
    uint8_t pad0[0x460];
    unsigned char m460; // +0x460
};

void hkgpTriangulatorBase_SparseEdgeDataPolicy_setEdgeData(void*);

void hkgpTriangulatorType_setEdgeData(Object* apArg1)
{
    hkgpTriangulatorBase_SparseEdgeDataPolicy_setEdgeData(&apArg1->m460);
}
}   // namespace ns_hkgpTriangulatorType_setEdgeData

// @f4 0x141977550
namespace ns_hkgpMesh_Location_setInside {
extern __m128 g_vectorfConstants_1_m128_f32_0;

struct Object
{
    uint8_t unk00[0x50];
    __m128 field50;
};

void hkgpMesh_Location_setInside(Object* obj)
{
    obj->field50 = g_vectorfConstants_1_m128_f32_0;
}
}   // namespace ns_hkgpMesh_Location_setInside

// @f4 0x141977560
namespace ns_hkMatrix4UtilImpl_float_setInverse {
void hkMatrix4UtilAlgo_setInverse_hkMatrix4f_hkMatrix4f_hkSimdFloat32(void*);

void* hkMatrix4UtilImpl_float_setInverse(void* apArg1)
{
    hkMatrix4UtilAlgo_setInverse_hkMatrix4f_hkMatrix4f_hkSimdFloat32(apArg1);
    return apArg1;
}
}   // namespace ns_hkMatrix4UtilImpl_float_setInverse

// @f4 0x1419776a0
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize_int {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize_int

// @f4 0x141977700
namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize_int_hkgpMeshBase_Vertex {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {};

struct hkResult { hkResult() : m_enum(0) {} int m_enum; };
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int minCapacity, int sizeElem);
};

struct hkgpMeshBase { struct Vertex; };

template <class T, class A>
class hkArray
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141977700
template <>
void hkArray<hkgpMeshBase::Vertex*, hkContainerHeapAllocator>::setSize(int size, hkgpMeshBase::Vertex* const& fill)
{
    int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < size)
    {
        int newCapacity = size < capacity * 2 ? capacity * 2 : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkgpMeshBase::Vertex*));
    }
    int count = size - m_size;
    __int64 n = count;
    hkgpMeshBase::Vertex** p = m_data + m_size;
    __int64 i = 0;
    if (count > 0)
    {
        do
        {
            p[i] = fill;
            ++i;
        } while (i < n);
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkgpMeshBase_Vertex_hkContainerHeapAllocator_setSize_int_hkgpMeshBase_Vertex

// @f4 0x1419777a0
namespace ns_hkArray_setSize_hkgpMesh {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(void*, void*, Object*, int, int);

void hkArray_setSize_hkgpMesh(Object* apArg1, int apArg2)
{
    int tmp;
    if (((int)(apArg1->mc & 0x3fffffff)) < apArg2)
    {
        hkArrayUtil_reserve(&tmp, hkContainerHeapAllocator_s_alloc, apArg1, (apArg2 < ((int)((apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff))) ? (apArg1->mc & 0x3fffffff) + (apArg1->mc & 0x3fffffff) : apArg2), 8);
        apArg1->m8 = apArg2;
        return;
    }
    apArg1->m8 = apArg2;
}
}   // namespace ns_hkArray_setSize_hkgpMesh

// @f4 0x141977a00
namespace ns_hkArray_setSize_hkgpMesh_4 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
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

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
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

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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
    // src: PC_PDB_2019 0x141977a00
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpMesh
{
public:
    // A 40-byte edge record.
    struct SingleEdge
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

template void hkArray<hkArray<hkgpMesh::SingleEdge, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_setSize_hkgpMesh_4

// @f4 0x141977b00
namespace ns_hkArray_setSize_hkgpMesh_5 {
struct hkResult
{
	hkResult() {}
	int m_enum;
};

// src: Havok 2014 SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

	template <typename T> static __forceinline void destruct(T* array, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
			array[i].~T();
	}

	template <typename T> static __forceinline void construct(T* array, int numElements)
	{
		for (int i = 0; i < numElements; ++i)
			::new (array + i) T();
	}
};

template <typename T> class hkArrayBase
{
public:
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
	int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <typename T, typename Allocator> class hkArray : public hkArrayBase<T>
{
public:
	hkArray() {}
	~hkArray() { releaseMemory(); }

	void releaseMemory()
	{
		this->m_size = 0;
		if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get(this).bufFree(this->m_data, this->getCapacity() * sizeof(T));
		this->m_data = 0;
		this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
	}

	void setSize(int n);
};

// src: Havok 2014 SDK (hkArray.inl)
template <typename T, typename Allocator> void hkArray<T, Allocator>::setSize(int n)
{
	const int cap = this->getCapacity();
	if (cap < n)
	{
		const int cap2 = 2 * cap;
		const int newSize = (n < cap2) ? cap2 : n;
		hkArrayUtil::_reserve(Allocator::get(this), this, newSize, sizeof(T));
	}
	hkArrayUtil::destruct(this->m_data + n, this->m_size - n);
	hkArrayUtil::construct(this->m_data + this->m_size, n - this->m_size);
	this->m_size = n;
}

namespace hkgpMeshInternals
{
	struct VertexPointer
	{
		void* m_vertex;
		int m_index;
	};
}

// src: PC_PDB_2019 0x141977b00 (Havok hkgpMesh.cpp)
template void hkArray<hkArray<hkgpMeshInternals::VertexPointer, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_setSize_hkgpMesh_5

// @f4 0x141977c40
namespace ns_hkgpMesh_FanEdgeCollector_setVerticesTag {
struct Object {
    void* object;
    uint32_t flags;
    uint32_t unk0c;
};

struct Container {
    Object* entries;
    int count;
};

struct Target {
    char unk00[0x54];
    int value;
};

void hkgpMesh_FanEdgeCollector_setVerticesTag(Container* container, int amount)
{
    int index = 0;
    if (container->count > 0) {
        uint64_t offset = 0;
        do {
            Object* base = container->entries;
            uint32_t shift = *(uint32_t*)((char*)base + offset + 8) * 2;
            int slot = (9 >> shift) & 3;
            void* object = *(void**)((char*)base + offset);
            Target* target = *(Target**)((char*)object + slot * 8 + 0x10);
            target->value = amount;
            ++index;
            offset += 0x10;
        } while (index < container->count);
    }
}
}   // namespace ns_hkgpMesh_FanEdgeCollector_setVerticesTag

// @f4 0x141977e20
namespace ns_hkgpTopology_Edge_tryBind {
namespace hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        char reserved[0x10];
        Vertex* m_vertices[3];
        unsigned __int64 m_links[3];
    };

    static __forceinline unsigned int ip1mod3(int i)
    {
        return (unsigned int)(((__int64)9 >> (i << 1)) & 3);
    }

    struct Edge
    {
        Triangle* m_triangle;
        unsigned int m_index;

        __forceinline bool isValid() const { return m_triangle != nullptr; }

        __forceinline Vertex*& start() const { return m_triangle->m_vertices[(int)m_index]; }

        __forceinline Vertex*& end() const { return m_triangle->m_vertices[ip1mod3((int)m_index)]; }

        __forceinline unsigned __int64 uid() const { return (unsigned __int64)m_triangle + m_index; }

        __forceinline bool canBind(const Edge& edge) const
        {
            return (!edge.isValid()) || ((start() == edge.end()) && (end() == edge.start()));
        }

        __forceinline void bind(const Edge& edge) const
        {
            m_triangle->m_links[(int)m_index] = edge.uid();
            if (edge.isValid())
                edge.m_triangle->m_links[(int)edge.m_index] = uid();
        }
    };
}

namespace hkgpTopology
{
    template <typename E, typename V, typename T, typename P>
    struct Edge : E
    {
        bool tryBind(Edge const& edge) const;
    };
}

// src: PC_PDB_2019 0x141977e20
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::tryBind(
    hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*> const& edge) const
{
    const bool cb(canBind(edge));
    if (cb)
        bind(edge);
    return cb;
}
}   // namespace ns_hkgpTopology_Edge_tryBind
