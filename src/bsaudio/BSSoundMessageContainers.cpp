// Functions of bsaudio/BSSoundMessageContainers in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "NiAVObject.h"
#include "NiPointer.h"

// @f4 0x141aee560  bsaudio/BSSoundMessageContainers.cpp:28
void SoundMessageList_Clear();

void SoundMessageList_dtor(void)
{
    SoundMessageList_Clear();
    return;
}

// @f4 0x141aee570  bsaudio/BSSoundMessageContainers.cpp:36
struct QueueNode
{
    uint8_t payload[0x28];
    QueueNode* pNext;
    QueueNode* pPrev;
};

struct SoundMessageList
{
    QueueNode* pHead;
    QueueNode* pTail;
};

QueueNode* SoundMessageList_RemoveHead(SoundMessageList* queue)
{
    QueueNode* presult = 0;
    if (queue->pHead || queue->pTail)
    {
        presult = queue->pHead;
        if (presult == queue->pTail)
        {
            queue->pTail = 0;
            queue->pHead = 0;
        }
        else
        {
            QueueNode* next = presult->pNext;
            queue->pHead = next;
            if (next)
                next->pPrev = 0;
            presult->pNext = 0;
            presult->pPrev = 0;
        }
    }
    return presult;
}

// @f4 0x141aee5c0  bsaudio/BSSoundMessageContainers.cpp:60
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
    void AddHead(BSSoundMessage* node);
};

void SoundMessageList::AddHead(BSSoundMessage* apMsg)
{
    BSSoundMessage* tail = pHead;
    if (tail == 0 && pTail == tail)
    {
        pTail = apMsg;
        pHead = apMsg;
        return;
    }
    apMsg->pNext = tail;
    apMsg->pPrev = 0;
    pHead->pPrev = apMsg;
    pHead = apMsg;
}
}   // namespace ns_SoundMessageList_AddHead

// @f4 0x141aee600  bsaudio/BSSoundMessageContainers.cpp:76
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
    BSSoundMessage* presult = nullptr;
    if (pHead || pTail) {
        presult = pTail;
        if (pHead == presult) {
            pTail = nullptr;
            pHead = nullptr;
        } else {
            pTail = presult->pPrev;
            if (pTail)
                pTail->pNext = nullptr;
            presult->pNext = nullptr;
            presult->pPrev = nullptr;
        }
    }
    return presult;
}
}   // namespace ns_SoundMessageList_RemoveTail

// @f4 0x141aee650  bsaudio/BSSoundMessageContainers.cpp:102
// A queued render command; only the intrusive links this function touches are named.
struct BSSoundMessage;

struct RenderCommandLinks
{
    BSSoundMessage* next;
    BSSoundMessage* prev;

    RenderCommandLinks(BSSoundMessage* next_, BSSoundMessage* prev_) : next(next_), prev(prev_) {}
};

struct BSSoundMessage
{
    RenderCommandLinks& Links() { return *reinterpret_cast<RenderCommandLinks*>(reinterpret_cast<char*>(this) + 0x28); }
};

struct RenderCommandList
{
    BSSoundMessage* pHead;
    BSSoundMessage* pTail;

    void PushBack(BSSoundMessage* apMsg);
};

// src: reasoned name: appends a node to a head/tail intrusive doubly linked list (next +0x28, prev +0x30);
// the callers queue freshly built render commands into a per-pass list.
void RenderCommandList::PushBack(BSSoundMessage* apMsg)
{
    if (!pHead && !pTail) {
        pHead = apMsg;
        pTail = apMsg;
        return;
    }
    apMsg->Links() = RenderCommandLinks(0, pTail);
    pTail->Links().next = apMsg;
    pTail = apMsg;
}

// @f4 0x141aee690  bsaudio/BSSoundMessageContainers.cpp:118
namespace ns_ExchangeQwordPairsAt0And8With0And8 {
class BSSoundMessage;
struct SoundMessageList { BSSoundMessage* pHead; BSSoundMessage* pTail; };   // the members used here

// src: REASONED exchanges the two corresponding fields in each record.
void ExchangeQwordPairsAt0And8With0And8(SoundMessageList* first, SoundMessageList* apSwapList) {
    const uint64_t pnewHead = reinterpret_cast<uint64_t>(apSwapList->pHead);
    const uint64_t pnewTail = reinterpret_cast<uint64_t>(apSwapList->pTail);
    apSwapList->pHead = first->pHead;
    apSwapList->pTail = first->pTail;
    first->pHead = reinterpret_cast<BSSoundMessage*>(pnewHead);
    first->pTail = reinterpret_cast<BSSoundMessage*>(pnewTail);
}
}   // namespace ns_ExchangeQwordPairsAt0And8With0And8

// @f4 0x141aee7c0  bsaudio/BSSoundMessageContainers.cpp:151
void SoundMessageStack_Clear();

void SoundMessageStack_dtor(void)
{
    SoundMessageStack_Clear();
    return;
}

// @f4 0x141aee7d0  bsaudio/BSSoundMessageContainers.cpp:159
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
    void Push(BSSoundMessage** slot);
};

void SoundMessageStack::Push(BSSoundMessage** apMsg)
{
    if (!*apMsg)
        return;
    if (bBottomless && uiCount > 0x200 &&
        GetTickCount64() - uiTimeLastAllocated > 1000) {
        BSSoundMessage* node = *apMsg;
        if (node) {
            BSSoundMessage_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        *apMsg = 0;
        return;
    }
    (*apMsg)->pNext = pTop;
    pTop = *apMsg;
    ++uiCount;
    *apMsg = 0;
}
}   // namespace ns_SoundMessageStack_Push

// @f4 0x141aee890  bsaudio/BSSoundMessageContainers.cpp:180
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
    BSSoundMessage* pTop;
    unsigned __int64 uiTimeLastAllocated;
    unsigned int uiCount;
    bool bBottomless;
};

// src: PC_PDB_2019 0x141aee890
BSSoundMessage* SoundMessageStack::Pop() {
    BSSoundMessage* message = nullptr;
    if (pTop) {
        message = pTop;
        pTop = message->pNext;
        message->pNext = nullptr;
        --uiCount;
    } else if (bBottomless) {
        void* storage = MemoryManager::GetSingleton()->Allocate(sizeof(BSSoundMessage), 0, false);
        message = storage ? ::new (storage) BSSoundMessage : nullptr;
        message->pNext = nullptr;
        uiTimeLastAllocated = GetTickCount64();
    }
    return message;
}
}   // namespace ns_SoundMessageStack_Pop

// @f4 0x141aee970  bsaudio/BSSoundMessageContainers.cpp:203
namespace ns_SoundMessageStack_Clear {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class NiRefObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    volatile long m_uiRefCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Ptr
{
    Ptr() throw() : object(0) {}
    Ptr(NiRefObject* p) throw() : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    ~Ptr() throw()
    {
        NiRefObject* p = object;
        if (p && AtomicDecrement(&p->m_uiRefCount) == 0)
            p->DeleteThis();
    }
    Ptr& operator=(NiRefObject* p) throw()
    {
        NiRefObject* old = object;
        if (old != p)
        {
            if (p)
                _InterlockedIncrement(&p->m_uiRefCount);
            object = p;
            if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }

    NiRefObject* object;
};

void NiObjectGarbage_Add(Ptr* ptr) throw();

struct BSSoundMessage
{
    char pad00[0x20];
    Ptr spData;   // 0x20

    ~BSSoundMessage() throw() {}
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

    BSSoundMessage* SoundMessageStack_Pop() throw();
    void SoundMessageStack_Clear() throw();
};

void SoundMessageStack_Clear(SoundMessageStack* self)
{
    uint8_t bwasBottomless = self->bBottomless;
    self->bBottomless = 0;
    BSSoundMessage* node = self->SoundMessageStack_Pop();
    while (node)
    {
        if (node)
        {
            if (node->spData.object)
            {
                {
                    Ptr tmp(node->spData.object);
                    NiObjectGarbage_Add(&tmp);
                }
                node->spData = 0;
            }
            delete node;
        }
        node = self->SoundMessageStack_Pop();
    }
    self->bBottomless = bwasBottomless;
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
