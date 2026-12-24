// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stddef.h>

// @f4 0x141b1b910
namespace ns_BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal {
struct Member
{
    uint8_t unk00;
};

struct Owner
{
    uint8_t unk00[0x1FE0];
    Member member; // 0x1FE0
};

// The owner of the member (the member lives at 0x1FE0).
Owner* BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(Member* member)
{
    return reinterpret_cast<Owner*>(reinterpret_cast<uint8_t*>(member) - 0x1FE0);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal

// @f4 0x141b1b920
namespace ns_BSSmallBlockAllocatorUtil_Pool_ctor {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* BSSmallBlockAllocatorUtil_Pool_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_ctor

// @f4 0x141b1b940
namespace ns_BSSmallBlockAllocatorUtil_Pool_dtor {
// Does nothing (an empty override or callback).
void BSSmallBlockAllocatorUtil_Pool_dtor()
{
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_dtor

// @f4 0x141b1b950
namespace ns_BSSmallBlockAllocatorUtil_Pool_RemovePage {
struct ListNode {
    ListNode* prev;
    ListNode* next;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint16_t unk1a;
};

struct ListHead {
    ListNode* head;
    ListNode* tail;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

void BSSmallBlockAllocatorUtil_Pool_RemovePage(ListHead* list, ListNode* node)
{
    ListNode* next = node->next;

    if (next == node) {
        list->head = 0;
    } else {
        if (node == list->head)
            list->head = next;
        next->prev = node->prev;
        node->prev->next = next;
    }

    if (node == list->tail)
        list->tail = 0;

    uint16_t end = node->unk1a;
    list->unk10 -= end;
    uint16_t start = node->unk18;
    list->unk18 += 0xffffe000;
    list->unk14 += (uint32_t)(end - start);

    node->next = 0;
    node->prev = 0;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_RemovePage

// @f4 0x141b1b9b0
namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPageExternal {
struct Page {
    Page* next;       // 0x00
    Page* prev;       // 0x08
    void* freeList;             // 0x10
    uint16_t count;             // 0x18
    uint16_t total;             // 0x1a
};

struct Pool {
    Page* head;       // 0x00
    Page* tail;       // 0x08
    uint32_t freeCount;         // 0x10
    uint32_t usedCount;         // 0x14
    uint32_t totalBytes;        // 0x18
    uint32_t elementSize;       // 0x1c
};

// BSSmallBlockAllocatorUtil_Pool_AddPageExternal
void BSSmallBlockAllocatorUtil_Pool_AddPageExternal(Pool* pool, Page* page)
{
    page->next = 0;
    page->prev = 0;
    uint32_t size = pool->elementSize;
    uint32_t remaining = 0x1fe0;
    char* element = (char*)page - 0x1fe0;
    void* last = 0;
    uint16_t count = 0;
    while (size <= remaining) {
        remaining -= size;
        *(void**)element = last;
        last = element;
        element += size;
        ++count;
    }
    page->count = count;
    page->total = count;
    page->freeList = last;
    pool->freeCount += count;
    pool->usedCount += page->count - count;
    pool->totalBytes += 0x2000;
    if (pool->head) {
        page->prev = pool->head;
        page->next = pool->head->next;
        pool->head->next->prev = page;
        pool->head->next = page;
    } else {
        page->prev = page;
        page->next = page;
    }
    pool->head = page;
    if (!pool->tail)
        pool->tail = page;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPageExternal

// @f4 0x141b1bb40
namespace ns_BSSmallBlockAllocatorUtil_Pool_AllocateFromPage {
// Fixed-size item block: a free list of items and its link in the owner's block ring.
struct PoolBlock {
    PoolBlock* prev;
    PoolBlock* next;
    void** freeList;
    uint16_t capacity;
    uint16_t freeCount;
};

// Ring of item blocks with running item and byte totals.
struct PoolBlockList {
    PoolBlock* head;
    PoolBlock* cursor;
    int32_t freeItems;
    int32_t usedItems;
    int32_t size;

    void Remove(PoolBlock* block) {
        PoolBlock* next = block->next;
        if (next == block) {
            head = 0;
        } else {
            if (block == head)
                head = next;
            next->prev = block->prev;
            block->prev->next = next;
        }
        if (block == cursor)
            cursor = 0;
        uint32_t free = block->freeCount;
        freeItems -= free;
        usedItems -= block->capacity - free;
        size -= 0x2000;
        block->next = 0;
        block->prev = 0;
    }

    void Add(PoolBlock* block) {
        uint32_t free = block->freeCount;
        freeItems += free;
        usedItems += block->capacity - free;
        size += 0x2000;
        if (head) {
            block->next = head;
            block->prev = head->prev;
            head->prev->next = block;
            head->prev = block;
        } else {
            block->next = block;
            block->prev = block;
            head = block;
        }
    }

    void* BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(PoolBlock* block);
};

void* PoolBlockList::BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(PoolBlock* block) {
    void** item = block->freeList;
    block->freeList = static_cast<void**>(*item);
    --block->freeCount;
    --freeItems;
    ++usedItems;
    if (block->freeCount == 0) {
        Remove(block);
        Add(block);
    } else {
        cursor = block;
    }
    return item;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_AllocateFromPage

// @f4 0x141b1bc20
namespace ns_BSSmallBlockAllocatorUtil_Pool_DeallocateToPage {
struct PoolBlock {
    PoolBlock* next;      // 0x00
    PoolBlock* prev;      // 0x08
    void* freeList;                 // 0x10
    uint16_t capacity;              // 0x18
    uint16_t freeCount;             // 0x1a
};

struct Pool {
    PoolBlock* head;      // 0x00
    PoolBlock* tail;      // 0x08
    int32_t freeTotal;              // 0x10
    int32_t usedTotal;              // 0x14
    int32_t bytes;                  // 0x18

    bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(PoolBlock* block, void** item);
};

bool Pool::BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(PoolBlock* block, void** item)
{
    *item = block->freeList;
    ++block->freeCount;
    block->freeList = item;
    --usedTotal;
    ++freeTotal;
    bool result = false;
    if (block->freeCount != 1 || block == head)
        result = block->freeCount == block->capacity;
    else {
    PoolBlock* prev = block->prev;
    PoolBlock* null = 0;
    if (prev == block) {
        head = null;
    } else {
        prev->next = block->next;
        block->next->prev = prev;
    }
    if (block == tail)
        tail = null;
    int32_t n = block->freeCount;
    freeTotal -= n;
    usedTotal += n - block->capacity;
    bytes -= 0x2000;
    block->prev = null;
    block->next = null;
    n = block->freeCount;
    freeTotal += n;
    usedTotal += block->capacity - n;
    bytes += 0x2000;
    if (head) {
        block->prev = head;
        block->next = head->next;
        head->next->prev = block;
        head->next = block;
    } else {
        block->prev = block;
        block->next = block;
    }
    head = block;
    if (tail == null)
        tail = block;
    }
    return result;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_DeallocateToPage

// @f4 0x141b1bd00
namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPage {
struct Chunk
{
    Chunk* next;
    Chunk* prev;
    void* block;
    uint16_t count;
    uint16_t used;
    uint16_t blockSize;
    uint16_t magic;
};

struct Pool
{
    Chunk* tail;
    Chunk* head;
    uint32_t count;
    uint32_t freeCount;
    uint32_t totalSize;
    uint32_t blockSize;
};

void BSSmallBlockAllocatorUtil_Pool_AddPage(Pool* pool, Chunk* chunk, uint8_t* memory)
{
    uint32_t blockSize = pool->blockSize;
    void* previous = 0;

    (&chunk->magic)[0] = 0xdeaf;
    (&chunk->blockSize)[0] = (uint16_t)blockSize;
    chunk->next = 0;
    chunk->prev = 0;

    uint32_t remaining = 0x2000;
    uint16_t count = 0;
    uint8_t* block = memory;
    while (remaining >= blockSize)
    {
        *(void**)block = previous;
        remaining -= blockSize;
        previous = block;
        block += blockSize;
        ++count;
    }

    chunk->count = count;
    chunk->used = count;
    chunk->block = previous;

    pool->count += count;
    pool->freeCount += chunk->count - count;
    pool->totalSize += 0x2000;

    if (pool->tail != 0)
    {
        chunk->prev = pool->tail;
        chunk->next = pool->tail->next;
        pool->tail->next->prev = chunk;
        pool->tail->next = chunk;
    }
    else
    {
        chunk->prev = chunk;
        chunk->next = chunk;
    }

    pool->tail = chunk;
    if (pool->head == 0)
        pool->head = chunk;
}
}   // namespace ns_BSSmallBlockAllocatorUtil_Pool_AddPage

// @f4 0x141b1be00
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_ctor {
namespace BSSmallBlockAllocatorUtil {
class UserPoolBase;
}

class BSSmallBlockAllocator;


void BSSmallBlockAllocator_RegisterUserPool(BSSmallBlockAllocator* owner, BSSmallBlockAllocatorUtil::UserPoolBase* pool, unsigned int reserve);

namespace BSSmallBlockAllocatorUtil {

class UserPoolBase {
public:
    struct Pool {
        unsigned __int64 Word0;
        unsigned __int64 Word1;
        unsigned __int64 Word2;
        union {
            unsigned __int64 Word3;
            struct {
                unsigned int Reserved24;
                unsigned int BlockStride;
            };
        };
    };

    UserPoolBase(BSSmallBlockAllocator* apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve);

    virtual ~UserPoolBase() {}

    Pool MyPool;
    BSSmallBlockAllocator* pOwner;
    unsigned int InitialReserve;
    unsigned int BatchModeEnableCount;
};

}

// src: PC_PDB_2019 0x141b1be00
BSSmallBlockAllocatorUtil::UserPoolBase::UserPoolBase(BSSmallBlockAllocator* apOwner, unsigned __int64 aElemSize, unsigned int aInitialReserve)
    : MyPool(), pOwner(apOwner), InitialReserve(aInitialReserve)
{
    MyPool.BlockStride = ((unsigned int)aElemSize + 7u) & ~7u;
    if (apOwner) {
        BSSmallBlockAllocator_RegisterUserPool(apOwner, this, aInitialReserve);
    }
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_ctor

// @f4 0x141b1be60
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_dtor {
// The destructor of BSSmallBlockAllocatorUtil::UserPoolBase: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSSmallBlockAllocatorUtil {
// src: RTTI
class UserPoolBase {
public:
    virtual ~UserPoolBase();
};
}

BSSmallBlockAllocatorUtil::UserPoolBase::~UserPoolBase()
{
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_dtor

// @f4 0x141b1be80
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate {
void* BSSmallBlockAllocator_AllocateFromPool(void* owner, void* part, bool flag);

// src: reasoned layout: a part at +8 and its owner at +0x28
struct Object {
    void* unk00;     // 00
    char part[0x20]; // 08
    void* owner;     // 28
};

// src: reasoned; BSSmallBlockAllocator_AllocateFromPool on the owner with the +8 part and true. Name unknown.
void* BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate(Object* object)
{
    return BSSmallBlockAllocator_AllocateFromPool(object->owner, object->part, true);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseAllocate

// @f4 0x141b1bea0
namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate {
void* BSSmallBlockAllocator_DeallocateToUserPool(void* owner, void* object, void* value);

// src: reasoned layout: the owner at +0x28
struct Object {
    char unk00[0x28];
    void* owner;     // 28
};

// src: reasoned; BSSmallBlockAllocator_DeallocateToUserPool on the owner with this object and the value. Name unknown.
void* BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate(Object* object, void* value)
{
    return BSSmallBlockAllocator_DeallocateToUserPool(object->owner, object, value);
}
}   // namespace ns_BSSmallBlockAllocatorUtil_UserPoolBase_BaseDeallocate

// @f4 0x141b1bec0
namespace ns_BSSmallBlockAllocator_ctor {
struct CriticalSection {
  void *debugInfo;
  long lockCount, recursionCount;
  void *owner;
  void *semaphore;
  size_t spinCount;
};
extern "C" __declspec(dllimport) void
InitializeCriticalSection(CriticalSection *);
extern "C" __declspec(dllimport) void *
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
enum { MEM_RESERVE = 0x2000, MEM_COMMIT = 0x1000, PAGE_READWRITE = 4 };
struct SmallBlockPage {
  unsigned char storage[0x1fffe0];
  SmallBlockPage *previous, *next;
  void *freeBlocks;
  unsigned short freeCount, nextUnused;
  unsigned char sizeClass;
};
struct SizeClassPool {
  void *active;
  void *retired;
  void *freeList;
  unsigned freeCount, blockSize;
  CriticalSection lock;
  SizeClassPool()
      : active(0), retired(0), freeList(0), freeCount(0), blockSize(0) {
    InitializeCriticalSection(&lock);
  }
};
struct IMemoryStore;
extern void IMemoryStore_ctor(IMemoryStore *);
struct __declspec(novtable) IMemoryStore {
  IMemoryStore() { IMemoryStore_ctor(this); }
  virtual ~IMemoryStore() {}
  virtual size_t Size(const void *) const = 0;
  virtual void GetMemoryStats(struct MemoryStats *) = 0;
  virtual bool ContainsBlockImpl(const void *) const = 0;
  virtual void *AllocateAlignImpl(size_t, unsigned) = 0;
  virtual void DeallocateAlignImpl(void *&) = 0;
  virtual void *TryAllocateImpl(size_t, unsigned) = 0;
};
struct BSSmallBlockAllocator : IMemoryStore {
  BSSmallBlockAllocator(unsigned capacityBytes, unsigned initialBytes);
  virtual ~BSSmallBlockAllocator();
  virtual size_t Size(const void *) const;
  virtual void GetMemoryStats(MemoryStats *);
  virtual bool ContainsBlockImpl(const void *) const;
  virtual void *AllocateAlignImpl(size_t, unsigned);
  virtual void DeallocateAlignImpl(void *&);
  virtual void *TryAllocateImpl(size_t, unsigned);
  SizeClassPool pools[64];
  CriticalSection lock;
  unsigned capacity;
  SmallBlockPage *base, *nextPage, *committedEnd, *available, *current;
  unsigned freeCount;
  bool enabled;
};

static size_t pageBytes(unsigned size) {
  return size < sizeof(SmallBlockPage)
             ? sizeof(SmallBlockPage)
             : (static_cast<size_t>(size) + sizeof(SmallBlockPage) - 1) &
                   ~(sizeof(SmallBlockPage) - 1);
}
// src: RTTI identifies the allocator initialized here.
BSSmallBlockAllocator::BSSmallBlockAllocator(unsigned capacityBytes,
                                             unsigned initial) {

  InitializeCriticalSection(&lock);
  capacity = capacityBytes;
  base = 0;
  nextPage = 0;
  committedEnd = 0;
  available = 0;
  current = 0;
  freeCount = 0;
  enabled = true;
  size_t reserve = pageBytes(capacityBytes), commit = pageBytes(initial);
  base = static_cast<SmallBlockPage *>(
      VirtualAlloc(0, reserve, MEM_RESERVE, PAGE_READWRITE));
  if (base && VirtualAlloc(base, commit, MEM_COMMIT, PAGE_READWRITE)) {
    const unsigned short pageCapacity = 255;
    SmallBlockPage *page = base;
    page->previous = page->next = page;
    page->freeBlocks = 0;
    page->freeCount = pageCapacity;
    page->nextUnused = 0;
    page->sizeClass = 0;
    freeCount += page->freeCount;
    available = page;
    nextPage = committedEnd = reinterpret_cast<SmallBlockPage *>(
        reinterpret_cast<char *>(base) + commit);
    for (++page; page < committedEnd; ++page) {
      page->freeBlocks = 0;
      page->freeCount = pageCapacity;
      page->nextUnused = 0;
      page->sizeClass = 0;
      freeCount += page->freeCount;
      page->next = available;
      page->previous = available->previous;
      available->previous->next = page;
      available->previous = page;
    }
    current = available;
  }
  for (unsigned i = 0; i < 64; ++i)
    pools[i].blockSize = (i + 1) * 8;
}
}   // namespace ns_BSSmallBlockAllocator_ctor
