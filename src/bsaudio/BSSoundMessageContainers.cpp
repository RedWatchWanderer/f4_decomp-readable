// Functions of bsaudio/BSSoundMessageContainers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "NiAVObject.h"
#include "NiPointer.h"

// @f4 0x141aee560
void SoundMessageList_Clear();

void SoundMessageList_dtor(void)
{
    SoundMessageList_Clear();
    return;
}

// @f4 0x141aee570
struct QueueNode
{
    uint8_t payload[0x28];
    QueueNode* next;
    QueueNode* previous;
};

struct NodeQueue
{
    QueueNode* first;
    QueueNode* last;
};

QueueNode* SoundMessageList_RemoveHead(NodeQueue* queue)
{
    QueueNode* node = 0;
    if (queue->first || queue->last)
    {
        node = queue->first;
        if (node == queue->last)
        {
            queue->last = 0;
            queue->first = 0;
        }
        else
        {
            QueueNode* next = node->next;
            queue->first = next;
            if (next)
                next->previous = 0;
            node->next = 0;
            node->previous = 0;
        }
    }
    return node;
}

// @f4 0x141aee5c0
namespace ns_SoundMessageList_AddHead {
struct BSSoundMessage
{
    uint8_t unknown000[0x28];
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
};

struct SoundMessageList
{
    BSSoundMessage* pHead;
    BSSoundMessage* pTail;
};

void SoundMessageList_AddHead(SoundMessageList* list, BSSoundMessage* node)
{
    BSSoundMessage* tail = list->pHead;
    if (tail == 0 && list->pTail == tail)
    {
        list->pTail = node;
        list->pHead = node;
        return;
    }
    node->pNext = tail;
    node->pPrev = 0;
    list->pHead->pPrev = node;
    list->pHead = node;
}
}   // namespace ns_SoundMessageList_AddHead

// @f4 0x141aee600
namespace ns_SoundMessageList_RemoveTail {


class BSSoundMessage {
public:
    union {
        float vector3[3];
        unsigned short curve[5];
    };
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageList {
public:
    BSSoundMessage* RemoveTail();

private:
    BSSoundMessage* pHead;
    BSSoundMessage* pTail;
};

// src: PC_PDB_2019 0x141aee600
BSSoundMessage* SoundMessageList::RemoveTail() {
    BSSoundMessage* message = nullptr;
    if (pHead || pTail) {
        message = pTail;
        if (pHead == message) {
            pTail = nullptr;
            pHead = nullptr;
        } else {
            pTail = message->pPrev;
            if (pTail)
                pTail->pNext = nullptr;
            message->pNext = nullptr;
            message->pPrev = nullptr;
        }
    }
    return message;
}
}   // namespace ns_SoundMessageList_RemoveTail

// @f4 0x141aee650
// A queued render command; only the intrusive links this function touches are named.
struct RenderCommand;

struct RenderCommandLinks
{
    RenderCommand* next;
    RenderCommand* prev;

    RenderCommandLinks(RenderCommand* next_, RenderCommand* prev_) : next(next_), prev(prev_) {}
};

struct RenderCommand
{
    RenderCommandLinks& Links() { return *reinterpret_cast<RenderCommandLinks*>(reinterpret_cast<char*>(this) + 0x28); }
};

struct RenderCommandList
{
    RenderCommand* head;
    RenderCommand* tail;

    void PushBack(RenderCommand* command);
};

// src: reasoned name: appends a node to a head/tail intrusive doubly linked list (next +0x28, prev +0x30);
// the callers queue freshly built render commands into a per-pass list.
void RenderCommandList::PushBack(RenderCommand* command)
{
    if (!head && !tail) {
        head = command;
        tail = command;
        return;
    }
    command->Links() = RenderCommandLinks(0, tail);
    tail->Links().next = command;
    tail = command;
}

// @f4 0x141aee690
// src: REASONED exchanges the two corresponding fields in each record.
void ExchangeQwordPairsAt0And8With0And8(uint64_t* first, uint64_t* second) {
    const uint64_t savedFirst = second[0];
    const uint64_t savedSecond = second[1];
    second[0] = first[0];
    second[1] = first[1];
    first[0] = savedFirst;
    first[1] = savedSecond;
}

// @f4 0x141aee7c0
void SoundMessageStack_Clear();

void SoundMessageStack_dtor(void)
{
    SoundMessageStack_Clear();
    return;
}

// @f4 0x141aee7d0
namespace ns_SoundMessageStack_Push {
// src: engine scrap-heap deferred-free queue (MemoryManager_Instance_cbuffer is the scrap heap,
// MemoryManager_Instance_uiinitFence its initialisation state, seen in sibling functions).
extern "C" __declspec(dllimport) unsigned __int64 GetTickCount64(void);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer;

void BSSoundMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, uint32_t flags);

struct BSSoundMessage {
    BSSoundMessage* unk00;
    BSSoundMessage* unk08;
    BSSoundMessage* iData;
    BSSoundMessage* pData;
    BSSoundMessage* spData;
    BSSoundMessage* pNext;
};

struct SoundMessageStack {
    BSSoundMessage* pTop;
    unsigned __int64 uiTimeLastAllocated;
    uint32_t uiCount;
    bool bBottomless;
};

void SoundMessageStack_Push(SoundMessageStack* queue, BSSoundMessage** slot)
{
    if (!*slot)
        return;
    if (queue->bBottomless && queue->uiCount > 0x200 &&
        GetTickCount64() - queue->uiTimeLastAllocated > 1000) {
        BSSoundMessage* node = *slot;
        if (node) {
            BSSoundMessage_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        *slot = 0;
        return;
    }
    (*slot)->pNext = queue->pTop;
    queue->pTop = *slot;
    ++queue->uiCount;
    *slot = 0;
}
}   // namespace ns_SoundMessageStack_Push

// @f4 0x141aee890
namespace ns_SoundMessageStack_Pop {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void* Allocate(size_t bytes, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};


class BSSoundMessage {
public:
    BSSoundMessage()
        : iData(0), pData(nullptr), pNext(nullptr), pPrev(nullptr), uiID(-1), uiMessage(0), bitForwarded(0) {
        memset(&vector3, 0, sizeof(vector3));
    }

private:
    friend class SoundMessageStack;

    struct SoundVector {
        float x;
        float y;
        float z;
    };
    union {
        SoundVector vector3;
        unsigned short curve[5];
    };
    __int64 iData;
    void* pData;
    NiPointer<NiAVObject> spData;
    BSSoundMessage* pNext;
    BSSoundMessage* pPrev;
    unsigned int uiID;
    unsigned int uiMessage : 31;
    unsigned int bitForwarded : 1;
};

class SoundMessageStack {
public:
    BSSoundMessage* Pop();

private:
    BSSoundMessage* pHead;
    unsigned __int64 lastAllocationTime;
    unsigned int count;
    bool canAllocate;
};

// src: PC_PDB_2019 0x141aee890
BSSoundMessage* SoundMessageStack::Pop() {
    BSSoundMessage* message = nullptr;
    if (pHead) {
        message = pHead;
        pHead = message->pNext;
        message->pNext = nullptr;
        --count;
    } else if (canAllocate) {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(BSSoundMessage), 0, false);
        message = storage ? ::new (storage) BSSoundMessage : nullptr;
        message->pNext = nullptr;
        lastAllocationTime = GetTickCount64();
    }
    return message;
}
}   // namespace ns_SoundMessageStack_Pop

// @f4 0x141aee970
namespace ns_SoundMessageStack_Clear {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class RefCounted
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Ptr
{
    Ptr() throw() : object(0) {}
    Ptr(RefCounted* p) throw() : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~Ptr() throw()
    {
        RefCounted* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    Ptr& operator=(RefCounted* p) throw()
    {
        RefCounted* old = object;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            object = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    RefCounted* object;
};

void NiObjectGarbage_Add(Ptr* ptr) throw();

struct Node
{
    char pad00[0x20];
    Ptr object;   // 0x20

    ~Node() throw() {}
    static void operator delete(void* p) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

struct SoundMessageStack
{
    char pad00[0x14];
    uint8_t bBottomless;   // 0x14

    Node* SoundMessageStack_Pop() throw();
    void SoundMessageStack_Clear() throw();
};

void SoundMessageStack_Clear(SoundMessageStack* self)
{
    uint8_t saved = self->bBottomless;
    self->bBottomless = 0;
    Node* node = self->SoundMessageStack_Pop();
    while (node)
    {
        if (node)
        {
            if (node->object.object)
            {
                {
                    Ptr tmp(node->object.object);
                    NiObjectGarbage_Add(&tmp);
                }
                node->object = 0;
            }
            delete node;
        }
        node = self->SoundMessageStack_Pop();
    }
    self->bBottomless = saved;
}
}   // namespace ns_SoundMessageStack_Clear

// @f4 0x141aeea60
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSoundMessage_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSSoundMessage_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSSoundMessage_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
