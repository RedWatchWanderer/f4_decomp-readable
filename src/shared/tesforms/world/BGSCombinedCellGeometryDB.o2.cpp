// Functions of shared/tesforms/world/BGSCombinedCellGeometryDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include <new>
#include <emmintrin.h>
#include <stdint.h>
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/RefCounted.h"
#include "shared/ScatterEntry.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTSingletonImplicit.h"
#include "Setting.h"
#include "types/BSGeometry.h"
#include "types/BSFadeNode.h"
#include "types/TESObjectCELL.h"
#include "TESForm.h"
#include "types/BSThread.h"
#include "shared/IOTask.h"
#include "enums/BSVisit.h"
#include "shared/BSSemaphore.h"
#include "types/BSSafeSleep.h"
#include "types/BSSemaphoreBase.h"
#include "layout/BGSCombinedCellGeometryDB_CDXInfoKey.h"
#include "layout/NiPointer_BSFadeNode.h"
#include "layout/NiPointer_NiNode.h"

// @f4 0x140370730  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiNode_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_NiPointer_NiNode_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_NiPointer_NiNode(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiPointer_NiNode_BSTScatterTableHeapAllocator

// @f4 0x140370880  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSFadeNode(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSFadeNode(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator

// @f4 0x140370a10  bscore/bstbtree.h:291
struct TreeNode {
    uint64_t Entries[6];
    TreeNode* pNodes[7];
    uint32_t uiUsedEntries;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* pNode;
    TreeSplit() : pNode(0) {}
};

struct TreePosition {
    uint8_t* rHandler;
    uint32_t uiUniqueKey;
    TreePosition(uint8_t* where) : rHandler(where), uiUniqueKey(1) {}
};

struct Tree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_TESBoundObject_PreviousValueInvokedDetect(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    TreeNode* pRoot;
    TreeNode* pAvailNodes;

    TreeNode* AllocNode() {
        TreeNode* node = pAvailNodes;
        if (node) {
            pAvailNodes = node->pNodes[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            uiAllocatedSize += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_TESBoundObject_BSTScrapSet(Tree* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->pRoot == 0) {
        TreeNode* first = tree->AllocNode();
        first->uiUsedEntries = 0;
        tree->pRoot = first;
        first->pNodes[0] = 0;
    }
    TreeNode* oldRoot = tree->pRoot;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_TESBoundObject_PreviousValueInvokedDetect(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->uiUsedEntries = 1;
        newRoot->pNodes[0] = oldRoot;
        newRoot->Entries[0] = split.key;
        newRoot->pNodes[1] = split.pNode;
        tree->pRoot = newRoot;
    }
    tree->uiActiveEntry += position.uiUniqueKey;
    return inserted;
}

// @f4 0x140370b30  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiPointer_NiNode_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_NiPointer_NiNode(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_NiPointer_NiNode_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_NiPointer_NiNode_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_NiPointer_NiNode(map);
    }
}

// @f4 0x140370bc0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSFadeNode(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSGeometry_NiPointer_BSFadeNode_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSFadeNode(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSGeometry_NiPointer_BSFadeNode_BSTScatterTableHeapAllocator

// @f4 0x140370f30  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_TESBoundObject {
struct Entry;
struct EntryMetadata;

struct EntrySlots
{
    Entry* entries[7];
    EntryMetadata* metadata[7];
};

void BSTBTreePolicy_ShiftRight_TESBoundObject(EntrySlots* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    const uint32_t count = auiEnd - auiStart;
    if (count)
    {
        const size_t bytes = static_cast<size_t>(count) * sizeof(apNode->entries[0]);
        Entry** entries = apNode->entries + auiStart;
        memmove_s(entries + 1, bytes, entries, bytes);
        const size_t firstSlot = auiStart;
        memmove_s(&apNode->metadata[firstSlot + 1], bytes, &apNode->metadata[firstSlot], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_TESBoundObject

// @f4 0x140370fd0  bssystem/BSTBTreeFile.h:269
namespace ns_BSBTreeFile_PageBasics_ShiftRight {
namespace BGSCombinedCellGeometryDB {
struct CDXInfoKey {
    uint8_t data[16];
};
}

namespace BSBTreeFile {

template <class Key, unsigned int Capacity>
struct PageBasics {
    struct InteriorNode {
        BGSCombinedCellGeometryDB::CDXInfoKey KeyA[170];
        uint8_t pad0AA0[8];
        uint64_t uiPageIndexA[171];
    };

    static void ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class Key, unsigned int Capacity>
// src: PC_PDB_2019 0x140370fd0
void PageBasics<Key, Capacity>::ShiftRight(InteriorNode* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count) {
        unsigned int keyBytes = count << 4;
        unsigned int uishiftPageIndexSize = count << 3;
        memmove_s(apNode->KeyA + auiStart + 1, keyBytes, apNode->KeyA + auiStart, keyBytes);
        memmove_s(apNode->uiPageIndexA + auiStart + 1, uishiftPageIndexSize, apNode->uiPageIndexA + auiStart, uishiftPageIndexSize);
    }
}

template struct PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>;

}
}   // namespace ns_BSBTreeFile_PageBasics_ShiftRight

// @f4 0x140371070  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1822
struct Thread;

struct Thread
{
	char pad00[0x50];
	unsigned __int64 pData;
    void Start(unsigned __int64 auiArg1);
};

void BSThread_Initialize(Thread*, unsigned int, void*);
void BSThread_SetThreadPriority(Thread*, unsigned int);

void Thread::Start(unsigned __int64 auiArg1)
{
	pData = auiArg1;
	BSThread_Initialize(this, BSThread::SS_64K, "UnpackTrishapeThread");
	BSThread_SetThreadPriority(this, 0);
}

// @f4 0x1403710a0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1091
namespace ns_BGSCombinedCellGeometryDB_LoadTask_StoreClone {
// src: PC_PDB_2019 0x1403710a0 (BGSCombinedCellGeometryDB::LoadTask::StoreClone,
// Shared/TESForms/World/BGSCombinedCellGeometryDB.cpp): under the clone-map lock, maps a geometry to its clone,
// growing the table until the insert succeeds.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock: one lock word; spins with Sleep(0), then Sleep(1) after 10000 tries)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed) throw();
}




// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    static unsigned int GetHash(const Key& aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey, 0);
        return uiHash;
    }
};



// src: PC_PDB_2019 (BSTScatterTableTraits)
template <class Key, class T, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef T mapped_type;
    typedef HashPolicy hash_policy;
    typedef BSTScatterTableEntry<Key, T, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel;

namespace BGSCombinedCellGeometryDB
{
    class LoadTask;
}

// src: PC_PDB_2019 (BSTScatterTableBase, reduced)
template <class Traits>
class BSTScatterTableBase
{
    friend class BSTScatterTableKernel<Traits>;

    friend class BGSCombinedCellGeometryDB::LoadTask;

public:
    char unk00[0x20];
    typename Traits::entry_type* pTable;   // 20

private:
    void Rehash() throw();
};

// src: PC_PDB_2019 (BSTScatterTableKernel, reduced)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class Functor>
    bool SetAt(typename Traits::entry_type* apTable, unsigned int auiHash, const key_type& aKey,
               const mapped_type& aValue, Functor& aFunctor) throw();

};

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSGeometry*, NiPointer<BSFadeNode>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSGeometry*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSGeometry*, NiPointer<BSFadeNode>, BSTScatterTableDefaultKVStorage> >,
    8> > CloneTable;

// src: PC_PDB_2019 (BSTHashMap<BSGeometry*, NiPointer<BSFadeNode>, BSTDefaultScatterTable>, reduced)
struct CloneHashMap
{
    unsigned __int64 uiHeader;  // 00
    CloneTable kTable;          // 08
};

namespace BGSCombinedCellGeometryDB
{
    // src: PC_PDB_2019 (BGSCombinedCellGeometryDB::LoadTask, reduced)
    class LoadTask
    {
    public:
        void StoreClone(BSGeometry* apGeom, const NiPointer<BSFadeNode>& arspClone);

        char unk00[0xd0];
        CloneHashMap CloneMap;                  // d0
        char unk100[0x128 - 0x100];
        BSNonReentrantSpinLock CloneMapLock;    // 128
    };

    void LoadTask::StoreClone(BSGeometry* apGeom, const NiPointer<BSFadeNode>& arspClone)
    {
        BSNonReentrantSpinLock* pLock = &CloneMapLock;
        pLock->Lock();
        CloneTable& table = CloneMap.kTable;
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<BSGeometry*>::GetHash(apGeom);
        CloneTable::NoOpPreviousValueFunctor functor;
        while (!table.SetAt(table.pTable, uiHash, apGeom, arspClone, functor))
            table.Rehash();
        if (pLock)
            pLock->Unlock();
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_LoadTask_StoreClone

// @f4 0x140371340  bscore/BSSemaphore.h:66
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject imp_WaitForSingleObject;
}

bool BSSemaphore_Test(BSSemaphore* self)
{
    void* handle = self->hSemaphore;
    uint32_t result = imp_WaitForSingleObject(handle, 0);

    return (result == 0x102);
}

// @f4 0x140371360  bscore/win32/bssemaphore_win32.inl:61
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject imp_WaitForSingleObject;
}

bool BSSemaphoreBase_Test(BSSemaphoreBase* self)
{
    void* handle = self->hSemaphore;
    uint32_t result = imp_WaitForSingleObject(handle, 0);

    return (result == 0x102);
}

// @f4 0x140371600  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_Data {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

// One value the acquisition protocol stages in the home area before the
// compare-exchange.  src: reasoned name
struct SpinWaitValue {
    volatile long value;
};

// The spin lock this acquisition routine belongs to.  src: reasoned name
// (BSSpinLock's fields are not declared in the shared header for a member
// function, so the lock word is modelled here)
struct BSResource_REntryCache {
    volatile long Ctrl;

    bool TryLock(BSSafeSleep* spins);
};

// Tries to take the lock by swapping 1 for the busy bit, and backs off with a
// yielding or sleeping wait when the lock is already held.  src: reasoned name
bool BSResource_REntryCache::TryLock(BSSafeSleep* arSleeper)
{
    SpinWaitValue desired;
    SpinWaitValue expected;
    desired.value = 0x80000000;
    expected.value = 1;

    bool ok = _InterlockedCompareExchange(&Ctrl, desired.value, expected.value) == 1;
    if (!ok) {
        _InterlockedDecrement(&Ctrl);
        if (arSleeper->uiCounter < 10000) {
            arSleeper->uiCounter += 1;
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_Data

// @f4 0x1403716a0  bsresource/bsresourceentrycache.h:156
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_ModelDB {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal {
    volatile long Ctrl;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_BGSCombinedCellGeometryDB(LockVal* lockVal, BSSafeSleep* arSleeper) {
    LockVal desired;
    desired.Ctrl = static_cast<long>(0x80000000u);
    LockVal expected;
    expected.Ctrl = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->Ctrl, desired.Ctrl, expected.Ctrl) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->Ctrl);
        if (arSleeper->uiCounter < 10000) {
            ++(arSleeper->uiCounter);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_ModelDB

// @f4 0x140371740  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1242


class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
};

// The TES singleton.
extern TES* tes;
// Switch for the combined-geometry path; a task has nothing left to do while it is off.
extern bool bUseCombinedObjects_uValue_str;

namespace BSResource
{
    // What a resource handle points at. The top bits of the control word hold the load state.
    struct EntryBase
    {
        enum
        {
            STATE_MASK    = 0x70000000,
            STATE_NONE    = 0x00000000,
            STATE_DROPPED = 0x50000000
        };

        unsigned int QState() const { return uiCtrl & STATE_MASK; }

        unsigned char pad_00[0xc];
        // Q14: the control word is an atomic value in the engine, read through a volatile.
        volatile unsigned int uiCtrl;   // 0x0c
    };

    struct EntryDBBaseUtil
    {
        enum RequestAction
        {
            RA_NONE = 0,
            RA_LOAD = 1
        };

        static RequestAction DemandUserCreateAction(EntryBase* apEntry);
        static void PostDemandEntryAction(EntryBase* apEntry);
    };

    template <class T, class TArgs>
    class Entry : public EntryBase
    {
    public:
        unsigned char pad_10[0x10];
        T             Value;   // 0x20
    };

    template <class TTraits, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class TEntry, class TDB>
    class RHandleType
    {
    public:
        TEntry* pEntry;   // 0x0
    };

    template <class TTraits>
    class EntryDB
    {
    public:
        typedef Entry<typename TTraits::U_Type, typename EntryDBTraits<TTraits, EntryDB<TTraits> >::CArgs> EntryType;

        void Cancel(RHandleType<EntryType, EntryDB<TTraits> >& arHandle);
    };
}

namespace BGSCombinedCellGeometryDB
{
    class Data;

    struct DBTraits
    {
        typedef Data* U_Type;
    };

    typedef BSResource::EntryDB<DBTraits>                                              DB;
    typedef BSResource::Entry<Data*, BSResource::EntryDBTraits<DBTraits, DB>::CArgs>   DataEntry;
    typedef BSResource::RHandleType<DataEntry, DB>                                     Handle;

    // Loads the combined geometry of one cell: waits for its queued tasks, then builds the data.
    class LoadTask
    {
    public:
        virtual ~LoadTask();

    private:
        bool  TryFinish();
        Data* CreateData();

    public:
        // ModelDB::QueuedHandles (0xd0 bytes)
        unsigned char pad_008[0x2c];
        int           eState;           // 0x34
        unsigned char pad_038[0x88];
        int           HandlesA_iSize;       // 0xc0
        unsigned char pad_0c4[0xc];
        // LoadTask
        unsigned char pad_0d0[0x48];
        Handle        hData;            // 0x118
        unsigned char pad_120[0xc];
        unsigned int  QueuedTasks;      // 0x12c
        unsigned int  CompletedTasks;   // 0x130
        unsigned int  CellID;           // 0x134
    };
}

// BSResource::EntryDB<BGSCombinedCellGeometryDB::DBTraits>* pinstanceS
extern BGSCombinedCellGeometryDB::DB* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;

// src: PC_PDB_2019 0x140371740
// Answers whether the task is finished. In state 6 it cancels its entry at once. Otherwise it waits until no
// queued task is outstanding; then it either builds the data for the entry and attaches the combined art to
// the cell if that is loaded, or cancels the entry when the count at 0xc0 is zero.
bool BGSCombinedCellGeometryDB::LoadTask::TryFinish()
{
    bool bResult = false;
    if (eState == 6)
    {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB->Cancel(hData);
        bResult = true;
    }
    else
    {
        bool bActive = true;
        if (hData.pEntry)
        {
            unsigned int uiState = hData.pEntry->QState();
            if (uiState == BSResource::EntryBase::STATE_NONE || uiState == BSResource::EntryBase::STATE_DROPPED)
                bActive = false;
        }
        if (bActive && bUseCombinedObjects_uValue_str)
        {
            if (QueuedTasks == 0)
            {
                if (HandlesA_iSize != 0)
                {
                    if (hData.pEntry && BSResource::EntryDBBaseUtil::DemandUserCreateAction(hData.pEntry) == BSResource::EntryDBBaseUtil::RA_LOAD)
                    {
                        hData.pEntry->Value = CreateData();
                        BSResource::EntryDBBaseUtil::PostDemandEntryAction(hData.pEntry);
                    }

                    TESObjectCELL* pcell = reinterpret_cast<TESObjectCELL*>(TESForm::GetFormByNumericID(CellID));
                    if (pcell && tes->IsCellLoaded(pcell, true))
                        pcell->AttachCombinedObjectArt();
                }
                else
                {
                    BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB->Cancel(hData);
                }
                bResult = true;
            }
        }
        else
            bResult = true;
    }
    return bResult;
}

// @f4 0x140371860  bssystem/BSTBTreeFile.h:1837
namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BGSCombinedCellGeometryDB {
extern "C" void* imp_memmove_s;

struct Cls {
    uint8_t unk00[0xffc];
    uint32_t unk_ffc;
};

extern "C" bool BSBTreeFile_PGFSEDL_TryInsertAt_BGSCombinedCellGeometryDB(Cls* apNode, const layout::BGSCombinedCellGeometryDB_CDXInfoKey* arEntry, uint32_t auiPos)
{
    uint32_t ebx = apNode->unk_ffc;
    ebx &= 0x7FFFFFFFU;
    if (ebx < 0xfeU) {
        uint32_t eax = ebx - auiPos;
        if (eax != 0) {
            uint32_t edx = eax << 4;
            uint64_t r8 = static_cast<uint64_t>(auiPos) << 4;
            uint8_t* base = reinterpret_cast<uint8_t*>(apNode) + r8;
            reinterpret_cast<int(*)(void*, size_t, const void*, size_t)>(imp_memmove_s)(base + 0x10, static_cast<size_t>(edx), base, static_cast<size_t>(edx));
        }
        uint8_t* dest = reinterpret_cast<uint8_t*>(apNode) + (static_cast<uint64_t>(auiPos) << 4);
        if (dest != nullptr) {
            *reinterpret_cast<uint64_t*>(dest) = arEntry->HighBits;
            *reinterpret_cast<uint64_t*>(dest + 8) = arEntry->LowBits;
        }
        apNode->unk_ffc = (ebx + 1) | 0x80000000U;
        return true;
    }
    return false;
}
}   // namespace ns_BSBTreeFile_PGFSEDL_TryInsertAt_BGSCombinedCellGeometryDB

// @f4 0x140371900  bssystem/BSTBTreeFile.h:403
namespace ns_BSBTreeFile_PageBasics_TryInsertAt {
struct Key {
    uint64_t HighBits;
    uint64_t LowBits;
    Key(const Key& other) : HighBits(other.HighBits), LowBits(other.LowBits) {}
};

void BSBTreeFile_PageBasics_ShiftRight(void* self, uint32_t index, uint32_t count);

struct Node {
    Key keys[170];
    uint64_t values[171];
    uint32_t extra;
    uint32_t count;

    bool Insert(const Key* key, uint64_t value, uint32_t index);
};

bool Node::Insert(const Key* arKey, uint64_t auiPageIndex, uint32_t auiPos)
{
    uint32_t uiactive = count;
    bool bresult = uiactive < 0xaa;
    if (bresult) {
        BSBTreeFile_PageBasics_ShiftRight(this, auiPos, uiactive);
        new ((void*)&keys[auiPos]) Key(*arKey);
        values[auiPos + 1] = auiPageIndex;
        count = uiactive + 1;
    }
    return bresult;
}
}   // namespace ns_BSBTreeFile_PageBasics_TryInsertAt

// @f4 0x1403719a0  bssystem/BSTBTreeFile.h:470
namespace ns_BSBTreeFile_PageBasics_TryOverflowLeft {
struct CDXInfoKey {
  unsigned __int64 HighBits, LowBits;
  CDXInfoKey(const CDXInfoKey &entry)
      : HighBits(entry.HighBits), LowBits(entry.LowBits) {}
};
struct InteriorPage {
  enum { capacity = 170 };
  CDXInfoKey keys[capacity];
  InteriorPage *children[capacity + 1];
  unsigned pageMetadata, count;
};
void BSBTreeFile_PageBasics_MoveToNode(InteriorPage *, unsigned, InteriorPage *, unsigned,
                   unsigned);
void BSBTreeFile_PageBasics_MoveLeft(InteriorPage *, unsigned, unsigned, unsigned);
bool BSBTreeFile_PageBasics_TryOverflowLeft(InteriorPage *apLeft, InteriorPage *apNode,
                   const CDXInfoKey &arKey, InteriorPage *auiPageIndex, unsigned auiPos,
                   InteriorPage *apParent, unsigned auiParentPos) {
  unsigned uisibused = apLeft->count;
  unsigned capacity = InteriorPage::capacity;
  bool bresult = uisibused < capacity;
  if (bresult) {
    unsigned uikeep = (uisibused + capacity) / 2;
    unsigned uitomove = capacity - uikeep;
    unsigned uitail = uitomove - 1;
    CDXInfoKey *separator = apParent->keys + auiParentPos - 1;
    memcpy_s(apLeft->keys + uisibused, sizeof(CDXInfoKey), separator,
             sizeof(CDXInfoKey));
    apLeft->children[uisibused + 1] = apNode->children[0];
    if (uitail < auiPos) {
      BSBTreeFile_PageBasics_MoveToNode(apLeft, uisibused + 1, apNode, 0, uitail);
      memcpy_s(separator, sizeof(CDXInfoKey), apNode->keys + uitail,
               sizeof(CDXInfoKey));
      apNode->children[0] = apNode->children[uitail + 1];
      size_t dest = auiPos - uitomove;
      BSBTreeFile_PageBasics_MoveLeft(apNode, 0, uitomove, static_cast<unsigned>(dest));
      new (apNode->keys + dest) CDXInfoKey(arKey);
      apNode->children[static_cast<unsigned>(dest) + 1] = auiPageIndex;
      BSBTreeFile_PageBasics_MoveLeft(apNode, static_cast<unsigned>(dest) + 1, auiPos,
                    capacity - auiPos);
      apNode->count = uikeep + 1;
      apLeft->count = uisibused + uitomove;
    } else if (uitail == auiPos) {
      new (separator) CDXInfoKey(arKey);
      apNode->children[0] = auiPageIndex;
      BSBTreeFile_PageBasics_MoveToNode(apLeft, uisibused + 1, apNode, 0, uitail);
      BSBTreeFile_PageBasics_MoveLeft(apNode, 0, uitail, capacity - uitail);
      apNode->count = uikeep + 1;
      apLeft->count = uisibused + uitomove;
    } else {
      memcpy_s(separator, sizeof(CDXInfoKey), apNode->keys + uitail,
               sizeof(CDXInfoKey));
      apNode->children[0] = apNode->children[uitail + 1];
      unsigned uidest = uisibused + 1;
      BSBTreeFile_PageBasics_MoveToNode(apLeft, uidest, apNode, 0, auiPos);
      uidest += auiPos;
      new (apLeft->keys + uidest) CDXInfoKey(arKey);
      apLeft->children[uidest + 1] = auiPageIndex;
      BSBTreeFile_PageBasics_MoveToNode(apLeft, uidest + 1, apNode, auiPos, uitail - auiPos);
      BSBTreeFile_PageBasics_MoveLeft(apNode, 0, uitomove, uikeep);
      apNode->count = uikeep;
      apLeft->count = uisibused + (uitomove + 1);
    }
  }
  return bresult;
}
}   // namespace ns_BSBTreeFile_PageBasics_TryOverflowLeft

// @f4 0x140371c60  bssystem/BSTBTreeFile.h:551
namespace ns_BSBTreeFile_PageBasics_TryOverflowRight {
extern int (*imp_memcpy_s)(void* dst, size_t dstSize, const void* src, size_t count);

namespace BGSCombinedCellGeometryDB
{
class CDXInfoKey
{
public:
    unsigned __int64 HighBits;
    unsigned __int64 LowBits;

    CDXInfoKey(const CDXInfoKey& arKey) : HighBits(arKey.HighBits), LowBits(arKey.LowBits) {}
    CDXInfoKey& operator=(const CDXInfoKey& arKey)
    {
        imp_memcpy_s(this, sizeof(*this), &arKey, sizeof(arKey));
        return *this;
    }
};
}

namespace BSBTreeFile
{
template <class K, int PageSize>
struct PageBasics
{
    struct InteriorNode
    {
        K KeyA[(PageSize - 8 - 8) / (sizeof(K) + 8)];
        unsigned __int64 uiPageIndexA[(PageSize - 8 - 8) / (sizeof(K) + 8) + 1];
    };

    // Page trailer: the entry count is the last dword of the page.
    static unsigned int& Count(InteriorNode* apNode)
    {
        return *(unsigned int*)((char*)apNode + PageSize - sizeof(unsigned int));
    }

    static void MoveRight(InteriorNode* apNode, unsigned int auiFrom, unsigned int auiTo, unsigned int auiCount);
    static void MoveToNode(InteriorNode* __restrict apDest, unsigned int auiDestPos, InteriorNode* __restrict apSrc, unsigned int auiSourcePos, unsigned int auiCount);
    static void ShiftRight(InteriorNode* apNode, unsigned int auiPos, unsigned int auiEnd);
    static bool TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const K& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos);
};

// src: PC_PDB_2019 0x140371c60
template <>
bool PageBasics<BGSCombinedCellGeometryDB::CDXInfoKey, 4096>::TryOverflowRight(InteriorNode* __restrict apRight, InteriorNode* __restrict apNode, const BGSCombinedCellGeometryDB::CDXInfoKey& arKey, unsigned __int64 auiPageIndex, unsigned int auiPos, InteriorNode* __restrict apParent, unsigned int auiParentPos)
{
    typedef BGSCombinedCellGeometryDB::CDXInfoKey Key;
    const unsigned int uiMaxKeys = 170;
    unsigned int uisibused = Count(apRight);
    bool bresult = uisibused < uiMaxKeys;
    if (bresult)
    {
        unsigned int uikeep = (uisibused + uiMaxKeys) / 2;
        unsigned int uitomove = uiMaxKeys - uikeep;
        unsigned int uitail = uikeep + 1;
        MoveRight(apRight, 0, uitomove, uisibused);
        apRight->uiPageIndexA[uitomove] = apRight->uiPageIndexA[0];

        (apRight->KeyA + uitomove)[-1] = apParent->KeyA[auiParentPos];
        if (auiPos < uitail)
        {
            MoveToNode(apRight, 0, apNode, uitail, uitomove - 1);
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uitail];
            apParent->KeyA[auiParentPos] = apNode->KeyA[uikeep];
            ShiftRight(apNode, auiPos, uikeep);
            new (apNode->KeyA + auiPos) Key(arKey);
            apNode->uiPageIndexA[auiPos + 1] = auiPageIndex;
        }
        else if (uitail == auiPos)
        {
            new (apParent->KeyA + auiParentPos) Key(arKey);
            MoveToNode(apRight, 0, apNode, uitail, uitomove - 1);
            apRight->uiPageIndexA[0] = auiPageIndex;
        }
        else
        {
            unsigned int uicm = auiPos - uitail - 1;
            apParent->KeyA[auiParentPos] = apNode->KeyA[uitail];
            apRight->uiPageIndexA[0] = apNode->uiPageIndexA[uitail + 1];
            MoveToNode(apRight, 0, apNode, uitail + 1, uicm);
            new (apRight->KeyA + uicm) Key(arKey);
            apRight->uiPageIndexA[uicm + 1] = auiPageIndex;
            MoveToNode(apRight, uicm + 1, apNode, auiPos, uiMaxKeys - auiPos);
        }
        Count(apNode) = uikeep + 1;
        Count(apRight) = uitomove + uisibused;
    }
    return bresult;
}
}
}   // namespace ns_BSBTreeFile_PageBasics_TryOverflowRight

// @f4 0x140371ed0  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_TryPop_PreloadTask {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_PreloadTask(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask(void* self, void* item);

struct BSTCommonStaticMessageQueue {
    uint8_t unk00[0xe480];
    void* pLLQueue;
};

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct Item {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct PreloadRequest {
    void* CellKey_HighBits;
    void* CellKey_LowBits;
    void* spLoadTask;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPop_PreloadTask(BSTCommonStaticMessageQueue* self, PreloadRequest* aMessage)
{
    void* rbx;
    void* queue = self->pLLQueue;
    if (queue != nullptr) {
        rbx = BSTLocklessQueue_PtrMultiProdCons_Next_PreloadTask(reinterpret_cast<uint8_t*>(queue) + 0x6000);
    } else {
        rbx = nullptr;
    }
    bool bresult = rbx != nullptr;
    if (bresult) {
        Item* item = reinterpret_cast<Item*>(rbx);
        void* v0 = item->unk00;
        long dec = -1;
        aMessage->CellKey_HighBits = v0;
        aMessage->CellKey_LowBits = item->unk08;
        void* old = (&aMessage->spLoadTask)[0];
        void* nw = item->unk10;
        if (old != nw) {
            if (nw != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted*>(nw)->refCount);
            }
            (&aMessage->spLoadTask)[0] = nw;
            if (old != nullptr) {
                long val = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted*>(old)->refCount, dec) + dec;
                if (val == 0) {
                    void** vtbl = *reinterpret_cast<void***>(old);
                    delete reinterpret_cast<IOTask*>(old);
                }
            }
        }
        void* rc = item->unk10;
        if (rc != nullptr) {
            long val = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rc)->refCount);
            if (val == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                delete reinterpret_cast<IOTask*>(rc);
            }
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask(reinterpret_cast<uint8_t*>(self->pLLQueue) + 0xa200, rbx);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPop_PreloadTask

// @f4 0x140371fa0  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_TryPop_ModelDB {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(void* self);
extern "C" void BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_operator_assign(void* self, void* arg);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(void* self, void* arg);

struct BSTCommonStaticMessageQueue {
    uint8_t unk00[0x60480];
    void* pLLQueue;
};

struct BGSCombinedCellGeometryDB_LoadTask {
    uint8_t unk00[0x30];
    volatile long iRefCount;
};

struct NiNode {
    uint8_t unk00[8];
    volatile long m_uiRefCount;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPop_ModelDB(BSTCommonStaticMessageQueue* self, void* aMessage)
{
    void* rbx;
    void* rcx = self->pLLQueue;
    if (rcx != nullptr) {
        rbx = BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(reinterpret_cast<uint8_t*>(rcx) + 0x20000);
    } else {
        rbx = nullptr;
    }
    bool bresult = rbx != nullptr;
    if (bresult) {
        BGSCombinedCellGeometryDB_ModelDB_DBTraits_StorageType_operator_assign(aMessage, rbx);
        BGSCombinedCellGeometryDB_LoadTask* rc = *reinterpret_cast<BGSCombinedCellGeometryDB_LoadTask**>(reinterpret_cast<uint8_t*>(rbx) + 8);
        if (rc != nullptr) {
            long old = _InterlockedExchangeAdd(&rc->iRefCount, -1);
            long val = old - 1;
            if (val == 0) {
                delete reinterpret_cast<IOTask*>(rc);
            }
        }
        NiNode* rc2 = *reinterpret_cast<NiNode**>(rbx);
        if (rc2 != nullptr) {
            long old2 = _InterlockedDecrement(&rc2->m_uiRefCount);
            if (old2 == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc2);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc2);
            }
        }
        void* rcx2 = self->pLLQueue;
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(reinterpret_cast<uint8_t*>(rcx2) + 0x40200, rbx);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPop_ModelDB

// @f4 0x140372060  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_TryPush_PreloadTask {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_PreloadTask(void* queue);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask(void* self, void* item);

struct BSTCommonStaticMessageQueue {
    uint8_t unk00[0xe480];
    uint8_t* pLLQueue;
};

struct PreloadRequest {
    void* CellKey_HighBits;
    void* CellKey_LowBits;
    void* spLoadTask;
};

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush_PreloadTask(BSTCommonStaticMessageQueue* self, PreloadRequest* aMessage)
{
    void* ptr = BSTLocklessQueue_PtrMultiProdCons_Next_PreloadTask(self->pLLQueue + 0xa200);
    bool bresult = ptr != nullptr;
    if (bresult) {
        void* dst = ptr;
        if (ptr != nullptr) {
            PreloadRequest* d = static_cast<PreloadRequest*>(dst);
            d->CellKey_HighBits = aMessage->CellKey_HighBits;
            d->CellKey_LowBits = aMessage->CellKey_LowBits;
            d->spLoadTask = aMessage->spLoadTask;
            void* ref = aMessage->spLoadTask;
            if (ref != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted*>(ref)->refCount);
            }
            d->spLoadTask = ref;
        } else {
            dst = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_PreloadTask(self->pLLQueue + 0x6000, dst);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPush_PreloadTask

// @f4 0x1403720f0  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_TryPush_ModelDB {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(void* self, void* item);

struct BSTCommonStaticMessageQueue {
    uint8_t unk00[0x60480];
    void* pLLQueue;
};

struct RefCounted2 {
    uint8_t unk00[0x30];
    volatile long refCount;
};

struct StorageType {
    void* spNode;
    void* spOwner;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush_ModelDB(BSTCommonStaticMessageQueue* self, StorageType* aMessage)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(reinterpret_cast<uint8_t*>(self->pLLQueue) + 0x40200);
    void* rdx = rax;
    bool bresult = (rax != nullptr);
    if (bresult) {
        if (rax != nullptr) {
            void* a = aMessage->spNode;
            *reinterpret_cast<void**>(rdx) = a;
            void* b = aMessage->spNode;
            if (b != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted*>(b)->refCount);
            }
            *reinterpret_cast<void**>(rdx) = b;
            void* c = aMessage->spOwner;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) = c;
            void* d = aMessage->spOwner;
            if (d != nullptr) {
                _InterlockedIncrement(&reinterpret_cast<RefCounted2*>(d)->refCount);
            }
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) = d;
        } else {
            rdx = nullptr;
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_BGSCombinedCellGeometryDB_ModelDB_StorageType_16384(reinterpret_cast<uint8_t*>(self->pLLQueue) + 0x20000, rdx);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPush_ModelDB

// @f4 0x1403721c0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:215
namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt {
namespace BSTextureDB {
struct TextureIDs { unsigned int ids[8]; };
}


extern unsigned int BSStaticTriShapeDB_ExtC_uiExt;
extern unsigned int BSMaterialDB_MaterialIDBGSM_uiExt;
extern unsigned int BSMaterialDB_MaterialIDBGEM_uiExt;
extern unsigned int BSModelDB_NifExt_uiExt;
extern unsigned int BSPrecomputedVisibility_BSVisDB_VisID_uiExt;

struct BGSCombinedCellGeometryDB
{
    struct CDXInfoKey
    {
        static unsigned int TypeToExt(unsigned int aType);
        unsigned long long HighBits;
        unsigned long long LowBits;
    };
};

// src: PC_PDB_2019 0x1403721c0
unsigned int BGSCombinedCellGeometryDB::CDXInfoKey::TypeToExt(unsigned int aType)
{
    unsigned int result = 0;
    switch (aType) {
    case 3:
    case 4: result = BSTSingletonImplicit<BSTextureDB::TextureIDs>::QInstance().ids[1]; break;
    case 1: result = BSMaterialDB_MaterialIDBGSM_uiExt; break;
    case 2: result = BSMaterialDB_MaterialIDBGEM_uiExt; break;
    case 5: result = BSModelDB_NifExt_uiExt; break;
    case 0: result = BSStaticTriShapeDB_ExtC_uiExt; break;
    case 7: result = BSPrecomputedVisibility_BSVisDB_VisID_uiExt; break;
    }
    return result;
}
}   // namespace ns_BGSCombinedCellGeometryDB_CDXInfoKey_TypeToExt

// @f4 0x140372270  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:956
extern "C" void BSVisit_TraverseScenegraphGeometries_lambda_1fdfd578(void* self, void** out);

struct BGSCombinedCellGeometryDB_LoadTask_UnpackGeometry_Struct
{
    uint8_t unk000[0x12C];
    long QueuedTasks;
    long CompletedTasks;
};

extern "C" void BGSCombinedCellGeometryDB_LoadTask_UnpackGeometry(BGSCombinedCellGeometryDB_LoadTask_UnpackGeometry_Struct* self, layout::NiPointer_NiNode* ptr)
{
    void* value = ptr->m_pObject;
    BGSCombinedCellGeometryDB_LoadTask_UnpackGeometry_Struct* local = self;
    BSVisit_TraverseScenegraphGeometries_lambda_1fdfd578(value, reinterpret_cast<void**>(&local));
    _mm_mfence();
    _InterlockedIncrement(&self->CompletedTasks);
    _InterlockedDecrement(&self->QueuedTasks);
}

// @f4 0x1403722b0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:936
extern "C" void BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(void* self, void* arg);

struct VTable {
    uint64_t unk_field_1[10];
    void* (__fastcall* func50)(void* self);
};

struct Obj {
    uint64_t unk_field_2[6];
    uint32_t iRefCount;
    uint32_t eState;
};

extern "C" int BGSCombinedCellGeometryDB_LoadTask_UnpackVisit(Obj* self, void* apGeom)
{
    BSVisit::BSVisitControl eresult = BSVisit::Continue;
    if (self->eState != 6) {
        VTable* vtbl = *reinterpret_cast<VTable**>(apGeom);
        void* ptri = vtbl->func50(apGeom);
        if (ptri != nullptr) {
            BGSCombinedCellGeometryDB_LoadTask_ProcessTriShape(self, ptri);
        }
    }
    if (self->eState == 6) {
        eresult = BSVisit::Stop;
    }
    return eresult;
}

// @f4 0x140372320  bsresource/bsresourcestreamer.h:352
namespace ns_BSResource_Streamer_UnscheduleRequest_Data {
struct Object;

struct Object
{
	char pad00[0x710];
	unsigned __int64 pLowest;
};

unsigned __int64 BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(unsigned __int64);
void BSTIntrusiveRBTree_Remove_Data(unsigned __int64);

void BSResource_Streamer_UnscheduleRequest_Data(Object* apThis, unsigned __int64 apReq)
{
	if (apReq == apThis->pLowest)
	{
	unsigned __int64 data = BSTIntrusiveRBTree_StreamRequest_StreamRequestKey_Iterate_LeftRight(apReq);
	apThis->pLowest = data;
	}
	BSTIntrusiveRBTree_Remove_Data(apReq);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_Data

// @f4 0x1403724d0  bsresource/BSResourceEntryDB.h:1377
// Reports that this object has no value to give: zero.
int BSResource_EntryDB_BGSCombinedCellGeometryDB_DBTraits_UserFlush()
{
    return 0;
}

// @f4 0x1403724e0  bsresource/BSResourceEntryDB.h:1377
// Reports that this object has no value to give: zero.
int BSResource_EntryDB_BGSCombinedCellGeometryDB_ModelDB_DBTraits_UserFlush()
{
    return 0;
}

// @f4 0x1403724f0  bscore/BSTArray.inl:276
// Copies a value or zero into the output slot depending on a flag. // src: PDB 1.10.155 name BSTArray::begin.

struct Source {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_unsigned_int_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}

// @f4 0x140372510  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_BSQueuedResourceCollection {
struct BSTArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x28];
    uint32_t iSize;
};

uint64_t* BSTArray_begin_BSQueuedResourceCollection(BSTArray* object, uint64_t* result)
{
    if (object->iSize == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_begin_BSQueuedResourceCollection

// @f4 0x140372540  bscore/BSTObjectArena.h:555
// src: PDB 1.10.155 name BSTObjectArena::begin; description (ours): constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BSTObjectArena_BSTTuple_CDXInfoKey_BSTObjectArenaScrapAlloc_begin(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x300) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x1403725b0  bscore/BSTArray.inl:297
// BSTArray_unsigned_int_BSTArrayHeapAllocator_end: end iterator of an array of 32-bit values; null for an empty array.

struct UIntIterator
{
    explicit UIntIterator(unsigned int* a_position) : position(a_position) {}

    unsigned int* position;
};

struct UIntArray
{
    UIntIterator BSTArray_unsigned_int_BSTArrayHeapAllocator_end() const;

    unsigned int* pBuffer;
    unsigned int iAllocSize;
    unsigned int pad0c;
    unsigned int iSize;
};

UIntIterator UIntArray::BSTArray_unsigned_int_BSTArrayHeapAllocator_end() const
{
    if (iSize == 0) {
        return UIntIterator(0);
    }
    return UIntIterator(pBuffer + iSize);
}

// @f4 0x1403725e0  bscore/BSTArray.inl:308
struct BSTArray_end_BSQueuedResourceCollection_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t pad10;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t pad1c;
    uint32_t pad20;
    uint32_t pad24;
    uint32_t pad28;
    uint32_t pad2c;
    uint32_t pad30;
    uint32_t pad34;
    uint32_t iSize;
};

extern "C" void** BSTArray_end_BSQueuedResourceCollection(BSTArray_end_BSQueuedResourceCollection_Array* self, void** out)
{
    uint32_t size = self->iSize;
    if (size == 0) {
        *out = nullptr;
        return out;
    }
    uint8_t* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(&self->data);
    } else {
        base = reinterpret_cast<uint8_t*>(self->data);
    }
    *out = base + static_cast<uint64_t>(size) * 24;
    return out;
}

// @f4 0x140372620  bscore/BSTObjectArena.h:551
// src: PDB 1.10.155 name BSTObjectArena::end; description (ours): builds the current iterator state, following the next chunk when needed.
uintptr_t* BSTObjectArena_BSTTuple_CDXInfoKey_BSTObjectArenaScrapAlloc_end(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x300) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x300);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}

// @f4 0x140372660  gamebryo/corelibs/nimain/nismartpointer.h:191
// Returns the first field of the object it is given.
void* NiPointer_BSFadeNode_getPtr(const layout::NiPointer_BSFadeNode* object)
{
    return object->m_pObject;
}

// @f4 0x140372670  gamebryo/corelibs/nimain/nismartpointer.h:191
namespace ns_NiPointer_BSTriShape_getPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t m_pObject;
};

// Reads the value through argument 1.
uint64_t NiPointer_BSTriShape_getPtr(Owner* p) { return p->m_pObject; }
}   // namespace ns_NiPointer_BSTriShape_getPtr

// @f4 0x140372680  gamebryo/corelibs/nimain/nismartpointer.h:191
namespace ns_NiPointer_BGSCombinedCellGeometryDB_LoadTask_getPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t m_pObject;
};

// Reads the value through argument 1.
uint64_t NiPointer_BGSCombinedCellGeometryDB_LoadTask_getPtr(Owner* p) { return p->m_pObject; }
}   // namespace ns_NiPointer_BGSCombinedCellGeometryDB_LoadTask_getPtr

// @f4 0x140372690  gamebryo/corelibs/nimain/nismartpointer.h:191
namespace ns_NiPointer_QueuedFile_getPtr {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t m_pObject;
};

// Reads the value through argument 1.
uint64_t NiPointer_QueuedFile_getPtr(Owner* p) { return p->m_pObject; }
}   // namespace ns_NiPointer_QueuedFile_getPtr

// @f4 0x1429ca830  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSCombinedCellGeometryDB[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSCombinedCellGeometryDB()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSCombinedCellGeometryDB, 0);
}

// @f4 0x1429ca840  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:88


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell;   // INISetting "bWarnFinishedCombinationNoCell:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bWarnFinishedCombinationNoCell:General": registers it with the INISettingCollection.
// src: STRING "bWarnFinishedCombinationNoCell:General" (the key of the setting at BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell)
void InitINISetting_bWarnFinishedCombinationNoCell_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell);
}

// @f4 0x1429ca8a0  shared/tesforms/world/BGSCombinedCellGeometryDB.cpp:1683
namespace ns_init_BGSCombinedCellGeometryDB_spPreloadTaskInstance {
void atexit_BGSCombinedCellGeometryDB_spPreloadTaskInstance();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BGSCombinedCellGeometryDB_spPreloadTaskInstance()
{
    atexit_atonexit(atexit_BGSCombinedCellGeometryDB_spPreloadTaskInstance);
}
}   // namespace ns_init_BGSCombinedCellGeometryDB_spPreloadTaskInstance

// @f4 0x142b67e70
namespace ns_atexit_BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bWarnFinishedCombinationNoCell:General".
extern SettingT<INISettingCollection> BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell;

// Exit-time destructor of the INI setting "bWarnFinishedCombinationNoCell:General".  src: STRING "bWarnFinishedCombinationNoCell:General" (the setting's key)
void DestroyINISetting_bWarnFinishedCombinationNoCell_General()
{
    BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell.~SettingT();
}
}   // namespace ns_atexit_BGSCombinedCellGeometryDB_bWarnFinishedCombinationNoCell

// @f4 0x142b67eb0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_instance;
void BSTextureDB_TextureIDs_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BSTextureDB() { BSTextureDB_TextureIDs_dtor(&BSTSingletonImplicit_BSTextureDB_TextureIDs_QInstance_instance); }

// @f4 0x142b67ec0
namespace ns_atexit_BGSCombinedCellGeometryDB_spPreloadTaskInstance {
struct PreloadTask
{
    virtual ~PreloadTask();
    volatile long refs;
};
extern PreloadTask* BGSCombinedCellGeometryDB_spPreloadTaskInstance;

void atexit_BGSCombinedCellGeometryDB_spPreloadTaskInstance()
{
    PreloadTask* object = BGSCombinedCellGeometryDB_spPreloadTaskInstance;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        delete object;
}
}   // namespace ns_atexit_BGSCombinedCellGeometryDB_spPreloadTaskInstance
