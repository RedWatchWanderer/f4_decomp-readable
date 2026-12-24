// Functions of gamebryo/corelibs/nimain/NiObjectGarbage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141ba6000
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add {
uint64_t BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve();
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint32_t BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult161 = BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve();
    if (!(callResult161 == 0)) {
        const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg2);
        *reinterpret_cast<uint64_t*>(callResult161) = value261;
        const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value321 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
        }
        *reinterpret_cast<uint64_t*>(callResult161) = value321;
    }
    const uint32_t value471 = *reinterpret_cast<const uint32_t*>(arg1 + 0x30);
    return (value471 - 1);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x141ba6040
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Clear {
struct RefObj_141ba6040 {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem_141ba6040 {
    RefObj_141ba6040* ptr;
    ~QueueElem_141ba6040() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage_141ba6040 {
    QueueElem_141ba6040 items[256];
    QueuePage_141ba6040* next;
};

struct PagedQueue_141ba6040 {
    QueuePage_141ba6040* headPage;
    QueuePage_141ba6040** tailNextPtr;
    QueuePage_141ba6040* tailPage;
    QueuePage_141ba6040* freePages;
    QueueElem_141ba6040* writePtr;
    QueueElem_141ba6040* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue_141ba6040* queue, QueuePage_141ba6040* page);

inline void PagedQueue_141ba6040::ReleaseHeadPage(bool freeMem) {
    QueuePage_141ba6040* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue_141ba6040(PagedQueue_141ba6040* q, bool freeAll) {
    while (q->count != 0) {
        q->readPtr->~QueueElem_141ba6040();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage_141ba6040* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x141ba6190
namespace ns_BSTObjectArena_ClearFront_NiObjectGarbage {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10_141ba6190;

void BSTObjectArena_RemoveHeadPage_NiObjectGarbage(PointerQueueEA10_141ba6190* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_NiObjectGarbage drops the front entry.
struct PointerQueueEA10_141ba6190
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_NiObjectGarbage(bool a_arg);
};

void PointerQueueEA10_141ba6190::BSTObjectArena_ClearFront_NiObjectGarbage(bool a_arg)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_NiObjectGarbage(this, a_arg);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_NiObjectGarbage

// @f4 0x141ba6220
namespace ns_BSTObjectArena_RemoveHeadPage_NiObjectGarbage {
struct QueuePage2048141ba6220 {
    void* entries[256];
    QueuePage2048141ba6220* next;
};

struct PagedPointerQueue2048141ba6220 {
    QueuePage2048141ba6220* first;
    QueuePage2048141ba6220** tailLink;
    QueuePage2048141ba6220* last;
    QueuePage2048141ba6220* recycled;
    void** writeCursor;
    QueuePage2048141ba6220* readPage;
};

void BSTObjectArenaHeapAlloc_Deallocate(PagedPointerQueue2048141ba6220* queue, QueuePage2048141ba6220* page);

// src: reasoned name from unlinking the first page and freeing or recycling it.
void DiscardFrontQueuePage2048_141ba6220(PagedPointerQueue2048141ba6220* queue, bool releaseMemory)
{
    QueuePage2048141ba6220* page = queue->first;
    QueuePage2048141ba6220* next = page->next;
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
        QueuePage2048141ba6220* recycledPage = queue->first;
        queue->first = next;
        queue->recycled = recycledPage;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiObjectGarbage

// @f4 0x141ba62a0
namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve {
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
void* BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve(Queue* q) {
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
}   // namespace ns_BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_Reserve

// @f4 0x142bfe040
namespace ns_atexit_NiObjectGarbage_ObjectGarbageA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NiObjectGarbage_ObjectGarbageA;
void BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor(void *object);

void atexit_NiObjectGarbage_ObjectGarbageA() { BSTObjectArena_NiPointer_NiRefObject_BSTObjectArenaHeapAlloc_256_dtor(&NiObjectGarbage_ObjectGarbageA); }
}   // namespace ns_atexit_NiObjectGarbage_ObjectGarbageA
