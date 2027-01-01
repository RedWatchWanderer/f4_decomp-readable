// Functions of shared/pathfinding/navmeshinfo/NavMeshInfoMap in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "shared/ArrayCount.h"
#include "shared/DispatchView.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/HashTable.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTableEntry.h"
#include "shared/NavMeshInfo.h"
#include "Setting.h"
#include "types/BSNavmeshInfo.h"
#include "BSTArray_inst.h"
#include "types/ScrapHeap.h"
#include "types/PathingCell.h"
#include "types/BSPathingCell.h"
#include "enums/BSContainer.h"
#include "types/TESObjectCELL.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTSmartPointer_BSPathingCell.h"
#include "BSTArray.inl"
#include "BSScrapArray.inl"
#include "TESForm.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x14074da80  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:98
namespace ns_NavMeshInfoMap_dtor {
struct NavMeshInfoMap
{
    char pad0[0x80];
    uint64_t StaleNavmeshInfos_pBuffer; // +0x80
    char pad88[0x8];
    unsigned int StaleNavmeshInfos_iSize; // +0x90
};

extern uint8_t NavMeshInfoMap_vftable_TESForm[];
extern uint8_t NavMeshInfoMap_vftable_BSNavmeshInfoMap[];
extern void TESForm_dtor(uint64_t);
extern void NavMeshInfoMap_Clear(void);
extern void BSTScatterTableBase_dtor_NavMeshInfo(uint64_t);
extern void BSTScatterTableBase_dtor_uint64_BSNavmeshInfo(uint64_t);
extern void PrecomputedNavmeshInfoPathMap_dtor(uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSNavmeshInfoMap_dtor(uint64_t);

void NavMeshInfoMap_dtor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(NavMeshInfoMap_vftable_TESForm);
  self[4] = reinterpret_cast<uint64_t>(NavMeshInfoMap_vftable_BSNavmeshInfoMap);
  NavMeshInfoMap_Clear();
  BSTScatterTableBase_dtor_uint64_BSNavmeshInfo((uint64_t)(self + 0x1a));
  BSTScatterTableBase_dtor_NavMeshInfo((uint64_t)(self + 0x14));
  if (reinterpret_cast<NavMeshInfoMap*>(self)->StaleNavmeshInfos_pBuffer != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(self + 0x10));
    reinterpret_cast<NavMeshInfoMap*>(self)->StaleNavmeshInfos_iSize = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x12));
  BSTArrayHeapAllocator_dtor((uint64_t)(self + 0x10));
  PrecomputedNavmeshInfoPathMap_dtor((uint64_t)(self + 6));
  BSNavmeshInfoMap_dtor((uint64_t)(self + 4));
  TESForm_dtor((uint64_t)(self));
}
}   // namespace ns_NavMeshInfoMap_dtor

// @f4 0x14074df90  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:650
namespace ns_NavMeshInfoMap_SetAltered {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void NavMeshInfo_SetAltered(void* item, int flag);

struct BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr {
    uint64_t key;
    void* Value;
    void* pNext;
};

struct LockGuard {
    explicit LockGuard(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    void Release() { if (lock) lock->UnlockWrite(); }
    BSReadWriteLock* lock;
};

struct NavMeshInfoMap {
    uint8_t pad[0xa4];
    uint32_t InfoMap_uiSize;
    uint8_t pad2[0x18];
    BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* InfoMap_pTable;
    uint8_t pad3[0x30];
    BSReadWriteLock MapLock;
};

void TESForm_SetAltered(NavMeshInfoMap* o, bool b);

inline bool IsEmpty(const BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* cur, const BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* end)
{
    return cur < end && cur->pNext == 0;
}

void NavMeshInfoMap_SetAltered(NavMeshInfoMap* self, bool abVal)
{
    TESForm_SetAltered(self, abVal);
    if (!abVal) {
        LockGuard guard(&self->MapLock);
        BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* it = 0;
        BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* end = 0;
        if (self->InfoMap_pTable) {
            it = self->InfoMap_pTable;
            end = self->InfoMap_pTable + self->InfoMap_uiSize;
            while (IsEmpty(it, end)) ++it;
        }
        void* pinfo;
        for (;;) {
            BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* cur = self->InfoMap_pTable ? self->InfoMap_pTable + self->InfoMap_uiSize : 0;
            if (it == cur) break;
            if (it) pinfo = it->Value;
            do ++it;
            while (IsEmpty(it, end));
            NavMeshInfo_SetAltered(pinfo, 0);
        }
        guard.Release();
    }
}
}   // namespace ns_NavMeshInfoMap_SetAltered

// @f4 0x14074ec50  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:108
namespace ns_NavMeshInfoMap_GetNavMeshInfoFixID {
class TESFile;

class NavMeshInfo : public BSNavmeshInfo {
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}


// Read lock held through a pointer (released only when set).
struct ReadLockScope {
    BSReadWriteLock* lock;
};

class TESFileArray;

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID) = 0;

    void* unk08;
};

class PrecomputedNavmeshInfoPathMap {
public:
    virtual ~PrecomputedNavmeshInfoPathMap();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* InfoToIndexMap_pTerminator;
    void* unk38;
    void* InfoToIndexMap_pTable;
};

struct BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr {
    uint32_t Key;          // 0x00
    NavMeshInfo* Value;    // 0x08
    BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* pNext;    // 0x10
};

struct NavInfoIterator {
    BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* entry;

    NavInfoIterator(BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* found) : entry(found) {}
};

// BSTHashMap<unsigned int, NavMeshInfo*> (scatter table).
struct BSTHashMap_unsigned_int_NavMeshInfo_ptr_BSTDefaultScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;        // 0x0C
    uint32_t uiFree;            // 0x10
    uint32_t uiLastFree;        // 0x14
    BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* pTerminator;   // 0x18
    uint64_t unk20;
    BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* pTable;    // 0x28

    NavInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* found = 0;
        if (pTable) {
            BSTScatterTableEntry_unsigned_int_NavMeshInfo_ptr* entry = &pTable[crc & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return NavInfoIterator(found);
    }
};

// BSTArray<BSNavmeshInfo*>.
struct NavmeshInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*> (scatter table).
struct CKNavmeshInfoHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;   // 0x0C
    uint32_t free;       // 0x10
    uint32_t lastFree;   // 0x14
    void* sentinel;      // 0x18
    uint64_t unk20;
    void* entries;       // 0x28
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap {
public:
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int auiNavMeshID);

    bool bUpdateAll;               // 0x78
    NavmeshInfoArray StaleNavmeshInfos;   // 0x80
    BSTHashMap_unsigned_int_NavMeshInfo_ptr_BSTDefaultScatterTable InfoMap;        // 0x98
    CKNavmeshInfoHashMap CKNavMeshInfoMap;   // 0xC8
    BSReadWriteLock MapLock;       // 0xF8
    bool bInit;                    // 0x100
};

// src: PC_PDB_2019 0x14074ec50
// Looks up the navmesh info for an id from this form's file (the id is fixed up by the file's compile index).
BSNavmeshInfo* NavMeshInfoMap::GetNavMeshInfoFixID(unsigned int auiNavMeshID)
{
    ReadLockScope scope = { &MapLock };
    scope.lock->LockForRead();
    uint32_t iID = auiNavMeshID;
    TESForm::AddCompileIndex(iID, GetFile(-1));
    BSNavmeshInfo* result = 0;
    NavInfoIterator it = InfoMap.Find(iID);
    if (it.entry)
        result = it.entry->Value;
    if (scope.lock)
        scope.lock->UnlockRead();
    return result;
}
}   // namespace ns_NavMeshInfoMap_GetNavMeshInfoFixID

// @f4 0x14074ed20  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:124
namespace ns_NavMeshInfoMap_GetNavmeshInfo {

struct BSReadWriteLock {
    uint32_t threadID;
    uint32_t lockValue;
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

struct NavMeshInfoEntry {
    uint32_t key;
    NavMeshInfo* value;
    NavMeshInfoEntry* next;
};

struct NavMeshInfoIterator {
    NavMeshInfoEntry* entry;
    NavMeshInfoIterator(NavMeshInfoEntry* e) : entry(e) {}
};

struct NavMeshInfoTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    NavMeshInfoEntry* sentinel;
    uint64_t unk18;
    NavMeshInfoEntry* entries;

    NavMeshInfoIterator Find(const uint32_t& key)
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, key, 0);
        NavMeshInfoEntry* found = 0;
        if (entries) {
            NavMeshInfoEntry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return NavMeshInfoIterator(found);
    }
};

struct ReadLockScope {
    BSReadWriteLock* lock;
};

struct NavMeshInfoMap {
    const void* const* vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t AllPaths_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t InfoToIndexMap_pTerminator;
    uint64_t unk68;
    uint64_t InfoToIndexMap_pTable;
    uint64_t unk78;
    NavMeshInfoTable infoMap;
    uint64_t unkA8;
    uint64_t InfoMap_pTerminator;
    uint64_t unkB8;
    uint64_t InfoMap_pTable;
    uint64_t unkC8;
    uint64_t unkD0;
    BSReadWriteLock lock;
    NavMeshInfo* GetNavmeshInfo(uint32_t formID);
};

// Looks up the navmesh info registered for a form id under the map's read lock.
NavMeshInfo* NavMeshInfoMap::GetNavmeshInfo(uint32_t auiNavMeshID)
{
    ReadLockScope scope = { &lock };
    scope.lock->BSReadWriteLock_LockForRead();
    NavMeshInfo* pinfo = 0;
    NavMeshInfoIterator it = infoMap.Find(auiNavMeshID);
    if (it.entry)
        pinfo = it.entry->value;
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    return pinfo;
}
}   // namespace ns_NavMeshInfoMap_GetNavmeshInfo

// @f4 0x14074ede0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:138
namespace ns_NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo {
// Key-to-value map (contents opaque here).
struct HandleMap
{
    uint8_t data[0x58];
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
bool BSTScatterTableBase_GetAtImpl_NavMeshInfo(HandleMap* map, const uint32_t* key, void* result) throw();

// Holds a spin lock for the lifetime of the scope.
struct BSAutoLock
{
    BSSpinLock* lock;

    explicit BSAutoLock(BSSpinLock* lockToHold) : lock(lockToHold) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// Map guarded by a spin lock.
struct NavMeshInfoMap
{
    uint8_t pad00[0xa0];
    HandleMap map;      // 0xa0
    BSSpinLock lock;    // 0xf8

    bool NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo(uint32_t key, void* result);
};

// Looks up key under the lock.
bool NavMeshInfoMap::NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo(uint32_t auiNavMeshID, void* arOutNavMeshInfo)
{
    BSAutoLock locker(&lock);
    return BSTScatterTableBase_GetAtImpl_NavMeshInfo(&map, &auiNavMeshID, arOutNavMeshInfo);
}
}   // namespace ns_NavMeshInfoMap_GetNavmeshInfo_NavMeshInfo

// @f4 0x14074fa40  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1848
namespace ns_NavMeshInfoMap_OnNavmeshDeleted {
// Handles the object returned by the sub-object's accessor.
// src: reasoned name
extern "C" void NavMeshInfoMap_RemoveNavMeshInfo(void* object, int32_t type);

// Adds a value to the set stored at 0x80.
// src: reasoned name
extern "C" void AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator(void* set, void** value);

// The embedded sub-object whose vtable lives at 0x20.
// src: reasoned name
class NavMeshInfoMap {
public:
    virtual void unknown00();
    virtual void GetFormComponentType();
    virtual void* GetNavmeshInfo(int32_t type);  // 0x10
};

// The owner: a sub-object at 0x20 and a collection at 0x80.
// src: reasoned name
struct Owner {
    uint8_t pad00[0x20];
    NavMeshInfoMap sub;      // 0x20
    uint8_t pad28[0x58];
    uint8_t set80[1];   // 0x80
};

// Acquires a value from the sub-object and registers it with the collection.
// src: reasoned name
void Owner_AcquireAndRegister(Owner* self, int32_t auiNavMeshID)
{
    void* value = self->sub.GetNavmeshInfo(auiNavMeshID);
    if (value != NULL) {
        NavMeshInfoMap_RemoveNavMeshInfo(self, auiNavMeshID);
        AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator(self->set80, &value);
    }
}
}   // namespace ns_NavMeshInfoMap_OnNavmeshDeleted

// @f4 0x140750930  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1298
namespace ns_NavMeshInfoMap_CheckAllNavmeshBoundingBoxes {
struct BSNavmeshInfo
{
    uint64_t unk00[9];
    class BSCompressedNavmeshBounds* pBounds;

    // Reasoned name: the exclusion predicate is constant in this build.
    bool SkipsBoundsCheck() const { return false; }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

template <class K, class V>
struct BSTHashMap
{
    struct Entry
    {
        K key;
        V value;
        Entry* pNext;
    };

    struct iterator
    {
        Entry* pCur;
        Entry* pEnd;

        iterator() : pCur(0), pEnd(0) {}

        bool operator!=(const iterator& other) const { return pCur != other.pCur; }

        iterator operator++(int)
        {
            iterator prior = *this;
            ++*this;
            return prior;
        }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
    };

    uint64_t unk00;
    uint32_t uiUnk08;
    uint32_t uiCapacity;
    uint64_t unk10[3];
    Entry* pEntries;

    void GetAt(const iterator& it, K& key, V& value) const
    {
        if (it.pCur) {
            key = it.pCur->key;
            value = it.pCur->value;
        }
    }
    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiCapacity;
            // Q14: the conditional keeps the end check at the head of the scan.
            while (it.pCur < it.pEnd ? !it.pCur->pNext : false)
                ++it.pCur;
        }
        return it;
    }

    iterator end() const
    {
        iterator it;
        it.pCur = pEntries ? pEntries + uiCapacity : 0;
        it.pEnd = it.pCur;
        return it;
    }
};

class NavMeshInfoMap
{
public:
    bool CheckAllNavmeshBoundingBoxes();

    uint64_t unk00[25];
    BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*> CKNavMeshInfoMap;
};

// src: PC_PDB_2019 0x140750930
bool NavMeshInfoMap::CheckAllNavmeshBoundingBoxes()
{
    bool bAllValid = true;
    for (BSTHashMap<uint64_t, BSTArray<BSNavmeshInfo*>*>::iterator it = CKNavMeshInfoMap.begin();
         it != CKNavMeshInfoMap.end();)
    {
        BSTArray<BSNavmeshInfo*>* parray = 0;
        uint64_t key;
        CKNavMeshInfoMap.GetAt(it, key, parray);
        it++;
        uint32_t uiCount = parray->size;
        if (uiCount > 1)
        {
            uint32_t uiWithBounds = 0;
            bool bSkip = false;
            for (uint32_t i = 0; !bSkip && i < uiCount; ++i)
            {
                BSNavmeshInfo* pInfo = (*parray)[i];
                bSkip = bSkip || pInfo->SkipsBoundsCheck();
                if (pInfo->pBounds != 0)
                {
                    ++uiWithBounds;
                }
            }
            if (!bSkip && uiWithBounds < uiCount - 1)
            {
                bAllValid = false;
            }
        }
    }
    return bAllValid;
}
}   // namespace ns_NavMeshInfoMap_CheckAllNavmeshBoundingBoxes

// @f4 0x140750a30  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1841
namespace ns_NavMeshInfoMap_ClearAllPrecomputedPathFlags {
class NavMeshInfoMap {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char ClearPrecomputedPathFlag_vftable[];

void NavMeshInfoMap_ClearAllPrecomputedPathFlags(uint64_t self)
{
    uint64_t
    outputValue1 = reinterpret_cast<uintptr_t>(ClearPrecomputedPathFlag_vftable);
    reinterpret_cast<NavMeshInfoMap*>((self + 0x20))->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
}
}   // namespace ns_NavMeshInfoMap_ClearAllPrecomputedPathFlags

// @f4 0x140750a60  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1056
namespace ns_NavMeshInfoMap_FindNavMeshInfoForCell {
class NavMeshInfoMap;
struct TESWorldSpace;
struct NavMeshInfoArray;

// src: PDB 1.10.155
struct TESObjectCELL {
    char pad00[0x40];
    unsigned short sCellFlags;
    char pad42[0xC8 - 0x42];
    TESWorldSpace* pWorldSpace;
};

extern "C" {
void TESObjectCELL_GetDataXandY(TESObjectCELL* apCell, int* apX, int* apY);  // TESObjectCELL::GetDataXandY
NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForCellKey(void* apMap, TESWorldSpace* apWorldSpace, unsigned int auiKey);  // NavMeshInfoMap::FindNavMeshInfoForCellKey
NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForInteriorCell(void* apMap, TESObjectCELL* apCell);  // NavMeshInfoMap::FindNavMeshInfoForInteriorCell
}

// NavMeshInfoMap::FindNavMeshInfoForCell  // src: PDB 1.10.155
extern "C" NavMeshInfoArray* NavMeshInfoMap_FindNavMeshInfoForCell(NavMeshInfoMap* apMap, TESObjectCELL* apCell)
{
    NavMeshInfoArray* pResult = nullptr;
    TESWorldSpace* pWorldSpace = nullptr;
    if (apCell != nullptr)
    {
        if ((apCell->sCellFlags & 1) != 0)
            pResult = NavMeshInfoMap_FindNavMeshInfoForInteriorCell(apMap, apCell);
        else
        {
            int ix;
            int iy;
            TESObjectCELL_GetDataXandY(apCell, &ix, &iy);
            unsigned int key = (unsigned int)(((short)ix << 16) | (unsigned short)iy);
            if ((apCell->sCellFlags & 1) == 0)
                pWorldSpace = apCell->pWorldSpace;
            pResult = NavMeshInfoMap_FindNavMeshInfoForCellKey(apMap, pWorldSpace, key);
        }
    }
    return pResult;
}
}   // namespace ns_NavMeshInfoMap_FindNavMeshInfoForCell

// @f4 0x140750b00  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1079
namespace ns_NavMeshInfoMap_FindNavMeshInfoForCellKey {
// src: PC_PDB_2019 (BSCRC32)
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arResult, unsigned __int64 aulData, unsigned int auiSeed) throw();
}

template <class T, class Allocator> class BSTArray;
class BSNavmeshInfo;
class TESWorldSpace;
typedef BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> NavmeshInfoArray;


// src: PC_PDB_2019 (BSAutoReadLock: read-locks a non-null lock for its scope)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock)
    {
        pLock->LockForRead();
    }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*>*>)
struct CellKeyNavmeshEntry
{
    unsigned __int64 key;          // 00
    NavmeshInfoArray* value;       // 08
    CellKeyNavmeshEntry* pNext;    // 10
};

// src: PC_PDB_2019 (BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*>*>, reduced)
struct CellKeyNavmeshMap
{
    __forceinline CellKeyNavmeshEntry* find(unsigned __int64 aulKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulKey, 0);
        CellKeyNavmeshEntry* pResult = 0;
        if (pEntries)
        {
            CellKeyNavmeshEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aulKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    __forceinline bool GetAt(unsigned __int64 aulKey, NavmeshInfoArray*& arValue) const
    {
        CellKeyNavmeshEntry* pEntry = find(aulKey);
        if (pEntry) {
            arValue = pEntry->value;
            return true;
        }
        return false;
    }

    char unk00[0x0c];
    unsigned int uiCapacity;           // 0c
    unsigned int uiFree;               // 10
    unsigned int uiLastFree;           // 14
    CellKeyNavmeshEntry* pSentinel;    // 18
    void* pAllocatorData;              // 20
    CellKeyNavmeshEntry* pEntries;     // 28
};

class TESWorldSpace
{
public:
    char unk00[0x14];
    unsigned int iFormID;  // 14
};

// src: PC_PDB_2019 (class NavMeshInfoMap, 264 bytes)
class NavMeshInfoMap
{
public:
    const NavmeshInfoArray* FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey);

    char unk00[0xc8];
    CellKeyNavmeshMap CKNavMeshInfoMap;  // c8
    BSReadWriteLock MapLock;             // f8
};

// src: PC_PDB_2019 0x140750b00
const NavmeshInfoArray* NavMeshInfoMap::FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey)
{
    BSAutoReadLock locker(&MapLock);
    NavmeshInfoArray* infoarray = 0;
    if (apWorldSpace) {
        unsigned __int64 ulKey = ((unsigned __int64)apWorldSpace->iFormID << 32) | (unsigned int)aiCellKey;
        CKNavMeshInfoMap.GetAt(ulKey, infoarray);
    }
    return infoarray;
}
}   // namespace ns_NavMeshInfoMap_FindNavMeshInfoForCellKey

// @f4 0x140750bd0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:1098
namespace ns_NavMeshInfoMap_FindNavMeshInfoForInteriorCell {


class TESObjectCELL {
public:
    uint64_t vtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
};


namespace BSCRC32 {
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BSTScatterTableEntry {
    uint64_t Key;
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    BSTScatterTableEntry* pTerminator;
    uint64_t unk20;
    BSTScatterTableEntry* pTable;

    BSTScatterTableEntry* FindBucket(uint64_t key, unsigned int hash) const {
        if (!pTable) {
            return 0;
        }
        BSTScatterTableEntry* entry = &pTable[(uiSize - 1) & hash];
        if (!entry || !entry->pNext) {
            return 0;
        }
        BSTScatterTableEntry* found = 0;
        do {
            if (entry->Key == key) {
                found = entry;
                break;
            }
            entry = entry->pNext;
        } while (entry && entry != pTerminator);
        return found;
    }
};

class NavMeshInfoMap {
public:
    uint64_t unk00[25];
    BSTHashMap CKNavMeshInfoMap;
    BSReadWriteLock MapLock;

    // src: PC_PDB_2019 0x140750bd0
    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell);
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;

    void Enter(BSReadWriteLock& arLock) {
        pLock = &arLock;
        pLock->LockForRead();
    }

    void Leave() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
};

// src: PC_PDB_2019 0x140750bd0
BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* NavMeshInfoMap::FindNavMeshInfoForInteriorCell(TESObjectCELL* apCell)
{
    BSAutoReadLock autoLock;
    autoLock.Enter(MapLock);

    BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator> const* infoarray = 0;
    if (apCell) {
        uint64_t key = apCell->iFormID;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        BSTScatterTableEntry* found = CKNavMeshInfoMap.FindBucket(key, hash);
        if (found) {
            infoarray = found->Value;
        }
    }

    autoLock.Leave();
    return infoarray;
}
}   // namespace ns_NavMeshInfoMap_FindNavMeshInfoForInteriorCell

// @f4 0x1407511c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshInfoMap_lambda_dbe78581_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshInfoMap_lambda_dbe78581_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_NavMeshInfoMap_lambda_dbe78581_operator_call

// @f4 0x140751240  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshInfoMap_lambda_03ce4f7b_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool NavMeshInfoMap_lambda_03ce4f7b_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_NavMeshInfoMap_lambda_03ce4f7b_operator_call

// @f4 0x1407512f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_a0bb5061_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshInfoMap_lambda_a0bb5061_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NavMeshInfoMap_lambda_a0bb5061_operator_call

// @f4 0x140751340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_a0bb5061_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshInfoMap_lambda_a0bb5061_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_NavMeshInfoMap_lambda_a0bb5061_helper_func_cdecl

// @f4 0x1407513c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_dcb0157e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshInfoMap_lambda_dcb0157e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshInfoMap_lambda_dcb0157e_operator_call

// @f4 0x1407513e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshInfoMap_lambda_dcb0157e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool NavMeshInfoMap_lambda_dcb0157e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshInfoMap_lambda_dcb0157e_helper_func_cdecl

// @f4 0x140751470  bscore/BSTArray.inl:629
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfo {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfo(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (iindex != uint32_t(-1))
        new (static_cast<void**>(array->data) + iindex) void*(aP0);
    return iindex;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Add_NavMeshInfo

// @f4 0x1407514d0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BSNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x140751580  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSNavmeshInfo_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            BSNavmeshInfo_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BSNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x140751650  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*, unsigned int, const unsigned int&, BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x140751720  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned __int64&, BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x140751920  bscore/bstarrayalg.h:197
int32_t Find_BSNavmeshInfo_ArrayEqualFunctor_BSScrapArrayAllocator_NavMeshInfoMap(const void* self, const uint64_t* val, uint32_t startIdx,
    const ArrayEqualFunctor<BSNavmeshInfo*,BSNavmeshInfo*>& arFunctor) {
    const uint32_t isize = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < isize && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140751970  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSNavmeshInfo_ArrayEqualFunctor_BSTArray_NavMeshInfoMap(BSTPointerArray* array, void* const* key, uint32_t startIndex,
    const ArrayEqualFunctor<BSNavmeshInfo*,BSNavmeshInfo*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1407519c0  bscore/bstarrayalg.h:220
namespace ns_Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_NavMeshInfoMap {
struct BSTArray_BSNavmeshInfo_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    const void** pBuffer;
    signed char pad10[8];
    uint32_t iSize;
};

int Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_NavMeshInfoMap(BSTArray_BSNavmeshInfo_ptr_BSScrapArrayAllocator* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->iSize; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->pBuffer + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BSNavmeshInfo_BSScrapArrayAllocator_BSNavmeshInfo_NavMeshInfoMap

// @f4 0x140751a10  bscore/bstarrayalg.h:220
struct Resource;
struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    int32_t Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshInfoMap(Resource* const& resource) const;
};

int32_t ResourceArray::Find_BSNavmeshInfo_BSTArrayHeapAllocator_BSNavmeshInfo_NavMeshInfoMap(Resource* const& resource) const
{
    int32_t found = -1;
    for (uint32_t index = 0; index < count && found == -1; ++index)
    {
        if (entries[index] == resource)
            found = index;
    }
    return found;
}

// @f4 0x140751a60  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_NavMeshInfoMap {
// BSTArray_ForEach_NavMeshInfoMap: destroys every item an array points to with BSNavmeshInfo_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void BSNavmeshInfo_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_NavMeshInfoMap(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BSNavmeshInfo_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_NavMeshInfoMap

// @f4 0x140751af0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*&) const;

// @f4 0x140751b60  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*, unsigned int, const unsigned int&, NavMeshInfo*&) const;

// @f4 0x140751bd0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::KillTable(void (&)(const unsigned int&, NavMeshInfo* const&), bool);

// @f4 0x140751c90  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::KillTable(void (&)(const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x140751d50  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*, unsigned int, const unsigned int&, NavMeshInfo* const&, BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140751ec0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140752030  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::SetAtImpl(const unsigned int&, NavMeshInfo* const&, BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1407520c0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140752160  bscore/BSScrapArray.inl:48
template BSScrapArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*>::BSScrapArray(unsigned int, unsigned int);

// @f4 0x140752180  bscore/BSScrapArray.inl:48
template BSScrapArray<BSNavmeshInfo*>::BSScrapArray(unsigned int, unsigned int);

// @f4 0x1407521a0  bscore/BSScrapArray.inl:48
template BSScrapArray<NavMeshInfo*>::BSScrapArray(unsigned int, unsigned int);

// @f4 0x1407521c0  bscore/BSScrapArray.inl:23
template BSScrapArray<NavMeshInfo*>::BSScrapArray();

// @f4 0x1407521f0  bscore/BSScrapArray.inl:48
template BSScrapArray<unsigned __int64>::BSScrapArray(unsigned int, unsigned int);

// @f4 0x140752210  bscore/BSTArray.inl:72
template BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);

// @f4 0x1407522a0  bscore/BSTArray.inl:72
template BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);

// @f4 0x140752330  bscore/BSTArray.inl:72
template BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);

// @f4 0x1407523c0  bscore/BSTArray.inl:43
template BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::BSTArray();

// @f4 0x1407523f0  bscore/BSTArray.inl:72
template BSTArray<unsigned __int64, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);

// @f4 0x140752750
template BSScrapArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*>::~BSScrapArray();

// @f4 0x140752780
template BSScrapArray<BSNavmeshInfo*>::~BSScrapArray();

// @f4 0x1407527b0
template BSScrapArray<NavMeshInfo*>::~BSScrapArray();

// @f4 0x1407527e0
template BSScrapArray<unsigned __int64>::~BSScrapArray();

// @f4 0x140752810  bscore/BSTArray.inl:155
template BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>::~BSTArray();

// @f4 0x140752840  bscore/BSTArray.inl:155
template BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>::~BSTArray();

// @f4 0x140752870  bscore/BSTArray.inl:155
template BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::~BSTArray();

// @f4 0x1407528a0  bscore/BSTArray.inl:155
template BSTArray<unsigned __int64, BSScrapArrayAllocator>::~BSTArray();

// @f4 0x140752970  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::~BSTScatterTableBase();

// @f4 0x140752a30  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::~BSTScatterTableBase();

// @f4 0x140752d60  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BSNavmeshInfo_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmeshInfo_dtor(void*, void*);

int BSContainer_ArrayElementDeleter_BSNavmeshInfo_operator_call(void* apArg1, void* apThing)
{
    if (apThing != 0)
    {
        BSNavmeshInfo_dtor(apThing, apThing);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BSNavmeshInfo_operator_call

// @f4 0x140752df0
namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct BSTArray_BSNavmeshInfo_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap(BSTArray_BSNavmeshInfo_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap

// @f4 0x140752e70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NavMeshInfo {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_NavMeshInfo(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NavMeshInfo

// @f4 0x140752ec0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSNavmeshInfo {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSNavmeshInfo(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTArray_BSNavmeshInfo

// @f4 0x140752f10
namespace ns_BSNavmeshInfo_scalar_deleting_dtor {
struct MemoryManager;
struct BSNavmeshInfo;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSNavmeshInfo_dtor(BSNavmeshInfo* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSNavmeshInfo* BSNavmeshInfo_scalar_deleting_dtor(BSNavmeshInfo* object, uint32_t deleteFlags)
{
    BSNavmeshInfo_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSNavmeshInfo_scalar_deleting_dtor

// @f4 0x140752f70
namespace ns_ClearPrecomputedPathFlag_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSNavmeshInfoMap_IVisitor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ClearPrecomputedPathFlag_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSNavmeshInfoMap_IVisitor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ClearPrecomputedPathFlag_scalar_deleting_dtor

// @f4 0x140752fc0
namespace ns_BSNavmeshInfoMap_IVisitor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSNavmeshInfoMap_IVisitor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSNavmeshInfoMap_IVisitor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSNavmeshInfoMap_IVisitor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSNavmeshInfoMap_IVisitor_scalar_deleting_dtor

// @f4 0x140753010
namespace ns_NavMeshInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMeshInfo_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshInfo_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshInfo_dtor(apArg1, apArg2);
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
}   // namespace ns_NavMeshInfo_scalar_deleting_dtor

// @f4 0x140753070
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMeshInfoMap_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshInfoMap_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshInfoMap_dtor(apArg1, apArg2);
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

// @f4 0x1407530d0  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>::Add(BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>* const&);

// @f4 0x140753130  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>::Add(BSNavmeshInfo* const&);

// @f4 0x140753190  bscore/BSTArray.inl:584
template unsigned int BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::Add(BSNavmeshInfo* const&);

// @f4 0x1407531f0  bscore/BSTArray.inl:584
template unsigned int BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::Add(NavMeshInfo* const&);

// @f4 0x140753250  bscore/BSTArray.inl:584
template unsigned int BSTArray<unsigned __int64, BSScrapArrayAllocator>::Add(const unsigned __int64&);

// @f4 0x1407532b0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1407532f0  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x140753330  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140753370  bscore/BSTArray.inl:731
template unsigned int BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1407533b0  bscore/BSTArray.inl:731
template unsigned int BSTArray<unsigned __int64, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1407533f0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned int, NavMeshInfo*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NavMeshInfo*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140753440  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140753590  bscore/BSTArray.inl:1188
template void BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x1407535c0  bscore/BSTArray.inl:1188
template void BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x1407535f0  bscore/BSTArray.inl:1188
template void BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x140753620  bscore/BSTArray.inl:1188
template void BSTArray<unsigned __int64, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x140753740  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, NavMeshInfo*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, NavMeshInfo*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140753780  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140753960  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry* BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x1407539c0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned __int64&) const;

// @f4 0x140753a40  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::GetAtImpl(const unsigned int&, NavMeshInfo*&) const;

// @f4 0x140753af0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::GetAtImpl(const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*&) const;

// @f4 0x140753ba0  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:73
namespace ns_GetKeyForNavMeshInfo {
struct BSNavmeshInfo { char pad00[0x50]; layout::BSTSmartPointer_BSPathingCell spCell; };   // the members used here

TESObjectCELL* PathingCell_GetInteriorCell(uint64_t);

uint32_t GetKeyForNavMeshInfo(BSNavmeshInfo* apNavMeshInfo)
{
    BSPathingCell* value1 = apNavMeshInfo->spCell.pPtr;
    TESObjectCELL* pcell = PathingCell_GetInteriorCell(reinterpret_cast<uint64_t>(value1));
    if (pcell != 0) {
        const uint32_t value3 = pcell->iFormID;
        return value3;
    }
    const uint64_t value3 = reinterpret_cast<uint64_t>(apNavMeshInfo->spCell.pPtr);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x14);
    return value4;
}
}   // namespace ns_GetKeyForNavMeshInfo

// @f4 0x140753bd0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry* BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*);

// @f4 0x140753c30  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140753da0  bscore/BSTArray.inl:1486
template bool BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140753de0  bscore/BSTArray.inl:1486
template bool BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140753e20  bscore/BSTArray.inl:1486
template bool BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140753e60  bscore/BSTArray.inl:1486
template bool BSTArray<unsigned __int64, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x140753ea0  bscore/BSTArray.inl:1495
template bool BSTArray<BSTArray<BSNavmeshInfo*,BSTArrayHeapAllocator>*, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);

// @f4 0x140753f00  bscore/BSTArray.inl:1495
template bool BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);

// @f4 0x140753f60  bscore/BSTArray.inl:1495
template bool BSTArray<NavMeshInfo*, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);

// @f4 0x140753fc0  bscore/BSTArray.inl:1495
template bool BSTArray<unsigned __int64, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);

// @f4 0x140754060  bscore/BSTArray.inl:1478
template void BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140754090  bscore/BSTScatterTable.h:148
void BSTScatterTableKernel_NoOpFunctor_NavMeshInfo()
{
}
template void BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::NoOpFunctor(const unsigned int&, NavMeshInfo* const&);

// @f4 0x1407540a0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::NoOpFunctor(const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* const&);

// @f4 0x1407540b0  bspathfinding/BSNavmeshInfo.h:284
// An object whose word at 0x50 is handed out by address.
struct Word50Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t pConnectedDoorsA; // 010
    uint64_t pAdjacentMeshesA; // 018
    uint64_t AdjacentDynamicMeshesA_pBuffer; // 020
    uint64_t unk28; // 028
    uint64_t unk30; // 030
    uint64_t unk38; // 038
    uint64_t pNavMesh; // 040
    uint64_t pBounds; // 048
    uint64_t spCell; // 050
};

uint64_t* BSNavmeshInfo_QCell(Word50Holder* object)
{
    return &object->spCell;
}

// @f4 0x1407540c0  shared/pathfinding/navmeshinfo/NavMeshInfo.h:112
namespace ns_NavMeshInfo_QCell {
struct NavMeshInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pConnectedDoorsA;
    uint64_t pAdjacentMeshesA;
    uint64_t AdjacentDynamicMeshesA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pNavMesh;
    uint64_t pBounds;
    BSPathingCell* spCell;
    void* QCell();
};

void* NavMeshInfo::QCell() {
    return spCell;
}
}   // namespace ns_NavMeshInfo_QCell

// @f4 0x1407540d0  shared/pathfinding/pathing/PathingCellInfo.h:56
namespace ns_PathingCellInfo_QCellKey {
// An object with a 32-bit field at 0x04; the words above it are not read here.
struct PathingCellInfo
{
    uint32_t WorldSpaceID;
    uint32_t iCellKey;   // 0x04
    uint32_t QCellKey();
};

// Reads the object's 32-bit field at 0x04.
uint32_t PathingCellInfo::QCellKey()
{
    return iCellKey;
}
}   // namespace ns_PathingCellInfo_QCellKey

// @f4 0x1407540e0  bspathfinding/BSNavmeshInfo.h:144
struct BSNavmeshInfo_QConnectedDoor_Entry
{
    uint64_t pPtr;
};

// Reasoned: the entry at a 16-bit index (entries at 0x10).
struct BSNavmeshInfo_QConnectedDoor_Table
{
    BSNavmeshInfo_QConnectedDoor_Entry* BSNavmeshInfo_QConnectedDoor(uint16_t index);

    uint8_t              unk00[0x10];
    BSNavmeshInfo_QConnectedDoor_Entry* pConnectedDoorsA; // 0x10
};

BSNavmeshInfo_QConnectedDoor_Entry* BSNavmeshInfo_QConnectedDoor_Table::BSNavmeshInfo_QConnectedDoor(uint16_t index)
{
    return &pConnectedDoorsA[index];
}

// @f4 0x1407540f0  bspathfinding/BSNavmeshInfo.h:178
namespace ns_BSNavmeshInfo_QHasPrecomputedPaths {
struct BSNavmeshInfo
{
    uint32_t BSNavmeshInfo_QHasPrecomputedPaths() const;

    uint8_t unk00[0x5A];
    uint8_t unkBits : 6; // 0x5A
    uint8_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t BSNavmeshInfo::BSNavmeshInfo_QHasPrecomputedPaths() const
{
    return flag;
}
}   // namespace ns_BSNavmeshInfo_QHasPrecomputedPaths

// @f4 0x140754100  bscore/BSTScatterTable.h:1615
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, NavMeshInfo*>::QKey() const;

// @f4 0x140754110  bscore/BSTScatterTable.h:1615
template const unsigned __int64& BSTScatterTableDefaultKVStorage<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::QKey() const;

// @f4 0x140754120  bscore/BSTScatterTable.h:77
template const unsigned int& BSTScatterTableEntry<unsigned int, NavMeshInfo*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140754130  bscore/BSTScatterTable.h:77
template const unsigned __int64& BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140754140  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<unsigned int, NavMeshInfo*>::MapBase::QSize() const;

// @f4 0x140754150  bscore/bsthashmap.h:309
template unsigned int BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::MapBase::QSize() const;

// @f4 0x140754160  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::QSizeImpl() const;

// @f4 0x140754170  bscore/BSTScatterTable.h:1243
template unsigned int BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::QSizeImpl() const;

// @f4 0x140754180  bscore/BSTScatterTable.h:163
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_NavMeshInfo[];

void* BSTScatterTableKernel_QTerminatorAddr_NavMeshInfo()
{
    return BSTScatterTableKernel_deadbeef_NavMeshInfo;
}

// @f4 0x140754190  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::QTerminatorAddr();

// @f4 0x1407541a0  bscore/BSTScatterTable.h:1616
template NavMeshInfo* const& BSTScatterTableDefaultKVStorage<unsigned int, NavMeshInfo*>::QValue() const;

// @f4 0x1407541b0  bscore/BSTScatterTable.h:1616
template BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::QValue() const;

// @f4 0x1407541c0  bscore/BSTScatterTable.h:78
template NavMeshInfo* const& BSTScatterTableEntry<unsigned int, NavMeshInfo*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1407541d0  bscore/BSTScatterTable.h:78
template BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1407541e0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::Rehash();

// @f4 0x1407542f0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::Rehash();

// @f4 0x140754400  bscore/BSTArray.inl:1040
template void BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x140754460  bscore/bsthashmap.h:410
template BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::Iterator BSTHashMap<unsigned int, NavMeshInfo*>::MapBase::RemoveAt(const BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::Iterator&);

// @f4 0x140754480  bscore/bsthashmap.h:228
template bool BSTHashMap<unsigned int, NavMeshInfo*>::MapBase::RemoveAt(const unsigned int&, NavMeshInfo*&);

// @f4 0x1407544e0  bscore/bsthashmap.h:410
template BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::Iterator BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::MapBase::RemoveAt(const BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::Iterator&);

// @f4 0x140754500  bscore/bsthashmap.h:228
template bool BSTHashMap<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::MapBase::RemoveAt(const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*&);

// @f4 0x140754560  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::RemoveAt(BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*, unsigned int, const unsigned int&, NavMeshInfo*&);

// @f4 0x140754590  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::RemoveAt(BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*&);

// @f4 0x1407545c0  bscore/BSTScatterTable.h:1442
template BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::Iterator BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::RemoveAtImpl(const BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::Iterator&);

// @f4 0x1407546c0  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::RemoveAtImpl(const unsigned int&, NavMeshInfo*&);

// @f4 0x140754720  bscore/BSTScatterTable.h:1442
template BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::Iterator BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::RemoveAtImpl(const BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::Iterator&);

// @f4 0x140754820  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::RemoveAtImpl(const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*&);

// @f4 0x1407548c0  bscore/BSTArray.inl:451
template bool BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

// @f4 0x140754920  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableEntry*);

// @f4 0x140754a70  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140754bc0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned int, NavMeshInfo*>::TableBase::SetAtImpl(const unsigned int&, NavMeshInfo* const&);

// @f4 0x140754c50  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned __int64, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const unsigned __int64&, BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>* const&);

// @f4 0x140754cf0  bscore/BSTArray.inl:380
template bool BSTArray<BSNavmeshInfo*, BSTArrayHeapAllocator>::SetSize(unsigned int);

// @f4 0x142a64b90  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap);
}

// @f4 0x142a64bc0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_NavMeshInfoMap()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a64bd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap

// @f4 0x142a64be0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap

// @f4 0x142a64bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap

// @f4 0x142a64c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap

// @f4 0x142a64c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap

// @f4 0x142a64c20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMeshInfoMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshInfoMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMeshInfoMap, 0);
}

// @f4 0x142a64c30  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:43


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFixNavmeshInfosOnLoadSC;   // INISetting "bFixNavmeshInfosOnLoad:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFixNavmeshInfosOnLoadSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFixNavmeshInfosOnLoad:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the key of the setting at bFixNavmeshInfosOnLoadSC)
void InitINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFixNavmeshInfosOnLoadSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bFixNavmeshInfosOnLoadSC);
}

// @f4 0x142a64c90  shared/pathfinding/navmeshinfo/NavMeshInfoMap.cpp:44
namespace ns_init_bUseTaskletsToRecomputeBoundsSC {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseTaskletsToRecomputeBoundsSC;   // INISetting "bUseTaskletsToRecomputeBounds:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseTaskletsToRecomputeBoundsSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTaskletsToRecomputeBounds:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the key of the setting at bUseTaskletsToRecomputeBoundsSC)
void InitINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseTaskletsToRecomputeBoundsSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseTaskletsToRecomputeBoundsSC);
}
}   // namespace ns_init_bUseTaskletsToRecomputeBoundsSC

// @f4 0x142bbdb60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_NavMeshInfoMap

// @f4 0x142bbdbc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshInfoMap

// @f4 0x142bbdbd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_NavMeshInfoMap

// @f4 0x142bbdbe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshInfoMap

// @f4 0x142bbdbf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_NavMeshInfoMap

// @f4 0x142bbdc00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_NavMeshInfoMap

// @f4 0x142bbdc10
namespace ns_atexit_bFixNavmeshInfosOnLoadSC {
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

// The INI setting "bFixNavmeshInfosOnLoad:Pathfinding".
extern SettingT<INISettingCollection> bFixNavmeshInfosOnLoadSC;

// Exit-time destructor of the INI setting "bFixNavmeshInfosOnLoad:Pathfinding".  src: STRING "bFixNavmeshInfosOnLoad:Pathfinding" (the setting's key)
void DestroyINISetting_bFixNavmeshInfosOnLoad_Pathfinding()
{
    bFixNavmeshInfosOnLoadSC.~SettingT();
}
}   // namespace ns_atexit_bFixNavmeshInfosOnLoadSC

// @f4 0x142bbdc50
namespace ns_atexit_bUseTaskletsToRecomputeBoundsSC {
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

// The INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".
extern SettingT<INISettingCollection> bUseTaskletsToRecomputeBoundsSC;

// Exit-time destructor of the INI setting "bUseTaskletsToRecomputeBounds:Pathfinding".  src: STRING "bUseTaskletsToRecomputeBounds:Pathfinding" (the setting's key)
void DestroyINISetting_bUseTaskletsToRecomputeBounds_Pathfinding()
{
    bUseTaskletsToRecomputeBoundsSC.~SettingT();
}
}   // namespace ns_atexit_bUseTaskletsToRecomputeBoundsSC
