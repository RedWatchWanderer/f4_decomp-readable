// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x140062f70
namespace ns_InitHiResData {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Policy>, set form: the key is the value)
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Policy, HashPolicy, Allocator, N>)
template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                                                    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*,
                                                                                                     const TESObjectCELL*,
                                                                                                     BSTSetKeyValuePolicy> >,
                                                    8> >
    CellSetKernel;

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    // src: PC_PDB_2019 (TESWorldSpace::CellDims): cell-coordinate bounds
    struct CellDims
    {
        short sMinX;  // 00
        short sMinY;  // 02
        short sMaxX;  // 04
        short sMaxY;  // 06
    };
};

extern CellSetKernel CellsWithHiRes;                // the high-resolution cell set
extern TESWorldSpace::CellDims CellDims_2;      // CellDims

// src: PC_PDB_2019 0x140062f70 (Shared/Havok/HeightFieldCaster.cpp, an anonymous-namespace function there):
// empties the high-resolution cell set and resets the bounds to an empty (inverted) box.
void InitHiResData()
{
    CellsWithHiRes.Clear();
    CellDims_2.sMinX = 0x7fff;
    CellDims_2.sMinY = 0x7fff;
    CellDims_2.sMaxX = -0x8000;
    CellDims_2.sMaxY = -0x8000;
}
}   // namespace ns_InitHiResData

// @f4 0x140063010
namespace ns_IsSetMember {
// src: PC_PDB_2019 0x140063010
// Shared/Havok/HeightFieldCaster.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

template <class Key>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef Key value_type;
    typedef BSTSetEntry<Key> entry_type;
    typedef BSTScatterTableDefaultHashPolicy<Key> hash_policy;
};

template <class Key, class Table>
class BSTSet : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
               public BSTScatterTableBase<BSTSetTraits<Key> >
{
};

class TESObjectCELL;

template <>
struct BSTScatterTableDefaultHashPolicy<TESObjectCELL*>
{
    unsigned int operator()(TESObjectCELL* const& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

// the cells the height-field caster works on
extern BSTSet<TESObjectCELL*, BSTDefaultScatterTable> CellsWithHiRes;


namespace
{
    bool IsSetMember(TESObjectCELL& arCell)
    {
        TESObjectCELL* pCell = &arCell;
        return CellsWithHiRes.QContainsKey(pCell);
    }
}
}   // namespace ns_IsSetMember

// @f4 0x1400630a0
namespace ns_CollectCellsMarkedHiRes {
struct TESObjectCELL;
struct TESObjectLAND;
namespace BSContainer { enum ForEachResult { kContinue = 1, kStop = 0 }; }

extern "C" {
extern unsigned char CellsWithHiRes_at_8[];
extern unsigned __int64 CellsWithHiRes_pTable;
extern short CellDims_2;
extern short CellDims_sMinCellY;
extern short CellDims_sMaxCellX;
extern short CellDims_sMaxCellY;

TESObjectLAND* TESObjectCELL_GetLand(TESObjectCELL* cell);
bool TESObjectLAND_IsLandMarkedHiRes(TESObjectLAND* land);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* crc, unsigned __int64 value, int start);
bool BSTScatterTableKernel_SetAt_HeightFieldCaster_2(void* table, void* pTable, unsigned int hash,
                   TESObjectCELL* const* key, TESObjectCELL* const* value,
                   void* previousValueHandler);
void BSTScatterTableBase_Rehash_HeightFieldCaster_2(void* table);
void TESObjectCELL_GetDataXandY(TESObjectCELL* cell, int* x, int* y);
}

namespace {

// Adds a cell with high-resolution land to the tracked set and expands the
// cell bounds to include it. // src: PC_PDB_2019 0x1400630a0
BSContainer::ForEachResult CollectCellsMarkedHiRes(TESObjectCELL* apCell)
{
    TESObjectCELL* cell = apCell;
    if (apCell != nullptr)
    {
        TESObjectLAND* land = TESObjectCELL_GetLand(cell);
        if (land != nullptr && TESObjectLAND_IsLandMarkedHiRes(land))
        {
            unsigned int crc;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&crc, (unsigned __int64)cell, 0);
            unsigned int hash = crc;

            char previousValueHandler;
            while (!BSTScatterTableKernel_SetAt_HeightFieldCaster_2(CellsWithHiRes_at_8, (void*)CellsWithHiRes_pTable, hash,
                                  &apCell, &apCell, &previousValueHandler))
                BSTScatterTableBase_Rehash_HeightFieldCaster_2(CellsWithHiRes_at_8);

            int x;
            int y;
            TESObjectCELL_GetDataXandY(cell, &x, &y);

            if (CellDims_sMinCellY >= y)
                CellDims_sMinCellY = (short)y;
            if (CellDims_2 >= x)
                CellDims_2 = (short)x;
            if (CellDims_sMaxCellY <= y)
                CellDims_sMaxCellY = (short)y;
            if (CellDims_sMaxCellX <= x)
                CellDims_sMaxCellX = (short)x;
        }
    }
    return BSContainer::kContinue;
}

} // namespace
}   // namespace ns_CollectCellsMarkedHiRes

// @f4 0x140063200
namespace ns_lambda_ac4f495c_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ac4f495c_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_ac4f495c_operator_call

// @f4 0x140063280
namespace ns_lambda_f505e360_operator_call {
// src: PC_PDB_2019 0x140063280 -- <lambda_f505e3606b021daa746af9ca727f2abb>::operator()
// (Shared/Havok/HeightFieldCaster.cpp): reschedules the stream entry a handle still holds.

// Streamer entry reschedule: takes the streamer, the entry and the id to move it to.
extern "C" void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* aStreamer, void* aEntry, unsigned int aId);
extern "C" void* BSTSingletonSDMBase_pinstanceS_2;

// A stream handle: its first member is the entry it currently holds.
struct HFC_Handle
{
    void* entry;
};

// The lambda's capture: the id the entry is rescheduled to.
struct HFC_Reschedule
{
    unsigned int m_id;

    bool lambda_f505e360_operator_call(HFC_Handle& aHandle) const;
};

bool HFC_Reschedule::lambda_f505e360_operator_call(HFC_Handle& aHandle) const
{
    if (aHandle.entry)
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, aHandle.entry, m_id);
    return false;
}
}   // namespace ns_lambda_f505e360_operator_call

// @f4 0x140063350
namespace ns_lambda_dae7bd69_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dae7bd69_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_dae7bd69_operator_call

// @f4 0x1400633a0
namespace ns_lambda_dae7bd69_helper_func_cdecl {
// src: PC_PDB_2019 0x1400633a0

// One entry in the Havok animation database's entry table. The state word is
// published by the database thread, so it is read back after a load request.
struct Entry
{
    int unk00;                      // +0x00
    int unk04;                      // +0x04
    int unk08;                      // +0x08
    volatile unsigned int m_flags;  // +0x0C
};

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void *self, Entry *entry);

// Pointer to the database singleton; its entry-table base object sits at +0x100.
extern "C" char *BSTSingletonSDMBase_pinstanceS;

bool lambda_dae7bd69_helper_func_cdecl(Entry **aHandle)
{
    char *db = BSTSingletonSDMBase_pinstanceS;
    Entry *entry = *aHandle;
    unsigned int state = entry->m_flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(db + 0x100, entry);
        (void)entry->m_flags;
    }
    return true;
}
}   // namespace ns_lambda_dae7bd69_helper_func_cdecl

// @f4 0x140063420
namespace ns_lambda_9a040334_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_9a040334_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_9a040334_operator_call

// @f4 0x140063440
namespace ns_lambda_9a040334_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_9a040334_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_9a040334_helper_func_cdecl

// @f4 0x140063470
namespace ns_BSCRC32_CRC_int_int_u_int {
namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x140063470
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue);

}
}   // namespace ns_BSCRC32_CRC_int_int_u_int

// @f4 0x140063490
namespace ns_BSCRC32_CRC_int_int_u_int_BSIntToType_4 {
template <unsigned int N>
struct BSIntToType
{
    enum
    {
        value = N
    };
};

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>);

// src: PC_PDB_2019 0x140063490
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue, BSIntToType<4>);

}
}   // namespace ns_BSCRC32_CRC_int_int_u_int_BSIntToType_4

// @f4 0x1400634b0
namespace ns_BSCRC32_CRC_TESObjectREFR_TESObjectREFR_u_int_HeightFieldCaster {
class TESObjectREFR;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634b0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectREFR*>(TESObjectREFR* const& aData, unsigned int aInitialValue);

}
}   // namespace ns_BSCRC32_CRC_TESObjectREFR_TESObjectREFR_u_int_HeightFieldCaster

// @f4 0x1400634d0
namespace ns_BSCRC32_CRC_TESObjectREFR_TESObjectREFR_u_int_BSIntToType_8_HeightFieldCaster {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_TESObjectREFR_HeightFieldCaster(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_TESObjectREFR_TESObjectREFR_u_int_BSIntToType_8_HeightFieldCaster

// @f4 0x1400634f0
namespace ns_BSCRC32_CRC_TESObjectCELL_TESObjectCELL_u_int_HeightFieldCaster {
class TESObjectCELL;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634f0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectCELL const*>(TESObjectCELL const* const& aData, unsigned int aInitialValue);

}
}   // namespace ns_BSCRC32_CRC_TESObjectCELL_TESObjectCELL_u_int_HeightFieldCaster

// @f4 0x140063510
namespace ns_BSCRC32_CRC_TESObjectCELL_TESObjectCELL_u_int_BSIntToType_8_HeightFieldCaster {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_TESObjectCELL_HeightFieldCaster(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_TESObjectCELL_TESObjectCELL_u_int_BSIntToType_8_HeightFieldCaster

// @f4 0x140063530
namespace ns_BSTBTreePolicy_ClearEachImpl_HeightFieldCaster {
// addr: 0x140063530
// src: public symbol PC_PDB_2019 0x140063530
// BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<NoOpFunctor>

struct Node {
    char pad[0x30];
    Node* next;
};

struct Policy {
    void* arena;
    unsigned int size;
    unsigned int pad0C;
    Node* root;
    Node* nodes;
};

// ClearNode<NoOpFunctor>(apNode, arFunctor, abFreeMemory)
extern "C" void BSTBTreePolicy_ClearNode_HeightFieldCaster(Policy* self, Node** node, void* functor, bool freeMemory);
// BSTObjectArenaScrapAlloc::Deallocate
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Policy* self, void* p);

void BSTBTreePolicy_ClearEachImpl_HeightFieldCaster(Policy* self, void* functor, bool freeMemory)
{
    BSTBTreePolicy_ClearNode_HeightFieldCaster(self, &self->root, functor, freeMemory);
    if (freeMemory) {
        Node* node = self->nodes;
        while (node) {
            Node* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(self, current);
        }
    }
    self->size = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_HeightFieldCaster

// @f4 0x140063590
namespace ns_BSTBTreePolicy_ClearNode_HeightFieldCaster {
class TESObjectREFR;

struct BSTObjectArenaScrapAlloc
{
    uint32_t uiPageSize;
    uint32_t uiElementSize;
    uint32_t uiNumPages;
    uint32_t uiAllocatedCount;
    void* pFirstPage;
    void* pFreeList;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(const BSTObjectArenaScrapAlloc* allocator, void* memory);

struct BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        TESObjectREFR* entries[6];
        Node* pChildren[7];
        uint32_t uiEntryCount;
    };

    struct NoOpFunctor
    {
    };

    void BSTBTreePolicy_ClearNode_HeightFieldCaster(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140063590
void BSTBTreePolicy::BSTBTreePolicy_ClearNode_HeightFieldCaster(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiEntryCount;
        if (uiCount)
        {
            Node** ppChild = pNode->pChildren;
            do
            {
                BSTBTreePolicy_ClearNode_HeightFieldCaster(ppChild, arFunctor, abFreeMemory);
                ++ppChild;
                --uiCount;
            } while (uiCount);
            BSTBTreePolicy_ClearNode_HeightFieldCaster(ppChild, arFunctor, abFreeMemory);
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pNode);
            uiAllocatedCount -= 6;
        }
        else
        {
            pNode->pChildren[0] = static_cast<Node*>(pFreeList);
            pNode->uiEntryCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_HeightFieldCaster

// @f4 0x140063670
namespace ns_BSTScatterTableKernel_GetAt_HeightFieldCaster {
class TESObjectCELL;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;                              // 0x00
    V value;                            // 0x08
    BSTScatterTableEntry* pNext;        // 0x10
};

struct ScatterKernelBase
{
    uint32_t pad00;
    uint32_t uiCapacity;                // 0x04
    uint32_t uiFreeCount;               // 0x08
    uint32_t pad0c;
    void* pSentinel;                    // 0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*> CellEntry;

// src: PC_PDB_2019 0x140063670
bool BSTScatterTableKernel_GetAt_HeightFieldCaster(const ScatterKernelBase* table, const CellEntry* apTable, uint32_t auiHashValue, const int& aKey, TESObjectCELL*& aValue)
{
    const CellEntry* result = 0;
    if (apTable)
    {
        const CellEntry* entry = &apTable[auiHashValue & (table->uiCapacity - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pSentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_HeightFieldCaster

// @f4 0x140063740
namespace ns_BSTBTreePolicy_InsertEntry_HeightFieldCaster {
struct BTreeNode {
    void* entries[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct EntryAccum {
    void* entry;
    BTreeNode* rightChild;
};

struct PrevValDetect {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree {
    bool InsertEntry(BTreeNode* node, uint32_t& splitFlag, EntryAccum& outAccum,
                     void* const& key, void* const& val,
                     PrevValDetect& prevVal, bool failIfPresent);
};

extern "C" {
void BSTBTreePolicy_ShiftRight_HeightFieldCaster(BTreeNode* node, uint32_t idx, uint32_t count);
BTreeNode* BSTBTreePolicy_NewNode_HeightFieldCaster(BTree* self);
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_HeightFieldCaster(EntryAccum* accum, BTreeNode* node, uint32_t idx);
void BSTBTreePolicy_MoveToNode_HeightFieldCaster(BTreeNode* dst, uint32_t dstIdx, BTreeNode* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140063740
bool BTree::InsertEntry(BTreeNode* node, uint32_t& splitFlag, EntryAccum& outAccum,
                                  void* const& key, void* const& val,
                                  PrevValDetect& prevVal, bool failIfPresent) {
    uint32_t count = node->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        void* k = key;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= node->entries[mid]) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && node->entries[hi] == k) {
            if (!failIfPresent) {
                prevVal.notFound = 0;
                return true;
            }
            prevVal.notFound = 0;
            return false;
        }
    }

    EntryAccum childAccum;
    childAccum.rightChild = 0;
    BTreeNode* child = node->children[hi];
    if (child) {
        bool ret = InsertEntry(child, splitFlag, childAccum, key, val, prevVal, failIfPresent);
        if (splitFlag == 0) {
            return ret;
        }
    } else {
        childAccum.entry = key;
        splitFlag = 1;
    }

    if (count < 6) {
        BSTBTreePolicy_ShiftRight_HeightFieldCaster(node, hi, count);
        new (&node->entries[hi]) void*(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        node->count = count + 1;
        splitFlag = 0;
        return true;
    }

    BTreeNode* newNode = BSTBTreePolicy_NewNode_HeightFieldCaster(this);
    if (hi < 3) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_HeightFieldCaster(&outAccum, node, 2);
        uint32_t moveCount = 2 - hi;
        if (moveCount != 0) {
            void** ep = &node->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(void*),
                      ep, moveCount * sizeof(void*));
            memmove_s((node->children + 2) + hi, moveCount * sizeof(BTreeNode*),
                      (node->children + 1) + hi, moveCount * sizeof(BTreeNode*));
        }
        new (&node->entries[hi]) void*(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        memcpy_s(&newNode->entries[0], 3 * sizeof(void*),
                 &node->entries[3], 3 * sizeof(void*));
        memcpy_s(&newNode->children[1], 3 * sizeof(BTreeNode*),
                 &node->children[4], 3 * sizeof(BTreeNode*));
    } else {
        uint32_t rIdx = hi - 3;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            BSTBTreePolicy_EntryAccum_AdoptNodeEntry_HeightFieldCaster(&outAccum, node, 3);
            uint32_t insIdx = rIdx - 1;
            BSTBTreePolicy_MoveToNode_HeightFieldCaster(newNode, 0, node, 4, insIdx);
            new (&newNode->entries[insIdx]) void*(childAccum.entry);
            newNode->children[insIdx + 1] = childAccum.rightChild;
            copyStart = rIdx;
        } else {
            outAccum.entry = childAccum.entry;
            outAccum.rightChild = childAccum.rightChild;
        }
        if (copyStart < 3) {
            BSTBTreePolicy_MoveToNode_HeightFieldCaster(newNode, copyStart, node, copyStart + 3, 3 - copyStart);
        }
    }
    node->count = 3;
    newNode->count = 3;
    newNode->children[0] = outAccum.rightChild;
    outAccum.rightChild = newNode;
    return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_HeightFieldCaster

// @f4 0x140063a20
namespace ns_BSTBTreePolicy_InsertEntry_HeightFieldCaster_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    uint8_t pad10[0x8];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    uint8_t pad40[0x28];
    int m68; // +0x68
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct StackObj70
{
    int m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_HeightFieldCaster(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_InsertEntry_HeightFieldCaster_2(Object2* arpNode, Object* arKey, void* arValue, void* arPreviousValue, void* abRequireUnique, unsigned char apArg6)
{
    StackObj40 tmp;
    StackObj70 tmp2;
    StackObj50 tmp3;
    void* value = arKey->m0;
    tmp.m8 = 0;
    tmp2.m0 = 0;
    tmp3.m0 = abRequireUnique;
    tmp3.m8 = 1;
    unsigned char result = BSTBTreePolicy_InsertEntry_HeightFieldCaster(arpNode, value, &tmp2, &tmp, arValue, arPreviousValue, &tmp3, apArg6);
    if (tmp2.m0 != 0)
    {
        Object4* value5;
        if (arpNode->m18 != 0)
        {
            void* value3 = arpNode->m18;
            arpNode->m18 = (Object3*)arpNode->m18->m30;
            value5 = (Object4*)value3;
        }
        else
        {
            void* result2 = BSTObjectArenaScrapAlloc_Allocate(arpNode, 0x80);
            arpNode->mc += 6;
            value5 = (Object4*)result2;
        }
        value5->m68 = 1;
        value5->m30 = value;
        value5->m0 = tmp.m0;
        value5->m38 = tmp.m8;
        arKey->m0 = value5;
    }
    arpNode->m8 += tmp3.m8;
    return result;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_HeightFieldCaster_2

// @f4 0x140063b00
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_HeightFieldCaster {
class TESObjectREFR;

template <class T>
class BSTScrapSet {
public:
	struct Entry {
		T Key;
	};
};

struct BSTObjectArenaScrapAlloc {
	void* Allocate(unsigned int auiSize) const;
	void* pArena;
};

template <class Key, class Value, class EntryT, class Alloc, int Size, int Unk>
class BSTBTreePolicy : public Alloc {
public:
	struct Node {
		EntryT Entries[6];
		Node* pNodes[7];
		unsigned int uiUsedEntries;
	};

	struct NoOpFunctor {};

private:
	template <class F>
	bool InsertEntry(Node*& arpNode, const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

	template <class F>
	bool InsertEntryAtRoot(const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

public:
	unsigned int uiActiveEntry;
	unsigned int uiAllocatedSize;
	Node* pRoot;
	Node* pAvailNodes;
};

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;

// src: PC_PDB_2019 0x140063b00
template <>
template <>
bool ScrapSetPolicy::InsertEntryAtRoot<ScrapSetPolicy::NoOpFunctor>(TESObjectREFR* const& arKey, TESObjectREFR* const& arValue, NoOpFunctor& arPreviousValue, bool abRequireUnique)
{
	if (!pRoot) {
		Node* pNode;
		if (pAvailNodes) {
			pNode = pAvailNodes;
			pAvailNodes = pNode->pNodes[0];
		} else {
			pNode = (Node*)Allocate(128);
			uiAllocatedSize += 6;
		}
		pNode->uiUsedEntries = 0;
		pRoot = pNode;
		pNode->pNodes[0] = 0;
	}
	return InsertEntry(pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_HeightFieldCaster

// @f4 0x140063ba0
namespace ns_BSTScatterTableBase_KillTable_void_TESObjectCELL_TESObjectCELL_bool {
// src: PC_PDB_2019 0x140063ba0
// Shared/Havok/HeightFieldCaster.cpp

class TESObjectCELL;

struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;                            // +0x00
    BSTScatterTableEntry* next;         // +0x08
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_Deallocate(char* cbuffer, void* ptr, bool unk);
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
}

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class Fun>
    void KillTable(Fun& aFunctor, bool abFreeMemory)
    {
        typedef typename Traits::EntryType Entry;

        Entry* pEntry = m_pTable;
        if (pEntry)
        {
            unsigned int i = m_uiCapacity;
            while (i-- != 0)
            {
                if (pEntry->next)
                {
                    aFunctor(pEntry->key, pEntry->key);
                    pEntry->next = 0;
                }
                ++pEntry;
            }

            if (abFreeMemory)
            {
                Entry* pTable = m_pTable;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTable, false);
                m_uiCapacity = 0;
                m_pTable = 0;
            }
        }
        else
        {
            m_uiCapacity = 0;
        }

        m_uiFreeCount = m_uiCapacity;
        m_uiFreeTail = m_uiCapacity;
    }

    unsigned int m_uiUnk00;            // +0x00
    unsigned int m_uiCapacity;         // +0x04
    unsigned int m_uiFreeCount;        // +0x08
    unsigned int m_uiFreeTail;         // +0x0C
    typename Traits::EntryType* m_pSentinel; // +0x10
    unsigned long long m_unk18;        // +0x18
    typename Traits::EntryType* m_pTable;    // +0x20
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >,
                              8>
    CellTraits;

typedef BSTScatterTableBase<CellTraits> CellTable;

typedef void CellFunctor(const TESObjectCELL* const&, const TESObjectCELL* const&);

template void CellTable::KillTable<CellFunctor>(CellFunctor& aFunctor, bool abFreeMemory);
}   // namespace ns_BSTScatterTableBase_KillTable_void_TESObjectCELL_TESObjectCELL_bool

// @f4 0x140063c60
namespace ns_BSTBTreePolicy_Search_HeightFieldCaster {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search_HeightFieldCaster(BTreeSearchNode const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor & arFunctor)
{
    BTreeSearchNode const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace ns_BSTBTreePolicy_Search_HeightFieldCaster

// @f4 0x140063ce0
namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster {
struct BaseForm {
    virtual ~BaseForm();
    uint64_t unk08[3];
};

struct BSHandleRefObj {
    virtual ~BSHandleRefObj();
    virtual void DeleteThis();
    volatile long refCount;
};

struct TESRefr : public BaseForm, public BSHandleRefObj {};

struct NiPtr {
    TESRefr* ptr;

    __forceinline NiPtr& operator=(const NiPtr& other) {
        TESRefr* old = ptr;
        TESRefr* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                BSHandleRefObj* refObj = static_cast<BSHandleRefObj*>(old);
                if (((_InterlockedExchangeAdd(&refObj->refCount, -1) - 1) & 0x3FF) == 0) {
                    refObj->DeleteThis();
                }
            }
        }
        return *this;
    }

    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        TESRefr* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry {
    uint64_t key;
    NiPtr value;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, const NiPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_HeightFieldCaster(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value);
};

// src: PC_PDB_2019 0x140063ce0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const NiPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HeightFieldCaster(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster

// @f4 0x140063eb0
namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster_2 {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;

    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_HeightFieldCaster_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x140063eb0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HeightFieldCaster_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_HeightFieldCaster_2

// @f4 0x140063fe0
namespace ns_BSTBTreePolicy_SetAtImpl_HeightFieldCaster {
class BSObjectRef;

bool BSTBTreePolicy_InsertEntryAtRoot_HeightFieldCaster(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor, bool abValue);

// src: PC_PDB_2019 0x140063fe0
bool BSTBTreePolicy_SetAtImpl_HeightFieldCaster(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor)
{
    return BSTBTreePolicy_InsertEntryAtRoot_HeightFieldCaster(apThis, arKey, arValue, apFunctor, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_HeightFieldCaster

// @f4 0x1429a2e90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster {
void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster

// @f4 0x1429a2ea0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2

// @f4 0x1429a2eb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3

// @f4 0x1429a2ec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4

// @f4 0x1429a2ed0
namespace ns_init_CellsWithHiRes {
void atexit_CellsWithHiRes();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_CellsWithHiRes()
{
    return atexit_atonexit(atexit_CellsWithHiRes);
}
}   // namespace ns_init_CellsWithHiRes

// @f4 0x1429a2ee0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HeightFieldCaster {
extern unsigned char EmptyIdentifierSC_HeightFieldCaster[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HeightFieldCaster()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_HeightFieldCaster, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_HeightFieldCaster

// @f4 0x1429a2ef0
namespace ns_init_bhkConvert_fBS2HkScaleSC_HeightFieldCaster {
extern float fHk2BSScaleSC_HeightFieldCaster;
extern float fBS2HkScaleSC_HeightFieldCaster;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_HeightFieldCaster()
{
    fBS2HkScaleSC_HeightFieldCaster = 1.0f / fHk2BSScaleSC_HeightFieldCaster;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HeightFieldCaster

// @f4 0x1429a2f10
namespace ns_init_fsphereRadC {
extern float fstepC;
extern float fsphereRadC;

// Derives one global setting from another at startup.
void init_fsphereRadC()
{
    fsphereRadC = fstepC * 0.5f;
}
}   // namespace ns_init_fsphereRadC

// @f4 0x1429a2f30
namespace ns_init_bhkConvert_vBS2HkScaleSC_HeightFieldCaster {
extern "C" float fBS2HkScaleSC_HeightFieldCaster;
extern "C" float vBS2HkScaleSC_HeightFieldCaster;
extern "C" float vBS2HkScaleSC_m128_f32_1_HeightFieldCaster;
extern "C" float vBS2HkScaleSC_m128_f32_2_HeightFieldCaster;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_HeightFieldCaster()
{
    float v = fBS2HkScaleSC_HeightFieldCaster;
    vBS2HkScaleSC_HeightFieldCaster = v;
    vBS2HkScaleSC_m128_f32_1_HeightFieldCaster = v;
    vBS2HkScaleSC_m128_f32_2_HeightFieldCaster = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HeightFieldCaster

// @f4 0x1429a2f60
namespace ns_init_bhkConvert_vHk2BSScaleSC_HeightFieldCaster {
extern "C" float fHk2BSScaleSC_HeightFieldCaster;
extern "C" float vHk2BSScaleSC_HeightFieldCaster;
extern "C" float vHk2BSScaleSC_m128_f32_1_HeightFieldCaster;
extern "C" float vHk2BSScaleSC_m128_f32_2_HeightFieldCaster;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_HeightFieldCaster()
{
    float v = fHk2BSScaleSC_HeightFieldCaster;
    vHk2BSScaleSC_HeightFieldCaster = v;
    vHk2BSScaleSC_m128_f32_1_HeightFieldCaster = v;
    vHk2BSScaleSC_m128_f32_2_HeightFieldCaster = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HeightFieldCaster

// @f4 0x142b52a10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster

// @f4 0x142b52a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_2

// @f4 0x142b52a30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_3

// @f4 0x142b52a40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_HeightFieldCaster_4

// @f4 0x142b52a50
namespace ns_atexit_CellsWithHiRes {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CellsWithHiRes_at_8;
void BSTScatterTableBase_dtor_HeightFieldCaster(void *object);

void atexit_CellsWithHiRes() { BSTScatterTableBase_dtor_HeightFieldCaster(&CellsWithHiRes_at_8); }
}   // namespace ns_atexit_CellsWithHiRes
