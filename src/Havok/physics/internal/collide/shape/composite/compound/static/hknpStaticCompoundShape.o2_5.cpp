// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x14156f1c0
namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hknpStaticCompoundShape {
extern void* (__stdcall *imp_TlsGetValue)(unsigned long idx);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchHeap {
    char pad[0x10];
    int limit;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchHeap* heap, int size);

enum { DONT_DEALLOCATE = 0x80000000 };

struct ScratchArray {
    void* data;
    int zero;
    int capacityFlags;
    void* data2;
    uint32_t count;
};

ScratchArray* hkcdTreeQueriesStacks_Dynamic_ctor_hknpStaticCompoundShape(ScratchArray* self, int n) {
    self->capacityFlags = 0x80000000;
    uint32_t count = n > 0x40 ? n : 0x40;
    self->data = 0;
    self->zero = 0;
    self->count = count;
    void* mem = 0;
    if (count != 0) {
        ScratchHeap* heap = (ScratchHeap*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (count * 0x30 + 0x7f) & ~0x7f;
        char* newCursor = heap->cursor + bytes;
        if (bytes <= heap->limit && newCursor <= heap->end) {
            mem = heap->cursor;
            heap->cursor = newCursor;
        } else {
            mem = hkLifoAllocator_allocateFromNewSlab(heap, bytes);
        }
    }
    self->data = mem;
    self->data2 = mem;
    self->capacityFlags = count | 0x80000000;
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hknpStaticCompoundShape

// @f4 0x14156f310
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_ctor {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct TreeNode64 { char data[64]; };

struct hkArrayNodes
{
    hkArrayNodes() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            static_cast<hkMemoryAllocator&>(hkContainerHeapAllocator_s_alloc).bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(TreeNode64));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    TreeNode64* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynamicTree
{
    DynamicTree();

    hkArrayNodes m_nodes;       // 0x00
    void* m_firstFree;          // 0x10
    void* m_numLeaves;          // 0x18
    void* m_root;               // 0x20
};

// src: PC_PDB_2019 0x14156f310
DynamicTree::DynamicTree()
{
    m_firstFree = 0;
    m_nodes.clearAndDeallocate();
    m_firstFree = 0;
    m_root = 0;
    m_numLeaves = 0;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_ctor

// @f4 0x14156f4e0
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_ctor {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element {
    char bytes[0x20];
};

struct Array {
    Element* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x14156f4e0 (hkArray<hkAabb,hkContainerHeapAllocator>::hkArray<hkAabb,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array* hkArray_hkAabb_hkContainerHeapAllocator_ctor(Array* array, int n)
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
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_ctor

// @f4 0x14156f700
namespace ns_hkLocalArray_ctor_hknpStaticCompoundShape {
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

    hkLocalArray* hkLocalArray_ctor_hknpStaticCompoundShape(int n);
};

hkLocalArray* hkLocalArray::hkLocalArray_ctor_hknpStaticCompoundShape(int n)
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
}   // namespace ns_hkLocalArray_ctor_hknpStaticCompoundShape

// @f4 0x14156fc10
namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUlong_dtor {
// hkArray of 64-byte elements: clears the size and, when the storage is heap-allocated (capacity flag clear), frees
// it through the container heap allocator; leaves the array empty with the "don't free" flag set.

class hkContainerHeapAllocator
{
public:
	virtual void Unk00() = 0;
	virtual void Unk01() = 0;
	virtual void Unk02() = 0;
	virtual void Unk03() = 0;
	virtual void BufFree(void* a_ptr, int32_t a_numBytes) = 0;  // 0x20
};

extern uint64_t hkContainerHeapAllocator_s_alloc;

struct Element64
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
};

struct hkArray64
{
	void hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUlong_dtor();

	Element64* data;                 // 00
	int32_t size;                    // 08
	int32_t capacityAndFlags;        // 0C
};

void hkArray64::hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUlong_dtor()
{
	size = 0;
	if (capacityAndFlags >= 0)
		reinterpret_cast<hkContainerHeapAllocator*>(&hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacityAndFlags & 0x3FFFFFFF) * sizeof(Element64));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdDynamicTree_DefaultDynamicStorage_hkcdDynamicTree_CodecRawUlong_dtor

// @f4 0x14156fc70
namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hknpStaticCompoundShape {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct hkLifoAllocator
{
    char pad[0x10];
    int slabSize;               // 0x10
    int pad14;
    char* current;              // 0x18
    char* end;                  // 0x20
    char* firstNonLifoEnd;      // 0x28
};

class hkContainerAllocator
{
public:
    virtual void* blockAlloc(int bytes);
    virtual void blockFree(void* block, int bytes);
    virtual void* bufAlloc(int& bytes);
    virtual void* bufRealloc(void* block, int oldBytes, int& newBytes);
    virtual void bufFree(void* block, int bytes);
};

struct Element
{
    char bytes[0x30];
};

struct hkLocalArray
{
    Element* data;            // 0x00
    int size;                           // 0x08
    int capacityAndFlags;               // 0x0c
    Element* localMemory;     // 0x10
    int localCapacity;                  // 0x18

    void hkcdTreeQueriesStacks_Dynamic_dtor_hknpStaticCompoundShape();
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern hkContainerAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* block, int size);

// hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6 in the 2019 PC symbols; placeholder name kept (template: hkcdTreeQueriesStacks::Dynamic<64,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>::~Dynamic<64,hk)
void hkLocalArray::hkcdTreeQueriesStacks_Dynamic_dtor_hknpStaticCompoundShape()
{
    Element* local = localMemory;
    if (local == data)
        size = 0;
    int bytes = (localCapacity * (int)sizeof(Element) + 127) & 0xffffff80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & 0xfffffff0;
    if (bytes > allocator->slabSize || (char*)local + aligned != allocator->current || allocator->firstNonLifoEnd == (char*)local)
        hkLifoAllocator_slowBlockFree(allocator, local, aligned);
    else
        allocator->current = (char*)local;
    int flags = capacityAndFlags;
    size = 0;
    if (flags >= 0) {
        hkContainerAllocator& container = hkContainerHeapAllocator_s_alloc;
        container.bufFree(data, (flags & 0x3fffffff) * (int)sizeof(Element));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_dtor_hknpStaticCompoundShape

// @f4 0x14156fd30
namespace ns_hkcdDynamicTree_DynamicStorage_dtor_hknpStaticCompoundShape {
class hkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void BufFree(void* data, int bytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // container heap allocator

struct Element
{
    char data[0x40];
};

struct hkArray
{
    Element* data;    // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0C: 0x80000000 = do not deallocate

    void hkcdDynamicTree_DynamicStorage_dtor_hknpStaticCompoundShape();
};

// Clears the array and frees its buffer unless it is marked do-not-deallocate.
void hkArray::hkcdDynamicTree_DynamicStorage_dtor_hknpStaticCompoundShape()
{
    size = 0;
    if (capacityAndFlags >= 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.BufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(Element));
    }
    data = 0;
    capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_dtor_hknpStaticCompoundShape

// @f4 0x14156fd90
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_dtor {
// The heap allocator's virtual table.  src: RTTI (hkMemoryAllocator)
struct hkAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* allocator, void* p, int numBytes);
};

// The allocator singleton the engine's heap containers use.  src: RTTI (hkContainerHeapAllocator)
struct hkContainerHeapAllocator {
    hkAllocatorVtable* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// The header shared by every hkArray<T>.  src: RTTI (class key)
struct hkArrayBase {
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
};

void hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_dtor(hkArrayBase* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, array->data,
                                      (array->capacityAndFlags & 0x3fffffff) * 6);
        array->data = 0;
        array->capacityAndFlags = 0x80000000;
        return;
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_dtor

// @f4 0x14156fe10
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_dtor

// @f4 0x14156fe70
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_dtor {
// The heap allocator's virtual table.  src: RTTI (hkMemoryAllocator)
struct hkAllocatorVtable {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void (*bufFree)(void* allocator, void* p, int numBytes);
};

// The allocator singleton the engine's heap containers use.  src: RTTI (hkContainerHeapAllocator)
struct hkContainerHeapAllocator {
    hkAllocatorVtable* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

// The header shared by every hkArray<T>.  src: RTTI (class key)
struct hkArrayBase {
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
};

void hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_dtor(hkArrayBase* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, array->data,
                                      (array->capacityAndFlags & 0x3fffffff) * 6);
        array->data = 0;
        array->capacityAndFlags = 0x80000000;
        return;
    }
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_dtor

// @f4 0x14156fed0
namespace ns_hkArray_hknpShapeKeyMask_hkContainerHeapAllocator_dtor {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_hknpShapeKeyMask_hkContainerHeapAllocator_dtor();
};

void BufferStub::hkArray_hknpShapeKeyMask_hkContainerHeapAllocator_dtor()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace ns_hkArray_hknpShapeKeyMask_hkContainerHeapAllocator_dtor

// @f4 0x14156ff30
namespace ns_hkArray_hkcdStaticTree_Codec3Axis6_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void bufFree(void* pointer, int32_t bytes);
};

struct hkContainerHeapAllocator {
    __forceinline hkMemoryAllocator& Get() {
        return *reinterpret_cast<hkMemoryAllocator*>(this);
    }

    void* vtable;
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Triple {
    uint16_t values[3];
};

template <class T>
struct hkArray {
    __forceinline void clearAndDeallocate() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            hkContainerHeapAllocator_s_alloc.Get().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct TripleArray : hkArray<Triple> {
    void hkArray_hkcdStaticTree_Codec3Axis6_hkContainerHeapAllocator_dtor();
};

// Empties the array and releases its storage.
void TripleArray::hkArray_hkcdStaticTree_Codec3Axis6_hkContainerHeapAllocator_dtor() {
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkcdStaticTree_Codec3Axis6_hkContainerHeapAllocator_dtor

// @f4 0x14156ff90
namespace ns_hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_dtor

// @f4 0x14156fff0
namespace ns_hkArray_dtor_hknpStaticCompoundShape {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_dtor_hknpStaticCompoundShape(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_dtor_hknpStaticCompoundShape
