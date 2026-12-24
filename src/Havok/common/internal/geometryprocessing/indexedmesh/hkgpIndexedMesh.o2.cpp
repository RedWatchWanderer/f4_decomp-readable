// Functions of Havok/common/internal/geometryprocessing/indexedmesh/hkgpIndexedMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x14197c000
namespace ns_hkArrayBase_setSize_hkgpIndexedMesh {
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
    // src: PC_PDB_2019 0x14197c000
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

class hkgpIndexedMesh
{
public:
    // A 16-byte edge match record.
    struct EdgeMatch
    {
        uint64_t unk00;
        uint64_t unk08;
    };
};

template void hkArrayBase<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_setSize_hkgpIndexedMesh

// @f4 0x14197c100
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh {
// src: PC_PDB_2019 0x14197c100 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh(uint8_t* self)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0xe00) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0xe00);
        *(uint64_t*)(v1 + 0xe00) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x60) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0xe18) = (*(uint32_t*)(v1 + 0xe18) + 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh

// @f4 0x14197c180
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh_2 {
// src: PC_PDB_2019 0x14197c180 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh_2(uint8_t* self)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x600) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x600);
        *(uint64_t*)(v1 + 0x600) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x20) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x618) = (*(uint32_t*)(v1 + 0x618) + 1);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpIndexedMesh_2

// @f4 0x14197c200
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMesh {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkContainerHeapAllocator;

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkGeometryProcessing
{
    struct Pool;

    struct PoolNode
    {
        PoolNode* next;
        uint8_t unknown008[0x58];
        Pool* owner;
    };

    struct Pool
    {
        uint8_t unknown000[0xe00];
        PoolNode* freeList;
        uint8_t unknowne08[0x10];
        uint32_t count;
    };

    template <typename T, uint32_t Capacity, typename Allocator>
    class PoolAllocator
    {
    public:
        Pool* pool;
    };
}

extern hkGeometryProcessing::Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object);

hkgpIndexedMeshDefinitions::Triangle* hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMesh(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object)
{
    hkGeometryProcessing::Pool* pool = object->pool;
    if (pool == NULL || pool->freeList == NULL)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh(object);
    if (pool != NULL)
    {
        hkGeometryProcessing::PoolNode* node = pool->freeList;
        pool->freeList = node->next;
        node->owner = pool;
        pool->count++;
        return (hkgpIndexedMeshDefinitions::Triangle*)node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMesh

// @f4 0x14197c250
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMesh_2 {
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

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2();

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMesh_2(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2();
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
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpIndexedMesh_2

// @f4 0x14197c2a0
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMesh {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkContainerHeapAllocator;

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

namespace hkGeometryProcessing
{
    struct Pool;

    struct PoolNode
    {
        PoolNode* next;
        uint8_t unknown008[0x58];
        Pool* owner;
    };

    struct Pool
    {
        uint8_t unknown000[0xe00];
        PoolNode* freeList;
        uint8_t unknowne08[0x10];
        uint32_t count;
    };

    template <typename T, uint32_t Capacity, typename Allocator>
    class PoolAllocator
    {
    public:
        Pool* pool;
    };
}

extern hkGeometryProcessing::Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object);

hkgpIndexedMeshDefinitions::Triangle* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMesh(hkGeometryProcessing::PoolAllocator<hkgpIndexedMeshDefinitions::Triangle, 32, hkContainerHeapAllocator>* object)
{
    hkGeometryProcessing::Pool* pool = object->pool;
    if (pool == NULL || pool->freeList == NULL)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh(object);
    if (pool != NULL)
    {
        hkGeometryProcessing::PoolNode* node = pool->freeList;
        pool->freeList = node->next;
        node->owner = pool;
        pool->count++;
        return (hkgpIndexedMeshDefinitions::Triangle*)node;
    }
    return NULL;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMesh

// @f4 0x14197c2f0
namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMesh_2 {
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

extern List* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2();

Node* hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMesh_2(Owner* object)
{
    List* list = object->list;
    if (list == NULL || list->firstNode == NULL)
        list = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2();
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
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateItem_hkgpIndexedMesh_2

// @f4 0x14197c340
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh {
// hkContainerHeapAllocator::s_alloc, declared over its placeholder: only the slot this function calls is named.
class ContainerHeapAllocator {
public:
    virtual void Slot0();
    virtual void *Allocate(int size);
};

extern ContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct PoolSlot {
    PoolSlot *next;
    char data[0x68];
};

struct PoolPage {
    PoolSlot slots[32];
    PoolSlot *freeList;
    PoolPage *previous;
    PoolPage *next;
    unsigned int used;
    char pad[4];
};

struct PoolPageList {
    PoolPage *head;
    PoolPage *hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh();
};

// src: PC_PDB_2019 0x14197c340
PoolPage *PoolPageList::hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh()
{
    ContainerHeapAllocator &allocator = hkContainerHeapAllocator_s_alloc;
    PoolSlot *free = 0;
    PoolPage *page = (PoolPage *)allocator.Allocate(sizeof(PoolPage));
    if (page) {
        for (int index = 31; index >= 0; --index) {
            PoolSlot *slot = &page->slots[index];
            slot->next = free;
            free = slot;
        }
        page->used = 0;
        page->freeList = free;
        page->previous = 0;
        page->next = head;
        head = page;
        if (page->next)
            page->next->previous = page;
    }
    return page;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh

// @f4 0x14197c3e0
namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2 {
struct Node {
    Node* next;
    uint8_t unk08[0x28];
};

struct Page {
    Node nodes[32];
    Node* freeList;
    Page* nextPage;
    Page* prevPage;
    uint32_t count;
};

struct AllocatorTable {
    void (*unk00)();
    Page* (*allocate)(void* instance, uint32_t size);
};

struct Allocator {
    AllocatorTable* table;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct Owner {
    Page* head;
};

Page* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2(Owner* owner)
{
    Node* tail = 0;
    Page* page = (*reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)).table->allocate(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc), 0x620);
    if (page)
    {
        for (int i = 31; i >= 0; --i) {
            Node* node = &page->nodes[i];
            node->next = tail;
            tail = node;
        }

        page->count = 0;
        page->freeList = tail;
        page->nextPage = 0;
        page->prevPage = owner->head;
        owner->head = page;
        if (page->prevPage)
            page->prevPage->nextPage = page;
    }
    return page;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpIndexedMesh_2

// @f4 0x14197c4a0
namespace ns_hkgpIndexedMeshInternals_RingCollector_appendTriangle {
struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

struct PtrArrayHolder {
    PtrArray* array;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, PtrArray* array, uint32_t itemSize);

void hkgpIndexedMeshInternals_RingCollector_appendTriangle(PtrArrayHolder* holder, void* value)
{
    PtrArray* array = holder->array;

    if (array->size == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    array->data[(int64_t)(int32_t)array->size] = value;
    array->size++;
}
}   // namespace ns_hkgpIndexedMeshInternals_RingCollector_appendTriangle

// @f4 0x14197c560
namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_bind {
namespace hkgpIndexedMeshDefinitions {
struct Edge {
    unsigned char data[16];
};
}

namespace hkgpIndexedMeshInternals {
struct DefaultEdgeCollapseInterface {
    virtual void bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1);
};

// src: PC_PDB_2019 0x14197c560
void DefaultEdgeCollapseInterface::bind(hkgpIndexedMeshDefinitions::Edge e0, hkgpIndexedMeshDefinitions::Edge e1) {}
}
}   // namespace ns_hkgpIndexedMeshInternals_DefaultEdgeCollapseInterface_bind

// @f4 0x14197c570
namespace ns_hkgpTopology_Edge_canBind {
struct FieldTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t values[1];
};

struct FieldHolder
{
    FieldTable* table;
    int32_t index;
};

bool hkgpTopology_Edge_canBind(FieldHolder* left, FieldHolder* right)
{
    FieldTable* rightTable = right->table;
    if (rightTable != 0)
    {
        int rightIndex = right->index;
        int leftIndex = left->index;
        FieldTable* leftTable = left->table;
        int64_t mask = 9;

        uint32_t rightField = (uint32_t)(mask >> (2 * rightIndex)) & 3;
        if (leftTable->values[leftIndex] == rightTable->values[rightField])
        {
            uint32_t leftField = (uint32_t)(mask >> (2 * leftIndex)) & 3;
            if (leftTable->values[leftField] == rightTable->values[rightIndex])
                return true;
        }
        return false;
    }
    return true;
}
}   // namespace ns_hkgpTopology_Edge_canBind

// @f4 0x14197c5c0
namespace ns_hkGeometryProcessing_HashTable_clear_hkgpIndexedMesh {
// src: PC_PDB_2019 0x14197c5c0
// Havok/Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.cpp
typedef void (*DeallocateFn)(void* self, void* p, unsigned int bytes);
struct Alloc { DeallocateFn* vtbl; };
extern "C" { extern Alloc hkContainerHeapAllocator_s_alloc; }

namespace hkgpIndexedMesh { struct EdgeMatch { }; }
struct hkContainerHeapAllocator { };

template <typename T, typename A> struct hkArray {
    T* m_data; int m_size; int m_capacityAndFlags;
    void clearAndDeallocate() {
        m_size = 0;
        if (!(m_capacityAndFlags < 0))
            hkContainerHeapAllocator_s_alloc.vtbl[4](&hkContainerHeapAllocator_s_alloc, m_data, (unsigned int)((m_capacityAndFlags & 0x3fffffff) * 16));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkGeometryProcessing {
template <typename T, typename A> class HashTable {
public:
    hkArray< hkArray<T, A>, A > m_buckets;
    int m_numItems;
    void clear();
};
template <typename T, typename A>
void HashTable<T, A>::clear() {
    hkArray<T, A>* data = m_buckets.m_data;
    int n = m_buckets.m_size;
    int i = n - 1;
    for (; i >= 0; --i) { data[i].clearAndDeallocate(); }
    m_numItems = 0;
    m_buckets.m_size = 0;
}
template class HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>;
}
}   // namespace ns_hkGeometryProcessing_HashTable_clear_hkgpIndexedMesh

// @f4 0x14197c690
namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMesh {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkgpIndexedMesh(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = reinterpret_cast<Object*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMesh

// @f4 0x14197c6f0
namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMesh_2 {
extern "C" char hkContainerHeapAllocator_s_alloc[];

struct Arr
{
    void* m_data;
    int m_size;
    int m_capacity;
};

// src: PC_PDB_2019 0x14197c6f0
void clearAndDeallocate(Arr* self)
{
    int cap = self->m_capacity;
    self->m_size = 0;
    if (cap >= 0)
    {
        void* p = self->m_data;
        void** vt = *(void***)hkContainerHeapAllocator_s_alloc;
        ((void (*)(void*, void*, unsigned int))vt[4])(hkContainerHeapAllocator_s_alloc, p,
            (unsigned int)(cap & 0x3fffffff) * 16u);
    }
    self->m_data = 0;
    self->m_capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkgpIndexedMesh_2

// @f4 0x14197c750
namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_expandOne {
// src: PC_PDB_2019 0x14197c750
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

class hkContainerTempAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkgpIndexedMesh
{
	struct EdgeMatch
	{
		char m_pad[16];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& expandOne();
};

// src: PC_PDB_2019 0x14197c750
template <typename T, typename A>
T& hkArray<T, A>::expandOne()
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>;
}   // namespace ns_hkArray_hkgpIndexedMesh_EdgeMatch_hkContainerHeapAllocator_expandOne

// @f4 0x14197c7a0
namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_expandOne {
struct PtrArray;

struct Object
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray*,uint32_t);

Object* hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray*)array, 0x10);

    Object* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk0c = 0x80000000;
        entry->unk00 = 0;
        entry->unk08 = 0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkgpIndexedMesh_SetInfos_hkContainerHeapAllocator_expandOne

// @f4 0x14197c800
namespace ns_hkArray_expandOne_hkgpIndexedMesh {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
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
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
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
    // src: PC_PDB_2019 0x14197c800
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }

    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

template hkArray<int, hkContainerHeapAllocator>& hkArray<hkArray<int, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_expandOne_hkgpIndexedMesh

// @f4 0x14197c860
namespace ns_hkGeometryProcessing_HashTable_find_hkgpIndexedMesh_EdgeMatch {
namespace hkgpIndexedMeshDefinitions {

// src: reasoned (the hash reads the vertex's key at +0x10)
struct Vertex {
    Vertex* m_prev;
    Vertex* m_next;
    hkUlong m_key;
};

// src: reasoned (the edges read three vertex pointers from +0x10)
struct Triangle {
    Triangle* m_prev;
    Triangle* m_next;
    Vertex* m_vertices[3];
};

// A triangle and the index of one of its edges.  src: PC_PDB_2019 (EdgeMatch::m_edge, 16 bytes)
struct Edge {
    static int next(int i) { return (9 >> (i << 1)) & 3; }

    Vertex* start() const { return m_triangle->m_vertices[m_index]; }
    Vertex* end() const { return m_triangle->m_vertices[next(m_index)]; }

    Triangle* m_triangle;
    int m_index;
};

}  // namespace hkgpIndexedMeshDefinitions

struct hkgpIndexedMesh {
    // An edge looking for its opposite: two edges match when they join the same vertices the other way round.
    // src: PC_PDB_2019
    struct EdgeMatch {
        static hkUint32 hashKeys(hkUlong a, hkUlong b) {
            hkUlong h;
            if (a < b) h = b * 0x1958e9 ^ a * 0x3442a5;
            else h = a * 0x1958e9 ^ b * 0x3442a5;
            return (hkUint32)h;
        }
        hkUint32 getHash() const { return hashKeys(m_edge.start()->m_key, m_edge.end()->m_key); }
        // An edge with no triangle matches any entry.
        bool operator==(const EdgeMatch& other) const {
            return !other.m_edge.m_triangle || (m_edge.start() == other.m_edge.end() && m_edge.end() == other.m_edge.start());
        }

        hkgpIndexedMeshDefinitions::Edge m_edge;
    };
};

namespace hkGeometryProcessing {

// src: PC_PDB_2019
template <typename T, typename ALLOCATOR>
class HashTable {
public:
    T* find(const T& value);

    hkArray<hkArray<T, ALLOCATOR>, ALLOCATOR> m_buckets;
    int m_numItems;
};

// src: PC_PDB_2019 0x14197c860
template <typename T, typename ALLOCATOR>
T* HashTable<T, ALLOCATOR>::find(const T& value) {
    hkArray<T, ALLOCATOR>& bucket = m_buckets[value.getHash() % m_buckets.getSize()];
    const int index = bucket.indexOf(value);
    return index == -1 ? 0 : &bucket[index];
}

template hkgpIndexedMesh::EdgeMatch* HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::find(const hkgpIndexedMesh::EdgeMatch&);

}  // namespace hkGeometryProcessing
}   // namespace ns_hkGeometryProcessing_HashTable_find_hkgpIndexedMesh_EdgeMatch

// @f4 0x14197c960
namespace ns_hkGeometryProcessing_HashTable_find_int_hkgpIndexedMesh_EdgeMatch {
struct Triangle
{
    char pad[0x10];
    uint64_t m_vertices[3];
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;
    static int Next(int i) { return (9 >> (i * 2)) & 3; }
    uint64_t Start() const { return m_triangle->m_vertices[m_index]; }
    uint64_t End() const { return m_triangle->m_vertices[Next(m_index)]; }
};

struct EdgeMatch
{
    Edge m_edge;
    bool operator==(const EdgeMatch& o) const
    {
        if (!o.m_edge.m_triangle)
            return true;
        return m_edge.Start() == o.m_edge.End() && m_edge.End() == o.m_edge.Start();
    }
};

struct EdgeArray
{
    EdgeMatch* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct HashTable
{
    EdgeArray* m_buckets;
    int m_bucketCount;
    int m_cap;
    int m_numItems;
    EdgeMatch* find(int hash, const EdgeMatch& value);
};

EdgeMatch* HashTable::find(int hash, const EdgeMatch& value)
{
    int bucketIndex = (int)((unsigned)hash % (unsigned)m_bucketCount);
    EdgeArray& bucket = m_buckets[bucketIndex];
    int index = -1;
    for (int i = 0; i < bucket.m_size; ++i)
    {
        if (bucket.m_data[i] == value)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
        return 0;
    return &bucket.m_data[index];
}
}   // namespace ns_hkGeometryProcessing_HashTable_find_int_hkgpIndexedMesh_EdgeMatch

// @f4 0x14197cb60
namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_indexOf {
struct Triangle
{
    char pad[0x10];
    uint64_t m_vertices[3];
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;
    static int Next(int i) { return (9 >> (i * 2)) & 3; }
    uint64_t Start() const { return m_triangle->m_vertices[m_index]; }
    uint64_t End() const { return m_triangle->m_vertices[Next(m_index)]; }
};

struct EdgeMatch
{
    Edge m_edge;
    bool operator==(const EdgeMatch& o) const
    {
        if (!o.m_edge.m_triangle)
            return true;
        return m_edge.Start() == o.m_edge.End() && m_edge.End() == o.m_edge.Start();
    }
};

struct EdgeArray
{
    EdgeMatch* m_data;
    int m_size;
    int m_capacityAndFlags;
    int indexOf(const EdgeMatch& t, int startIdx, int endIdx) const;
};

int EdgeArray::indexOf(const EdgeMatch& t, int startIdx, int endIdx) const
{
    if (endIdx < 0)
        endIdx = m_size;
    for (int i = startIdx; i < endIdx; ++i)
    {
        if (m_data[i] == t)
            return i;
    }
    return -1;
}
}   // namespace ns_hkArrayBase_hkgpIndexedMesh_EdgeMatch_indexOf

// @f4 0x14197cc20
namespace ns_hkGeometryProcessing_HashTable_insert_hkgpIndexedMesh_EdgeMatch {
// Havok geometry-processing types this unit needs, declared where the shared headers leave them out.
typedef int32_t hkInt32;
typedef uint32_t hkUint32;
typedef int64_t hkInt64;
typedef uint64_t hkUint64;

class hkMemoryAllocator;
struct hkContainerHeapAllocator;

// The heap allocator instance the mesh arrays reserve through.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
	static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);
};

template <typename T, typename Allocator>
struct hkArray
{
	T* m_data;
	hkInt32 m_size;
	hkInt32 m_capacityAndFlags;

	T& operator[](int i) { return m_data[i]; }
	T& back() { return m_data[m_size - 1]; }

	void pushBack(const T& t)
	{
		if (m_size == (m_capacityAndFlags & 0x3fffffff))
		{
			hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, (int)sizeof(T));
		}
		T* element = m_data + m_size;
		m_size = m_size + 1;
		*element = t;
	}
};

namespace hkgpIndexedMeshDefinitions
{
	struct Vertex
	{
		hkUint64 m_unknown00;
		hkUint64 m_unknown08;
		hkUint64 m_key;              // +0x10, what the vertex is identified by
	};

	struct Triangle
	{
		hkUint64 m_unknown00;
		hkUint64 m_unknown08;
		Vertex* m_vertex[3];         // +0x10, one pointer per corner
	};

	struct Edge
	{
		Triangle* m_triangle;        // +0x00
		hkInt32 m_vertexIndex;       // +0x08, the corner the edge leaves from
	};
}

namespace hkgpIndexedMesh
{
	// An edge of a triangle together with the triangle it came from.
	struct EdgeMatch
	{
		hkgpIndexedMeshDefinitions::Edge m_edge;

		// A match pairs an edge with the edge that runs the other way, so the hash of the
		// two end points must not depend on which of them is stored first.
		static hkUint64 getHash(const EdgeMatch& value)
		{
			const hkgpIndexedMeshDefinitions::Edge& edge = value.m_edge;
			const int index = edge.m_vertexIndex;
			const hkgpIndexedMeshDefinitions::Vertex* vertexA = edge.m_triangle->m_vertex[index];
			const hkgpIndexedMeshDefinitions::Vertex* vertexB =
				edge.m_triangle->m_vertex[(int)(((hkInt64)0x9 >> (2 * index)) & 3)];
			const hkUint64 keyB = vertexB->m_key;
			const hkUint64 keyA = vertexA->m_key;
			if (keyA < keyB)
			{
				return (keyB * 0x1958e9) ^ (keyA * 0x3442a5);
			}
			return (keyA * 0x1958e9) ^ (keyB * 0x3442a5);
		}
	};
}

namespace hkGeometryProcessing
{
	template <typename T, typename Allocator>
	struct HashTable
	{
		hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
		hkInt32 m_numItems;

		T* insert(const T& value);
	};
}

// src: PC_PDB_2019 0x14197cc20
template <typename T, typename Allocator>
T* hkGeometryProcessing::HashTable<T, Allocator>::insert(const T& value)
{
	const hkUint32 hash = (hkUint32)T::getHash(value);
	++m_numItems;
	hkArray<T, Allocator>& bucket = m_buckets[hash % m_buckets.m_size];
	bucket.pushBack(value);
	return &bucket.back();
}

template struct hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>;
}   // namespace ns_hkGeometryProcessing_HashTable_insert_hkgpIndexedMesh_EdgeMatch

// @f4 0x14197cd00
namespace ns_hkGeometryProcessing_HashTable_insert_int_hkgpIndexedMesh_EdgeMatch {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkgpIndexedMesh
{
    struct EdgeMatch
    {
        uint64_t unknown000;
        uint64_t unknown008;
    };
}

struct Bucket
{
    hkgpIndexedMesh::EdgeMatch* data;
    int32_t count;
    int32_t capacity;
};

struct HashTable
{
    Bucket* buckets;
    uint32_t bucketCount;
    uint8_t unknown00c[4];
    uint32_t unknown010;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

hkgpIndexedMesh::EdgeMatch* hkGeometryProcessing_HashTable_insert_int_hkgpIndexedMesh_EdgeMatch(HashTable* table, int key, const hkgpIndexedMesh::EdgeMatch& value)
{
    table->unknown010++;
    int32_t index = static_cast<uint32_t>(key) % table->bucketCount;
    Bucket* bucket = table->buckets + index;
    if (bucket->count == (bucket->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, bucket, 0x10);
    hkgpIndexedMesh::EdgeMatch* entry = bucket->data + bucket->count;
    bucket->count++;
    entry->unknown000 = value.unknown000;
    entry->unknown008 = value.unknown008;
    return bucket->data + (bucket->count - 1);
}
}   // namespace ns_hkGeometryProcessing_HashTable_insert_int_hkgpIndexedMesh_EdgeMatch

// @f4 0x14197ce50
namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Triangle {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Triangle

// @f4 0x14197ceb0
namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Vertex {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Vertex

// @f4 0x14197cf10
namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Edge {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_pushBack_hkgpIndexedMeshDefinitions_Edge(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_pushBack_hkgpIndexedMeshDefinitions_Edge

// @f4 0x14197cf90
namespace ns_hkGeometryProcessing_HashTable_remove_hkgpIndexedMesh_EdgeMatch {
// src: PC_PDB_2019 0x14197cf90
struct hkgpIndexedMeshDefinitions {
    struct Vertex { void* owner; void* next; unsigned __int64 key; };
    struct Triangle { void* vtable; void* owner; Vertex* vertices[3]; };
    struct Edge { Triangle* triangle; int index; };
};
struct hkgpIndexedMesh {
    struct EdgeMatch {
        hkgpIndexedMeshDefinitions::Edge m_edge;
        unsigned __int64 getHash() const {
            unsigned __int64 a = m_edge.triangle->vertices[(9LL >> (2 * m_edge.index)) & 3]->key;
            unsigned __int64 b = m_edge.triangle->vertices[m_edge.index]->key;
            if (b < a) return a * 0x1958e9 ^ b * 0x3442a5; return b * 0x1958e9 ^ a * 0x3442a5;
        }
        bool operator==(const EdgeMatch& other) const {
            return !other.m_edge.triangle || (m_edge.triangle->vertices[m_edge.index] == other.m_edge.triangle->vertices[(9LL >> (2 * other.m_edge.index)) & 3] && m_edge.triangle->vertices[(9LL >> (2 * m_edge.index)) & 3] == other.m_edge.triangle->vertices[other.m_edge.index]);
        }
    };
};
struct hkGeometryProcessing {
    template<class VALUE, class ALLOCATOR> class HashTable {
    public:
        hkArray<hkArray<VALUE, ALLOCATOR>, ALLOCATOR> m_buckets;
        int m_numItems;
        void remove(const VALUE& value);
    };
};
// src: PC_PDB_2019 0x14197cf90
template<> void hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(const hkgpIndexedMesh::EdgeMatch& value) {
    unsigned int hash = (unsigned int)value.getHash();
    --m_numItems;
    hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>& values = m_buckets[hash % m_buckets.getSize()];
    const int index = values.indexOf(value);
    if (index >= 0) values.removeAt(values.indexOf(value));
}


}   // namespace ns_hkGeometryProcessing_HashTable_remove_hkgpIndexedMesh_EdgeMatch
