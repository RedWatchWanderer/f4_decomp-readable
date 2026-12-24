// Functions of bsmain/BSTextureStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <atomic>
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141cb2090
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSTextureStreamer {
void BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSTextureStreamer(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSTextureStreamer

// @f4 0x141cb20b0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSTextureStreamer_2 {
void BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer_2(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSTextureStreamer_2(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer_2(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSTextureStreamer_2

// @f4 0x141cb20d0
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer {
namespace TextureStreaming {

struct TextureEntry {
    void* texture;
    TextureEntry() : texture(0) {}
};

struct PointerQueue {
    TextureEntry* entries[64];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    PointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureEscalateRequest(PointerQueue*, TextureEntry*);

struct TextureEntryQueue {
    TextureEntry storage[32];
    PointerQueue queued;
    PointerQueue free;

    TextureEntryQueue();
};

// src: INFERRED fixed storage and paired producer-consumer queues
TextureEntryQueue::TextureEntryQueue() {
    for (unsigned i = 0; i < 32; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSTextureStreamer_TextureEscalateRequest(&free, &storage[i]);
}

}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer

// @f4 0x141cb22e0
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer_2 {
namespace BSTextureStreamer {
struct TextureHeaderDesc {
    uint64_t uiHeaderWords[16];
};
struct TextureRequest {
    TextureRequest(uint32_t auiDefault = 0);

    TextureHeaderDesc Desc;
    uint32_t uiUncompressedSizesA[4];
    uint64_t uiParentAndBlack;
    TextureRequest* pLeft;
    TextureRequest* pRight;
    TextureRequest** ppRoot;
    TextureRequest* pNext;
    TextureRequest* pAuxBatchLink;
    void* Handle;
    void* spTexture;
    void* Name;
    volatile uint32_t* puiUserTag;
    void* pInputBuffer;
    uint32_t uiMinLODOrSlice;
    uint32_t uiPriority;
    uint32_t uiReqID;
    uint32_t uiTotalLoadSize;
    volatile uint32_t uiIoTag;
    uint32_t uiIoTagValue;
    uint16_t usFirstDesiredChunk;
    uint16_t usLastDesiredChunk;
    int32_t eType;
    bool bForceSRGB;
    bool bAllowDegrade;
    bool bEscalated;
    bool bQueueAllocated;
    bool bNeedTagSignal;
    bool bDegradeInProgress;
};
}  // namespace BSTextureStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141cb22e0
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTextureStreamer::TextureRequest, 4096, 0>,
    BSTextureStreamer::TextureRequest,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTextureStreamer_2

// @f4 0x141cb24b0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer

// @f4 0x141cb24f0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer_2 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer_2();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer_2()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSTextureStreamer_2

// @f4 0x141cb2580
namespace ns_BSBTreeFile_BPTree_Cursor_ctor_BSTextureStreamer {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Pair10 {
    uint64_t a;
    uint64_t b;
    Pair10() : a(0), b(0) {}
};

struct Cursor16 {
    Pair10 slots[16];
    uint64_t vals[8];
    uint32_t depth140;
    Cursor16();
};

// src: PC_PDB_2019 0x141cb2580
Cursor16::Cursor16() : depth140(0) {
    memset(vals, 0, sizeof(vals));
}
}   // namespace ns_BSBTreeFile_BPTree_Cursor_ctor_BSTextureStreamer

// @f4 0x141cb25f0
namespace ns_BSTextureIndex_Index_CursorWithEntry_ctor {
extern "C" void BSBTreeFile_BPTree_Cursor_ctor_BSTextureStreamer(void* self);
extern "C" void BSFixedString_ctor_void(void* self);

struct Cls {
    uint8_t unk000[0x148];
    uint64_t unk148;
    uint64_t unk150;
    uint16_t unk158;
    uint8_t unk15a[6];
    uint64_t unk160;
    uint64_t unk168;
    uint32_t unk170;
    uint32_t unk174;
    uint64_t unk178;
    uint64_t unk180;
    uint32_t unk188;
    uint32_t unk18c;
    uint64_t unk190;
    uint64_t unk198;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint8_t unk1c0[8];
};

extern "C" Cls* BSTextureIndex_Index_CursorWithEntry_ctor(Cls* self)
{
    BSBTreeFile_BPTree_Cursor_ctor_BSTextureStreamer(self);
    uint8_t* rcx = reinterpret_cast<uint8_t*>(self) + 0x1c0;
    self->unk148 = 0;
    self->unk150 = 0;
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 0x158) = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk160 = 0;
    self->unk168 = 0;
    self->unk170 = 0;
    self->unk178 = 0;
    self->unk180 = 0;
    self->unk188 = 0;
    self->unk190 = 0;
    self->unk198 = 0;
    self->unk1a0 = 0;
    self->unk1a8 = 0;
    self->unk1b0 = 0;
    self->unk1b8 = 0;
    BSFixedString_ctor_void(rcx);
    *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(self) + 0x156) = 0x18;
    return self;
}
}   // namespace ns_BSTextureIndex_Index_CursorWithEntry_ctor

// @f4 0x141cb26c0
namespace ns_BSTextureStreamer_LocalHeap_ctor {
namespace BSTextureStreamer
{
class LocalHeap
{
public:
    struct FreeBlock
    {
        uint64_t Size;
        FreeBlock* pNext;
    };

    LocalHeap();

private:
    char* pMemoryBase;
    FreeBlock* pFreeList;
    unsigned int uiFreeBlocks;
    unsigned int uiAllocatedBlocks;

    void InsertFreeBlock(FreeBlock* block);
};
}

void BSTextureStreamer_LocalHeap_InsertFreeBlock(BSTextureStreamer::LocalHeap* heap, BSTextureStreamer::LocalHeap::FreeBlock* block);

namespace BSTextureStreamer
{
// src: PC_PDB_2019 0x141cb26c0
LocalHeap::LocalHeap()
{
    char* base = (char*)VirtualAlloc(0, 0x2000000, MEM_RESERVE, PAGE_READWRITE);
    uint64_t zero = 0;
    pMemoryBase = base;
    pFreeList = 0;
    uiFreeBlocks = 0;
    uiAllocatedBlocks = 0;
    if (VirtualAlloc(base, 0x2000000, MEM_COMMIT, PAGE_READWRITE) != 0)
    {
        FreeBlock* block = (FreeBlock*)pMemoryBase;
        block->Size = 0x1fffff0;
        block->pNext = 0;
        InsertFreeBlock(block);
    }
}
}
}   // namespace ns_BSTextureStreamer_LocalHeap_ctor

// @f4 0x141cb2a60
namespace ns_BSTextureStreamer_Pager_ctor {
void BSBTreeFile_MemoryPager_ctor(void*, void*, int);

void* BSTextureStreamer_Pager_ctor(void* apArg1, void* apArg2)
{
    BSBTreeFile_MemoryPager_ctor(apArg1, apArg2, 0x1000);
    return apArg1;
}
}   // namespace ns_BSTextureStreamer_Pager_ctor

// @f4 0x141cb2a90
namespace ns_BSTextureIndex_Index_Reader_ctor {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void BSTextureIndex_Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForRead(void*);

Object* BSTextureIndex_Index_Reader_ctor(Object* apThis, Arg1* apArg1)
{
	BSTextureIndex_Index_CursorWithEntry_ctor();
	apThis->p1c8 = &apArg1->kc58;
	BSReadWriteLock_LockForRead(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace ns_BSTextureIndex_Index_Reader_ctor

// @f4 0x141cb2b80
namespace ns_BSTextureStreamer_TextureRequest_ctor {
// src: PC_PDB_2019 0x141cb2b80
class BSFixedString { public: BSFixedString(); const char* data; };
extern long BSTextureStreamer_GlobalReqID;
namespace BSTextureStreamer {
struct Chunk {
    void* data;
    void* stream;
    unsigned size;
    Chunk() : data(0),stream(0),size(0) {}
};
struct NativeDesc {
    void* texture;
    unsigned format;
    unsigned short width, headerSize;
    void* stream;
    Chunk chunks[4];
    BSFixedString name;
    NativeDesc() : texture(0),format(0),width(0),headerSize(0),stream(0) { headerSize=24; }
};
template<class T> struct ResourceHandle { T* ptr; ResourceHandle() : ptr(0) {} };
template<class T> struct NiPointer { T* ptr; NiPointer() : ptr(0) {} };
class NiTexture;
struct TextureRequest {
    NativeDesc desc;
    unsigned uncompressedSizes[4];
    uintptr_t parentAndBlack;
    TextureRequest* left;
    TextureRequest* right;
    TextureRequest** root;
    TextureRequest* next;
    TextureRequest* auxBatchLink;
    ResourceHandle<NiTexture> handle;
    NiPointer<NiTexture> texture;
    BSFixedString name;
    volatile unsigned* userTag;
    void* inputBuffer;
    unsigned minLOD, priority, reqID, totalLoadSize;
    volatile unsigned ioTag;
    unsigned ioTagValue;
    unsigned short firstChunk, lastChunk;
    unsigned type;
    bool forceSRGB, allowDegrade, escalated, queueAllocated, needTagSignal, degradeInProgress;
    TextureRequest(bool abQueueAllocated);
};
TextureRequest::TextureRequest(bool abQueueAllocated)
    : parentAndBlack(0),left(0),right(0),root(0),next(0),auxBatchLink(0),handle(),texture(),
    inputBuffer(0),minLOD(0),priority(0),reqID(_InterlockedExchangeAdd(&BSTextureStreamer_GlobalReqID,1)),
    totalLoadSize(0),ioTag(0),ioTagValue(0),forceSRGB(false),allowDegrade(true),escalated(false),
    queueAllocated(abQueueAllocated),needTagSignal(true),degradeInProgress(false) {}
}
}   // namespace ns_BSTextureStreamer_TextureRequest_ctor

// @f4 0x141cb2c90
namespace ns_BSTextureStreamer_Manager_UpdateContext_ctor {
extern "C" void BSTextureStreamer_LocalHeap_ctor(void* self);
extern "C" void* BSTextureStreamer_TextureModifyBatch_vftable;

struct TextureModifyBatch {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* vtable18;
    uint64_t unk20;
    void* ptr28;
    void* vtable30;
    uint64_t unk38;
    void* ptr40;
};

extern "C" TextureModifyBatch* BSTextureStreamer_Manager_UpdateContext_ctor(TextureModifyBatch* self)
{
    BSTextureStreamer_LocalHeap_ctor(self);
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* p20 = base + 0x20;
    self->ptr28 = p20;
    *reinterpret_cast<void**>(p20) = nullptr;
    void* p38 = base + 0x38;
    self->vtable18 = &BSTextureStreamer_TextureModifyBatch_vftable;
    *reinterpret_cast<void**>(p38) = nullptr;
    self->ptr40 = p38;
    self->vtable30 = &BSTextureStreamer_TextureModifyBatch_vftable;
    return self;
}
}   // namespace ns_BSTextureStreamer_Manager_UpdateContext_ctor

// @f4 0x141cb2cd0
namespace ns_BSTextureIndex_Index_Writer_ctor {
struct Arg1;
struct Object;

struct Memberc58_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0xc58];
	Memberc58_Arg1 kc58;
};

struct Object
{
	char pad00[0x1c8];
	void* p1c8;
	Arg1* p1d0;
};

void BSTextureIndex_Index_CursorWithEntry_ctor();
void BSReadWriteLock_LockForWrite(void*);

Object* BSTextureIndex_Index_Writer_ctor(Object* apThis, Arg1* apArg1)
{
	BSTextureIndex_Index_CursorWithEntry_ctor();
	apThis->p1c8 = &apArg1->kc58;
	BSReadWriteLock_LockForWrite(&apArg1->kc58);
	apThis->p1d0 = apArg1;
	return apThis;
}
}   // namespace ns_BSTextureIndex_Index_Writer_ctor

// @f4 0x141cb2d40
namespace ns_BSTArray_dtor_BSTextureStreamer {
struct RefCountedNode
{
    void* dispatch;
    uint32_t unk08;
    uint32_t refState;
};

struct ReferenceArrayOwner
{
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

void BSTArrayBase_dtor(void* obj);
void BSTArrayHeapAllocator_dtor(void* obj);

void BSTArray_dtor_BSTextureStreamer(ReferenceArrayOwner* owner)
{
    RefCountedNode** slot = (RefCountedNode**)owner->allocator.data;
    if (slot != 0)
    {
        uint32_t n = owner->count;
        for (uint32_t i = 0; i < n; ++i)
        {
            RefCountedNode* node = *slot;
            if (node != 0)
            {
                uint32_t observed = node->refState;
                uint32_t desired;
                uint32_t previous;
                do
                {
                    previous = observed;
                    desired = previous - 0x1000;
                    observed = _InterlockedCompareExchange((long*)&node->refState, desired, previous);
                } while (observed != previous);

                if ((desired & 0xfffff000) == 0)
                {
                    void** vtable = (void**)node->dispatch;
                    ((void (*)(RefCountedNode*, int))vtable[0])(node, 1);
                }
            }
            ++slot;
        }
        owner->allocator.Deallocate();
        owner->count = 0;
    }
    BSTArrayBase_dtor(&owner->count);
    BSTArrayHeapAllocator_dtor(owner);
}
}   // namespace ns_BSTArray_dtor_BSTextureStreamer

// @f4 0x141cb2dd0
namespace ns_BSTObjectArena_dtor_BSTextureStreamer {
struct QueueElem;
extern void BSTextureStreamer_TextureRequest_dtor(QueueElem* elem);
struct QueueElem {
    uint64_t payload[34];
    ~QueueElem() {
        BSTextureStreamer_TextureRequest_dtor(this);
    }
};

struct QueuePage {
    QueueElem items[512];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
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

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSTextureStreamer

// @f4 0x141cb2f20
namespace ns_BSTextureIndex_Index_dtor {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x10];
	Member20_Object k20;
};

void BSTArray_dtor_BSTextureStreamer(void*);
void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned __int64);

void BSTextureIndex_Index_dtor(Object* apThis)
{
	BSTArray_dtor_BSTextureStreamer(&apThis->k20);
	BSTSmallIndexScatterTableUtil_DeleteTable(apThis->u8);
}
}   // namespace ns_BSTextureIndex_Index_dtor

// @f4 0x141cb2f50
namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_BSTextureStreamer {
extern "C" void BSTextureStreamer_TextureRequest_dtor(void* self);

extern "C" void BSTLocklessQueue_ObjMultiProdCons_dtor_BSTextureStreamer(void* self)
{
    uint8_t* p = static_cast<uint8_t*>(self) + 0x88000;
    int count = 0x7FF;
    do {
        p -= 0x110;
        BSTextureStreamer_TextureRequest_dtor(p);
        --count;
    } while (count >= 0);
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_BSTextureStreamer

// @f4 0x141cb2f90
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTextureStreamer {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_23;

extern bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);               // ReleaseEntryAction
extern void BSResource_EntryQueue_Push_ModelLoader_5(void* bucket, void* entry); // EntryQueue::Push

struct QueueSlot {
    void* entry;
};

struct ObjQueueBase {
    QueueSlot queued[32];
};

struct ReleaseBucket {
    char data[24];
};

struct EntryDbSingleton {
    char pad[0x22700];
    ReleaseBucket buckets[64];
    volatile unsigned int uiStep;
};

// Destroys the escalation-request queue, returning pending entries to the
// texture database's release queue.
// Real name: BSTLocklessQueue::ObjQueueBase<...>::~ObjQueueBase  // src: PDB 1.10.155
void BSTLocklessQueue_ObjQueueBase_dtor_BSTextureStreamer(ObjQueueBase* self)
{
    QueueSlot* cursor = self->queued + 32;
    for (int i = 31; i >= 0; --i) {
        QueueSlot* slot = --cursor;
        void* entry = slot->entry;
        if (entry != nullptr) {
            EntryDbSingleton* db = (EntryDbSingleton*)BSTSingletonSDMBase_pinstanceS_23;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
                unsigned int uiIndex = db->uiStep + 63;
                uiIndex &= 0x3F;
                ReleaseBucket* bucket = &db->buckets[uiIndex];
                BSResource_EntryQueue_Push_ModelLoader_5(bucket, entry);
            }
        }
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTextureStreamer

// @f4 0x141cbb190
namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_Underflow {
struct TreeKey {
    unsigned file;
    unsigned extension;
    unsigned directory;
    void copyFrom(const TreeKey& source) {
        memcpy_s(this, sizeof(*this), &source, sizeof(source));
    }
};

struct ArchiveTreePage {
    TreeKey keys[204];
    ArchiveTreePage* children[205];
    unsigned char reserved[4];
    unsigned count;

};
typedef ArchiveTreePage TreePage;

extern void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(TreePage*, unsigned first, unsigned last);
extern void BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(TreePage*, unsigned dest, const TreePage*, unsigned first, unsigned count);

enum ChangedSibling { NoSibling, LeftSibling, RightSibling };

TreePage* BSBTreeFile_PageBasics_BSResource_ID_4096_Underflow(TreePage* left, TreePage* right, TreePage* page, unsigned child,
                        TreePage* parent, unsigned parentChild, ChangedSibling& changed)
{
    unsigned leftCount = left ? left->count : 0;
    unsigned rightCount = right ? right->count : 0;
    unsigned count = page->count;
    unsigned index = child - 1;
    TreePage* retired = 0;
    if (rightCount > 102) {
        unsigned last = rightCount - 1;
        unsigned tail = count - index - 1;
        if (tail) {
            unsigned keyBytes = tail * unsigned(sizeof(TreeKey));
            unsigned childBytes = tail * unsigned(sizeof(TreePage*));
            memmove_s(page->keys + index, keyBytes, page->keys + index + 1, keyBytes);
            memmove_s(page->children + index + 1, childBytes, page->children + index + 2, childBytes);
        }
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        parent->keys[parentChild].copyFrom(right->keys[0]);
        right->children[0] = right->children[1];
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(right, 0, last);
        right->count = last;
        changed = RightSibling;
    } else if (leftCount > 102) {
        unsigned last = leftCount - 1;
        unsigned separator = parentChild - 1;
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftRight(page, 0, index);
        page->children[1] = page->children[0];
        page->keys[0].copyFrom(parent->keys[separator]);
        page->children[0] = left->children[leftCount];
        parent->keys[separator].copyFrom(left->keys[last]);
        left->count = last;
        changed = LeftSibling;
    } else if (rightCount) {
        BSBTreeFile_PageBasics_BSResource_ID_4096_ShiftLeft(page, index, count - 1);
        (page->keys + count)[-1].copyFrom(parent->keys[parentChild]);
        page->children[count] = right->children[0];
        BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(page, count, right, 0, rightCount);
        page->count = count + rightCount;
        retired = right;
    } else if (leftCount) {
        unsigned dest = leftCount + 1;
        left->keys[leftCount].copyFrom((parent->keys + parentChild)[-1]);
        left->children[dest] = page->children[0];
        BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(left, dest, page, 0, index);
        BSBTreeFile_PageBasics_BSResource_ID_4096_MoveToNode(left, dest + index, page, child, count - child);
        left->count = leftCount + count;
        changed = LeftSibling;
        retired = page;
    }
    return retired;
}
}   // namespace ns_BSBTreeFile_PageBasics_BSResource_ID_4096_Underflow

// @f4 0x141cbb4c0
namespace ns_BSTextureStreamer_zlibStreamDetail_Uninitialize {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void inflateEnd_2(void*);

void BSTextureStreamer_zlibStreamDetail_Uninitialize(Object* apArg1)
{
    inflateEnd_2(&apArg1->m10);
}
}   // namespace ns_BSTextureStreamer_zlibStreamDetail_Uninitialize

// @f4 0x141cbb4d0
namespace ns_BSTextureStreamer_Manager_Unschedule {
struct Object;

struct Object
{
	char pad00[0x98d98];
	unsigned __int64 u98d98;
};

unsigned __int64 BSTIntrusiveRBTree_Iterate_BSTextureStreamer_TextureRequest(unsigned __int64);
void BSTIntrusiveRBTree_Remove_BSTextureStreamer_TextureRequest(unsigned __int64);

void BSTextureStreamer_Manager_Unschedule(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1 == apThis->u98d98)
	{
	unsigned __int64 r0 = BSTIntrusiveRBTree_Iterate_BSTextureStreamer_TextureRequest(auiArg1);
	apThis->u98d98 = r0;
	}
	BSTIntrusiveRBTree_Remove_BSTextureStreamer_TextureRequest(auiArg1);
}
}   // namespace ns_BSTextureStreamer_Manager_Unschedule

// @f4 0x141cbb510
namespace ns_BSTextureStreamer_Manager_WaitForStreamedHandle {
class NiTexture;
template<class T> class NiPointer;
namespace BSTextureDB { struct DBTraits; }

namespace BSResource {
    enum ErrorCode { kNone, kNotExist };
    struct FileID { unsigned int uiFile, uiExt; };
    struct ID : FileID { unsigned int uiDir; };
    struct EntryBase {
        ID NameID;
        long Ctrl;
    };
    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase*);
    };
    template<class T, class Args> class Entry : public EntryBase {};
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class E, class DB> class RHandleType {
    public:
        E* pEntry;
    };
    template<class E> class EntryQueue {
    public:
        void Push(E*);
        char pad[24];
    };
}
static __forceinline bool Pending(const void* owner, BSResource::EntryBase* e)
{
    if (!owner) return false;
    unsigned int s = (unsigned int)e->Ctrl & 0x70000000u;
    if (s == 0x20000000u || s == 0x10000000u) return true;
    return false;
}

namespace BSTextureStreamer {
    typedef BSResource::EntryDB<BSTextureDB::DBTraits> TextureDB;
    typedef BSResource::Entry<NiPointer<NiTexture>,
        BSResource::EntryDBTraits<BSTextureDB::DBTraits, TextureDB>::CArgs> TextureEntry;
    typedef BSResource::RHandleType<TextureEntry, TextureDB> TextureHandle;
    struct TextureEscalateRequest { TextureHandle handle; };
}

namespace BSResource {
    template<> class EntryDB<BSTextureDB::DBTraits> {
    public:
        char pad[0x22700];
        EntryQueue<BSTextureStreamer::TextureEntry> releaseQueues[64];
        volatile uint32_t releaseCount;
    };
}
extern BSTextureStreamer::TextureDB* BSTSingletonSDMBase_pinstanceS_23;

namespace BSTLocklessQueue {
    template<class T, unsigned int N, unsigned int M> class PtrMultiProdCons {
    public:
        void Add(T*);
        char pad[0x400];
    };
    template<class T, unsigned int N, unsigned int M> class ObjMultiProdCons {
    public:
        PtrMultiProdCons<T, 2 * N, M> used;
        PtrMultiProdCons<T, 2 * N, M> free;
    };
}

struct RingQueue;
void* RingQueuePop(RingQueue*);

class BSEventFlag {
public:
    HANDLE hEvent;
};

namespace BSTextureStreamer {
    class Manager {
    public:
        BSResource::ErrorCode WaitForStreamedHandle(const TextureHandle& arHandle);
        char pad0[0x98580];
        BSTLocklessQueue::ObjMultiProdCons<TextureEscalateRequest, 32, 0> EscalateQueue;
        char pad1[0x98da0 - 0x98d80];
        BSEventFlag HasWork;
        BSEventFlag AnyTextureComplete;
        char pad2[0x99a50 - 0x98db0];
        bool bRun;
    };
}

// src: PC_PDB_2019 0x141cbb510
BSResource::ErrorCode BSTextureStreamer::Manager::WaitForStreamedHandle(const TextureHandle& arHandle)
{
    bool escalated = false;
    while (true) {
        if (!Pending(arHandle.pEntry, arHandle.pEntry)) break;
        if (!escalated) {
            TextureEscalateRequest* request = static_cast<TextureEscalateRequest*>(
                RingQueuePop(reinterpret_cast<RingQueue*>(&EscalateQueue.free)));
            escalated = request != 0;
            if (escalated) {
                TextureEntry* entry = arHandle.pEntry;
                _InterlockedIncrement(&entry->Ctrl);
                TextureEntry* old = request->handle.pEntry;
                if (entry != old) {
                    request->handle.pEntry = entry;
                    if (old) {
                        TextureDB* db = BSTSingletonSDMBase_pinstanceS_23;
                        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(old)) {
                            unsigned int i = db->releaseCount + 0x3f;
                            db->releaseQueues[i & 0x3f].Push(old);
                        }
                    }
                }
                EscalateQueue.used.Add(request);
                SetEvent(HasWork.hEvent);
            }
        }
        if (bRun) {
            SetEvent(HasWork.hEvent);
            WaitForSingleObjectEx(AnyTextureComplete.hEvent, 16u, FALSE);
        }
    }
    bool missing = false;
    if (arHandle.pEntry) {
        unsigned int state = 0x70000000 & arHandle.pEntry->Ctrl;
        missing = state == 0x50000000 || state == 0;
    }
    return missing ? BSResource::kNotExist : BSResource::kNone;
}
}   // namespace ns_BSTextureStreamer_Manager_WaitForStreamedHandle

// @f4 0x141cbb6a0
namespace ns_BSTObjectArena_begin_void_BSTextureStreamer {
struct Page
{
    unsigned char data[0x22000];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x22000 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_begin_void_BSTextureStreamer() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_begin_void_BSTextureStreamer() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_begin_void_BSTextureStreamer

// @f4 0x141cbb780
namespace ns_std_unique_ptr_reset_BSTextureStreamer_StreamDetailI {
struct Deletable
{
	virtual void* Dtor(unsigned int auiFlags);
};

void std_unique_ptr_reset_BSTextureStreamer_StreamDetailI(Deletable** apThis, Deletable* apObject)
{
	if (apObject != *apThis)
	{
		if (*apThis)
			(*apThis)->Dtor(1);
		*apThis = apObject;
	}
}
}   // namespace ns_std_unique_ptr_reset_BSTextureStreamer_StreamDetailI

// @f4 0x141cbb7c0
namespace ns_BSTextureStreamer_Manager_zscrapAllocate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Allocate_u_int64_u_int64(void*, uint32_t, uint32_t);

void BSTextureStreamer_Manager_zscrapAllocate(void*, uint32_t value2, uint32_t value3)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), value2 * value3, 8);
}
}   // namespace ns_BSTextureStreamer_Manager_zscrapAllocate

// @f4 0x141cbb820
namespace ns_BSTextureStreamer_Manager_zscrapDeallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTextureStreamer_Manager_zscrapDeallocate(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTextureStreamer_Manager_zscrapDeallocate
