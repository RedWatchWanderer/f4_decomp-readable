// Functions of game/savegame/BGSSaveLoadChangesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include <cstdint>
#include <string.h>
#include <stdint.h>
#include <stdarg.h>
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/HashMap.h"
#include "shared/BGSChangeFlags.h"
#include "types/BGSFormChanges.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x140cd7f70  game/savegame/BGSSaveLoadChangesMap.cpp:17
namespace ns_BGSSaveLoadChangesMap_ctor {
extern unsigned char BSTScatterTableKernel_deadbeef_uint_BGSFormChanges[];
class BSReadWriteLock {
public:
    BSReadWriteLock();
    unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};
class ChangesHashTable {
public:
    unsigned int unknown0, unknown4, unknown8;
    unsigned int size, freeCount, lastFree;
    void* sentinel;
    unsigned int unknown32, unknown36;
    void* table;
    ChangesHashTable() : size(0), freeCount(0), lastFree(0), sentinel(BSTScatterTableKernel_deadbeef_uint_BGSFormChanges), table(0) {}
};
class BGSSaveLoadChangesMap : public ChangesHashTable {
public:
    BSReadWriteLock RWLock;
    BGSSaveLoadChangesMap();
};
// src: PC_PDB_2019 0x140cd7f70
BGSSaveLoadChangesMap::BGSSaveLoadChangesMap() : RWLock(BSReadWriteLock()) {}
}   // namespace ns_BGSSaveLoadChangesMap_ctor

// @f4 0x140cd7fb0  game/savegame/BGSSaveLoadChangesMap.cpp:20
namespace ns_BGSSaveLoadChangesMap_dtor {
extern "C" {
    void BGSSaveLoadChangesMap_RemoveAllChanges(void* param);
    void BSTScatterTableBase_dtor_uint_BGSFormChanges(void* param2);
}

void BGSSaveLoadChangesMap_dtor(void* param) {
    BGSSaveLoadChangesMap_RemoveAllChanges(param);
    BSTScatterTableBase_dtor_uint_BGSFormChanges((uint8_t*)param + 8);
}
}   // namespace ns_BGSSaveLoadChangesMap_dtor

// @f4 0x140cd85b0  game/savegame/BGSSaveLoadChangesMap.cpp:107
namespace ns_BGSSaveLoadChangesMap_SetChangeFlags {
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy
{
    BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    void Release()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
    BSReadWriteLock* pLock;
};


// src: PC_PDB_2019 (layout from the code)
class BGSFormChanges
{
public:
    BGSFormChanges() : UnloadedFormBuffer(0) {}

    BGSChangeFlags iChangeFlags; // 00
    void* UnloadedFormBuffer;          // 08
};

typedef BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSFormChanges,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormChangesTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSFormChanges, BSTDefaultScatterTable>; layout from the code)
struct FormChangesHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<FormChangesTraits> m_table;     // 08
};

// src: PC_PDB_2019
class BGSSaveLoadChangesMap : public FormChangesHashMap
{
public:
    void SetChangeFlags(uint32_t aiFormID, BGSChangeFlags aiChangeFlags);

    BSReadWriteLock RWLock;     // 30
};

// src: PC_PDB_2019 0x140cd85b0
void BGSSaveLoadChangesMap::SetChangeFlags(uint32_t aiFormID, BGSChangeFlags aiChangeFlags)
{
    FormTypeScope scope(0x58);
    BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy lock(&RWLock);
    BGSFormChanges changes;
    m_table.GetAt(aiFormID, changes);
    changes.iChangeFlags = aiChangeFlags;
    m_table.SetAt(aiFormID, changes);
    lock.Release();
    scope.Restore();
}
}   // namespace ns_BGSSaveLoadChangesMap_SetChangeFlags

// @f4 0x140cd8720  game/savegame/BGSSaveLoadChangesMap.cpp:119
namespace ns_BGSSaveLoadChangesMap_SetChanges {
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy
{
    BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    void Release()
    {
        if (pLock)
            pLock->UnlockWrite();
    }
    BSReadWriteLock* pLock;
};



typedef BSTScatterTableTraits<uint32_t, BGSFormChanges, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, BGSFormChanges,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormChangesTraits;

// src: PC_PDB_2019 (BSTHashMap<uint32_t, BGSFormChanges, BSTDefaultScatterTable>; layout from the code)
struct FormChangesHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<FormChangesTraits> m_table;     // 08
};

// src: PC_PDB_2019
class BGSSaveLoadChangesMap : public FormChangesHashMap
{
public:
    void SetChanges(uint32_t aiFormID, const BGSFormChanges& arChanges);

    BSReadWriteLock RWLock;     // 30
};

// src: PC_PDB_2019 0x140cd8720
void BGSSaveLoadChangesMap::SetChanges(uint32_t aiFormID, const BGSFormChanges& arChanges)
{
    FormTypeScope scope(0x58);
    BSAutoLock_BSReadWriteLock_BSAutoLockWriteLockPolicy lock(&RWLock);
    m_table.SetAt(aiFormID, arChanges);
    lock.Release();
    scope.Restore();
}
}   // namespace ns_BGSSaveLoadChangesMap_SetChanges

// @f4 0x140cd8ad0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSSaveLoadChangesMap_lambda_02d4c07b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSSaveLoadChangesMap_lambda_02d4c07b_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_BGSSaveLoadChangesMap_lambda_02d4c07b_operator_call

// @f4 0x140cd8b60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSSaveLoadChangesMap_lambda_77f284c4_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSSaveLoadChangesMap_lambda_77f284c4_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSSaveLoadChangesMap_lambda_77f284c4_operator_call

// @f4 0x140cd8b80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSSaveLoadChangesMap_lambda_77f284c4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140cd8bd0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*, unsigned int, const unsigned int&, BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::AlwaysMatchExtractValueFunctor&);

// @f4 0x140cd8d60  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::KillTable(void (&)(const unsigned int&, const BGSFormChanges&), bool);

// @f4 0x140cd8e20  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_DeleteFormChangesBufferFunctor {
// The process memory manager and its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* pManager, int* pState);
extern "C" void MemoryManager_Deallocate(void* pManager, void* pBlock, bool bAligned);

// One slot of the block table.  src: reasoned name
struct BSTScatterTableEntry_unsigned_int_BGSFormChanges
{
    uint8_t m_auUnk000[0x10];
    void* Value_UnloadedFormBuffer;       // 0x10
    uint64_t pNext;    // 0x18
};

// A counted block table with cached bounds.  src: reasoned name
struct BlockTable
{
    uint32_t m_uiUnk00;   // 0x00
    uint32_t m_uiCount;   // 0x04
    uint32_t m_uiBegin;   // 0x08
    uint32_t m_uiEnd;     // 0x0c
    uint8_t m_auUnk010[0x10];
    BSTScatterTableEntry_unsigned_int_BGSFormChanges* m_pSlots;  // 0x20
};

// Releases every slot's block and optionally frees the slot array.  src: reasoned name
void BSTScatterTableBase_KillTable_DeleteFormChangesBufferFunctor(BlockTable* self, void* aFunctor, bool abFreeMemory)
{
    if (self->m_pSlots != NULL)
    {
        uint32_t uisize = self->m_uiCount;
        BSTScatterTableEntry_unsigned_int_BGSFormChanges* pentry = self->m_pSlots;
        while (uisize > 0)
        {
            --uisize;
            if (pentry->pNext != 0)
            {
                void* pBlock = pentry->Value_UnloadedFormBuffer;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pBlock, false);
                pentry->Value_UnloadedFormBuffer = NULL;
                pentry->pNext = 0;
            }
            ++pentry;
        }

        if (abFreeMemory)
        {
            void* pSlots = self->m_pSlots;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pSlots, false);
            self->m_uiCount = 0;
            self->m_pSlots = NULL;
        }
    }
    else
    {
        self->m_uiCount = 0;
    }

    self->m_uiBegin = self->m_uiCount;
    self->m_uiEnd = self->m_uiCount;
}
}   // namespace ns_BSTScatterTableBase_KillTable_DeleteFormChangesBufferFunctor

// @f4 0x140cd90c0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::SetAtImpl(const unsigned int&, const BGSFormChanges&, BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140cd9320  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::~BSTScatterTableBase();

// @f4 0x140cd9450  game/savegame/BGSSaveLoadChangesMap.cpp:25
namespace ns_DeleteFormChangesBufferFunctor_operator_call {
struct MemoryManager;
struct DeleteFormChangesBufferFunctor;
struct ReleaseEvent;

struct BGSFormChanges
{
    uint64_t metadata;
    void* UnloadedFormBuffer;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, 0);
}

void DeleteFormChangesBufferFunctor_operator_call(DeleteFormChangesBufferFunctor* context, const ReleaseEvent* event, BGSFormChanges* arChanges)
{
    ReleaseAllocation(arChanges->UnloadedFormBuffer);
    arChanges->UnloadedFormBuffer = 0;
}
}   // namespace ns_DeleteFormChangesBufferFunctor_operator_call

// @f4 0x140cd94b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSFormChanges {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct BSTScatterTableEntry_unsigned_int_BGSFormChanges
{
    uint8_t pad0[0x18];
    void* pNext;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSFormChanges(BSTScatterTableEntry_unsigned_int_BGSFormChanges* apObject, unsigned char apArg2)
{
    apObject->pNext = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apObject, 0);
    }
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSFormChanges

// @f4 0x140cd9500  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140cd9580  bscore/BSTScatterTable.h:1666
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSFormChanges, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140cd95c0  game/savegame/buffers/BGSUnloadedFormBuffer.h:76
namespace ns_BGSUnloadedFormBuffer_DeleteBuffer {
class BGSUnloadedFormBuffer;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BGSUnloadedFormBuffer_DeleteBuffer(BGSUnloadedFormBuffer* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace ns_BGSUnloadedFormBuffer_DeleteBuffer

// @f4 0x140cd9680  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::GetAtImpl(const unsigned int&, BGSFormChanges&) const;

// @f4 0x140cd9720  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*);

// @f4 0x140cd9770  bscore/BSTScatterTable.h:217
template BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::HashToEntry(BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*, unsigned int);

// @f4 0x140cd9790  bscore/BSTScatterTable.h:215
template const BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::HashToEntry(const BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*, unsigned int) const;

// @f4 0x140cd97b0  bscore/BSTScatterTable.h:213
template unsigned int BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x140cd97c0  bscore/BSTScatterTable.h:701
template void BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::InitializeTable(BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*);

// @f4 0x140cd97e0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::NoOpFunctor(const unsigned int&, const BGSFormChanges&);

// @f4 0x140cd97f0  bscore/bsthashmap.h:216
template bool BSTHashMap<unsigned int, BGSFormChanges>::MapBase::QContainsKey(const unsigned int&) const;

// @f4 0x140cd9800  bscore/BSTScatterTable.h:360
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::QContainsKey(const BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x140cd9850  bscore/BSTScatterTable.h:1138
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::QContainsKeyImpl(const unsigned int&) const;

// @f4 0x140cd9920  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::Rehash();

// @f4 0x140cd9a30  bscore/bsthashmap.h:228
template bool BSTHashMap<unsigned int, BGSFormChanges>::MapBase::RemoveAt(const unsigned int&, BGSFormChanges&);

// @f4 0x140cd9a90  bscore/BSTScatterTable.h:681
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::RemoveAt(BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*, unsigned int, const unsigned int&, BGSFormChanges&);

// @f4 0x140cd9ac0  bscore/BSTScatterTable.h:1150
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::RemoveAtImpl(const unsigned int&, BGSFormChanges&);

// @f4 0x140cd9b30  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableEntry*);

// @f4 0x140cd9cc0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSFormChanges_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BGSFormChanges(HashMap* map);
inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}
template bool BSTDefaultScatterTable<unsigned int, BGSFormChanges>::TableBase::SetAtImpl(const unsigned int&, const BGSFormChanges&);

// @f4 0x142a9c310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap

// @f4 0x142bd7ec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSaveLoadChangesMap
