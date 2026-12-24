// Functions of Havok/physics/internal/collide/shape/composite/compound/dynamic/hknpDynamicCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x14153a6c0
namespace ns_hkcdTreeQueries_visible_hknpDynamicCompoundShape {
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
void __fastcall hkcdTreeQueries_unary_hknpDynamicCompoundShape_14(const void* tree, void* stack, void* wrapper);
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
    bool isVisible;
};

// Allocates a LIFO-backed traversal stack and tests ray visibility against the tree.
// src: PC_PDB_2019 0x14153a6c0
bool hkcdTreeQueries_visible(const void* tree, const Ray& ray, void* collector) {
    Wrapper w;
    w.collector = collector;
    w.ray = ray;
    w.isVisible = true;
    {
        hkLocalArray stack(0x40);
        hkcdTreeQueries_unary_hknpDynamicCompoundShape_14(tree, &stack, &w);
    }
    return w.isVisible;
}
}   // namespace ns_hkcdTreeQueries_visible_hknpDynamicCompoundShape

// @f4 0x14153a8f0
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_ctor {
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* self, uint32_t size);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* imp_TlsGetValue;

struct Cls {
    void* data;
    uint32_t unk08;
    int32_t flags;
    void* unk10;
    uint32_t capacity;
};

extern "C" Cls* hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_ctor(Cls* self, int requested)
{
    int count = 0x40;
    self->flags = 0x80000000U;
    if (requested > count) {
        count = requested;
    }
    self->data = nullptr;
    self->unk08 = 0;
    self->capacity = static_cast<uint32_t>(count);
    void* result = nullptr;
    if (count != 0) {
        uint32_t tlsIndex = hkMemoryRouter_s_memoryRouter;
        typedef void*(__stdcall* TlsGetValueFn)(uint32_t);
        void* tls = reinterpret_cast<TlsGetValueFn>(imp_TlsGetValue)(tlsIndex);
        uint32_t r8d = static_cast<uint32_t>((count * 2 + 0x7f)) & 0xffffff80U;
        uint8_t* base = static_cast<uint8_t*>(tls);
        uint8_t* cur = *reinterpret_cast<uint8_t**>(base + 0x18);
        uint8_t* next = cur + static_cast<int64_t>(static_cast<int32_t>(r8d));
        if (static_cast<int32_t>(r8d) <= *reinterpret_cast<int32_t*>(base + 0x10) &&
            next <= *reinterpret_cast<uint8_t**>(base + 0x20)) {
            *reinterpret_cast<uint8_t**>(base + 0x18) = next;
            result = cur;
        } else {
            result = hkLifoAllocator_allocateFromNewSlab(tls, r8d);
        }
    }
    self->data = result;
    self->unk10 = result;
    self->flags = static_cast<uint32_t>(count) | 0x80000000U;
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_ctor

// @f4 0x14153a9e0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_ctor {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};


	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 32-byte array element.
struct Element
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
};

// An owner of such an array, a 16-bit counter and a pointer-sized value.
struct ElementArrayOwner
{
	hkArray<Element> m_elements;  // 00
	uint16_t m_count;                       // 10
	uint64_t m_value;                       // 18
	uint16_t m_flags;                       // 20

	ElementArrayOwner* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_ctor();
};

ElementArrayOwner* ElementArrayOwner::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_ctor()
{
	m_elements.m_capacityAndFlags = hkArray<Element>::DONT_DEALLOCATE_FLAG;
	m_elements.m_data = 0;
	m_count = 0;
	m_elements.clearAndDeallocate();
	m_count = 0;
	m_flags = 0;
	m_value = 0;
	return this;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_ctor

// @f4 0x14153abe0
namespace ns_hkLocalArray_unsigned_short_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<uint16_t>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<uint16_t>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_unsigned_short_ctor

// @f4 0x14153ac80
namespace ns_hkcdDynamicTree_DefaultTree32Storage_ctor {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// hkContainerHeapAllocator: the heap that Havok's containers allocate from.
struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};


	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkContainerHeapAllocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 32-byte array element.
struct Element
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
};

// An owner of such an array, a 16-bit counter and a pointer-sized value.
struct ElementArrayOwner
{
	hkArray<Element> m_elements;  // 00
	uint16_t m_count;                       // 10
	uint64_t m_value;                       // 18
	uint16_t m_flags;                       // 20

	ElementArrayOwner* hkcdDynamicTree_DefaultTree32Storage_ctor();
};

ElementArrayOwner* ElementArrayOwner::hkcdDynamicTree_DefaultTree32Storage_ctor()
{
	m_elements.m_capacityAndFlags = hkArray<Element>::DONT_DEALLOCATE_FLAG;
	m_elements.m_data = 0;
	m_count = 0;
	m_elements.clearAndDeallocate();
	m_count = 0;
	m_flags = 0;
	m_value = 0;
	return this;
}
}   // namespace ns_hkcdDynamicTree_DefaultTree32Storage_ctor

// @f4 0x14153ad90
namespace ns_hknpDynamicCompoundShapeData_ctor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
};
extern void* hknpDynamicCompoundShapeData_vftable[];
void hkcdDynamicTree_DefaultTree32Storage_ctor(void* apThis);

Object* hknpDynamicCompoundShapeData_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->pVtable = hknpDynamicCompoundShapeData_vftable;
	hkcdDynamicTree_DefaultTree32Storage_ctor(&apThis->k10);
	return apThis;
}
}   // namespace ns_hknpDynamicCompoundShapeData_ctor

// @f4 0x14153adc0
namespace ns_hknpDynamicCompoundShapeTree_ctor {
void hkcdDynamicTree_DefaultTree32Storage_ctor(void* apThis);

void* hknpDynamicCompoundShapeTree_ctor(void* apThis)
{
	hkcdDynamicTree_DefaultTree32Storage_ctor(apThis);
	return apThis;
}
}   // namespace ns_hknpDynamicCompoundShapeTree_ctor

// @f4 0x14153ade0
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_Codec32_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_Codec32_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_Codec32_dtor

// @f4 0x14153ae40
namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_dtor {
// The per-thread scrap heap: a bump allocator whose last block can be returned by moving the top back.
struct ScrapHeap {
    void Deallocate(void* block, int32_t size);

    void* vtable;
    void* base;
    int32_t maxBlockSize;
    uint32_t pad14;
    char* top;
    void* end;
    void* lastAllocation;
};

// The engine's memory pool object; slot 4 frees a block of a known size.
struct MemoryPoolInterface {
    virtual void Function0();
    virtual void Function1();
    virtual void Function2();
    virtual void Function3();
    virtual void Deallocate(void* block, uint32_t size);
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern MemoryPoolInterface hkContainerHeapAllocator_s_alloc;
void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int32_t size);

// Returns a block; the most recent one is given back by moving the top down.
inline void ScrapHeap::Deallocate(void* block, int32_t size) {
    int32_t alignedSize = (size + 0xf) & ~0xf;
    if (size <= maxBlockSize && static_cast<char*>(block) + alignedSize == top && lastAllocation != block) {
        top = static_cast<char*>(block);
    } else {
        hkLifoAllocator_slowBlockFree(this, block, alignedSize);
    }
}

// A wide-character buffer with a scrap-heap work area.
struct ScrapWideBuffer {
    void hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_dtor();

    wchar_t* data;
    uint32_t length;
    uint32_t capacity;
    wchar_t* scrap;
    uint32_t scrapLength;
};

// Returns the scrap work area to the thread's scrap heap and frees the owned buffer.
void ScrapWideBuffer::hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_dtor() {
    wchar_t* block = scrap;
    if (block == data) {
        length = 0;
    }
    int32_t size = (scrapLength * sizeof(wchar_t) + 0x7f) & ~0x7f;
    ScrapHeap* heap = static_cast<ScrapHeap*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    heap->Deallocate(block, size);
    length = 0;
    if ((capacity & 0x80000000) == 0) {
        MemoryPoolInterface& pool = hkContainerHeapAllocator_s_alloc;
        pool.Deallocate(data, (capacity & 0x3fffffff) * sizeof(wchar_t));
    }
    data = nullptr;
    capacity = 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_64_unsigned_short_dtor

// @f4 0x14153af00
namespace ns_hkcdDynamicTree_DynamicStorage_dtor_hknpDynamicCompoundShape {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_DynamicStorage_dtor_hknpDynamicCompoundShape(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_dtor_hknpDynamicCompoundShape

// @f4 0x14153af70
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStorage16_dtor

// @f4 0x14153afd0
namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 32);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkcdDynamicTree_Codec32_hkContainerHeapAllocator_dtor
