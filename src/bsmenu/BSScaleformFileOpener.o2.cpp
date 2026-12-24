// Functions of bsmenu/BSScaleformFileOpener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x142117000
namespace ns_Scaleform_GFx_FileOpenerBase_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char Scaleform_GFx_State_vftable[];
void Scaleform_RefCountImplCore_dtor(Object*, int);

void* Scaleform_GFx_FileOpenerBase_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = Scaleform_GFx_State_vftable;
    Scaleform_RefCountImplCore_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_Scaleform_GFx_FileOpenerBase_scalar_deleting_dtor

// @f4 0x142117050
namespace ns_Scaleform_MemoryFile_scalar_deleting_dtor {
struct Object;
struct Owner;

struct RefObj
{
    uint64_t unk00;
    long refCount;
};

struct AllocManager
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Release(void* object);
};

struct SmartPtr
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t object;
};

extern Object* Scaleform_Memory_pGlobalHeap;
void Scaleform_RefCountImplCore_dtor(Owner*);

SmartPtr* Scaleform_MemoryFile_scalar_deleting_dtor(SmartPtr* ptr, uint32_t flags)
{
    RefObj* object = (RefObj*)(ptr->object & 0xfffffffffffffffc);
    if (_InterlockedDecrement(&object->refCount) == 0)
    {
        AllocManager* manager = (*reinterpret_cast<AllocManager**>(&Scaleform_Memory_pGlobalHeap));
        manager->Release(object);
    }

    Scaleform_RefCountImplCore_dtor(reinterpret_cast<Owner*>(ptr));

    if (flags & 1)
    {
        AllocManager* manager = (*reinterpret_cast<AllocManager**>(&Scaleform_Memory_pGlobalHeap));
        manager->Release(ptr);
    }

    return ptr;
}
}   // namespace ns_Scaleform_MemoryFile_scalar_deleting_dtor

// @f4 0x1421170b0
namespace ns_ScaleformFile_MemoryFile_scalar_deleting_dtor {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object* Scaleform_Memory_pGlobalHeap;
void ScaleformFile_MemoryFile_dtor(void*, int);

void* ScaleformFile_MemoryFile_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ScaleformFile_MemoryFile_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        Scaleform_Memory_pGlobalHeap->vf12(apArg1);
    }
    return apArg1;
}
}   // namespace ns_ScaleformFile_MemoryFile_scalar_deleting_dtor

// @f4 0x142117110
namespace ns_BSResource_Streamer_AcquireEntry_BSScaleformFileOpener {
extern void BSFixedString_operator_assign_BSFixedString(uint64_t, uint64_t);

uint64_t BSResource_Streamer_AcquireEntry_BSScaleformFileOpener(int64_t argument1,int64_t argument2,int64_t argument3)
{
  uint64_t value1;

  value1 = *(uint64_t *)(argument2 + 0x38);
  argument1 = (((((argument2 - argument1) + -0x80) >> 6) & 0xffffffffU) + 0x60) * 0x10 + argument1;
  BSFixedString_operator_assign_BSFixedString((uint64_t)(argument3), (uint64_t)(argument1));
  BSFixedString_operator_assign_BSFixedString((uint64_t)(argument3 + 8), (uint64_t)(argument1 + 8));
  *(uint64_t *)(argument2 + 0x38) = 0;
  return value1;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BSScaleformFileOpener

// @f4 0x142117180
namespace ns_BSResource_REntryCache_AcquireIfExist_BSScaleformFileOpener {
struct _142117180_VolInt {
    volatile long v;
    _142117180_VolInt() {}
    explicit _142117180_VolInt(long x) : v(x) {}
};

static __forceinline long _142117180_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _142117180_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl_BSScaleformFileOpener(_142117180_Lock* self, void* arg);
}


struct _142117180_Lock {
    _142117180_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _142117180_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _142117180_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: PC_PDB_2019 0x142117180
    void WithReadLock(void* arg);
};


void _142117180_Lock::WithReadLock(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl_BSScaleformFileOpener(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BSScaleformFileOpener

// @f4 0x142117230
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSScaleformFileOpener {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_16;

Entry** BSResource_REntryCache_Search_BSScaleformFileOpener(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BSScaleformFileOpener(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BSScaleformFileOpener(a_map, a_key, &BSResource_REntryCache_deadbeef_16);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_16 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSScaleformFileOpener

// @f4 0x1421172b0
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSScaleformFileOpener {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

typedef volatile long BSAtomicLong;
typedef volatile uint32_t BSAtomicUInt32;

template <class T>
class BSTAtomicValue {
public:
    T Value;

    __forceinline uint32_t CAS(T auiExpect, T auiNew)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            reinterpret_cast<BSAtomicLong*>(&Value),
            static_cast<long>(auiNew),
            static_cast<long>(auiExpect)));
    }
};

class BSSafeSleep {
public:
    uint32_t uiCounter;

    __forceinline void SafeSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            ::Sleep(0);
            std::atomic_signal_fence(std::memory_order_seq_cst);
        } else {
            ::Sleep(1);
        }
    }
};

namespace BSResource {

struct EntryCacheTraits {};

template <class Traits>
class REntryCache {
public:
    static const uint32_t COUNT_MASK = 0x7fffffffu;
    BSTAtomicValue<BSAtomicUInt32> Ctrl;

private:
    void AcquireReadCtrl(BSSafeSleep& arSleeper);
};

// src: PC_PDB_2019 0x1421172b0
template <>
void REntryCache<EntryCacheTraits>::AcquireReadCtrl(BSSafeSleep& arSleeper)
{
    uint32_t val = Ctrl.Value;
    for (;;) {
        val &= COUNT_MASK;
        uint32_t prev = Ctrl.CAS(val, val + 1);
        if (prev == val) {
            return;
        }
        if (static_cast<int32_t>(prev) < 0) {
            arSleeper.SafeSleep();
            val = Ctrl.Value;
        } else {
            std::atomic_signal_fence(std::memory_order_seq_cst);
            val = prev;
        }
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSScaleformFileOpener

// @f4 0x142117340
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSScaleformFileOpener {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BSScaleformFileOpener(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSScaleformFileOpener

// @f4 0x1421173c0
namespace ns_BSTObjectArena_Add_BSScaleformFileOpener {
namespace ScaleformFile {
struct FileData;
struct DBTraits;
}  // namespace ScaleformFile

namespace BSResource {
template <class DB>
class EntryDB;

template <class DBT, class DB>
struct EntryDBTraits {
    struct CArgs {
    };
};

template <class ElemT, class ArgsT>
class Entry;
}  // namespace BSResource

struct BSTObjectArenaScrapAlloc {
};

template <class T, class Alloc, unsigned int PageSize>
class BSTObjectArena {
public:
    unsigned int Add(T const& arElem);

private:
    void* Reserve();
};

typedef BSResource::Entry<
    ScaleformFile::FileData*,
    BSResource::EntryDBTraits<ScaleformFile::DBTraits,
                              BSResource::EntryDB<ScaleformFile::DBTraits> >::CArgs>
    ArenaEntry;

// src: PC_PDB_2019 0x1421173c0
template <>
unsigned int BSTObjectArena<ArenaEntry*, BSTObjectArenaScrapAlloc, 128>::Add(
    ArenaEntry* const& arElem) {
    void* slot = this->Reserve();
    if (slot) {
        *static_cast<ArenaEntry**>(slot) = arElem;
    }
    unsigned int& count =
        *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x38);
    return count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSScaleformFileOpener

// @f4 0x1421173f0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSScaleformFileOpener {
struct StreamRequest;

// BSTLocklessQueue::PtrMultiProdCons<StreamRequest, 4, 0> (PC_PDB_2019): a ring of 4 pointers with
// cache-line separated cursors.
class StreamRequestQueue {
public:
    enum {
        kSize = 4,
        kMask = kSize - 1,
    };

    // BSTLocklessQueue::PtrMultiProdCons<...StreamRequest, 4, 0>::Add (PC_PDB_2019)
    void BSTLocklessQueue_PtrMultiProdCons_Add_BSScaleformFileOpener(StreamRequest* apElement);

    StreamRequest* QueueA[kSize];
    uint8_t padQueue[0x80 - kSize * sizeof(StreamRequest*)];
    volatile long uiQueueStart;
    uint8_t pad10004[0x80 - 4];
    volatile long uiQueueFetched;
    uint8_t pad10084[0x80 - 4];
    volatile long uiQueueEnd;
    uint8_t pad10104[0x80 - 4];
    volatile long uiQueueAlloced;
    uint8_t pad10184[0x80 - 4];
};

void StreamRequestQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSScaleformFileOpener(StreamRequest* apElement)
{
    // Reserve a slot; wait while the ring is full.
    unsigned int alloced = uiQueueAlloced;
    for (;;) {
        unsigned int next = alloced + 1;
        if (((uiQueueFetched ^ next) & kMask) == 0) {
            Sleep(0);
            alloced = uiQueueAlloced;
            continue;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueAlloced, next, alloced)) == alloced) {
            break;
        }
        alloced = uiQueueAlloced;
    }
    QueueA[alloced & kMask] = apElement;

    // Publish every filled slot from the current end on.
    unsigned int end = uiQueueEnd;
    while (QueueA[end & kMask]) {
        if (static_cast<unsigned int>(uiQueueEnd) == static_cast<unsigned int>(uiQueueAlloced)) {
            break;
        }
        if (static_cast<unsigned int>(_InterlockedCompareExchange(&uiQueueEnd, end + 1, end)) != end) {
            break;
        }
        end = uiQueueEnd;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSScaleformFileOpener

// @f4 0x1421174f0
namespace ns_BSTObjectArena_Begin_BSScaleformFileOpener {
struct ScaleformFileData;
struct ScaleformDBTraits;
struct ScaleformEntryDB;
struct BSTObjectArenaScrapAlloc;

namespace BSResource {

template <typename T>
struct EntryDB;

template <typename Traits, typename DB>
struct EntryDBTraits {
    struct CArgs;
};

template <typename T, typename Args>
struct Entry;

}

namespace ScaleformFile {

struct DBTraits;

}

struct ScaleformArenaIterator {
    ScaleformArenaIterator(uint8_t* position, void* owner) : position(position), owner(owner) {}
    ScaleformArenaIterator(const ScaleformArenaIterator& other) : position(other.position), owner(other.owner) {}

    uint8_t* position;
    void* owner;
};

struct ScaleformArena {
    ScaleformArenaIterator Begin() const;

    uint8_t pad00[0x8];
    void* owner;
    uint8_t pad10[0x8];
    void* firstBlock;
    uint8_t pad20[0x8];
    uint8_t* head;
    uint8_t* tail;

    uint8_t* GetStart() const
    {
        uint8_t* position = head;
        if (firstBlock) {
            uint8_t** link = reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(firstBlock) + 0x400);
            if (position >= reinterpret_cast<uint8_t*>(link) && *link)
                position = *link;
        }
        return position;
    }
};

// src: PC_PDB_2019 0x1421174f0
ScaleformArenaIterator ScaleformArena::Begin() const
{
    return tail == head ? ScaleformArenaIterator(GetStart(), 0)
                        : ScaleformArenaIterator(owner ? tail : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BSScaleformFileOpener

// @f4 0x142117560
namespace ns_Scaleform_MemoryFile_BytesAvailable {
namespace Scaleform {

class String {
public:
    char* ptr;
};

class MemoryFile {
public:
    // src: PC_PDB_2019 0x142117560
    virtual int BytesAvailable();

    int unk08;
    String FilePath;
    const unsigned char* FileData;
    int FileSize;
    int FileIndex;
    bool Valid;
};

int MemoryFile::BytesAvailable() {
    return FileSize - FileIndex;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_MemoryFile_BytesAvailable

// @f4 0x142117570
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSScaleformFileOpener {
// src: PC_PDB_2019 0x142117570

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSResource
{
    class Stream;
}

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace ScaleformFile
{
    struct FileData;

    struct DBTraits
    {
        struct ArgsType
        {
            char* RealPath;
        };

        static void Create(
            BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
            char const* apNameText,
            ArgsType const& arUserArgs,
            FileData*& apData);
    };
}

struct BSIntToType0 {};

struct ScaleformEntry
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    ScaleformFile::FileData* pData;
};

struct EntryDBBaseStandIn
{
    void BSResource_EntryDBBase_CallFactoryCreate_BSScaleformFileOpener(
        BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
        char const* apNameText,
        ScaleformFile::DBTraits::ArgsType const& arUserArgs,
        ScaleformEntry* apEntry,
        BSIntToType0);
};

void EntryDBBaseStandIn::BSResource_EntryDBBase_CallFactoryCreate_BSScaleformFileOpener(
    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>& arspCurr,
    char const* apNameText,
    ScaleformFile::DBTraits::ArgsType const& arUserArgs,
    ScaleformEntry* apEntry,
    BSIntToType0)
{
    ScaleformFile::DBTraits::Create(arspCurr, apNameText, arUserArgs, apEntry->pData);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BSScaleformFileOpener

// @f4 0x1421175b0
namespace ns_BSResource_EntryDBBase_CancelEntry_BSScaleformFileOpener {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" int32_t BSResource_EntryDBBaseUtil_TryFailEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BSScaleformFileOpener(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BSScaleformFileOpener(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + 1U;
        Buckets[s & 1U].Push(apEntry);
    }
};

struct EntryDBBase {
    uint64_t aHeader[272];
    BucketQueue Queue;

    void CancelEntry(EntryNode* apEntry);
};

// src: PC_PDB_2019 0x1421175b0
void EntryDBBase::CancelEntry(EntryNode* apEntry) {
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) == 1) {
        Queue.Push(apEntry);
    }
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BSScaleformFileOpener

// @f4 0x142117600
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BSScaleformFileOpener(void*);

void BSResource_EntryDB_ScaleformFile_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BSScaleformFileOpener(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_CancelLoads

// @f4 0x142117610
namespace ns_Scaleform_MemoryFile_ChangeSize {
namespace Scaleform {
class MemoryFile { public: unsigned __int64 baseFile[3]; int size; virtual bool ChangeSize(int newSize); };
// src: PC_PDB_2019 0x142117610
bool MemoryFile::ChangeSize(int newSize) { size = newSize; return true; }
}
}   // namespace ns_Scaleform_MemoryFile_ChangeSize

// @f4 0x142117620
namespace ns_BSTObjectArena_Clear_BSScaleformFileOpener {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* alloc, void* page);

struct Item {
    uint32_t data[2];
};

struct Page {
    Item items[128];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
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

// Clears all active arena entries and either returns pages to free list or frees them.
// src: PC_PDB_2019 0x142117620
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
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
}   // namespace ns_BSTObjectArena_Clear_BSScaleformFileOpener

// @f4 0x1421177a0
namespace ns_BSResource_REntryCache_Clear_BSScaleformFileOpener {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_BSScaleformFileOpener(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BSScaleformFileOpener

// @f4 0x142117860
namespace ns_BSTObjectArena_ClearFront_BSScaleformFileOpener {
// BSTObjectArena_ClearFront_BSScaleformFileOpener: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BSScaleformFileOpener(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BSScaleformFileOpener(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSScaleformFileOpener

// @f4 0x1421178f0
namespace ns_Scaleform_MemoryFile_Close {
namespace Scaleform {

class MemoryFile {
public:
    // src: PC_PDB_2019 0x1421178f0
    virtual bool Close();

private:
    // Scaleform::File base (16 bytes; vtable pointer supplied by the compiler)
    int   unk08;
    int   unk0C;

    // Scaleform::MemoryFile fields
    void* FilePath_10;
    const unsigned char* FileData_18;
    int   FileSize_20;
    int   FileIndex_24;
    bool  Valid_28;
};

bool MemoryFile::Close()
{
    Valid_28 = false;
    return false;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_MemoryFile_Close

// @f4 0x142117900
namespace ns_BSTLocklessQueue_ObjQueueBase_Consume {
struct Object;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

void BSTLocklessQueue_PtrMultiProdCons_Next_BSScaleformFileOpener(void*);

void BSTLocklessQueue_ObjQueueBase_Consume(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Next_BSScaleformFileOpener(&apArg1->m80);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Consume

// @f4 0x142117a70
namespace ns_Scaleform_MemoryFile_CopyFromStream {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int Scaleform_MemoryFile_CopyFromStream();
};

int BGSActionData::Scaleform_MemoryFile_CopyFromStream() {
    return 0;
}
}   // namespace ns_Scaleform_MemoryFile_CopyFromStream

// @f4 0x142117a80
namespace ns_BSTSingletonSDMOpStaticBuffer_Create_void {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_223[];
void BSResource_EntryDB_ScaleformFile_DBTraits_ctor(void*);

void BSTSingletonSDMOpStaticBuffer_Create_void()
{
    BSResource_EntryDB_ScaleformFile_DBTraits_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_223);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_Create_void

// @f4 0x142117a90
namespace ns_BSResource_REntryCache_Create_BSScaleformFileOpener {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

namespace ScaleformFile
{
    struct FileData;
    struct DBTraits;
}

namespace BSResource
{
    struct ID { char data[12]; };
    struct DAP {};

    template <class T>
    class EntryDB {};

    template <class T, class DB>
    struct EntryDBTraits
    {
        struct CArgs {};
    };

    template <class T, class CArgs, class A, int N>
    struct EntryCacheTraits {};

    // base of every cache entry; its constructor is at 0x141b6cfb0
    struct BSResource_EntryBase_ctor_BSResource_ID_
    {
        BSResource_EntryBase_ctor_BSResource_ID_(const ID& id) throw();
        char data[0x18];
    };

    template <class T, class CArgs>
    class Entry : public BSResource_EntryBase_ctor_BSResource_ID_
    {
    public:
        Entry(const ID& id) throw() : BSResource_EntryBase_ctor_BSResource_ID_(id), pData(0), pExtra(0), uiState(0) {}

        static void* operator new(size_t size) throw()
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
        }

        void* pData;
        void* pExtra;
        uint32_t uiState;
    };

    template <class Traits>
    class REntryCache;

    template <class T, class CArgs, class A, int N>
    class REntryCache<EntryCacheTraits<T, CArgs, A, N> >
    {
    public:
        Entry<T, CArgs>* Create(const ID& arID);
    };

    typedef EntryDBTraits<ScaleformFile::DBTraits, EntryDB<ScaleformFile::DBTraits> >::CArgs FileCArgs;
    typedef Entry<ScaleformFile::FileData*, FileCArgs> FileEntry;
    typedef REntryCache<EntryCacheTraits<ScaleformFile::FileData*, FileCArgs, DAP, 64> > FileCache;

    // src: PC_PDB_2019 0x142117a90
    template <>
    FileEntry* FileCache::Create(const ID& arID)
    {
        return new FileEntry(arID);
    }
}
}   // namespace ns_BSResource_REntryCache_Create_BSScaleformFileOpener

// @f4 0x142117c60
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_Demand {
// src: PC_PDB_2019 0x142117c60

namespace ScaleformFile
{
    struct FileData;

    class DBTraits
    {
    public:
        struct ArgsType
        {
            void* RealPath;   // BSFixedString
        };
    };
}

namespace BSResource
{
    enum ErrorCode
    {
        ERROR_NONE = 0
    };
}

struct EntryDBBase
{
    char data[1];
};

extern BSResource::ErrorCode BSResource_EntryDBBase_Demand_BSScaleformFileOpener(EntryDBBase* self,
                                           const char* apName,
                                           const void* arNameID,
                                           void* arResult,
                                           bool abCreateIfNotExist,
                                           const ScaleformFile::DBTraits::ArgsType& aArgs);

namespace BSResource
{
    struct ID
    {
        unsigned char pad00[8];
        unsigned int uiDir;
    };

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs
        {
            char data[1];
        };
    };

    template <class Item, class CArgs>
    struct Entry;

    template <class EntryType, class DB>
    class RHandleType;

    template <class Traits>
    class EntryDB
    {
    public:
        ErrorCode Demand(const ID& arNameID,
                         RHandleType<Entry<ScaleformFile::FileData*,
                                           typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>,
                                     EntryDB<Traits> >& arResult,
                         bool abCreateIfNotExist,
                         const typename Traits::ArgsType& aArgs);

        char pad00[0x100];
        EntryDBBase base;   // 0x100
    };

    template <class Traits>
    ErrorCode EntryDB<Traits>::Demand(const ID& arNameID,
                                      RHandleType<Entry<ScaleformFile::FileData*,
                                                        typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>,
                                                  EntryDB<Traits> >& arResult,
                                      bool abCreateIfNotExist,
                                      const typename Traits::ArgsType& aArgs)
    {
        return BSResource_EntryDBBase_Demand_BSScaleformFileOpener(&base, 0, &arNameID, &arResult, abCreateIfNotExist, aArgs);
    }

    template class EntryDB<ScaleformFile::DBTraits>;
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_Demand

// @f4 0x142117c90
namespace ns_BSResource_EntryDBBase_Demand_BSScaleformFileOpener {
// src: PC_PDB_2019 0x142117c90
// BSResource::EntryDBBase<...>::Demand for ScaleformFile DB entries.

namespace ScaleformFile {
    struct FileData;
    struct DBTraits {
        struct ArgsType { void* RealPath; };
    };
}

namespace BSResource {
    struct ID { unsigned char data[12]; };
    enum ErrorCode { kError_None = 0, kError_Missing = 1 };
    template<class T> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
    template<class Data, class Args> class Entry { public: Data* data; };
    template<class E, class DB> class RHandleType { public: E* handle; };
    struct REntryCache {};
}

typedef BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > SFDBTraits;
typedef BSResource::Entry<ScaleformFile::FileData*, SFDBTraits::CArgs> SFEntry;
typedef BSResource::RHandleType<SFEntry, BSResource::EntryDB<ScaleformFile::DBTraits> > SFHandle;

struct Cursor;
struct Reader { Cursor* cursor; };
struct OnCreate { Reader* reader; };

extern "C" {
    void BSResource_SDirectory2_HandlePolicy_ReleaseReader(Cursor* cursor);
    void BSResource_SDirectory2_GetReader(Reader* result);
    bool BSResource_SDirectory2_Exists(Cursor& cursor, const BSResource::ID& id);
    SFEntry* BSResource_REntryCache_Acquire_BSScaleformFileOpener(BSResource::REntryCache* cache, const BSResource::ID& id, void (*functor)(const SFEntry&));
    SFEntry* BSResource_REntryCache_AcquireIfExist_BSScaleformFileOpener(BSResource::REntryCache* cache, const BSResource::ID& id);
    SFEntry* BSResource_REntryCache_Acquire_BSResource_ID_lambda_7706abfa(BSResource::REntryCache* cache, const BSResource::ID& id, OnCreate* lambda);
    void BSResource_RHandleType_operator_assign_BSScaleformFileOpener(void* handle, SFEntry* entry);
    BSResource::ErrorCode BSResource_EntryDBBase_DemandEntry_BSScaleformFileOpener(void* self, const char* name, SFEntry* entry, void* handle, const ScaleformFile::DBTraits::ArgsType& args, bool create);
    void BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener(const SFEntry& entry);
}

namespace BSResource {

template<class Traits>
struct EntryDBBase {
    char reserved[0x80];
    REntryCache ECache;

private:
    ErrorCode Demand(char const* apNameText, ID const& arNameID, SFHandle& arResult,
                     bool abCreateIfNotExist, ScaleformFile::DBTraits::ArgsType const& arUserArgs);
};

template<class Traits>
ErrorCode EntryDBBase<Traits>::Demand(char const* apNameText, ID const& arNameID, SFHandle& arResult,
                                       bool abCreateIfNotExist, ScaleformFile::DBTraits::ArgsType const& arUserArgs)
{
    SFEntry* entry;
    if (abCreateIfNotExist) {
        entry = BSResource_REntryCache_Acquire_BSScaleformFileOpener(&ECache, arNameID, BSResource_REntryCache_NoOpFunctor_BSScaleformFileOpener);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist_BSScaleformFileOpener(&ECache, arNameID);
        if (!entry) {
            Reader reader;
            BSResource_SDirectory2_GetReader(&reader);
            if (BSResource_SDirectory2_Exists(*reader.cursor, arNameID)) {
                OnCreate onCreate = { &reader };
                entry = BSResource_REntryCache_Acquire_BSResource_ID_lambda_7706abfa(&ECache, arNameID, &onCreate);
            }
            BSResource_SDirectory2_HandlePolicy_ReleaseReader(reader.cursor);
        }
    }
    if (!entry) return kError_Missing;
    if (arResult.handle == entry)
        BSResource_RHandleType_operator_assign_BSScaleformFileOpener(&arResult, nullptr);
    return BSResource_EntryDBBase_DemandEntry_BSScaleformFileOpener(this, apNameText, entry, &arResult, arUserArgs, abCreateIfNotExist);
}

} // namespace BSResource

template struct BSResource::EntryDBBase<SFDBTraits>;
}   // namespace ns_BSResource_EntryDBBase_Demand_BSScaleformFileOpener

// @f4 0x142117da0
namespace ns_BSResource_EntryDBBase_Demand_BSScaleformFileOpener_2 {
namespace BSResource {
enum ErrorCode { RC_OK };
struct ID { uint32_t file, ext, dir; };
template <class T, class CA> class Entry {};
template <class T, class DB> class RHandleType {};
template <class Traits> class EntryDB {};
template <class Traits, class DB> struct EntryDBTraits { struct CArgs {}; };
}
namespace ScaleformFile {
struct FileData;
struct DBTraits { struct ArgsType {}; };
}
namespace BSResource {
template <class T>
class EntryDBBase {
public:
    ErrorCode Demand(const ID& arID, RHandleType<Entry<ScaleformFile::FileData*, typename T::CArgs>, EntryDB<ScaleformFile::DBTraits> >& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs);
private:
    ErrorCode Demand(const char* apName, const ID& arID, RHandleType<Entry<ScaleformFile::FileData*, typename T::CArgs>, EntryDB<ScaleformFile::DBTraits> >& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs);
};
}
typedef BSResource::EntryDBTraits<ScaleformFile::DBTraits, BSResource::EntryDB<ScaleformFile::DBTraits> > SFTraits;
typedef BSResource::RHandleType<BSResource::Entry<ScaleformFile::FileData*, SFTraits::CArgs>, BSResource::EntryDB<ScaleformFile::DBTraits> > SFHandle;

// src: PC_PDB_2019 0x142117da0
template <>
BSResource::ErrorCode BSResource::EntryDBBase<SFTraits>::Demand(const ID& arID, SFHandle& arHandle, bool abBlocking, const ScaleformFile::DBTraits::ArgsType& arArgs) {
    return Demand(static_cast<const char*>(0), arID, arHandle, abBlocking, arArgs);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BSScaleformFileOpener_2

// @f4 0x142117dd0
namespace ns_BSResource_EntryDBBase_DemandEntry_BSScaleformFileOpener {
// Handle string used as a local; its constructor and destructor are engine functions.
struct BSFixedString {
    uint64_t handle;
};

// Reference-counted object (count word at +0xc, release through slot 0).
struct RefCountedObject {
    virtual ~RefCountedObject();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void slot_4();
    virtual void slot_5();
    virtual void slot_6();
    virtual void slot_7();
    virtual void slot_8();
    virtual void slot_9();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual bool Matches(BSFixedString* name);

    uint32_t field_08;
    uint32_t refCount;
};

struct Context {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
};

int BSResource_EntryDBBaseUtil_DemandEntryAction(void* first, const char* name, Context* second, RefCountedObject** found, int* state, uint8_t flag);
int BSResource_RHandleType_operator_assign_BSScaleformFileOpener(void* owner, Context* second);
void BSFixedString_ctor_void(BSFixedString* text);
void BSFixedString_dtor(BSFixedString* text);
const char* BSFixedString_QString(BSFixedString* text);
void ScaleformFile_DBTraits_Create(RefCountedObject** slot, const char* name, void* extra, void* target);
void BSResource_EntryDBBaseUtil_PostDemandEntryAction(Context* object);

int BSResource_EntryDBBase_DemandEntry_BSFaceGenDB_2(void* first, const char* name, Context* second, void* owner, void* extra, uint8_t flag)
{
    RefCountedObject* found = nullptr;
    int state = 0;
    int result = BSResource_EntryDBBaseUtil_DemandEntryAction(first, name, second, &found, &state, flag);
    BSResource_RHandleType_operator_assign_BSScaleformFileOpener(owner, second);
    if (state == 1) {
        BSFixedString text;
        BSFixedString_ctor_void(&text);
        if (name == nullptr || *name == 0) {
            if (found->Matches(&text)) {
                name = BSFixedString_QString(&text);
            }
        }
        ScaleformFile_DBTraits_Create(&found, name, extra, &second->field_20);
        BSResource_EntryDBBaseUtil_PostDemandEntryAction(second);
        BSFixedString_dtor(&text);
    }
    RefCountedObject* owned = found;
    if (owned) {
        uint32_t current = owned->refCount;
        uint32_t seen;
        uint32_t desired;
        do {
            seen = current;
            desired = seen - 0x1000;
            current = static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&owned->refCount), desired, seen));
        } while (current != seen);
        if ((desired & 0xfffff000) == 0) {
            delete owned;
        }
    }
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DemandEntry_BSScaleformFileOpener

// @f4 0x142117ee0
namespace ns_BSResource_REntryCache_Destroy_BSScaleformFileOpener {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BSScaleformFileOpener(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BSScaleformFileOpener

// @f4 0x142117f30
namespace ns_ScaleformFile_DBTraits_Destroy {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);
extern void BSFixedString_dtor(uint64_t);
extern uint64_t ScaleformFile_FileData_QEmptyFileData(void);

void ScaleformFile_DBTraits_Destroy(int64_t *argument1)
{
  int64_t value1;
  int64_t value2;

  value1 = *argument1;
  *argument1 = 0;
  value2 = ScaleformFile_FileData_QEmptyFileData();
  if (value1 == value2) {
    return;
  }
  if (value1 != 0) {
    BSFixedString_dtor((uint64_t)(value1 + 8));
  }
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value1), (uint64_t)(0));
  return;
}
}   // namespace ns_ScaleformFile_DBTraits_Destroy

// @f4 0x142117fa0
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoLoadIfSameOrBetter {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_PopIfSameOrBetter_BSScaleformFileOpener(void*, void*, unsigned char);

void BSResource_EntryDB_ScaleformFile_DBTraits_DoLoadIfSameOrBetter(Object* apArg1, void* apArg2)
{
    BSResource_EntryDBBase_PopIfSameOrBetter_BSScaleformFileOpener(&apArg1->m100, apArg2, 1);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoLoadIfSameOrBetter

// @f4 0x142117fb0
namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoMergeLoadsFromTo {
struct Object;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
};

void BSResource_Streamer_Reschedule_BSScaleformFileOpener(void*);

void BSResource_EntryDB_ScaleformFile_DBTraits_DoMergeLoadsFromTo(Object* apArg1)
{
    BSResource_Streamer_Reschedule_BSScaleformFileOpener(&apArg1->m200);
}
}   // namespace ns_BSResource_EntryDB_ScaleformFile_DBTraits_DoMergeLoadsFromTo
