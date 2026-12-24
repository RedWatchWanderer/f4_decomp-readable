// Functions of game/misc/DeferredDeleter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x140d34730
namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_MuzzleFlashQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_QueueSize

// @f4 0x140d34740
namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_QueueSize {
// Returns zero.
int DoNothingProcessPolicy_QueuedFileQueuePolicy_QueueSize() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_QueueSize

// @f4 0x140d34750
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_QueueSize {
// Returns the fixed size 0x800.
int ProcessQueuePolicyBase_ReferenceQueuePolicy_QueueSize()
{
    return 0x800;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_QueueSize

// @f4 0x140d34760
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_QueueSize {
// Returns the fixed size 0x800.
int ProcessQueuePolicyBase_TempEffectQueuePolicy_QueueSize()
{
    return 0x800;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_QueueSize

// @f4 0x140d34770
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DeferredDeleter_QueueStatusEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_RegisterSink

// @f4 0x140d34940
namespace ns_BSTArray_RemoveFast_DeferredDeleter {
void BSTArray_RemoveFast_DeferredDeleter(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_DeferredDeleter

// @f4 0x140d349a0
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_RemoveHeadPage {
struct Node
{
    uint8_t unknown000[0x800];
    Node* unknown800;
};

struct Object
{
    Node* unknown000;
    Object* unknown008;
    Node* unknown010;
    Node* unknown018;
    Node* unknown020;
    Node* unknown028;
};

void BSTObjectArenaHeapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_RemoveHeadPage(Object* object, bool flag)
{
    Node* node = object->unknown000;
    Node* next = node->unknown800;
    if (node == object->unknown010)
    {
        object->unknown008 = object;
        object->unknown020 = NULL;
        object->unknown028 = NULL;
        object->unknown010 = NULL;
    }
    else
    {
        object->unknown028 = next;
    }
    if (flag)
    {
        BSTObjectArenaHeapAlloc_Deallocate(object, node);
        object->unknown000 = next;
    }
    else
    {
        Node* previous = object->unknown018;
        node->unknown800 = previous;
        Node* current = object->unknown000;
        object->unknown000 = next;
        object->unknown018 = current;
    }
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_RemoveHeadPage

// @f4 0x140d34a20
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_RemoveHeadPage {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_RemoveHeadPage

// @f4 0x140d34aa0
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_RemoveHeadPage {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x1000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_RemoveHeadPage(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_RemoveHeadPage

// @f4 0x140d34b20
namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_DeferredDeleter(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter

// @f4 0x140d34ba0
namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_2 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_2

// @f4 0x140d34c20
namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_3 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_3

// @f4 0x140d34ca0
namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_4 {
// BSTObjectArena<NiPointer<BSCloneReserver>,BSTObjectArenaHeapAlloc,256>::RemoveHeadPage  // src: PDB 1.10.155

void BSTObjectArenaHeapAlloc_Deallocate(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate

struct BSTObjectArenaHeapAlloc
{
    void BSTObjectArenaHeapAlloc_Deallocate(void* page);
};

// Arena of 256 NiPointer<BSCloneReserver> objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x800];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void RemoveHeadPage(bool abFreeMemory);
};

void BSTObjectArena::RemoveHeadPage(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pNext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        this->BSTObjectArenaHeapAlloc_Deallocate(pHead);
        this->pHead = pNext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pNext;
        this->pAvail = oldHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_4

// @f4 0x140d34d20
namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_5 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_5

// @f4 0x140d34da0
namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_6 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_6

// @f4 0x140d34e20
namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_7 {
struct QueuePage2048 {
    void* entries[256];
    QueuePage2048* next;
};

struct PagedPointerQueue2048 {
    QueuePage2048* first;
    QueuePage2048** tailLink;
    QueuePage2048* last;
    QueuePage2048* recycled;
    void** writeCursor;
    QueuePage2048* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048* queue, QueuePage2048* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048(PagedPointerQueue2048* queue, bool releaseMemory)
{
    QueuePage2048* page = queue->first;
    QueuePage2048* next = page->next;
    if (page == queue->last) {
        queue->tailLink = &queue->first;
        queue->writeCursor = nullptr;
        queue->readPage = nullptr;
        queue->last = nullptr;
    } else {
        queue->readPage = next;
    }

    if (releaseMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(queue, page);
        queue->first = next;
    } else {
        page->next = queue->recycled;
        QueuePage2048* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_DeferredDeleter_7

// @f4 0x140d34ea0
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d34f30
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d34fc0
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" uint8_t* BSTObjectArenaHeapAlloc_Allocate(void* alloc, uint32_t sz);

void* BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve(uint8_t* pool)
{
    uint8_t* cur_blk = *reinterpret_cast<uint8_t**>(pool + 0x10);
    if (!cur_blk || *reinterpret_cast<uint8_t**>(pool + 0x20) == cur_blk + 4096) {
        uint8_t* blk = *reinterpret_cast<uint8_t**>(pool + 0x18);
        if (blk) {
            *reinterpret_cast<uint8_t**>(pool + 0x18) = *reinterpret_cast<uint8_t**>(blk + 4096);
        } else {
            blk = BSTObjectArenaHeapAlloc_Allocate(pool, 4104);
        }
        if (blk) {
            *reinterpret_cast<uint8_t**>(blk + 4096) = nullptr;
            **reinterpret_cast<uint8_t***>(pool + 8) = blk;
            *reinterpret_cast<uint8_t**>(pool + 8) = blk + 4096;
        }
        *reinterpret_cast<uint8_t**>(pool + 0x10) = blk;
        *reinterpret_cast<uint8_t**>(pool + 0x20) = blk;
        if (!*reinterpret_cast<uint8_t**>(pool + 0x28)) {
            *reinterpret_cast<uint8_t**>(pool + 0x28) = blk;
        }
    }
    void* res = *reinterpret_cast<void**>(pool + 0x20);
    ++(*reinterpret_cast<uint32_t*>(pool + 0x30));
    *reinterpret_cast<uint8_t**>(pool + 0x20) = static_cast<uint8_t*>(res) + 16;
    return res;
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d35050
namespace ns_BSTObjectArena_Reserve_DeferredDeleter {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_DeferredDeleter(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x4;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_DeferredDeleter

// @f4 0x140d350e0
namespace ns_BSTObjectArena_Reserve_DeferredDeleter_2 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_DeferredDeleter_2(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_DeferredDeleter_2

// @f4 0x140d35170
namespace ns_BSTObjectArena_Reserve_DeferredDeleter_3 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_DeferredDeleter_3(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_DeferredDeleter_3

// @f4 0x140d35200
namespace ns_BSTObjectArena_Reserve_DeferredDeleter_4 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_DeferredDeleter_4(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_DeferredDeleter_4

// @f4 0x140d35290
namespace ns_BSTObjectArena_Reserve_DeferredDeleter_5 {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_DeferredDeleter_5(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_DeferredDeleter_5

// @f4 0x140d35320
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d353b0
namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x800];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x800) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0x808);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x8;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x140d35460
namespace ns_QueueInternals_ClearItem_MovieResource_1_Run {
// A loaded Scaleform movie and its id.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct MovieResource {
    MovieResource() : movie(0), id(0) {}

    void* movie;
    uint32_t id;
};

namespace QueueInternals {
// Empties a queue slot.  src: modding community (Buffout 4 PDB)
template <class T, int N>
struct ClearItem {
    static void Run(T& item);
};

template <>
void ClearItem<MovieResource, 1>::Run(MovieResource& item)
{
    item = MovieResource();
}
}
}   // namespace ns_QueueInternals_ClearItem_MovieResource_1_Run

// @f4 0x140d354c0
namespace ns_QueueInternals_ClearItem_Run_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
extern "C" void BipedAnim_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

extern "C" void QueueInternals_ClearItem_Run_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(RefCounted** self)
{
    RefCounted* obj = *self;
    if (obj == nullptr) {
        return;
    }
    *self = nullptr;
    if (_InterlockedDecrement(&obj->refCount) != 0) {
        return;
    }
    BipedAnim_dtor(obj);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
}
}   // namespace ns_QueueInternals_ClearItem_Run_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d356a0
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_DeferredDeleter(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_DeferredDeleter(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_UnregisterSink

// @f4 0x142a9efe0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter

// @f4 0x142a9f010
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DeferredDeleter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DeferredDeleter()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DeferredDeleter

// @f4 0x142a9f020
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter

// @f4 0x142a9f030
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2

// @f4 0x142a9f040
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3

// @f4 0x142a9f050
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4

// @f4 0x142a9f060
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5

// @f4 0x142a9f070
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6

// @f4 0x142a9f080
namespace ns_init_DEG_15_DeferredDeleter {
extern float DEG_1_DeferredDeleter;
extern float real_41700000;
extern float DEG_15_DeferredDeleter;

void init_DEG_15_DeferredDeleter()
{
	DEG_15_DeferredDeleter = real_41700000 * DEG_1_DeferredDeleter;
}
}   // namespace ns_init_DEG_15_DeferredDeleter

// @f4 0x142a9f0a0
namespace ns_init_DEG_1_DeferredDeleter {
extern float DEG_TO_RAD_DeferredDeleter;
extern float DEG_1_DeferredDeleter;

void init_DEG_1_DeferredDeleter()
{
    DEG_1_DeferredDeleter = DEG_TO_RAD_DeferredDeleter;
}
}   // namespace ns_init_DEG_1_DeferredDeleter

// @f4 0x142a9f0c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DeferredDeleter {
extern unsigned char EmptyIdentifierSC_DeferredDeleter[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DeferredDeleter()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_DeferredDeleter, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DeferredDeleter

// @f4 0x142a9f0d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_DeferredDeleter {
extern float fHk2BSScaleSC_DeferredDeleter;
extern float fBS2HkScaleSC_DeferredDeleter;

float init_bhkConvert_fBS2HkScaleSC_DeferredDeleter()
{
    fBS2HkScaleSC_DeferredDeleter = 1.0f / fHk2BSScaleSC_DeferredDeleter;
    return 1.0f / fHk2BSScaleSC_DeferredDeleter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DeferredDeleter

// @f4 0x142a9f160
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DeferredDeleter {
extern float DEG_15_DeferredDeleter;
extern float fMaxAngleToConsiderForwardC_DeferredDeleter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DeferredDeleter()
{
    fMaxAngleToConsiderForwardC_DeferredDeleter = DEG_15_DeferredDeleter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DeferredDeleter

// @f4 0x142a9f180
namespace ns_init_Movement_Constants_fSmallAngleS_DeferredDeleter {
extern float DEG_1_DeferredDeleter;
extern float fSmallAngleS_DeferredDeleter;

void init_Movement_Constants_fSmallAngleS_DeferredDeleter()
{
    fSmallAngleS_DeferredDeleter = DEG_1_DeferredDeleter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DeferredDeleter

// @f4 0x142a9f1a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DeferredDeleter {
extern float DEG_1_DeferredDeleter;
extern float fSmallAngleSpeedS_DeferredDeleter;

void init_Movement_Constants_fSmallAngleSpeedS_DeferredDeleter()
{
    fSmallAngleSpeedS_DeferredDeleter = DEG_1_DeferredDeleter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DeferredDeleter

// @f4 0x142a9f1c0
namespace ns_init_bhkConvert_vBS2HkScaleSC_DeferredDeleter {
extern float fBS2HkScaleSC_DeferredDeleter;
extern float vBS2HkScaleSC_DeferredDeleter;
extern float vBS2HkScaleSC_m128_f32_1_DeferredDeleter;
extern float vBS2HkScaleSC_m128_f32_2_DeferredDeleter;

void init_bhkConvert_vBS2HkScaleSC_DeferredDeleter()
{
	vBS2HkScaleSC_DeferredDeleter = fBS2HkScaleSC_DeferredDeleter;
	vBS2HkScaleSC_m128_f32_1_DeferredDeleter = fBS2HkScaleSC_DeferredDeleter;
	vBS2HkScaleSC_m128_f32_2_DeferredDeleter = fBS2HkScaleSC_DeferredDeleter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DeferredDeleter

// @f4 0x142a9f1f0
namespace ns_init_bhkConvert_vHk2BSScaleSC_DeferredDeleter {
extern float fHk2BSScaleSC_DeferredDeleter;
extern float vHk2BSScaleSC_DeferredDeleter;
extern float vHk2BSScaleSC_m128_f32_1_DeferredDeleter;
extern float vHk2BSScaleSC_m128_f32_2_DeferredDeleter;

void init_bhkConvert_vHk2BSScaleSC_DeferredDeleter()
{
	vHk2BSScaleSC_DeferredDeleter = fHk2BSScaleSC_DeferredDeleter;
	vHk2BSScaleSC_m128_f32_1_DeferredDeleter = fHk2BSScaleSC_DeferredDeleter;
	vHk2BSScaleSC_m128_f32_2_DeferredDeleter = fHk2BSScaleSC_DeferredDeleter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DeferredDeleter

// @f4 0x142bd95b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DeferredDeleter

// @f4 0x142bd9610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter

// @f4 0x142bd9620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_2

// @f4 0x142bd9630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_3

// @f4 0x142bd9640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_4

// @f4 0x142bd9650
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_5

// @f4 0x142bd9660
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_DeferredDeleter_6
