// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1424ac700
namespace ns_BSNavmeshWaypoint_Write {
struct Cls {
    float f00;
    float f04;
    float f08;
    uint16_t u0c;
    uint32_t u10;
};

extern "C" void BSNavmeshWaypoint_Write(Cls* self, void* writer)
{
    void** vtbl = *reinterpret_cast<void***>(writer);
    typedef void (*SetFloatFn)(void*, float);
    typedef void (*SetWordFn)(void*, uint16_t);
    typedef void (*SetDwordFn)(void*, uint32_t);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f00);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f04);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetFloatFn>(vtbl[1])(writer, self->f08);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetWordFn>(vtbl[6])(writer, self->u0c);
    vtbl = *reinterpret_cast<void***>(writer);
    reinterpret_cast<SetDwordFn>(vtbl[4])(writer, self->u10);
}
}   // namespace ns_BSNavmeshWaypoint_Write

// @f4 0x1424ac770
namespace ns_BSNavmeshWaypoint_Read {
struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void BSNavmeshWaypoint_Read(Cls* self, void* reader)
{
    void** vtbl = *reinterpret_cast<void***>(reader);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    typedef void (*Fn20)(void*, void*);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk00);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk04);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtbl[1])(reader, &self->unk08);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtbl[6])(reader, &self->unk0c);
    vtbl = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn20>(vtbl[4])(reader, &self->unk10);
}
}   // namespace ns_BSNavmeshWaypoint_Read

// @f4 0x1424ac7e0
namespace ns_BSNavmesh_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
void BSTArrayBase_ctor(BSTArrayBase *);
struct NavArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  NavArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
extern char BSTScatterTableKernel_deadbeef_385, BSTScatterTableKernel_deadbeef_386, BSTScatterTableKernel_deadbeef_12, BSTScatterTableKernel_deadbeef_4,
    BSTScatterTableKernel_deadbeef_387;
struct NavTable {
  __int64 allocator;
  unsigned bucketPolicy, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocationPolicy, *entries;
  NavTable(const void *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct BSNavmeshGrid;
void BSNavmeshGrid_ctor(BSNavmeshGrid *);
struct BSNavmeshGrid {
  BSNavmeshGrid() { BSNavmeshGrid_ctor(this); }
  unsigned gridSize;
  float columnLength, rowLength, minBounds[3], maxBounds[3];
  void *gridData;
};

extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryScope {
  unsigned previous;
  MemoryScope(unsigned n) : previous(etMemContextS_2) { etMemContextS_2 = n; }
  void restore() { etMemContextS_2 = previous; }
};
extern unsigned MemoryManager_Instance_uiinitFence;
struct NavMemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
};
extern NavMemoryManager MemoryManager_Instance_cbuffer;
// src: RTTI and public BSNavmesh layout
struct BSIntrusiveRefCounted {
  unsigned refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};
struct CellPointer {
  void *ptr;
  CellPointer() : ptr(0) {}
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  NavArray vertices, triangles, extraEdgeInfo, doorPortals, closedDoors,
      coverArray;
  NavTable coverMap;
  BSNavmeshGrid meshGrid;
  NavArray obstacles;
  NavTable *triangleToObstacleMap;
  NavArray obstaclePOVs;
  NavTable precuts, activePrecuts, portalSwaps;
  NavArray disabledLinks;
  CellPointer parentCell;
  void *navmeshInfo;
  NavArray waypoints;
  BSNavmesh();
};
BSNavmesh::BSNavmesh()
    : coverMap(&BSTScatterTableKernel_deadbeef_385), triangleToObstacleMap(0),
      precuts(&BSTScatterTableKernel_deadbeef_386), activePrecuts(&BSTScatterTableKernel_deadbeef_12),
      portalSwaps(&BSTScatterTableKernel_deadbeef_4), navmeshInfo(0) {
  MemoryScope context(72);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  void *storage = MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NavTable), 0, false);
  triangleToObstacleMap = storage ? new (storage) NavTable(&BSTScatterTableKernel_deadbeef_387) : 0;
  context.restore();
}
}   // namespace ns_BSNavmesh_ctor

// @f4 0x1424acde0
namespace ns_BSNavmesh_QParentCell {
struct Obj { char m_pad[1]; };
Obj* BSNavmesh_QParentCell(Obj* self) { return (Obj*)((char*)self + 0x1e0); }
}   // namespace ns_BSNavmesh_QParentCell

// @f4 0x1424acdf0
namespace ns_BSNavmesh_QNavmeshInfo {
struct Obj {
    char m_pad_0x0[0x1e8];
    void* m_value;
};

void* BSNavmesh_QNavmeshInfo(Obj* self) { return self->m_value; }
}   // namespace ns_BSNavmesh_QNavmeshInfo

// @f4 0x1424bf040
namespace ns_BSTArray_BSNavmeshEdge_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshEdge;  // BSNavmeshEdge

// BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>
struct BSNavmeshEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSNavmeshEdge) */);
}
}   // namespace ns_BSTArray_BSNavmeshEdge_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424bf080
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmesh {
struct NameEntry
{
    uint64_t unk00;
    uint64_t value;
};

struct NameTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t entries[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmesh(NameEntry* output, NameTable* table, uint32_t index)
{
    uint16_t* chars = (uint16_t*)table;
    memcpy_s(output, 2, &chars[index], 2);
    output->value = table->entries[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSNavmesh

// @f4 0x1424bf0d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmesh {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSNavmesh(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmesh

// @f4 0x1424bf290
namespace ns_BSTObjectArena_Clear_BSNavmesh {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefObj {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item items[128];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSNavmesh

// @f4 0x1424bf3f0
namespace ns_BSTObjectArena_ClearFront_BSNavmesh {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue;
void BSTObjectArena_RemoveHeadPage_BSNavmesh(SmartPointerQueue* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 128 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void BSTObjectArena_ClearFront_BSNavmesh(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue::BSTObjectArena_ClearFront_BSNavmesh(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 128)
		BSTObjectArena_RemoveHeadPage_BSNavmesh(this, a_flag);
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSNavmesh

// @f4 0x1424bf450
namespace ns_BSTBTreePolicy_ClearImpl_BSNavmesh {
extern void BSTBTreePolicy_ClearNode_BSNavmesh(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSNavmesh(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSNavmesh(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x18);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSNavmesh

// @f4 0x1424bf510
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy

// @f4 0x1424bf560
namespace ns_BSTBTreePolicy_DeleteNode_BSNavmesh {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct Cls {
    uint8_t unk00[0xc];
    uint32_t count;
    uint8_t unk10[0x8];
    void* list;
};

struct Node {
    uint8_t unk00[0x18];
    void* next;
    uint8_t unk20[0x50];
    uint32_t field70;
};

extern "C" void BSTBTreePolicy_DeleteNode_BSNavmesh(Cls* self, Node* node, bool flag)
{
    if (flag) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->count -= 0xa;
        return;
    }
    void* head = self->list;
    node->field70 = 0;
    node->next = head;
    self->list = node;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSNavmesh

// @f4 0x1424bf780
namespace ns_BSTHashMapBase_GetAt_u_short_NiPointer_BSNavmeshObstacleData {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_GetAt_BSNavmesh_2(void* self, void* a, uint32_t b, void* c, void* d);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0x20];
    void* ptr28;
};

extern "C" void BSTHashMapBase_GetAt_u_short_NiPointer_BSNavmeshObstacleData(Cls* self, void* arg2, void* arg3)
{
    uint32_t local;
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 8;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&local, *reinterpret_cast<uint16_t*>(arg2), 0);
    BSTScatterTableKernel_GetAt_BSNavmesh_2(rsi, *reinterpret_cast<void**>(rsi + 0x20), local, arg2, arg3);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_short_NiPointer_BSNavmeshObstacleData

// @f4 0x1424bf890
namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_3 {
// src: PC_PDB_2019 0x1424bf890
// BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>::GetAt (BSPathfinding/BSNavmesh.cpp):
// walks the chain starting at the key's home slot and returns the entry holding the key, or null.

class BSNavmeshObstacleData;

// src: PC_PDB_2019 (NiPointer, reduced)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>>)
struct NavmeshObstacleTableEntry
{
    unsigned short key;
    NiPointer<BSNavmeshObstacleData> value;
    NavmeshObstacleTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
struct NavmeshObstacleTableTraits
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<unsigned short>)
struct UShortHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
class NavmeshObstacleTableKernel : public NavmeshObstacleTableTraits, public UShortHashPolicy
{
public:
    const NavmeshObstacleTableEntry* GetAt(const NavmeshObstacleTableEntry* apTable, unsigned int aHashValue,
                                           const unsigned short& aKey) const;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    NavmeshObstacleTableEntry* pTerminator;
};

const NavmeshObstacleTableEntry* NavmeshObstacleTableKernel::GetAt(const NavmeshObstacleTableEntry* apTable,
                                                                   unsigned int aHashValue,
                                                                   const unsigned short& aKey) const
{
    const NavmeshObstacleTableEntry* pResult = 0;
    if (apTable)
    {
        const NavmeshObstacleTableEntry* pEntry = &apTable[aHashValue & (uiSize - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
    }
    return pResult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_3

// @f4 0x1424bf8f0
namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_4 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSNavmesh_3(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSNavmesh_3(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_4

// @f4 0x1424bf970
namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmesh {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSNavmesh(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmesh

// @f4 0x1424bfa20
namespace ns_BSTScatterTableBase_GetAtImpl_u_short_u_int {
struct Uint16Bucket
{
    uint16_t key;
    uint16_t unk02;
    uint32_t unk04;
    Uint16Bucket* next;
};

struct Uint16HashTable
{
    uint32_t unk00;
    uint32_t mask;
    uint64_t unk08;
    Uint16Bucket* end;
    uint64_t unk18;
    Uint16Bucket* buckets;
};
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t*,uint32_t,uint32_t);

bool BSTScatterTableBase_GetAtImpl_u_short_u_int(Uint16HashTable* table, const uint16_t* key, uint32_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    Uint16Bucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        Uint16Bucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->unk04;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_short_u_int

// @f4 0x1424bfab0
namespace ns_BSTScatterTableBase_GetAtImpl_u_short_NiPointer_BSNavmeshObstacleData {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(void* self, uint32_t a, uint32_t b);
extern "C" void BSTScatterTableKernel_GetAt_BSNavmesh_2(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_GetAtImpl_u_short_NiPointer_BSNavmeshObstacleData(void* self, void* a, void* b)
{
    uint32_t local;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&local, *reinterpret_cast<uint16_t*>(a), 0);
    BSTScatterTableKernel_GetAt_BSNavmesh_2(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, a, b);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_short_NiPointer_BSNavmeshObstacleData

// @f4 0x1424bfb10
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSTArray_u_short_BSTArrayHeapAllocator {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_u_int_BSTArray_u_short_BSTArrayHeapAllocator(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSTArray_u_short_BSTArrayHeapAllocator

// @f4 0x1424bfd40
namespace ns_BSNavmeshGrid_GetGridSize {
// Reports the handle stored at the address the interface slot is given.
int BSNavmeshGrid_GetGridSize(const int* value)
{
    return *value;
}
}   // namespace ns_BSNavmeshGrid_GetGridSize

// @f4 0x1424bfd50
namespace ns_BSTScrapSet_unsigned_short_GetIsElement {
void BSTBTreePolicy_QContainsKeyImpl_u_short();

void BSTScrapSet_unsigned_short_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl_u_short();
    return;
}
}   // namespace ns_BSTScrapSet_unsigned_short_GetIsElement

// @f4 0x1424bfd60
namespace ns_BSNavmeshGrid_GetMeshBounds {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

void BSNavmeshGrid_GetMeshBounds(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->uc;
	apArg1->u4 = apThis->u10;
	apArg1->u8 = apThis->u14;
	apArg2->u0 = apThis->u18;
	apArg2->u4 = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg2->u8 = v0;
}
}   // namespace ns_BSNavmeshGrid_GetMeshBounds

// @f4 0x1424bfd90
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy

// @f4 0x1424bfde0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmesh {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSNavmesh(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmesh

// @f4 0x1424bfe30
namespace ns_BSNavmeshTriangle_GetObjectCount {
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint32_t bits;

    uint32_t BSNavmeshTriangle_GetObjectCount() const;
};

// The 3-bit field at bit 13.
uint32_t Flags::BSNavmeshTriangle_GetObjectCount() const
{
    return (bits >> 13) & 7;
}
}   // namespace ns_BSNavmeshTriangle_GetObjectCount

// @f4 0x1424bfe40
namespace ns_BSTScatterTableKernel_GetOccupied_BSNavmesh {
// BSTScatterTableKernel_GetOccupied_BSNavmesh: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSNavmesh(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSNavmesh

// @f4 0x1424bfe60
namespace ns_BSTScatterTableKernel_GetOccupied_BSNavmesh_2 {
// BSTScatterTableKernel_GetOccupied_BSNavmesh_2: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSNavmesh_2(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSNavmesh_2

// @f4 0x1424bfe80
namespace ns_BSNavmeshTriangle_GetPrecutCount {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned int NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh;

unsigned int BSNavmeshTriangle_GetPrecutCount(Object* apThis)
{

	return (apThis->u10 >> 0x14) & (NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh >> 0x14);
}
}   // namespace ns_BSNavmeshTriangle_GetPrecutCount

// @f4 0x1424bfea0
namespace ns_BSNavmeshGrid_GetTriangleArray_BSNavmesh {
struct Array2D {
    uint32_t rowSize;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    void** data;
};

void* BSNavmeshGrid_GetTriangleArray_BSNavmesh(Array2D* self, uint32_t col, uint32_t row) {
    uint64_t index = (uint64_t)(self->rowSize * row + col) * 3;
    return &self->data[index];
}
}   // namespace ns_BSNavmeshGrid_GetTriangleArray_BSNavmesh

// @f4 0x1424bfec0
namespace ns_BSNavmeshGrid_GetTriangleArray_u_int {
struct BSNavmeshGrid_GetTriangleArray_u_int_Cell
{
    uint8_t data[0x18];
};

// Reasoned: a square grid (side at 0x00, cells at 0x28); the cell at a flat index, or NULL.
struct BSNavmeshGrid_GetTriangleArray_u_int_Grid
{
    BSNavmeshGrid_GetTriangleArray_u_int_Cell* BSNavmeshGrid_GetTriangleArray_u_int(uint32_t index);

    uint32_t            side;  // 0x00
    uint8_t             unk04[0x24];
    BSNavmeshGrid_GetTriangleArray_u_int_Cell* cells; // 0x28
};

BSNavmeshGrid_GetTriangleArray_u_int_Cell* BSNavmeshGrid_GetTriangleArray_u_int_Grid::BSNavmeshGrid_GetTriangleArray_u_int(uint32_t index)
{
    if (index >= side * side)
        return NULL;
    return &cells[index];
}
}   // namespace ns_BSNavmeshGrid_GetTriangleArray_u_int

// @f4 0x1424bfee0
namespace ns_BSNavmeshGrid_GetTriangleArray_BSNavmesh_2 {
struct Array2D {
    uint32_t rowSize;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    void** data;
};

void* BSNavmeshGrid_GetTriangleArray_BSNavmesh_2(Array2D* self, uint32_t col, uint32_t row) {
    uint64_t index = (uint64_t)(self->rowSize * row + col) * 3;
    return &self->data[index];
}
}   // namespace ns_BSNavmeshGrid_GetTriangleArray_BSNavmesh_2

// @f4 0x1424bff00
namespace ns_BSNavmeshTriangle_GetTriangleFlags {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int BSNavmeshTriangle_GetTriangleFlags(const Record* record)
{
    return record->unk10;
}
}   // namespace ns_BSNavmeshTriangle_GetTriangleFlags

// @f4 0x1424bff10
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh

// @f4 0x1424bff30
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_2

// @f4 0x1424bff50
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_3 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh_3(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_3

// @f4 0x1424bff70
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_4 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh_4(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_4

// @f4 0x1424bff90
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_5 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_5

// @f4 0x1424bffb0
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_6 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_6

// @f4 0x1424bffd0
namespace ns_BSTScatterTableKernel_HashToIndex_BSNavmesh {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSNavmesh(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSNavmesh

// @f4 0x1424bffe0
namespace ns_BSTScatterTableKernel_HashToIndex_BSNavmesh_2 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSNavmesh_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSNavmesh_2

// @f4 0x1424bfff0
namespace ns_BSTScatterTableKernel_InitializeTable_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSTScatterTableEntry_u_short_u_short_BSTSetKeyValuePolicy
