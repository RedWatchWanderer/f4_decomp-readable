// Functions of bscore/CompactingStore in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BSNonReentrantSpinLock.h"

// @f4 0x141b17010
namespace ns_CompactingStore_Store_dtor {
extern "C" void* CompactingStore_Store_vftable;
extern "C" void* imp_VirtualFree;
extern "C" void* imp_TlsFree;
extern "C" void IMemoryStoreBase_dtor(void* self);

struct Store {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18[0x280];
    uint32_t tlsIndex;
};

extern "C" void CompactingStore_Store_dtor(Store* self)
{
    typedef int (__stdcall *VirtualFree_t)(void*, size_t, uint32_t);
    typedef int (__stdcall *TlsFree_t)(uint32_t);
    self->vtable = &CompactingStore_Store_vftable;
    reinterpret_cast<VirtualFree_t>(imp_VirtualFree)(self->unk10, 0, 0x8000);
    reinterpret_cast<TlsFree_t>(imp_TlsFree)(self->tlsIndex);
    IMemoryStoreBase_dtor(self);
}
}   // namespace ns_CompactingStore_Store_dtor

// @f4 0x141b175f0
namespace ns_CompactingStore_Store_Deallocate {
struct Task {
    uint64_t unk00;
    long refCount;
};

struct AllocHeader {
    uint64_t info;
    uint64_t unk08;
};

struct Context {
    uint64_t unk00;
    uint32_t lockWord;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint32_t threadId;
    uint32_t unk274;
    uint32_t unk278;
    uint32_t unk27c;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t tlsIndex;
};

extern uint8_t CompactingStore_NoopMoveCallback_instance;
extern long CompactingStore_uiWantFree;

extern void* imp_TlsGetValue;
extern void* imp_Sleep;
extern void* imp_GetCurrentThreadId;

uint8_t* CompactingStore_Accessor_BeginStoreBlockAccess(Task* task);
Task** BSTObjectArena_Reserve_CompactingStore(void* tlsValue);
void CompactingStore_Store_DeallocateBlock(Context* self, void* arg, bool flag, void* task);

static inline void* callTlsGetValue(unsigned long index)
{
    typedef void* (__stdcall *Fn)(unsigned long);
    return ((Fn)imp_TlsGetValue)(index);
}

static inline void callSleep(unsigned long ms)
{
    typedef void (__stdcall *Fn)(unsigned long);
    ((Fn)imp_Sleep)(ms);
}

static inline unsigned long callGetCurrentThreadId()
{
    typedef unsigned long (__stdcall *Fn)();
    return ((Fn)imp_GetCurrentThreadId)();
}

// src: PC_PDB_2019 0x141b175f0
void CompactingStore_Store_Deallocate(Context* self, void* arg, bool flag, Task** outPtr)
{
    void* tlsValue = callTlsGetValue(self->tlsIndex);
    if (tlsValue != 0) {
        Task* task = *outPtr;
        if (task != 0) {
            uint8_t* data = CompactingStore_Accessor_BeginStoreBlockAccess(task);
            AllocHeader* header = (AllocHeader*)data - 1;
            uint64_t info = header->info;
            if ((info & 2) != 0) {
                uint32_t offset = ((uint32_t)info & ~3u) - 0x18;
                *(void**)&data[offset] = &CompactingStore_NoopMoveCallback_instance;
            }
            Task** slot = BSTObjectArena_Reserve_CompactingStore(tlsValue);
            if (slot != 0)
                *slot = *outPtr;
            *outPtr = 0;
            _InterlockedDecrement(&task->refCount);
        }
    } else {
        void* task = *outPtr;
        _InterlockedIncrement(&CompactingStore_uiWantFree);
        long* lockPtr = (long*)&self->lockWord;
        uint32_t spinCount = 0;
        while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
            if (spinCount < 10000) {
                ++spinCount;
                callSleep(0);
            } else {
                callSleep(1);
            }
        }
        _mm_mfence();
        self->threadId = callGetCurrentThreadId();
        *outPtr = 0;
        CompactingStore_Store_DeallocateBlock(self, arg, flag, task);
        self->threadId = 0;
        _InterlockedDecrement(&CompactingStore_uiWantFree);
        if (lockPtr != 0) {
            _mm_mfence();
            _InterlockedExchange(lockPtr, 0);
        }
    }
}
}   // namespace ns_CompactingStore_Store_Deallocate

// @f4 0x141b17730
namespace ns_CompactingStore_Store_BeginBatchDeallocate {
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(unsigned long index, void* value);

struct Owner
{
    char pad000[0x298];
    uint32_t tlsIndex;      // 0x298
};

struct Context
{
    char pad00[0x40];
    Owner* owner; // 0x40
    void* target;           // 0x48
    uint8_t flag;           // 0x50
};

int CompactingStore_Store_BeginBatchDeallocate(Owner* owner, void* target, uint8_t flag, Context* context)
{
    context->target = target;
    context->owner = owner;
    context->flag = flag;
    return TlsSetValue(owner->tlsIndex, context);
}
}   // namespace ns_CompactingStore_Store_BeginBatchDeallocate

// @f4 0x141b17760
namespace ns_CompactingStore_Store_FlushBatchDeallocates {
class BSNonReentrantSpinLock
{
public:
    uint32_t lock;
    uint32_t unk04;
};

namespace CompactingStore
{
    class BlockHeader;
    class FreeBlock;
    class StoreBlock;

    // Pointers waiting to be freed, kept in fixed blocks of 32 slots; emptied blocks go to a free list.
    class BatchDeallocateOperation
    {
    public:
        struct Block
        {
            void* items[32];
            Block* next;
        };

        void ReleaseHeadBlock()
        {
            Block* next = head->next;
            if (head == tail)
            {
                writePos = 0;
                readPos = 0;
                tailLink = &head;
                tail = 0;
            }
            else
            {
                readPos = next->items;
            }
            head->next = freeBlocks;
            freeBlocks = head;
            head = next;
        }

        void PopFront()
        {
            *readPos = 0;
            ++readPos;
            if (readPos >= head->items + 32)
                ReleaseHeadBlock();
            --count;
        }

        uint64_t unk00;
        Block* head;
        Block** tailLink;
        Block* tail;
        Block* freeBlocks;
        void** writePos;
        void** readPos;
        uint32_t count;
    };

    class Store
    {
    public:
        virtual ~Store();

        void FlushBatchDeallocates();

    private:
        void ProcessBatchDeallocate(BatchDeallocateOperation& arOperation);

    public:
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
        unsigned int CurrentThread;
        unsigned __int64 uiAllocated;
        unsigned int uiNumAllocatedBlocks;
        unsigned __int64 uiFree;
        unsigned int uiNumFreeBlocks;
        unsigned int uiCompacted;
        unsigned int uiBatchDeallocateTlsSlot;
    };
}

// src: PC_PDB_2019 0x141b17760
void CompactingStore::Store::FlushBatchDeallocates()
{
    BatchDeallocateOperation* operation = (BatchDeallocateOperation*)TlsGetValue(uiBatchDeallocateTlsSlot);
    if (operation)
    {
        ProcessBatchDeallocate(*operation);
        while (operation->count)
            operation->PopFront();
        while (operation->head)
            operation->ReleaseHeadBlock();
        operation->tailLink = &operation->head;
        operation->tail = 0;
        operation->writePos = 0;
        operation->readPos = 0;
    }
}
}   // namespace ns_CompactingStore_Store_FlushBatchDeallocates

// @f4 0x141b17870
namespace ns_CompactingStore_Store_AllocateAlignPinned {
class IMemoryTracker;

namespace CompactingStore
{
	struct StoreBlock;
	class MoveCallback;

	class HandleType
	{
	public:
		StoreBlock* pStoreBlock;
	};

	class Store
	{
	public:
		// Q14: noalias stands in for AllocateAlign's body, which the original unit compiled in this same file; with it in view the compiler sees the handle's address is not kept, so the final call stays a tail jump.
		__declspec(noalias) bool AllocateAlign(IMemoryTracker* apTrack, bool abTrack, HandleType& arResult, unsigned __int64 auiSize, unsigned __int64 auiAlignment, MoveCallback* apCallback, bool abMustSucceed, bool abAllowExtend);
		void RequestFullCompact();
		void* AllocateAlignPinned(IMemoryTracker* apTrack, bool abTrack, unsigned __int64 auiSize, unsigned __int64 auiAlignment);
	};

	class Accessor
	{
		friend class Store;

	private:
		// Pointer to volatile, as in the original's decorated name.
		static void* BeginStoreBlockAccess(volatile StoreBlock* apBlock);
	};
}

// src: PC_PDB_2019 0x141b17870
// Allocates a pinned block: on success the store is compacted and the block is opened for access.
void* CompactingStore::Store::AllocateAlignPinned(IMemoryTracker* apTrack, bool abTrack, unsigned __int64 auiSize, unsigned __int64 auiAlignment)
{
	HandleType hresult;
	hresult.pStoreBlock = nullptr;
	void* pResult = nullptr;  // Q14: one result and a single return; two returns place the handle's zero store differently.
	if (AllocateAlign(apTrack, abTrack, hresult, auiSize, auiAlignment, nullptr, true, true))
	{
		RequestFullCompact();
		pResult = Accessor::BeginStoreBlockAccess(hresult.pStoreBlock);
	}
	return pResult;
}
}   // namespace ns_CompactingStore_Store_AllocateAlignPinned

// @f4 0x141b178e0
namespace ns_CompactingStore_Store_DeallocatePinned {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct SpinWait
{
    unsigned int count;
    SpinWait() : count(0) {}
    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    volatile long lLock;

    void Lock()
    {
        SpinWait spin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            spin.Wait();
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

class IMemoryTracker;

namespace CompactingStore {

struct StoreBlock
{
    char pad00[8];
    volatile long uiPinCount;       // 0x08
};

class Store
{
public:
    void DeallocatePinned(IMemoryTracker* apTrack, bool abTrack, void* apPtr);

    virtual void Slot0();
    BSNonReentrantSpinLock Lock;    // 0x08
    char pad0c[0x270 - 0x0c];
    uint32_t CurrentThread;         // 0x270

private:
    void DeallocateBlock(IMemoryTracker* apTrack, bool abTrack, StoreBlock* apBlock) throw();
};

// src: PC_PDB_2019 0x141b178e0
void Store::DeallocatePinned(IMemoryTracker* apTrack, bool abTrack, void* apPtr)
{
    if (apPtr)
    {
        BSAutoLock<BSNonReentrantSpinLock> kAutoLock(Lock);
        CurrentThread = GetCurrentThreadId();
        StoreBlock* block = ((StoreBlock**)apPtr)[-1];
        _InterlockedDecrement(&block->uiPinCount);
        DeallocateBlock(apTrack, abTrack, block);
        CurrentThread = 0;
    }
}

}
}   // namespace ns_CompactingStore_Store_DeallocatePinned

// @f4 0x141b179b0
namespace ns_CompactingStore_Store_RequestDecommit {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Heap
{
    void CompactingStore_Store_RequestDecommit(bool flush);
    void CompactingStore_Store_RequestCompact(uint64_t size);
    void CompactingStore_Store_TryDecommit();

    char pad00[8];
    volatile long lock;     // 0x08
    char pad0c[4];
    uint64_t start;         // 0x10
    uint64_t base;          // 0x18
    uint64_t top;           // 0x20
    char pad28[0x230];
    uint64_t limit;         // 0x258
    char pad260[0x10];
    uint32_t owner;         // 0x270
    char pad274[0x14];
    uint64_t committed;     // 0x288
};

void Heap::CompactingStore_Store_RequestDecommit(bool flush)
{
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        owner = GetCurrentThreadId();
        if (committed >= 0x10000 && top > base)
        {
            CompactingStore_Store_RequestCompact(limit - start);
            CompactingStore_Store_TryDecommit();
        }
        else if (flush)
            CompactingStore_Store_RequestCompact(limit - start);
        owner = 0;
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
}
}   // namespace ns_CompactingStore_Store_RequestDecommit

// @f4 0x141b17a50
namespace ns_CompactingStore_Store_RequestFullCompact {
// Blocks the calling thread for the given number of milliseconds.  src: Win32
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t milliseconds);

// The id of the calling thread.  src: Win32
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

// Runs the locked update step of the object.  src: reasoned name
extern "C" void CompactingStore_Store_RequestCompact(void* self, uint64_t value);

// A one-word busy flag.  src: reasoned name
struct BusyFlag {
    volatile long flag;  // 0x00
};

// The object guarded by the busy flag.  src: reasoned name
struct GuardedObject {
    uint8_t pad00[0x08];
    BusyFlag lock;        // 0x08
    uint8_t pad0c[0x04];
    uint64_t field10;     // 0x10
    uint8_t pad18[0x240];
    uint64_t field258;    // 0x258
    uint8_t pad260[0x10];
    uint32_t threadId;    // 0x270
};

// Takes the busy flag, updates the object on the current thread and releases it.
// src: reasoned name
void GuardedObject_Update(GuardedObject* self)
{
    BusyFlag* lock = &self->lock;
    uint32_t spin = 0;

    if (_InterlockedCompareExchange(&lock->flag, 1, 0) != 0) {
        do {
            if (spin < 0x2710) {
                ++spin;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&lock->flag, 1, 0) != 0);
    }
    _mm_mfence();

    self->threadId = GetCurrentThreadId();
    CompactingStore_Store_RequestCompact(self, self->field258 - self->field10);
    self->threadId = 0;

    if (lock != NULL) {
        _mm_mfence();
        _InterlockedExchange(&lock->flag, 0);
    }
}
}   // namespace ns_CompactingStore_Store_RequestFullCompact

// @f4 0x141b17b00
namespace ns_CompactingStore_Store_RequestCompactForSize {
extern "C" unsigned long (__stdcall* imp_GetCurrentThreadId)();
extern "C" void CompactingStore_Store_RequestCompact(void* self, void* ptr);

struct Cls {
    uint8_t unk00[8];
    volatile long lock;
    uint8_t unk0c[0x264];
    uint32_t threadId;
    uint8_t unk274[0x14];
    uint64_t unk288;
};

extern "C" void CompactingStore_Store_RequestCompactForSize(Cls* self, uint64_t* ptr)
{
    uint64_t* rdi = reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x10);
    if (self->unk288 < reinterpret_cast<uint64_t>(rdi)) {
        return;
    }
    long expected = 0;
    uint8_t ok = (_InterlockedCompareExchange(&self->lock, 1, expected) == 0);
    if (!ok) {
        return;
    }
    _mm_mfence();
    self->threadId = imp_GetCurrentThreadId();
    CompactingStore_Store_RequestCompact(self, rdi);
    self->threadId = 0;
    _mm_mfence();
    _InterlockedExchange(&self->lock, 0);
}
}   // namespace ns_CompactingStore_Store_RequestCompactForSize

// @f4 0x141b17b70
namespace ns_CompactingStore_Store_RequestStepMerge {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Node
{
    char pad00[0x10];
    Node* next;   // 0x10
};

struct Heap
{
    void CompactingStore_Store_RequestStepMerge();
    void CompactingStore_Store_MergeFrom(Node* node);
    void CompactingStore_Store_TryDecommit();

    char pad00[8];
    volatile long lock;     // 0x08
    char pad0c[0x23c];
    Node* head;   // 0x248
    Node* current;    // 0x250
    char pad258[0x18];
    uint32_t owner;         // 0x270
};

void Heap::CompactingStore_Store_RequestStepMerge()
{
    bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
    if (locked)
    {
        _mm_mfence();
        owner = GetCurrentThreadId();
        Node* node = current;
        if (!node)
            node = head;
        if (node)
        {
            CompactingStore_Store_MergeFrom(node);
            node = node->next;
        }
        current = node;
        CompactingStore_Store_TryDecommit();
        owner = 0;
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }
}
}   // namespace ns_CompactingStore_Store_RequestStepMerge

// @f4 0x141b17c00
namespace ns_CompactingStore_Store_QSizePinned {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// BSNonReentrantSpinLock  src: PDB 1.10.155
struct BSNonReentrantSpinLock {
    unsigned int uiLock;
};

// CompactingStore::Store  src: PDB 1.10.155
struct CompactingStoreStore {
    unsigned char pad0[8];
    BSNonReentrantSpinLock Lock;  // 0x08
    unsigned char pad1[0x264];
    unsigned int CurrentThread;   // 0x270
};

// CompactingStore::Store::QSizePinned  src: PDB 1.10.155
unsigned __int64 CompactingStore_Store_QSizePinned(CompactingStoreStore* self, unsigned int* apPtr)
{
    unsigned __int64 result = 0;
    if (apPtr != nullptr)
    {
        BSNonReentrantSpinLock* lock = &self->Lock;
        for (unsigned int spinCount = 0;
             _InterlockedCompareExchange((long*)&lock->uiLock, 1, 0) != 0; )
        {
            if (spinCount < 0x2710)
            {
                ++spinCount;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
        self->CurrentThread = (unsigned int)GetCurrentThreadId();
        result = apPtr[-4] & 0xFFFFFFFCu;
        self->CurrentThread = 0;
        if (lock != nullptr)
        {
            _mm_mfence();
            _InterlockedExchange((long*)&lock->uiLock, 0);
        }
    }
    return result;
}
}   // namespace ns_CompactingStore_Store_QSizePinned

// @f4 0x141b17cc0
namespace ns_CompactingStore_Store_Size {
// CompactingStore::Store keeps its entries in a compacted block. A reference
// holds a pointer to an entry's data; the entry's leading qword lies 0x10
// bytes before that data pointer. This accessor returns that leading qword.
class CompactingStore {
public:
    class Store {
    public:
        void* Size(void* ref);
    };
};

void* CompactingStore::Store::Size(void* ref)
{
    char* entry = *static_cast<char**>(ref);
    return *reinterpret_cast<void**>(entry - 0x10);
}
}   // namespace ns_CompactingStore_Store_Size

// @f4 0x141b17cd0
namespace ns_CompactingStore_Store_GetMemoryStats {
struct MemoryStats
{
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint64_t unk28;
};

struct CompactingStore
{
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0xc];
    uint32_t unk20;
    uint8_t unk24[0x4];
    uint32_t unk28;
    uint8_t unk2c[0x22c];
    uint32_t unk258;
    uint8_t unk25c[0x1c];
    uint32_t unk278;
    uint32_t unk27c;
    uint32_t unk280;
    uint32_t unk284;
    uint32_t unk288;
};

extern const char cstoreName_CompactingStore[];

void CompactingStore_Store_GetMemoryStats(CompactingStore* store, MemoryStats* stats)
{
    stats->name = cstoreName_CompactingStore;

    uint32_t used = store->unk28 - store->unk258;
    used = (used + 0xffff) & 0xffff0000;
    used += store->unk20;
    used -= store->unk10;
    stats->unk10 = used;

    stats->unk28 = store->unk288;

    uint32_t total = (store->unk280 << 4) + store->unk278;
    stats->unk08 = total;

    stats->unk18 = store->unk28 - store->unk10;

    stats->unk20 = 0x2a0;
}
}   // namespace ns_CompactingStore_Store_GetMemoryStats

// @f4 0x141b17d30
namespace ns_CompactingStore_Store_GetHeapStats {
struct HeapStats
{
    const char* pHeapName;
    uint64_t MemHeapSize;
    uint64_t MemHeapCommitted;
    uint64_t iMemAllocatedToBlocks;
    int iNumBlocks;
    int iNumFreeBlocks;
    uint64_t iMemFreeInBlocks;
    uint64_t iMemUsedInBlocks;
    uint64_t iSmallestFreeBlock;
    uint64_t iLargestFreeBlock;
    uint64_t iHeapOverhead;
    uint64_t iFreeListOverhead;
    uint64_t iBlockOverhead;
    uint64_t iTotalFree;
};

class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore
{
    struct BlockHeader;
    struct FreeBlock;
    struct StoreBlock;

    class Store : public IMemoryStoreBase
    {
    public:
        void GetHeapStats(HeapStats* apStats, bool abFullBlockInfo);

    private:
        BSNonReentrantSpinLock Lock;
        void* pAllocBase;
        void* pAllocEndMin;
        void* pAllocEnd;
        void* pStoreEnd;
        BlockHeader* pLastBlock;
        FreeBlock* pSmallFreeA[66];
        FreeBlock* pCurrentFree;
        FreeBlock* pNextMerge;
        StoreBlock* pStoreBlockMin;
        StoreBlock* pNextStoreBlock;
        StoreBlock* pFreeStoreBlockList;
        unsigned int CurrentThread;
        uint64_t uiAllocated;
        unsigned int uiNumAllocatedBlocks;
        uint64_t uiFree;
        unsigned int uiNumFreeBlocks;
        unsigned int uiCompacted;
        unsigned int uiBatchDeallocateTlsSlot;
    };
}

extern const char cstoreName_CompactingStore_2[]; // cstoreName

// src: PC_PDB_2019 0x141b17d30
void CompactingStore::Store::GetHeapStats(HeapStats* apStats, bool abFullBlockInfo)
{
    unsigned int storeBlockBytes = (static_cast<unsigned int>(reinterpret_cast<char*>(pStoreEnd) - reinterpret_cast<char*>(pStoreBlockMin)) + 0xffff) & 0xffff0000;
    uint64_t committedBytes = storeBlockBytes + reinterpret_cast<uintptr_t>(pAllocEnd) - reinterpret_cast<uintptr_t>(pAllocBase); // Q14: the committed byte count, kept for the bytes (362 B with it, 362 B without but the bytes differ; the PDB lists no such local)
    uint64_t allocated = uiAllocated;
    uint64_t freeBytes = uiFree;
    unsigned int blocks = uiNumFreeBlocks + uiNumAllocatedBlocks; // Q14: the total block count, kept for the bytes (362 B with it, 362 B without but the bytes differ; the PDB lists no such local)

    apStats->pHeapName = cstoreName_CompactingStore_2;
    apStats->MemHeapSize = static_cast<unsigned int>(reinterpret_cast<char*>(pStoreEnd) - static_cast<char*>(pAllocBase));
    apStats->MemHeapCommitted = static_cast<unsigned int>(committedBytes);
    apStats->iMemAllocatedToBlocks = static_cast<int>(allocated + freeBytes);
    apStats->iNumBlocks = static_cast<int>(blocks);
    apStats->iNumFreeBlocks = static_cast<int>(uiNumFreeBlocks);
    apStats->iHeapOverhead = sizeof(Store);
    uint64_t blockOverhead = static_cast<uint64_t>(uiNumFreeBlocks) * 24 + (static_cast<uint64_t>(uiNumAllocatedBlocks) << 5);
    apStats->iSmallestFreeBlock = 0xfffffff;
    apStats->iLargestFreeBlock = 0;
    apStats->iBlockOverhead = blockOverhead;
    apStats->iFreeListOverhead = static_cast<uint64_t>(storeBlockBytes) - blockOverhead;
    apStats->iMemFreeInBlocks = static_cast<int>(freeBytes);
    apStats->iMemUsedInBlocks = static_cast<int>(allocated);

    if (!abFullBlockInfo)
        return;

    bool locked = _InterlockedCompareExchange(reinterpret_cast<long*>(&Lock.uiLock), 1, 0) == 0;
    if (locked)
        _mm_mfence();
    else if (CurrentThread != GetCurrentThreadId())
        return;

    apStats->iMemFreeInBlocks = 0;
    apStats->iMemUsedInBlocks = 0;
    if (!locked)
        return;

    char* end = static_cast<char*>(pAllocEnd);
    for (char* block = static_cast<char*>(pAllocBase); block < end; )
    {
        uint64_t header = *reinterpret_cast<uint64_t*>(block);
        unsigned int size = static_cast<unsigned int>(header) & ~3u;
        apStats->iMemUsedInBlocks += size;
        if (!(header & 1))
        {
            if (size < static_cast<unsigned int>(apStats->iSmallestFreeBlock))
                apStats->iSmallestFreeBlock = size;
            if (size > static_cast<unsigned int>(apStats->iLargestFreeBlock))
                apStats->iLargestFreeBlock = size;
        }
        block += size;
    }
    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long*>(&Lock.uiLock), 0);
}
}   // namespace ns_CompactingStore_Store_GetHeapStats

// @f4 0x141b17ea0
namespace ns_CompactingStore_Store_ContainsBlockImpl {
struct Pool {
    char unk000[0x28];
    const char* end;     // 28
    char unk030[0x228];
    const char* base;    // 258
};

// src: reasoned; true when the address is a 16-byte-aligned block inside the pool. Name unknown.
bool CompactingStore_Store_ContainsBlockImpl(const Pool* pool, const char* address)
{
    const char* base = pool->base;
    return ((unsigned char)((unsigned char)(unsigned long long)address - (unsigned char)(unsigned long long)base) & 0xf) == 0
        && address >= base && address < pool->end;
}
}   // namespace ns_CompactingStore_Store_ContainsBlockImpl

// @f4 0x141b17ed0
namespace ns_CompactingStore_Store_RequestCompact {
extern int CompactingStore_uiWantFree;

class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
};

namespace CompactingStore {

struct BlockHeader;
struct FreeBlock;

class Store : public IMemoryStoreBase
{
public:
    uint64_t RequestCompact(uint64_t auiAmount);

private:
    uint64_t MergeFrom(FreeBlock* apBlock);
    uint64_t PushFree(FreeBlock*& apBlock, bool abFlag);
    uint64_t UpdateFree(FreeBlock*& apBlock);
    BlockHeader* MergeBlockList(FreeBlock*& apList, BlockHeader* apPrev);

    char pad08[0x30 - 0x08];
    BlockHeader* pLastBlock;            // 0x30
    FreeBlock* pSmallFreeA[66];         // 0x38
    FreeBlock* pCurrentFree;            // 0x248
    char pad250[0x290 - 0x250];
    uint32_t uiNumFreeBlocks;           // 0x290
    uint32_t uiCompacted;               // 0x294
};

// src: PC_PDB_2019 0x141b17ed0
uint64_t Store::RequestCompact(uint64_t auiAmount)
{
    uint64_t result = 0;
    if (uiCompacted < 1 && uiNumFreeBlocks > 1)
    {
        BlockHeader* block = pLastBlock;
        for (uint32_t i = 0; i < 66; ++i)
            block = MergeBlockList(pSmallFreeA[i], block);
        block = MergeBlockList(pCurrentFree, block);
        if (block != pLastBlock)
        {
            FreeBlock* pgap = (FreeBlock*)block;
            uint64_t status = PushFree(pgap, true);
            do
            {
                if (CompactingStore_uiWantFree)
                {
                    status = 0;
                }
                else if (status)
                {
                    if (!(status & 1))
                    {
                        uint64_t merged = MergeFrom(pgap);
                        if (merged >= auiAmount)
                        {
                            status = 0;
                            result = merged;
                        }
                        else
                        {
                            status = PushFree(pgap, true);
                        }
                    }
                    else
                    {
                        status = UpdateFree(pgap);
                    }
                }
            } while (pgap && status);
        }
        ++uiCompacted;
    }
    return result;
}

}
}   // namespace ns_CompactingStore_Store_RequestCompact

// @f4 0x141b17fe0
namespace ns_CompactingStore_Store_TryDecommit {
extern "C" __declspec(dllimport) int VirtualFree(void* address, size_t size, uint32_t type);

struct Heap
{
    void CompactingStore_Store_TryDecommit();
    void CompactingStore_Store_RemoveFreeBlock(uint64_t* block, uint64_t size);
    void CompactingStore_Store_InsertFreeBlock(uint64_t* block, uint64_t size);

    char pad00[0x18];
    uint64_t base;          // 0x18
    uint64_t top;           // 0x20
    char pad28[8];
    uint64_t* lastBlock;    // 0x30
    char pad38[0x220];
    uint64_t limit;         // 0x258
    char pad260[0x28];
    uint64_t committed;     // 0x288
};

void Heap::CompactingStore_Store_TryDecommit()
{
    uint64_t* block = lastBlock;
    if (!block)
        return;
    uint64_t size = *block;
    if (size & 1)
        return;
    uint64_t end = (top + 0xffff) & 0xffff0000ULL;
    if (end > limit)
        return;
    uint64_t blockEnd = (uint64_t)block + 0x18;
    uint64_t start = base;
    uint64_t aligned = (blockEnd + 0xffff) & 0xffff0000ULL;
    if (aligned > start)
        start = aligned;
    if (start >= blockEnd && start < end)
    {
        uint64_t length = end - start;
        if (length != 0)
        {
            CompactingStore_Store_RemoveFreeBlock(block, size);
            committed -= length;
            size -= length;
            top = start;
            VirtualFree((void*)start, length, 0x4000);
            *block = size;
            CompactingStore_Store_InsertFreeBlock(block, size);
        }
    }
}
}   // namespace ns_CompactingStore_Store_TryDecommit
