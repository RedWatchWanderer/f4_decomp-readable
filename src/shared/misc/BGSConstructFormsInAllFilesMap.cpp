// Functions of shared/misc/BGSConstructFormsInAllFilesMap in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>
#include "shared/ArrayCount.h"
#include "shared/DispatchView.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/HashTable.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/MapEntry.h"
#include "shared/PoolState.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TableEntry.h"
#include "shared/ScatterEntry.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "types/OffsetData.h"
#include "types/ScrapHeap.h"
#include "types/ConstructFormData.h"
#include "types/TESObjectCELL.h"
#include "types/UnloadedRefData.h"
#include "enums/BSContainer.h"
#include "BSTArray.inl"
#include "BSScrapArray.inl"
#include "BSTScatterTable.h"

// @f4 0x140176400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConstructFormsInAllFilesMap_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConstructFormsInAllFilesMap_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_3917b636_operator_call

// @f4 0x140176450  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructFormsInAllFilesMap_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructFormsInAllFilesMap_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_4b841932_operator_call

// @f4 0x1401764d0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:63
namespace ns_BGSConstructFormsMap_dtor {
extern "C" void BSTScatterTableKernel_NoOpFunctor_ConstructFormData(void* entry, void* value);

struct ConstructFormSlot {
    uint64_t unk00;
    uint64_t value;
    uint64_t unk10;
    ConstructFormSlot* next;
};

struct ConstructFormTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t sentinel;
    ConstructFormSlot* slots;
};

struct ConstructFormMapBase {
    ConstructFormTable table;
    uint64_t unk28;
};

struct BGSConstructFormsMap {
    ConstructFormMapBase base;
    uint32_t iFlags;

    ~BGSConstructFormsMap();
};

extern "C" void BSTScatterTableBase_dtor_ConstructFormData(ConstructFormMapBase* base);

// src: PC_PDB_2019 0x1401764d0
BGSConstructFormsMap::~BGSConstructFormsMap()
{
    ConstructFormSlot* slot = *(ConstructFormSlot**)((uint8_t*)this + 0x28);
    ConstructFormMapBase* scatter = (ConstructFormMapBase*)((uint8_t*)this + 8);
    if (slot) {
        uint32_t remaining = *(uint32_t*)((uint8_t*)scatter + 4);
        if (remaining) {
            ConstructFormSlot* nullSlot = nullptr;
            do {
                --remaining;
                if (slot->next != nullSlot) {
                    BSTScatterTableKernel_NoOpFunctor_ConstructFormData(slot, &slot->value);
                    slot->next = nullSlot;
                }
                ++slot;
            } while (remaining);
        }
    } else {
        *(uint32_t*)((uint8_t*)scatter + 4) = 0;
    }
    uint32_t value = *(uint32_t*)((uint8_t*)scatter + 4);
    *(uint32_t*)((uint8_t*)scatter + 8) = value;
    *(uint32_t*)((uint8_t*)scatter + 0xc) = value;
    BSTScatterTableBase_dtor_ConstructFormData(scatter);
}
}   // namespace ns_BGSConstructFormsMap_dtor

// @f4 0x1401766b0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:109
namespace ns_BGSConstructCellsMap_dtor {
void BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructFormsMap(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructFormsMap(list); }
}   // namespace ns_BGSConstructCellsMap_dtor

// @f4 0x1401766e0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:119
namespace ns_BGSConstructCellsMap_AddCellForm_TESObjectCELL {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_ConstructFormData[];

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(char* marker) : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<Entry*>(marker)) {}

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14017b5c0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase(char* marker) : Kernel(marker) { this->entries = 0; }

    bool GetAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        typename Kernel::Entry* entry = this->Find(this->entries, Traits::Hasher::Hash(key), key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    BSTHashMap(char* marker) : table(marker) {}

    bool GetAt(const K& key, V& value) { return table.GetAt(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESWorldSpace;


// The key of a cell: its column and row, sixteen bits each.
inline unsigned int CellKey(int cellX, int cellY)
{
    return (static_cast<short>(cellX) << 16) | static_cast<unsigned short>(cellY);
}

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& x, int& y) const;
    // An interior cell's form number, or an exterior cell's position.
    unsigned int GetKey() const
    {
        if (IsInterior())
            return iFormID;
        int icellX;
        int icellY;
        GetDataXandY(icellX, icellY);
        return CellKey(icellX, icellY);
    }
    bool IsInterior() const { return (sCellFlags & 1) != 0; }

    uint64_t unk20[4];
    unsigned short sCellFlags;
};

class BGSConstructFormsMap : public BSTHashMap<unsigned int, TESForm*> {
public:
    BGSConstructFormsMap() : BSTHashMap<unsigned int, TESForm*>(BSTScatterTableKernel_deadbeef_ConstructFormData), iFlags(0) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddForm(TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    unsigned int iFlags;
};

class BGSConstructCellsMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

// src: PC_PDB_2019 0x1401766e0
void BGSConstructCellsMap::AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    unsigned int icellID = apCell->GetKey();

    BGSConstructFormsMap* pformsMap;
    if (!GetAt(icellID, pformsMap)) {
        pformsMap = new BGSConstructFormsMap;
        SetAt(icellID, pformsMap);
    }
    if (apCell == apForm)
        pformsMap->iFlags |= aiFlags | 1;
    else
        pformsMap->AddForm(apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructCellsMap_AddCellForm_TESObjectCELL

// @f4 0x140176aa0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:221
namespace ns_BGSConstructCellSubBlocksMap_dtor {
void BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructCellsMap(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructCellsMap(list); }
}   // namespace ns_BGSConstructCellSubBlocksMap_dtor

// @f4 0x140176e70  shared/misc/BGSConstructFormsInAllFilesMap.cpp:272
namespace ns_BGSConstructCellBlocksMap_dtor {
void BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(list); }
}   // namespace ns_BGSConstructCellBlocksMap_dtor

// @f4 0x140177370  shared/misc/BGSConstructFormsInAllFilesMap.cpp:351
namespace ns_BGSConstructCellBlocksMap_GetFormMapFlag {
struct BGSConstructFormsMap { char pad00[0x30]; unsigned int iFlags; };   // the members used here
struct BGSConstructCellBlocksMap { char pad00[0x30]; BGSConstructFormsMap* pPersistentCell; };   // the members used here

struct MaskSearch {
  uint32_t uiFlags;
  bool bFound;
};
extern void BSTScatterTableBase_ForEachImpl_BGSConstructCellSubBlocksMap(void *entries, MaskSearch *search);
// src: reasoned search for any requested flag in the cached entry or collection.
bool HasAnyRequestedEntryFlag(BGSConstructCellBlocksMap* owner, uint32_t aiFlags) {
  BGSConstructCellBlocksMap* data = owner;
  BGSConstructFormsMap* entry = data->pPersistentCell;
  if (entry && (entry->iFlags & aiFlags))
    return true;
  MaskSearch search = {aiFlags, false};
  BSTScatterTableBase_ForEachImpl_BGSConstructCellSubBlocksMap(reinterpret_cast<uint8_t*>(data) + 8, &search);
  return search.bFound;
}
}   // namespace ns_BGSConstructCellBlocksMap_GetFormMapFlag

// @f4 0x1401773e0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:372
namespace ns_BGSConstructWorldSpacesMap_dtor {
void BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructCellBlocksMap(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructCellBlocksMap(list); }
}   // namespace ns_BGSConstructWorldSpacesMap_dtor

// @f4 0x1401777a0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:426
namespace ns_BGSConstructFormsInFileMap_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BGSConstructFormsInFileMap;
struct BGSConstructCellBlocksMap;
struct BGSConstructWorldSpacesMap;

struct BGSConstructFormsInFileMap
{
    ~BGSConstructFormsInFileMap();
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    BGSConstructCellBlocksMap* pInteriorCells; // +0x30
    BGSConstructWorldSpacesMap* pWorldSpaces; // +0x38
};

struct BGSConstructCellBlocksMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct BGSConstructWorldSpacesMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer(void*, void*, unsigned char);
void* BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(void*, void*, unsigned char);
void* BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructCellBlocksMap(void*);
void* BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(void*);
void BSTScatterTableBase_dtor_BGSConstructFormsMap(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

// src: PC_PDB_2019 0x1401777a0
BGSConstructFormsInFileMap::~BGSConstructFormsInFileMap()
{
    {
        __int64 tmp;
        BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(&this->m8, &tmp, 1);
        void* value7 = this->pInteriorCells;
        if (this->pInteriorCells != 0)
        {
            BGSConstructCellBlocksMap* value2 = this->pInteriorCells;
            BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(&this->pInteriorCells->m8, &tmp, 1);
            BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(&value2->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
            value7 = value2;
        }
        void* value13 = this->pWorldSpaces;
        if (this->pWorldSpaces != 0)
        {
            BGSConstructWorldSpacesMap* value8 = this->pWorldSpaces;
            BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer(&this->pWorldSpaces->m8, &tmp, 1);
            BSTScatterTableBase_dtor_BGSConstructCellBlocksMap(&value8->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value8, 0);
            value13 = value8;
        }
    }
    BSTScatterTableBase_dtor_BGSConstructFormsMap(&this->m8);
}
}   // namespace ns_BGSConstructFormsInFileMap_dtor

// @f4 0x140177c30  shared/misc/BGSConstructFormsInAllFilesMap.cpp:513
namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern uint32_t BSTScatterTableKernel_deadbeef_BGSConstructCellSubBlocksMap;
extern uint32_t BSTScatterTableKernel_deadbeef_BGSConstructCellBlocksMap;

struct TESObjectCELL {
    uint64_t unk000;
    uint64_t SourceFiles;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t strFullName;
    uint64_t GrassCreateLock;
    uint64_t GrassTaskLock;
    uint8_t flags;
};

struct BGSConstructWorldSpacesMap {
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BGSConstructWorldSpacesMap() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_BGSConstructCellBlocksMap), pTable(0) {}
    explicit BGSConstructWorldSpacesMap(uint32_t* table) : uiSize(0), uiFree(0), uiLastFree(0), pTable(0) { pTerminator = table; }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint32_t* pTerminator;
    uint64_t unk20;
    uint64_t pTable;
};

// The extra state of the first collector.
struct Unknown_FirstState {
    Unknown_FirstState() : unk00(0), unk08(false) {}

    uint64_t unk00;
    bool unk08;
};

struct BGSConstructCellBlocksMap : public BGSConstructWorldSpacesMap {
    BGSConstructCellBlocksMap() : BGSConstructWorldSpacesMap(&BSTScatterTableKernel_deadbeef_BGSConstructCellSubBlocksMap) {}

    Unknown_FirstState unk30;
};

void BGSConstructCellBlocksMap_AddCellForm(BGSConstructCellBlocksMap* first, TESObjectCELL* arg, void* data, uint32_t arg3, uint32_t arg4);
void BGSConstructWorldSpacesMap_AddCellForm_TESObjectCELL(BGSConstructWorldSpacesMap* second, TESObjectCELL* arg, void* data, uint32_t arg3, uint32_t arg4);

class BGSConstructFormsInFileMap {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t pTerminator;
    uint64_t unk020;
    uint64_t pTable;
    BGSConstructCellBlocksMap* pInteriorCells;
    BGSConstructWorldSpacesMap* pWorldSpaces;
    uint32_t iCount;

    void BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL(TESObjectCELL* arg, TESForm* data, uint32_t arg3, uint32_t arg4);
};

// Hands the entry to the first or the second collector by its flag, creating the collector on first use.
void BGSConstructFormsInFileMap::BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL(TESObjectCELL* apCell, TESForm* apForm, uint32_t aiFormID, uint32_t aiFlags)
{
    if (apCell->flags & 1) {
        if (!pInteriorCells) {
            pInteriorCells = new BGSConstructCellBlocksMap;
        }
        BGSConstructCellBlocksMap_AddCellForm(pInteriorCells, apCell, apForm, aiFormID, aiFlags);
    } else {
        if (!pWorldSpaces) {
            pWorldSpaces = new BGSConstructWorldSpacesMap;
        }
        BGSConstructWorldSpacesMap_AddCellForm_TESObjectCELL(pWorldSpaces, apCell, apForm, aiFormID, aiFlags);
    }
    ++iCount;
}
}   // namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL

// @f4 0x140177d80  shared/misc/BGSConstructFormsInAllFilesMap.cpp:540
namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESWorldSpace {
struct Entry;
struct TESWorldSpace;
struct EntryContext;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern Entry BSTScatterTableKernel_deadbeef_BGSConstructCellBlocksMap;

struct BGSConstructWorldSpacesMap
{
    void* allocatorContext;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t nextFree;
    Entry* sentinel;
    void* allocator;
    Entry* buckets;

    BGSConstructWorldSpacesMap() throw()
        : capacity(0), freeSlots(0), nextFree(0), sentinel(&BSTScatterTableKernel_deadbeef_BGSConstructCellBlocksMap), buckets(0)
    {
    }
};

struct BGSConstructFormsInFileMap
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t pTerminator;
    uint64_t unknown20;
    uint64_t pTable;
    uint64_t pInteriorCells;
    BGSConstructWorldSpacesMap* pWorldSpaces;
    uint32_t iCount;
    void AddCellForm(TESWorldSpace* source, int first, int last, EntryContext* context, uint32_t flags, uint32_t mode);
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BGSConstructWorldSpacesMap_AddCellForm_TESWorldSpace(BGSConstructWorldSpacesMap* index, TESWorldSpace* source, uint32_t first, uint32_t last,
    EntryContext* context, uint32_t flags, uint32_t mode);

inline void* AllocateIndex(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

void BGSConstructFormsInFileMap::AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY,
    EntryContext* apForm, uint32_t aiFormID, uint32_t aiFlags)
{
    if (!pWorldSpaces)
    {
        void* memory = AllocateIndex(sizeof(BGSConstructWorldSpacesMap));
        pWorldSpaces = new (memory) BGSConstructWorldSpacesMap;
    }
    BGSConstructWorldSpacesMap_AddCellForm_TESWorldSpace(pWorldSpaces, apWorldSpace, aiCellX, aiCellY, apForm, aiFormID, aiFlags);
    ++iCount;
}
}   // namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESWorldSpace

// @f4 0x140178a80  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1106
namespace ns_BGSConstructedForms_Clear {
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);

struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" void BGSConstructedForms_Clear(BSTArrayHeapAllocator* self)
{
    uint64_t count = 3;
    BSTArrayHeapAllocator* p = self;
    do {
        if (p->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(p);
            p->size = 0;
        }
        p = reinterpret_cast<BSTArrayHeapAllocator*>(reinterpret_cast<uint8_t*>(p) + 0x18);
    } while (--count);
}
}   // namespace ns_BGSConstructedForms_Clear

// @f4 0x140178ad0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1114
namespace ns_BGSConstructedForms_AddFormData {
extern "C" void BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(void* self, void* arg);

struct BGSConstructedForms {
    uint8_t unk00[0x18];
    uint8_t unk18[0x18];
    uint8_t unk30[0x8];
};

extern "C" void BGSConstructedForms_AddFormData(BGSConstructedForms* self, ConstructFormData* arFormData)
{
    void* obj = arFormData->pForm;
    void* result = reinterpret_cast<TESForm*>(obj)->IsReference();
    if (result != nullptr) {
        BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(self->unk30, arFormData);
        return;
    }
    TESForm* inner = arFormData->pForm;
    uint8_t type = inner->cFormType;
    if (type == 0x3f || type == 0x4a) {
        BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(self->unk18, arFormData);
    } else {
        BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(self, arFormData);
    }
}
}   // namespace ns_BGSConstructedForms_AddFormData

// @f4 0x140178b50  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1141
namespace ns_BGSConstructedForms_FindForm {
extern "C" bool FindFormID(const void* entry, uint32_t value);

struct Entry {
    uint8_t unk00[0x10];
};

struct BGSConstructedForms {
    Entry* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool BGSConstructedForms_FindForm(BGSConstructedForms* self, uint32_t aiFormID)
{
    for (uint32_t i = 0; i < 3; ++i) {
        uint32_t count = self->count;
        uint32_t idx = 0xFFFFFFFFU;
        for (uint32_t j = 0; j < count && idx == 0xFFFFFFFFU; ++j) {
            if (FindFormID(&self->data[j], aiFormID)) {
                idx = j;
            }
        }
        if (idx != 0xFFFFFFFFU) {
            return true;
        }
        self = reinterpret_cast<BGSConstructedForms*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    }
    return false;
}
}   // namespace ns_BGSConstructedForms_FindForm

// @f4 0x140178be0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1160
namespace ns_BGSConstructFormsInAllFilesMap_ctor {
struct HeapArrayStorage
{
    void* pBuffer;
    uint32_t iAllocSize;
};

struct HeapArraySize
{
    uint32_t iSize;
};

struct BGSConstructedForms
{
    HeapArrayStorage storage;
    HeapArraySize size;
};

struct HashEntry;

struct EntryIndex
{
    uint64_t tableReserved;
    uint32_t hashReserved;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t lastFreeSlot;
    const HashEntry* chainEnd;
    uint64_t allocatorReserved;
    HashEntry* entries;
};

struct BGSConstructFormsInAllFilesMap
{
    EntryIndex index;
    BGSConstructedForms ConstructedForms[3];
    uint32_t iCount;
};

extern const HashEntry BSTScatterTableKernel_deadbeef_BGSConstructFormsInFileMap;

HeapArrayStorage* BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage);
HeapArraySize* BSTArrayBase_ctor(HeapArraySize* size);

inline void InitializeArray(BGSConstructedForms& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

BGSConstructFormsInAllFilesMap* BGSConstructFormsInAllFilesMap_ctor(BGSConstructFormsInAllFilesMap* collection)
{
    collection->index.capacity = 0;
    collection->index.freeSlots = 0;
    collection->index.lastFreeSlot = 0;
    collection->index.chainEnd = &BSTScatterTableKernel_deadbeef_BGSConstructFormsInFileMap;
    collection->index.entries = 0;

    BGSConstructedForms* group = collection->ConstructedForms;
    const int groupCount = sizeof(collection->ConstructedForms) / sizeof(*group);
    for (int remaining = groupCount - 1; remaining >= 0; --remaining, ++group)
        InitializeArray(*group);

    collection->iCount = 0;
    return collection;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_ctor

// @f4 0x140178cd0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1170
namespace ns_BGSConstructFormsInAllFilesMap_Clear {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Empties the array and frees its buffer.
    void Clear()
    {
        if (Allocator::data)
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

class TESFile;

// src: PC_PDB_2019 (BGSConstructFormsInFileMap)
class BGSConstructFormsInFileMap
{
public:
    ~BGSConstructFormsInFileMap();

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (BSTHashMap<const TESFile*, BGSConstructFormsInFileMap*>: the capacity at 0x0c, the free count at 0x10,
// the last free index at 0x14, the entries at 0x28; an entry owns its map)
class BSTHashMap
{
public:
    struct Entry
    {
        const TESFile* Key;                   // 0x00
        BGSConstructFormsInFileMap* Value;    // 0x08
        Entry* pNext;                          // 0x10
    };

    char cData00[0x0c];
    unsigned int uiSize;   // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    char cData18[0x28 - 0x18];
    Entry* pTable;           // 0x28
};

// src: PC_PDB_2019 (BGSConstructFormsInAllFilesMap: the maps by file, three form lists at 0x30, a count at 0x78)
class BGSConstructFormsInAllFilesMap
{
public:
    void Clear();

    BSTHashMap kFileMaps;       // 0x00
    BSTArray<TESForm*> ConstructedForms[3];            // 0x30
    unsigned int iCount;                    // 0x78
};

// Forgets every file's construct forms.
// src: PC_PDB_2019 0x140178cd0
void BGSConstructFormsInAllFilesMap::Clear()
{
    if (kFileMaps.pTable)
    {
        BSTHashMap::Entry* pEntry = kFileMaps.pTable;
        unsigned int uiRemaining = kFileMaps.uiSize;
        while (uiRemaining--)
        {
            if (pEntry->pNext)
            {
                BGSConstructFormsInFileMap* pMap = pEntry->Value;
                delete pMap;
                pEntry->pNext = 0;
            }
            ++pEntry;
        }
    }
    else
        kFileMaps.uiSize = 0;
    kFileMaps.uiFree = kFileMaps.uiSize;
    kFileMaps.uiLastFree = kFileMaps.uiSize;
    for (unsigned int i = 0; i < 3; ++i)
        ConstructedForms[i].Clear();
    iCount = 0;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_Clear

// @f4 0x1401791d0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1247
namespace ns_BGSConstructFormsInAllFilesMap_AddReference_TESWorldSpace {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_BGSConstructFormsMap[];   // the end-of-chain marker of every scatter table

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel() : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<Entry*>(BSTScatterTableKernel_deadbeef_BGSConstructFormsMap)) {}

    Entry* GetEntry(Entry* table, unsigned int hash) { return table + (hash & (size - 1)); }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14017b8d0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() { this->entries = 0; }

    bool GetAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        typename Kernel::Entry* entry = this->Find(this->entries, Traits::Hasher::Hash(key), key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) { return table.GetAt(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESFile;

class TESWorldSpace;

class BGSConstructFormsMap;

class BGSConstructFormsInFileMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructFormsInFileMap() : pInteriorCells(0), pWorldSpaces(0), iCount(0) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    uint64_t pInteriorCells;
    uint64_t pWorldSpaces;
    unsigned int iCount;
};

class BGSConstructFormsInAllFilesMap : public BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> {
public:
    void AddReference(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, unsigned int aiRefID, unsigned int aiFlags);

protected:
    TESFile* GetFileForFormID(unsigned int aiFormID) const;

public:

    uint64_t ConstructedForms[9];
    unsigned int iCount;
};

// src: PC_PDB_2019 0x1401791d0
void BGSConstructFormsInAllFilesMap::AddReference(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, unsigned int aiRefID, unsigned int aiFlags)
{
    if (apWorldSpace) {
        TESFile* pfile = GetFileForFormID(aiRefID);
        if (pfile) {
            BGSConstructFormsInFileMap* pformsInFileMap;
            if (!GetAt(pfile, pformsInFileMap)) {
                pformsInFileMap = new BGSConstructFormsInFileMap;
                SetAt(pfile, pformsInFileMap);
            }
            pformsInFileMap->AddCellForm(apWorldSpace, aiCellX, aiCellY, 0, aiRefID, aiFlags);
            ++iCount;
        }
    }
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_AddReference_TESWorldSpace

// @f4 0x1401793e0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1277
namespace ns_BGSConstructFormsInAllFilesMap_AddReference_UnloadedRefData {
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad00[0x1a];
    uint8_t cFormType;   // 0x3f cell, 0x4a worldspace
};

class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {};


class BGSConstructFormsInAllFilesMap {
public:
    void AddReference(TESObjectCELL* apCell, uint32_t aiRefID, uint32_t aiFlags);
    void AddReference(TESWorldSpace* apWorld, int32_t aiCellX, int32_t aiCellY, uint32_t aiRefID, uint32_t aiFlags);
    void AddReference(const UnloadedRefData* apUnloadedRefData, uint32_t aiFlags);

    uint8_t hashMap[0x30];
    uint8_t ConstructedForms[0x48];
    uint32_t iCount;
};

// src: PC_PDB_2019 0x1401793e0
void BGSConstructFormsInAllFilesMap::AddReference(const UnloadedRefData* apUnloadedRefData, uint32_t aiFlags)
{
    TESForm* pspace = TESForm::GetFormByNumericID(apUnloadedRefData->iParentSpaceID);
    if (pspace) {
        if (pspace->cFormType == 0x3f) {
            AddReference(static_cast<TESObjectCELL*>(pspace), apUnloadedRefData->iRefID, aiFlags);
        } else if (pspace->cFormType == 0x4a) {
            uint32_t uiCellKey = apUnloadedRefData->uiCellKey;
            AddReference(static_cast<TESWorldSpace*>(pspace), static_cast<int16_t>(uiCellKey >> 16), static_cast<int16_t>(uiCellKey),
                         apUnloadedRefData->iRefID, aiFlags);
        }
    }
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_AddReference_UnloadedRefData

// @f4 0x140179470  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1348
namespace ns_BGSConstructFormsInAllFilesMap_ConstructForms {

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

// The array type with its iteration helpers.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<T*>(data);
    }
    T* end() const
    {
        if (!size)
            return 0;
        return static_cast<T*>(data) + size;
    }
};

class BGSConstructedForms {
public:
    void SetAllocSize(unsigned int size);
    template <class F>
    void ForEach(F& function) const;

    BSTArray<ConstructFormData> FormsArray[3];
};

struct ConstructFormsFunctor {
    ConstructFormsFunctor(BGSConstructedForms& forms) : rForms(&forms) {}

    BGSConstructedForms* rForms;
};

void BSTScatterTableBase_ForEachImpl_TESFile(void* table, ConstructFormsFunctor& functor);
BSContainer::ForEachResult CallInitItem(const ConstructFormData& data);

struct ThreadFlags {
    unsigned int bSkip : 1;
    unsigned int unk01 : 31;
};
extern __declspec(thread) ThreadFlags BGSSaveLoadGame_iThreadSpecificFlags;
extern __declspec(thread) bool TESDataHandler_bSaveLoad;

class BGSConstructFormsInAllFilesMap {
public:
    void ConstructForms(bool abStillLoading);
    static void InitConstructedForm(const ConstructFormData& data, bool stillLoading);

    uint64_t unk00;
    uint64_t table[5];
    BGSConstructedForms ConstructedForms;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140179470
void BGSConstructFormsInAllFilesMap::ConstructForms(bool abStillLoading)
{
    bool wasClear = !BGSSaveLoadGame_iThreadSpecificFlags.bSkip;
    BGSSaveLoadGame_iThreadSpecificFlags.bSkip = true;
    ConstructedForms.SetAllocSize(iCount);
    bool saved = TESDataHandler_bSaveLoad;
    TESDataHandler_bSaveLoad = true;
    ConstructFormsFunctor functor(ConstructedForms);
    BSTScatterTableBase_ForEachImpl_TESFile(table, functor);
    TESDataHandler_bSaveLoad = saved;
    ConstructedForms.ForEach(CallInitItem);
    for (int i = 0; i < 3; ++i) {
        ConstructFormData* it = ConstructedForms.FormsArray[i].begin();
        ConstructFormData* end = ConstructedForms.FormsArray[i].end();
        for (; it != end; ++it)
            InitConstructedForm(*it, abStillLoading);
    }
    if (!wasClear)
        BGSSaveLoadGame_iThreadSpecificFlags.bSkip = true;
    else
        BGSSaveLoadGame_iThreadSpecificFlags.bSkip = false;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_ConstructForms

// @f4 0x140179780  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1434
namespace ns_BGSConstructFormsInAllFilesMap_GetFileForFormID {
// src: PC_PDB_2019 0x140179780

class TESFile;

// Form lookup and the file that owns a form.  src: PC_PDB_2019 (callees)
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t aiFormID);
    TESFile* GetFile(int32_t aiFileIndex);
};

// A loaded plugin file.  src: PC_PDB_2019 (callees)
class TESFile {
public:
    static TESFile* GetFileForTempID(uint32_t aiFormID);
};

// One dynamic array of TESFile pointers as TESDataHandler stores it: the
// allocator's block first, the element count after it.
struct TESFileArray {
    TESFile** data;      // 0x00
    uint32_t capacity;   // 0x08
    uint32_t unk0C;      // 0x0C
    uint32_t size;       // 0x10
};

// Stand-in for TESDataHandler with only the two mod-file arrays this function
// reads.  src: PC_PDB_2019 (data_names)
class TESDataHandler {
public:
    uint8_t unk0000[0xFC0];
    TESFileArray loadedMods;       // 0xFC0
    TESFileArray loadedLightMods;  // 0xFD8
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // TESDataHandler::GetSingleton::singleton

class BGSConstructFormsInAllFilesMap {
protected:
    TESFile* GetFileForFormID(uint32_t aiFormID) const;
};

TESFile* BGSConstructFormsInAllFilesMap::GetFileForFormID(uint32_t aiFormID) const
{
    TESForm* pform = TESForm::GetFormByNumericID(aiFormID);
    if (pform)
        return pform->GetFile(-1);

    uint32_t modIndex = aiFormID >> 24;
    if (modIndex == 0) {
        TESFile* tempFile = TESFile::GetFileForTempID(aiFormID);
        if (tempFile)
            return tempFile;
    }

    TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;

    if (modIndex == 0xFE) {
        uint32_t lightIndex = (aiFormID >> 12) & 0xFFF;
        if (lightIndex < dataHandler->loadedLightMods.size)
            return dataHandler->loadedLightMods.data[lightIndex];
    } else if (modIndex < dataHandler->loadedMods.size) {
        return dataHandler->loadedMods.data[modIndex];
    }

    return NULL;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_GetFileForFormID

// @f4 0x140179840  game/ai/AIProcess.h:1380
namespace ns_BGSConstructFormsInAllFilesMap_lambda_5cd39af8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSConstructFormsInAllFilesMap_lambda_5cd39af8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_5cd39af8_operator_call

// @f4 0x140179870  game/ai/AIProcess.h:1395
namespace ns_BGSConstructFormsInAllFilesMap_lambda_404f0cfd_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSConstructFormsInAllFilesMap_lambda_404f0cfd_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_404f0cfd_operator_call

// @f4 0x140179890  shared/misc/BGSConstructFormsInAllFilesMap.cpp:44
namespace ns_IsReferencePersistent {
// Stand-in for the reference object; only the flag byte at +0x18 is observed.
class TESObjectREFR {
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    volatile unsigned char flags18;

    // True when bit 1 of the flag byte is set.
    bool isBlendBit() const { unsigned char c = (unsigned char)(flags18 >> 1); return (c & 1) != 0; }
};

extern bool TESObjectREFR_GetPermanentlyPersistent(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x140179890
bool IsReferencePersistent(TESObjectREFR* apRef)
{
    return TESObjectREFR_GetPermanentlyPersistent(apRef) && !apRef->isBlendBit();
}
}   // namespace ns_IsReferencePersistent

// @f4 0x1401798f0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1135
namespace ns_FindFormID {

// Reasoned: whether the referenced data has the id.
struct ConstructFormData
{
    TESForm* pForm;
    bool FindFormID(uint32_t id) const;
};

bool ConstructFormData::FindFormID(uint32_t auiFormID) const
{
    return pForm->iFormID == auiFormID;
}
}   // namespace ns_FindFormID

// @f4 0x140179910  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1329
namespace ns_CallInitItem {
uint64_t TESForm_InitItem(uint64_t);

uint32_t CallInitItem(const ConstructFormData* arFormData)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(arFormData->pForm);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 3)) & 1) != 0) {
        return BSContainer::Continue;
    }
    TESForm_InitItem(value1);
    return BSContainer::Continue;
}
}   // namespace ns_CallInitItem

// @f4 0x140179950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConstructFormsInAllFilesMap_lambda_3f062803_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConstructFormsInAllFilesMap_lambda_3f062803_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_3f062803_operator_call

// @f4 0x1401799d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSConstructFormsInAllFilesMap_lambda_d99692b1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSConstructFormsInAllFilesMap_lambda_d99692b1_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_d99692b1_operator_call

// @f4 0x140179a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructFormsInAllFilesMap_lambda_72f7b464_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSConstructFormsInAllFilesMap_lambda_72f7b464_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_72f7b464_operator_call

// @f4 0x140179a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructFormsInAllFilesMap_lambda_72f7b464_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSConstructFormsInAllFilesMap_lambda_72f7b464_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_72f7b464_helper_func_cdecl

// @f4 0x140179b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructFormsInAllFilesMap_lambda_985cba07_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructFormsInAllFilesMap_lambda_985cba07_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_985cba07_operator_call

// @f4 0x140179b60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSConstructFormsInAllFilesMap_lambda_985cba07_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSConstructFormsInAllFilesMap_lambda_985cba07_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_985cba07_helper_func_cdecl

// @f4 0x140179c00  game/ai/AIProcess.h:1441
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}

// @f4 0x140179c40  game/ai/AIProcess.h:1453
namespace ns_BGSConstructFormsInAllFilesMap_lambda_ae8c45bd_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSConstructFormsInAllFilesMap_lambda_ae8c45bd_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_ae8c45bd_operator_call

// @f4 0x140179c80  game/ai/AIProcess.h:1441
namespace ns_BGSConstructFormsInAllFilesMap_lambda_05e086ff_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSConstructFormsInAllFilesMap_lambda_05e086ff_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_lambda_05e086ff_operator_call

// @f4 0x140179cb0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:201
namespace ns_GetFlagFunctor_operator_call_BGSConstructCellSubBlocksMap {
struct FlaggedObject
{
    uint8_t  unk00;
    uint8_t  unk01;
    uint8_t  unk02;
    uint8_t  unk03;
    uint8_t  bFound;
};

void BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap(void* arg, FlaggedObject* self);

bool GetFlagFunctor_operator_call_BGSConstructCellSubBlocksMap(FlaggedObject* self, void* unusedTag, void* apMap)
{
    char* data = (char*)apMap + 8;
    BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap(data, self);

    uint8_t value = self->bFound;
    return value == 0;
}
}   // namespace ns_GetFlagFunctor_operator_call_BGSConstructCellSubBlocksMap

// @f4 0x140179ce0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:201
namespace ns_GetFlagFunctor_operator_call_BGSConstructCellsMap {
struct FlaggedObject
{
    uint8_t  unk00;
    uint8_t  unk01;
    uint8_t  unk02;
    uint8_t  unk03;
    uint8_t  bFound;
};

void BSTScatterTableBase_ForEachImpl_BGSConstructFormsMap(void* arg, FlaggedObject* self);

bool GetFlagFunctor_operator_call_BGSConstructCellsMap(FlaggedObject* self, void* unusedTag, void* apMap)
{
    char* data = (char*)apMap + 8;
    BSTScatterTableBase_ForEachImpl_BGSConstructFormsMap(data, self);

    uint8_t value = self->bFound;
    return value == 0;
}
}   // namespace ns_GetFlagFunctor_operator_call_BGSConstructCellsMap

// @f4 0x140179d10  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_TESFile_BGSConstructFormsInAllFilesMap {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESFile_BGSConstructFormsInAllFilesMap: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESFile_BGSConstructFormsInAllFilesMap(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESFile_BGSConstructFormsInAllFilesMap

// @f4 0x140179d30  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESFile_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESFile_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESFile_BSIntToType

// @f4 0x140179ef0  bscore/bstarrayalg.h:197
namespace ns_Find_ConstructFormData {
struct BSTArray_ConstructFormData {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
};

extern "C" int32_t Find_ConstructFormData(BSTArray_ConstructFormData* arArray, void* arValue, uint32_t aiStartIndex, bool (*arFunctor)(void*, uint32_t))
{
    uint32_t isize = arArray->iSize;
    unsigned int iretIndex = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < isize; ++i) {
        if (iretIndex != 0xFFFFFFFF) break;
        uint32_t value = *reinterpret_cast<uint32_t*>(arValue);
        void* element = reinterpret_cast<uint8_t*>(arArray->pBuffer) + (static_cast<uint64_t>(i) << 4);
        if (arFunctor(element, value)) {
            iretIndex = i;
        }
    }
    return iretIndex;
}
}   // namespace ns_Find_ConstructFormData

// @f4 0x140179f60  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_ForEachResult {
struct Item
{
    uint64_t first;
    uint64_t second;
};

struct ItemArray
{
    Item* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item* begin() { return size == 0 ? 0 : data; }
    Item* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_ForEachResult(int (*visitor)(Item*));
};

int ItemArray::BSTArray_ForEach_ForEachResult(int (*functor)(Item*))
{
    Item* it = begin();
    Item* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = functor(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ForEachResult

// @f4 0x140179fd0  shared/misc/BGSConstructFormsInAllFilesMap.h:191
namespace ns_BGSConstructedForms_ForEach {

template <class T>
struct BSTArray_ForEach : BSTArrayHeapAllocator {
    BSTArrayBase base;
    uint32_t pad14;
    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

class BGSConstructedForms {
public:
    BSTArray_ForEach<ConstructFormData> FormsArray[3];
    template <class F> void ForEach(F& arFunctor) const;
};

// src: PC_PDB_2019 0x140179fd0
template <>
void BGSConstructedForms::ForEach<BSContainer::ForEachResult (const ConstructFormData&)>(BSContainer::ForEachResult (&arFunctor)(const ConstructFormData&)) const
{
    for (int i = 0; i < 3; i++) {
        BSTArray_ForEach<ConstructFormData>& arr = const_cast<BSTArray_ForEach<ConstructFormData>&>(FormsArray[i]);
        ConstructFormData* it = arr.begin();
        ConstructFormData* last = arr.end();
        for (; it != last; ++it) {
            if (arFunctor(*it) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace ns_BGSConstructedForms_ForEach

// @f4 0x14017a0a0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_InitReconstructedFormFunctor {
struct InitReconstructedFormFunctor { bool bStillLoading; };   // the members used here

struct Element
{
    uint8_t unknown000[0x10];
};

void BGSConstructFormsInAllFilesMap_InitConstructedForm(Element* element, uint8_t value);

struct BSTArray_ConstructFormData
{
    Element* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_ForEach_InitReconstructedFormFunctor(const BSTArray_ConstructFormData* array, const InitReconstructedFormFunctor* functor)
{
    uint32_t count = array->iSize;
    Element* last = 0;
    Element* first = last;
    if (count != 0)
    {
        first = array->pBuffer;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        BGSConstructFormsInAllFilesMap_InitConstructedForm(element, functor->bStillLoading);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_InitReconstructedFormFunctor

// @f4 0x14017a100  shared/misc/BGSConstructFormsInAllFilesMap.h:191
namespace ns_BGSConstructedForms_ForEach_InitReconstructedFormFunctor {
struct ObjectReference;
struct UpdateContext;

struct ReferenceEntry
{
    ObjectReference* pForm;
    UpdateContext* context;
};

struct ReferenceStorage
{
    ReferenceEntry* pBuffer;
    uint32_t iAllocSize;
};

struct BSTArray_ConstructFormData
{
    ReferenceStorage storage;
    uint32_t iSize;

    ReferenceEntry* Begin() const
    {
        return iSize == 0 ? 0 : storage.pBuffer;
    }

    ReferenceEntry* End() const
    {
        return iSize == 0 ? 0 : storage.pBuffer + iSize;
    }
};

void BGSConstructFormsInAllFilesMap_InitConstructedForm(ReferenceEntry* entry, bool enabled);

struct BGSConstructedForms
{
    BSTArray_ConstructFormData FormsArray[3];

    void BGSConstructedForms_ForEach_InitReconstructedFormFunctor(const bool& enabled);
};

void BGSConstructedForms::BGSConstructedForms_ForEach_InitReconstructedFormFunctor(const bool& arFunctor)
{
    for (size_t index = 0; index < 3; ++index)
    {
        BSTArray_ConstructFormData* group = &FormsArray[index];
        ReferenceEntry* entry = group->Begin();
        ReferenceEntry* end = group->End();
        for (; entry != end; ++entry)
            BGSConstructFormsInAllFilesMap_InitConstructedForm(entry, arFunctor);
    }
}
}   // namespace ns_BGSConstructedForms_ForEach_InitReconstructedFormFunctor

// @f4 0x14017a190  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_TESFile {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// A plugin file.  src: RTTI
class TESFile {
public:
    // TESFile::GetThreadSafeFile  // src: modding community (Buffout 4 PDB)
    TESFile* GetThreadSafeFile(uint32_t bufferSize);
};

// The forms that were constructed.  src: modding community (Buffout 4 PDB, name)
class BGSConstructedForms;

// The forms to construct in one file.  src: modding community (Buffout 4 PDB, name)
class BGSConstructFormsInFileMap {
public:
    // BGSConstructFormsInFileMap::ConstructForms  // src: modding community (Buffout 4 PDB)
    void ConstructForms(TESFile* file, BGSConstructedForms* forms);
};

// A hash table: files to the forms to construct in them.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FileMapTable {
public:
    struct Entry {
        TESFile* Key;
        BGSConstructFormsInFileMap* Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::ConstructFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_TESFile(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace {
// Constructs the forms of each file.  src: modding community (Buffout 4 PDB, name)
struct ConstructFormsFunctor {
    BSContainer::ForEachResult operator()(TESFile*& file, BGSConstructFormsInFileMap*& map)
    {
        BGSConstructFormsInFileMap* fileMap = map;
        fileMap->ConstructForms(file->GetThreadSafeFile(0x4000), forms);
        return BSContainer::Continue;
    }

    BGSConstructedForms* forms;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FileMapTable::BSTScatterTableBase_ForEachImpl_TESFile<ConstructFormsFunctor>(ConstructFormsFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_TESFile

// @f4 0x14017a240  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructCellSubBlocksMap {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


namespace {
struct GetFlagFunctor;
}

// The cells to construct in one sub-block.  src: modding community (Buffout 4 PDB, name)
class BGSConstructCellsMap;

// A hash table: ids to cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CellsTable {
public:
    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    void BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap(GetFlagFunctor& functor);

    uint8_t data[0x30];
};

// The sub-blocks of the cells to construct.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its
// table at +8)
class BGSConstructCellSubBlocksMap {
public:
    uint64_t pad00;
    CellsTable cells;
};

// A hash table: cell ids to their sub-block maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class SubBlockTable {
public:
    struct Entry {
        uint32_t Key;
        BGSConstructCellSubBlocksMap* Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSConstructCellSubBlocksMap(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace {
// Looks for a flag in the cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t& id, BGSConstructCellSubBlocksMap*& subBlocks)
    {
        subBlocks->cells.BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap(*this);
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    uint32_t uiFlags;
    bool bFound;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void SubBlockTable::BSTScatterTableBase_ForEachImpl_BGSConstructCellSubBlocksMap<GetFlagFunctor>(GetFlagFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    while (entry != stop && eresult == BSContainer::Continue) {
        eresult = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructCellSubBlocksMap

// @f4 0x14017a2f0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// The forms to construct in one cell.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at
// +0x30)
class BGSConstructFormsMap {
public:
    uint8_t pad00[0x30];
    uint32_t flags;
};

// A hash table: ids to form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at
// +4, entries at +0x20; an empty entry has no next)
class FormsTable {
public:
    struct Entry {
        uint32_t key;
        BGSConstructFormsMap* value;
        Entry* next;
    };

    // Calls the functor on each used entry until it says to stop.  src: modding community (Buffout 4 PDB, name:
    // BSTScatterTableBase<...>::ForEachImpl)
    template <class F>
    void ForEachImpl(F& functor)
{
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            last = entries + capacity;
            entry = entries;
            bool found = false;
            while (!found && entry < last) {
                if (entry->next) {
                    found = true;
                } else {
                    ++entry;
                }
            }
        }
        Entry* stop = entries ? entries + capacity : 0;
        BSContainer::ForEachResult result = BSContainer::Continue;
        while (entry != stop && result == BSContainer::Continue) {
            result = functor(entry->key, entry->value);
            do {
                ++entry;
            } while (entry < last && !entry->next);
        }
    }

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// The cells to construct in one sub-block.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (its
// table at +8)
class BGSConstructCellsMap {
public:
    uint64_t pad00;
    FormsTable forms;
};

// A hash table: cell ids to cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CellsTable {
public:
    struct Entry {
        uint32_t Key;
        BGSConstructCellsMap* Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace {
// Looks for a flag in the form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t id, BGSConstructCellsMap* cells)
    {
        cells->forms.ForEachImpl(*this);
        return found ? BSContainer::Stop : BSContainer::Continue;
    }

    BSContainer::ForEachResult operator()(uint32_t id, BGSConstructFormsMap* forms)
    {
        found = (flag & forms->flags) != 0;
        return found ? BSContainer::Stop : BSContainer::Continue;
    }

    uint32_t flag;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void CellsTable::BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap<GetFlagFunctor>(GetFlagFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructCellsMap

// @f4 0x14017a420  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsMap {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// The forms one file builds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x30)
class BGSConstructFormsMap {
public:
    uint8_t pad00[0x30];
    uint32_t iFlags;
};

// A hash table: file indexes to construct-form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ConstructFormsTable {
public:
    struct Entry {
        uint32_t Key;
        BGSConstructFormsMap* Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSConstructFormsMap(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace {
// Finds out whether a map has one of some flags.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t& fileIndex, BGSConstructFormsMap*& map)
    {
        found = (map->iFlags & mask) != 0;
        return found ? BSContainer::Stop : BSContainer::Continue;
    }

    uint32_t mask;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void ConstructFormsTable::BSTScatterTableBase_ForEachImpl_BGSConstructFormsMap<GetFlagFunctor>(GetFlagFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsMap

// @f4 0x14017a4b0  bscore/BSTScatterTable.h:342
class BGSConstructCellBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructCellBlocksMap*&) const;

// @f4 0x14017a520  bscore/BSTScatterTable.h:342
class BGSConstructCellSubBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructCellSubBlocksMap*&) const;

// @f4 0x14017a590  bscore/BSTScatterTable.h:342
class BGSConstructCellsMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructCellsMap*&) const;

// @f4 0x14017a600  bscore/BSTScatterTable.h:342
class BGSConstructFormsInFileMap;
template bool BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry*, unsigned int, TESFile* const&, BGSConstructFormsInFileMap*&) const;

// @f4 0x14017a670  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructFormsMap*&) const;

// @f4 0x14017a740  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ConstructFormData {
struct Item {
    uint64_t pForm;
    uint64_t second;
};

struct BSTArray_ConstructFormData {
    Item* pBuffer;
    uint64_t unk08;
    uint32_t iSize;
};

bool IsInArray_ConstructFormData(BSTArray_ConstructFormData* arArray, uint32_t* arValue, bool (*arFunctor)(Item* item, uint32_t arValue))
{
    uint32_t size = arArray->iSize;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        Item* item = &arArray->pBuffer[i];
        if (arFunctor(item, *arValue))
            index = i;
        ++i;
    }
    return index != UINT32_MAX;
}
}   // namespace ns_IsInArray_ConstructFormData

// @f4 0x14017a7c0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
class BGSConstructCellBlocksMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableBase::KillTable(void (&)(const unsigned int&, BGSConstructCellBlocksMap* const&), bool);

// @f4 0x14017a880  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
class BGSConstructCellSubBlocksMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableBase::KillTable(void (&)(const unsigned int&, BGSConstructCellSubBlocksMap* const&), bool);

// @f4 0x14017a940  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
class BGSConstructCellsMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableBase::KillTable(void (&)(const unsigned int&, BGSConstructCellsMap* const&), bool);

// @f4 0x14017aa00  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
template void BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableBase::KillTable(void (&)(const unsigned int&, BGSConstructFormsMap* const&), bool);

// @f4 0x14017aac0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
template void BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableBase::KillTable(void (&)(const unsigned int&, const ConstructFormData&), bool);

// @f4 0x14017ab80  bscore/BSTScatterTable.h:962
class BGSConstructFormsInFileMap;
template void BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableBase::KillTable(void (&)(TESFile* const&, BGSConstructFormsInFileMap* const&), bool);

// @f4 0x14017ac40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer {
// BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer: clears a hash map whose values own a nested hash map.

struct HashMapBase
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

struct NestedValue
{
    uint64_t unk00;     // 00
    HashMapBase map;    // 08
};

struct MapEntry
{
    uint64_t key;       // 00
    NestedValue* value; // 08
    MapEntry* next;     // 10
};

struct ClearScratch
{
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* p, bool aligned);
void BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}

void BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer(HashMapBase* map, ClearScratch* aFunctor, bool abFreeMemory)
{
    MapEntry* pentry = (MapEntry*)map->entries;
    if (pentry)
    {
        uint32_t uisize = map->capacity;
        while (uisize)
        {
            --uisize;
            if (pentry->next)
            {
                NestedValue* v = pentry->value;
                if (v)
                {
                    ClearScratch inner;
                    BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(&v->map, &inner, true);
                    BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(&v->map);
                    FreeBlock(v);
                }
                pentry->next = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            FreeBlock(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeIndex = map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer

// @f4 0x14017ad50  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer {
// BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer: clears a hash map whose values own a nested hash map.

struct HashMapBase
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

struct NestedValue
{
    uint64_t unk00;     // 00
    HashMapBase map;    // 08
};

struct MapEntry
{
    uint64_t key;       // 00
    NestedValue* value; // 08
    MapEntry* next;     // 10
};

struct ClearScratch
{
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* p, bool aligned);
void BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void BSTScatterTableBase_dtor_BGSConstructCellsMap(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}

void BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(HashMapBase* map, ClearScratch* aFunctor, bool abFreeMemory)
{
    MapEntry* pentry = (MapEntry*)map->entries;
    if (pentry)
    {
        uint32_t uisize = map->capacity;
        while (uisize)
        {
            --uisize;
            if (pentry->next)
            {
                NestedValue* v = pentry->value;
                if (v)
                {
                    ClearScratch inner;
                    BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(&v->map, &inner, true);
                    BSTScatterTableBase_dtor_BGSConstructCellsMap(&v->map);
                    FreeBlock(v);
                }
                pentry->next = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            FreeBlock(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeIndex = map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer

// @f4 0x14017ae60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer {
// BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer: clears a hash map whose values own a nested hash map.

struct HashMapBase
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint32_t freeCount; // 08
    uint32_t freeIndex; // 0C
    void* sentinel;     // 10
    void* allocator;    // 18
    void* entries;      // 20
};

struct NestedValue
{
    uint64_t unk00;     // 00
    HashMapBase map;    // 08
};

struct MapEntry
{
    uint64_t key;       // 00
    NestedValue* value; // 08
    MapEntry* next;     // 10
};

struct ClearScratch
{
};

extern void* MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* p, bool aligned);
void BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void BSTScatterTableBase_dtor_BGSConstructFormsMap(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}

void BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(HashMapBase* map, ClearScratch* aFunctor, bool abFreeMemory)
{
    MapEntry* pentry = (MapEntry*)map->entries;
    if (pentry)
    {
        uint32_t uisize = map->capacity;
        while (uisize)
        {
            --uisize;
            if (pentry->next)
            {
                NestedValue* v = pentry->value;
                if (v)
                {
                    ClearScratch inner;
                    BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(&v->map, &inner, true);
                    BSTScatterTableBase_dtor_BGSConstructFormsMap(&v->map);
                    FreeBlock(v);
                }
                pentry->next = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            FreeBlock(map->entries);
            map->capacity = 0;
            map->entries = 0;
        }
    }
    else
    {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeIndex = map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer

// @f4 0x14017af70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer {
struct BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr {
    void* field_00;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr* pTable;
};

extern void BGSConstructFormsMap_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(BSTScatterTableBase* container, int aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr* entries = container->pTable;
    if (entries) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    void* data = entry->Value;
                    if (data) {
                        BGSConstructFormsMap_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* storage = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer

// @f4 0x14017b070  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESFile_BGSConstructFormsInFileMap_BSContainer {
struct BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr {
    void* Key;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* field_18;
    BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr* pTable;
};

extern void BGSConstructFormsInFileMap_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_TESFile_BGSConstructFormsInFileMap_BSContainer(BSTScatterTableBase* container, int aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr* entries = container->pTable;
    if (entries) {
        uint32_t uisize = container->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    void* data = entry->Value;
                    if (data) {
                        BGSConstructFormsInFileMap_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* storage = container->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->uiSize = 0;
            container->pTable = 0;
        }
    } else {
        container->uiSize = 0;
    }
    container->uiFree = container->uiSize;
    container->uiLastFree = container->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESFile_BGSConstructFormsInFileMap_BSContainer

// @f4 0x14017b170  bscore/BSTScatterTable.h:438
class BGSConstructCellBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructCellBlocksMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017b2e0  bscore/BSTScatterTable.h:438
class BGSConstructCellSubBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructCellSubBlocksMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017b450  bscore/BSTScatterTable.h:438
class BGSConstructCellsMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructCellsMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017b5c0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry*, unsigned int, const unsigned int&, BGSConstructFormsMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017b730  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableEntry*, unsigned int, const unsigned int&, const ConstructFormData&, BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017b8d0  bscore/BSTScatterTable.h:438
class BGSConstructFormsInFileMap;
template bool BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::SetAt(BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry*, unsigned int, TESFile* const&, BGSConstructFormsInFileMap* const&, BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017ba40  bscore/BSTScatterTable.h:1058
class BGSConstructCellBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructCellBlocksMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017bad0  bscore/BSTScatterTable.h:1058
class BGSConstructCellSubBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructCellSubBlocksMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017bb60  bscore/BSTScatterTable.h:1058
class BGSConstructCellsMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructCellsMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017bbf0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructFormsMap* const&, BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017bc80  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableBase::SetAtImpl(const unsigned int&, const ConstructFormData&, BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017bd10  bscore/BSTScatterTable.h:1058
class BGSConstructFormsInFileMap;
template bool BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableBase::SetAtImpl(TESFile* const&, BGSConstructFormsInFileMap* const&, BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14017bda0  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_OffsetData_ctor {
struct BSScrapArray_OffsetData
{
    uint64_t pScrapHeap;
    uint64_t pBuffer;
    uint32_t uiAllocSize;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup(BSScrapArray_OffsetData* object, uint32_t count, uint32_t flags);

BSScrapArray_OffsetData* BSScrapArray_OffsetData_ctor(BSScrapArray_OffsetData* object, uint32_t auiReserveSize, uint32_t auiInitialSize)
{
    void* field = &object->unknown018;
    object->pScrapHeap = 0;
    object->pBuffer = 0;
    object->uiAllocSize = 0;
    BSTArrayBase_ctor(field);
    BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup(object, auiReserveSize, auiInitialSize);
    return object;
}
}   // namespace ns_BSScrapArray_OffsetData_ctor

// @f4 0x14017bdf0  bscore/BSTArray.inl:43
template BSTArray<ConstructFormData, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x14017be10  bscore/BSTArray.inl:72
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_ctor {
struct ArrayEntry;

struct BSTArrayCount
{
    uint32_t iSize;
};

struct BSScrapArrayAllocator
{
    ScrapHeap* heap;
    ArrayEntry* entries;
    uint32_t capacity;
};

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayCount count;
};

void BSTArrayBase_ctor(BSTArrayCount* count);
void BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup(ScrapArray* array, uint32_t minimumCapacity, uint32_t initialCount);

ScrapArray* BSTArray_OffsetData_BSScrapArrayAllocator_ctor(ScrapArray* array, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    array->heap = 0;
    array->entries = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->count);
    BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup(array, aiReserveSize, aiInitialSize);
    return array;
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_ctor

// @f4 0x14017c4a0
namespace ns_BGSConstructedForms_ctor {
// BGSConstructedForms_ctor: sets up the three arrays of a set: each array's allocator and then its count.

struct ArrayAllocator
{
    void* pBuffer;
    unsigned int iAllocSize;
};


void BSTArrayHeapAllocator_ctor(ArrayAllocator* a_alloc);
void BSTArrayBase_ctor(ArrayCount* a_count);

struct SimpleArray
{
    void Init()
    {
        BSTArrayHeapAllocator_ctor(&alloc);
        BSTArrayBase_ctor(&count);
    }

    ArrayAllocator alloc;
    ArrayCount count;
};

struct BGSConstructedForms
{
    BGSConstructedForms* BGSConstructedForms_ctor();

    SimpleArray FormsArray[3];
};

BGSConstructedForms* BGSConstructedForms::BGSConstructedForms_ctor()
{
    SimpleArray* array = FormsArray;
    for (int remaining = 2; remaining >= 0; --remaining) {
        array->Init();
        ++array;
    }
    return this;
}
}   // namespace ns_BGSConstructedForms_ctor

// @f4 0x14017c4f0  shared/misc/BGSConstructFormsInAllFilesMap.cpp:568
namespace ns_BGSOffsetDataArray_ctor {
struct BGSOffsetDataArray
{
    char pad0[0x18];
    unsigned int iSize; // +0x18
};

uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BGSOffsetDataArray_ctor(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((self + 0x18));
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    reinterpret_cast<BGSOffsetDataArray*>(self)->iSize = 0;
    localState1.value2 = self;
    BSTArrayBase_InitialReserve(self + 0x18, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x20), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    return self;
}
}   // namespace ns_BGSOffsetDataArray_ctor

// @f4 0x14017c610
template BSScrapArray<OffsetData>::~BSScrapArray();

// @f4 0x14017c640  bscore/BSTArray.inl:155
template BSTArray<ConstructFormData, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x14017c680  bscore/BSTArray.inl:155
template BSTArray<OffsetData, BSScrapArrayAllocator>::~BSTArray();

// @f4 0x14017c840  bscore/BSTScatterTable.h:1024
class BGSConstructCellBlocksMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableBase::~BSTScatterTableBase();

// @f4 0x14017c900  bscore/BSTScatterTable.h:1024
class BGSConstructCellSubBlocksMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableBase::~BSTScatterTableBase();

// @f4 0x14017c9c0  bscore/BSTScatterTable.h:1024
class BGSConstructCellsMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableBase::~BSTScatterTableBase();

// @f4 0x14017ca80  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableBase::~BSTScatterTableBase();

// @f4 0x14017cb40  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableBase::~BSTScatterTableBase();

// @f4 0x14017cc00  bscore/BSTScatterTable.h:1024
class BGSConstructFormsInFileMap;
template BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableBase::~BSTScatterTableBase();

// @f4 0x14017cdf0
namespace ns_BGSConstructedForms_dtor {
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

void BGSConstructedForms_dtor(uint64_t self)
{
    uint64_t loopValue1 = self + 0x48;
    uint32_t loopValue2 = 2;
    for (;;) {
        loopValue1 = (loopValue1 - 0x18);
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (value361 != static_cast<uint64_t>(0)) {
            BSTArrayHeapAllocator_Deallocate(loopValue1);
            *reinterpret_cast<uint32_t*>(loopValue1 + 0x10) = 0;
        }
        BSTArrayBase_dtor(loopValue1 + 0x10);
        BSTArrayHeapAllocator_dtor(loopValue1);
        loopValue2 = (loopValue2 - 1);
        if (!(static_cast<int32_t>(loopValue2) >= 0)) {
            break;
        }
    }
}
}   // namespace ns_BGSConstructedForms_dtor

// @f4 0x14017ce50
namespace ns_BGSOffsetDataArray_dtor {
class ScrapHeap;
struct BGSOffsetDataArray {
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BGSOffsetDataArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(BGSOffsetDataArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BGSOffsetDataArray::BGSOffsetDataArray_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BGSOffsetDataArray_dtor

// @f4 0x14017d040  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructCellBlocksMap {
struct Local18;
struct Arg2;

struct Local18
{
	char pad00[0x8];
};

struct Member8_Arg2
{
	char data[0x8];
};

struct Arg2
{
	char pad00[0x8];
	Member8_Arg2 k8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(void*, void*, unsigned char);
void BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(void*);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_HashMapDeleter_operator_call_BGSConstructCellBlocksMap(void*, void*, Arg2* apArg2)
{
	Local18 kLocal18;
	if (apArg2)
	{
	BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(&apArg2->k8, &kLocal18, 1);
	BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(&apArg2->k8);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apArg2, false);
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructCellBlocksMap

// @f4 0x14017d0b0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructCellSubBlocksMap {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(void* table, void** deleter, bool value);
extern "C" void BSTScatterTableBase_dtor_BGSConstructCellsMap(void* table);
extern "C" void MemoryManager_UpdateInitState(char* buffer, unsigned* fence);
extern "C" void MemoryManager_Deallocate(void* buffer, void* item, bool free);

struct BGSConstructCellSubBlocksMap {
    void* mapTraits;     // src: PDB 1.10.155
    void* scatterTable;  // src: PDB 1.10.155
};

namespace BSContainer {
// HashMapDeleter<unsigned int, BGSConstructCellSubBlocksMap*>::operator()  // src: PDB 1.10.155
__int64 HashMapDeleter_BGSConstructCellSubBlocksMap_operator(void* deleter, const unsigned int* key, BGSConstructCellSubBlocksMap* apItem)
{
    void* apItema;
    if (apItem != nullptr) {
        BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(&apItem->scatterTable, &apItema, true);
        BSTScatterTableBase_dtor_BGSConstructCellsMap(&apItem->scatterTable);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, false);
    }
    return ::BSContainer::Continue;
}
}  // namespace BSContainer
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructCellSubBlocksMap

// @f4 0x14017d120  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructCellsMap {
extern "C" {
void BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(void* a, void* b, bool c);
void BSTScatterTableBase_dtor_BGSConstructFormsMap(void* a);
void MemoryManager_Deallocate(void* a, void* b, bool c);
void MemoryManager_UpdateInitState(void* a, void* b);
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
}

int BSContainer_HashMapDeleter_operator_call_BGSConstructCellsMap(void* self, void* a2, unsigned char* apItem)
{
    if (!apItem)
        return BSContainer::Continue;
    unsigned char scratch;
    BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(apItem + 8, &scratch, true);
    BSTScatterTableBase_dtor_BGSConstructFormsMap(apItem + 8);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructCellsMap

// @f4 0x14017d190  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructFormsMap {
// BSContainer_HashMapDeleter_operator_call_BGSConstructFormsMap: deleter callback: tears down the given object and returns its block to the
// small-block pool; always reports success.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct BGSConstructFormsMap
{
    void BGSConstructFormsMap_dtor();
};

unsigned int BSContainer_HashMapDeleter_operator_call_BGSConstructFormsMap(void* a_context, void* a_key, BGSConstructFormsMap* apItem)
{
    if (apItem) {
        apItem->BGSConstructFormsMap_dtor();
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSConstructFormsMap

// @f4 0x14017d1e0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_TESFile {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSConstructFormsInFileMap_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_operator_call_TESFile(void* apArg1, void* apArg2, void* apItem)
{
    if (apItem != 0)
    {
        BGSConstructFormsInFileMap_dtor(apItem, apArg2, apItem);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_TESFile

// @f4 0x14017d230  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1313
namespace ns_ConstructFormsFunctor_operator_call {
struct Object;

struct Object
{
	unsigned __int64 rForms;
};

unsigned __int64 TESFile_GetThreadSafeFile(unsigned __int64, unsigned int);
void BGSConstructFormsInFileMap_ConstructForms(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int ConstructFormsFunctor_operator_call(Object* apThis, unsigned __int64 apFile, unsigned __int64 apMap)
{
	unsigned __int64 pthreadSafeFile = TESFile_GetThreadSafeFile(apFile, 0x4000);
	BGSConstructFormsInFileMap_ConstructForms(apMap, pthreadSafeFile, apThis->rForms);
	return BSContainer::Continue;
}
}   // namespace ns_ConstructFormsFunctor_operator_call

// @f4 0x14017d290  shared/misc/BGSConstructFormsInAllFilesMap.cpp:1340
namespace ns_InitReconstructedFormFunctor_operator_call {
struct InitReconstructedFormFunctor { bool bStillLoading; };   // the members used here

struct ConstructFormData;
void BGSConstructFormsInAllFilesMap_InitConstructedForm(ConstructFormData* arg, uint8_t key);

// Hands the argument the captured key; always continues.
int InitReconstructedFormFunctor_operator_call(const InitReconstructedFormFunctor* key, ConstructFormData* arFormData)
{
    BGSConstructFormsInAllFilesMap_InitConstructedForm(arFormData, key->bStillLoading);
    return BSContainer::Continue;
}
}   // namespace ns_InitReconstructedFormFunctor_operator_call

// @f4 0x14017d2b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellBlocksMap {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BGSConstructCellBlocksMap_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BGSConstructCellBlocksMap_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BGSConstructCellBlocksMap_ptr* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellBlocksMap(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_unsigned_int_BGSConstructCellBlocksMap_ptr* BSTScatterTableEntry_unsigned_int_BGSConstructCellBlocksMap_ptr::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellBlocksMap(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellBlocksMap

// @f4 0x14017d300
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellSubBlocksMap {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellSubBlocksMap(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellSubBlocksMap(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellSubBlocksMap

// @f4 0x14017d350
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellsMap {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BGSConstructCellsMap_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BGSConstructCellsMap_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BGSConstructCellsMap_ptr* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellsMap(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_unsigned_int_BGSConstructCellsMap_ptr* BSTScatterTableEntry_unsigned_int_BGSConstructCellsMap_ptr::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellsMap(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructCellsMap

// @f4 0x14017d3a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsMap {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsMap(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr* BSTScatterTableEntry_unsigned_int_BGSConstructFormsMap_ptr::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsMap(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsMap

// @f4 0x14017d3f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ConstructFormData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct BSTScatterTableEntry_unsigned_int_ConstructFormData
{
    uint8_t pad0[0x18];
    void* pNext;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_ConstructFormData(BSTScatterTableEntry_unsigned_int_ConstructFormData* apObject, unsigned char apArg2)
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ConstructFormData

// @f4 0x14017d440
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInFileMap {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInFileMap(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr* BSTScatterTableEntry_TESFile_ptr_BGSConstructFormsInFileMap_ptr::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInFileMap(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInFileMap

// @f4 0x14017d490
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void AIProcess_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* AIProcess_scalar_deleting_dtor(void* object, uint32_t flags)
{
    AIProcess_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14017d4f0
namespace ns_BGSConstructCellBlocksMap_scalar_deleting_dtor {
struct BGSConstructCellBlocksMap;

struct BGSConstructCellBlocksMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructCellBlocksMap_scalar_deleting_dtor(BGSConstructCellBlocksMap* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BGSConstructCellSubBlocksMap_BSContainer(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructCellSubBlocksMap(&apArg1->m8);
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
}   // namespace ns_BGSConstructCellBlocksMap_scalar_deleting_dtor

// @f4 0x14017d570
namespace ns_BGSConstructCellSubBlocksMap_scalar_deleting_dtor {
struct BGSConstructCellSubBlocksMap;

struct BGSConstructCellSubBlocksMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructCellsMap(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructCellSubBlocksMap_scalar_deleting_dtor(BGSConstructCellSubBlocksMap* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BGSConstructCellsMap_BSContainer(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructCellsMap(&apArg1->m8);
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
}   // namespace ns_BGSConstructCellSubBlocksMap_scalar_deleting_dtor

// @f4 0x14017d5f0
namespace ns_BGSConstructCellsMap_scalar_deleting_dtor {
struct BGSConstructCellsMap;

struct BGSConstructCellsMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructFormsMap(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructCellsMap_scalar_deleting_dtor(BGSConstructCellsMap* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BGSConstructFormsMap_BSContainer(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructFormsMap(&apArg1->m8);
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
}   // namespace ns_BGSConstructCellsMap_scalar_deleting_dtor

// @f4 0x14017d670
namespace ns_BGSConstructFormsInFileMap_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSConstructFormsInFileMap_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSConstructFormsInFileMap_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSConstructFormsInFileMap_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSConstructFormsInFileMap_scalar_deleting_dtor

// @f4 0x14017d6d0
namespace ns_BGSConstructFormsMap_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSConstructFormsMap_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSConstructFormsMap_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSConstructFormsMap_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSConstructFormsMap_scalar_deleting_dtor

// @f4 0x14017d730
namespace ns_BGSConstructWorldSpacesMap_scalar_deleting_dtor {
struct BGSConstructWorldSpacesMap;

struct BGSConstructWorldSpacesMap
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructCellBlocksMap(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructWorldSpacesMap_scalar_deleting_dtor(BGSConstructWorldSpacesMap* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BGSConstructCellBlocksMap_BSContainer(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructCellBlocksMap(&apArg1->m8);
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
}   // namespace ns_BGSConstructWorldSpacesMap_scalar_deleting_dtor

// @f4 0x14017d7b0  bscore/BSTArray.inl:584
template unsigned int BSTArray<ConstructFormData, BSTArrayHeapAllocator>::Add(const ConstructFormData&);

// @f4 0x14017d820  bscore/BSTArray.inl:584
template unsigned int BSTArray<OffsetData, BSScrapArrayAllocator>::Add(const OffsetData&);

// @f4 0x14017d890  shared/misc/BGSConstructFormsInAllFilesMap.cpp:571
namespace ns_BGSOffsetDataArray_AddOffset {
class BGSConstructFormsMap;
// addr: 0x14017d890
// src: reasoned name

class BSScrapArrayAllocator;

struct OffsetData {
    uint32_t iOffset;
    void* pFormsMap;
};

class ScrapHeap;
struct BGSOffsetDataArray {
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad014;
    BSTArrayBase base;
    void AddOffset(uint32_t first, BGSConstructFormsMap* second);
};

void BGSOffsetDataArray::AddOffset(uint32_t aiOffset, BGSConstructFormsMap* apFormsMap)
{
    OffsetData data;
    data.iOffset = aiOffset;
    data.pFormsMap = apFormsMap;

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(this));
    uint32_t index = base.AddUninitialized(functor, uiAllocSize, sizeof(OffsetData));
    if (index != 0xffffffff) {
        OffsetData* slot = &static_cast<OffsetData*>(pBuffer)[index];
        if (slot != NULL) {
            *slot = data;
        }
    }
}
}   // namespace ns_BGSOffsetDataArray_AddOffset

// @f4 0x14017d900  bscore/BSTArray.inl:731
template unsigned int BSTArray<ConstructFormData, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x14017d940  bscore/BSTArray.inl:731
template unsigned int BSTArray<OffsetData, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x14017d980  bscore/BSTScatterTable.h:1665
class BGSConstructCellBlocksMap;
template BSTScatterTableEntry<unsigned int, BGSConstructCellBlocksMap*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructCellBlocksMap*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14017d9d0  bscore/BSTScatterTable.h:1665
class BGSConstructCellSubBlocksMap;
template BSTScatterTableEntry<unsigned int, BGSConstructCellSubBlocksMap*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructCellSubBlocksMap*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14017da20  bscore/BSTScatterTable.h:1665
class BGSConstructCellsMap;
template BSTScatterTableEntry<unsigned int, BGSConstructCellsMap*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructCellsMap*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14017da70  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned int, BGSConstructFormsMap*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructFormsMap*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14017dac0  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<unsigned int, ConstructFormData, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ConstructFormData, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14017db10  bscore/BSTScatterTable.h:1665
class BGSConstructFormsInFileMap;
template BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14017dc60  bscore/BSTArray.inl:1188
template void BSTArray<ConstructFormData, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x14017dc90  bscore/BSTArray.inl:1188
template void BSTArray<OffsetData, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x14017de10  bscore/BSTScatterTable.h:1666
class BGSConstructCellBlocksMap;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructCellBlocksMap*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSConstructCellBlocksMap*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14017de50  bscore/BSTScatterTable.h:1666
class BGSConstructCellSubBlocksMap;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructCellSubBlocksMap*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSConstructCellSubBlocksMap*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14017de90  bscore/BSTScatterTable.h:1666
class BGSConstructCellsMap;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructCellsMap*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSConstructCellsMap*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14017ded0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSConstructFormsMap*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BGSConstructFormsMap*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14017df10  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, ConstructFormData, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, ConstructFormData, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14017df50  bscore/BSTScatterTable.h:1666
class BGSConstructFormsInFileMap;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14017e140  bscore/BSTScatterTable.h:301
class BGSConstructCellBlocksMap;
template const BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x14017e1a0  bscore/BSTScatterTable.h:301
class BGSConstructCellSubBlocksMap;
template const BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x14017e200  bscore/BSTScatterTable.h:301
class BGSConstructCellsMap;
template const BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x14017e260  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x14017e310  bscore/BSTScatterTable.h:301
class BGSConstructFormsInFileMap;
template const BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry* BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::GetAt(const BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry*, unsigned int, TESFile* const&) const;

// @f4 0x14017e370  bscore/BSTScatterTable.h:1133
class BGSConstructCellBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableBase::GetAtImpl(const unsigned int&, BGSConstructCellBlocksMap*&) const;

// @f4 0x14017e400  bscore/BSTScatterTable.h:1133
class BGSConstructCellSubBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableBase::GetAtImpl(const unsigned int&, BGSConstructCellSubBlocksMap*&) const;

// @f4 0x14017e490  bscore/BSTScatterTable.h:1133
class BGSConstructCellsMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableBase::GetAtImpl(const unsigned int&, BGSConstructCellsMap*&) const;

// @f4 0x14017e520  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableBase::GetAtImpl(const unsigned int&, BGSConstructFormsMap*&) const;

// @f4 0x14017e5b0  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableBase::GetAtImpl(const unsigned int&, ConstructFormData&) const;

// @f4 0x14017e650  bscore/BSTScatterTable.h:1133
class BGSConstructFormsInFileMap;
template bool BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableBase::GetAtImpl(TESFile* const&, BGSConstructFormsInFileMap*&) const;

// @f4 0x14017e720  bscore/BSTScatterTable.h:236
class BGSConstructCellBlocksMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry*);

// @f4 0x14017e780  bscore/BSTScatterTable.h:236
class BGSConstructCellSubBlocksMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry*);

// @f4 0x14017e7e0  bscore/BSTScatterTable.h:236
class BGSConstructCellsMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry*);

// @f4 0x14017e840  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry*);

// @f4 0x14017e8a0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableEntry* BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableEntry*);

// @f4 0x14017e8f0  bscore/BSTScatterTable.h:236
class BGSConstructFormsInFileMap;
template BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry* BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry*);

// @f4 0x14017ea00  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<TESFile*>::Hash(TESFile* const&) const;

// @f4 0x14017ec00  bscore/BSTArray.inl:1486
template bool BSTArray<OffsetData, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x14017ec40  bscore/BSTArray.inl:1495
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup {
// src: PDB 1.10.155

extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" bool BSTArrayBase_InitialReserve(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);

struct LocalFunc {
    void* vftable;
    void* allocator;
};

struct OffsetData {
    uint32_t iOffset;
    uint32_t unk04;
    uint64_t pFormsMap;
    OffsetData() : iOffset(0), pFormsMap(0) {}
};

struct BSTArray_OffsetData_BSScrapArrayAllocator {
    void* pScrapHeap;
    OffsetData* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    uint32_t iSize;

    bool InitialSetup(uint32_t initCap, uint32_t initSize);
};

bool BSTArray_OffsetData_BSScrapArrayAllocator::InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize) {
    iSize = 0;
    uint32_t allocCap = (aiReserveSize > aiInitialSize) ? aiReserveSize : aiInitialSize;
    LocalFunc func;
    func.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    func.allocator = this;
    bool bres = BSTArrayBase_InitialReserve(&iSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(OffsetData));
    if (bres && aiInitialSize) {
        OffsetData* p = pBuffer;
        for (uint32_t i = 0; i < aiInitialSize; ++i) {
            ::new (&p[i]) OffsetData();
        }
        iSize = aiInitialSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup

// @f4 0x14017edb0  bscore/BSTScatterTable.h:148
class BGSConstructCellBlocksMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::NoOpFunctor(const unsigned int&, BGSConstructCellBlocksMap* const&);

// @f4 0x14017edc0  bscore/BSTScatterTable.h:148
class BGSConstructCellSubBlocksMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::NoOpFunctor(const unsigned int&, BGSConstructCellSubBlocksMap* const&);

// @f4 0x14017edd0  bscore/BSTScatterTable.h:148
class BGSConstructCellsMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::NoOpFunctor(const unsigned int&, BGSConstructCellsMap* const&);

// @f4 0x14017ede0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::NoOpFunctor(const unsigned int&, BGSConstructFormsMap* const&);

// @f4 0x14017edf0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableKernel::NoOpFunctor(const unsigned int&, const ConstructFormData&);

// @f4 0x14017ee00  bscore/BSTScatterTable.h:148
class BGSConstructFormsInFileMap;
template void BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::NoOpFunctor(TESFile* const&, BGSConstructFormsInFileMap* const&);

// @f4 0x14017ee10  shared/fileio/TESDataHandler.h:699
namespace ns_TESDataHandler_QCompiledFiles {
    struct TESDataHandler { char m_pad[1];
    TESDataHandler* QCompiledFiles();
};
TESDataHandler* TESDataHandler::QCompiledFiles() { return this + 0xfc0; }
}   // namespace ns_TESDataHandler_QCompiledFiles

// @f4 0x14017ee20  shared/tesforms/world/TESObjectREFR.h:2095
namespace ns_TESObjectREFR_QForcedPersistent {
struct TESObjectREFR
{
	char pad00[0x18];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
    bool QForcedPersistent() const;
};

bool TESObjectREFR::QForcedPersistent() const
{
	return ucField;
}
}   // namespace ns_TESObjectREFR_QForcedPersistent

// @f4 0x14017ee30  bscore/BSTScatterTable.h:1615
class BGSConstructCellBlocksMap;
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructCellBlocksMap*>::QKey() const;

// @f4 0x14017ee40  bscore/BSTScatterTable.h:1615
class BGSConstructCellSubBlocksMap;
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructCellSubBlocksMap*>::QKey() const;

// @f4 0x14017ee50  bscore/BSTScatterTable.h:1615
class BGSConstructCellsMap;
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructCellsMap*>::QKey() const;

// @f4 0x14017ee60  bscore/BSTScatterTable.h:1615
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructFormsMap*>::QKey() const;

// @f4 0x14017ee70  bscore/BSTScatterTable.h:1615
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, ConstructFormData>::QKey() const;

// @f4 0x14017ee80  bscore/BSTScatterTable.h:1615
class BGSConstructFormsInFileMap;
template TESFile* const& BSTScatterTableDefaultKVStorage<TESFile*, BGSConstructFormsInFileMap*>::QKey() const;

// @f4 0x14017ee90  bscore/BSTScatterTable.h:77
class BGSConstructCellBlocksMap;
template const unsigned int& BSTScatterTableEntry<unsigned int, BGSConstructCellBlocksMap*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14017eea0  bscore/BSTScatterTable.h:77
class BGSConstructCellSubBlocksMap;
template const unsigned int& BSTScatterTableEntry<unsigned int, BGSConstructCellSubBlocksMap*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14017eeb0  bscore/BSTScatterTable.h:77
class BGSConstructCellsMap;
template const unsigned int& BSTScatterTableEntry<unsigned int, BGSConstructCellsMap*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14017eec0  bscore/BSTScatterTable.h:77
template const unsigned int& BSTScatterTableEntry<unsigned int, BGSConstructFormsMap*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14017eed0  bscore/BSTScatterTable.h:77
template const unsigned int& BSTScatterTableEntry<unsigned int, ConstructFormData, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14017eee0  bscore/BSTScatterTable.h:77
class BGSConstructFormsInFileMap;
template TESFile* const& BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14017eef0  bscore/BSTScatterTable.h:163
class BGSConstructCellBlocksMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::QTerminatorAddr();

// @f4 0x14017ef00  bscore/BSTScatterTable.h:163
class BGSConstructCellSubBlocksMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::QTerminatorAddr();

// @f4 0x14017ef10  bscore/BSTScatterTable.h:163
class BGSConstructCellsMap;
template BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::QTerminatorAddr();

// @f4 0x14017ef20  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry* BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::QTerminatorAddr();

// @f4 0x14017ef30  bscore/BSTScatterTable.h:163
extern unsigned char BSTScatterTableKernel_deadbeef_ConstructFormData[];
template BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableEntry* BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableKernel::QTerminatorAddr();

// @f4 0x14017ef40  bscore/BSTScatterTable.h:163
class BGSConstructFormsInFileMap;
template BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry* BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::QTerminatorAddr();

// @f4 0x14017ef50  bscore/BSTScatterTable.h:1616
class BGSConstructCellBlocksMap;
template BGSConstructCellBlocksMap* const& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructCellBlocksMap*>::QValue() const;

// @f4 0x14017ef60  bscore/BSTScatterTable.h:1616
class BGSConstructCellSubBlocksMap;
template BGSConstructCellSubBlocksMap* const& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructCellSubBlocksMap*>::QValue() const;

// @f4 0x14017ef70  bscore/BSTScatterTable.h:1616
class BGSConstructCellsMap;
template BGSConstructCellsMap* const& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructCellsMap*>::QValue() const;

// @f4 0x14017ef80  bscore/BSTScatterTable.h:1616
template BGSConstructFormsMap* const& BSTScatterTableDefaultKVStorage<unsigned int, BGSConstructFormsMap*>::QValue() const;

// @f4 0x14017ef90  bscore/BSTScatterTable.h:1616
template const ConstructFormData& BSTScatterTableDefaultKVStorage<unsigned int, ConstructFormData>::QValue() const;

// @f4 0x14017efa0  bscore/BSTScatterTable.h:1616
class BGSConstructFormsInFileMap;
template BGSConstructFormsInFileMap* const& BSTScatterTableDefaultKVStorage<TESFile*, BGSConstructFormsInFileMap*>::QValue() const;

// @f4 0x14017efb0  bscore/BSTScatterTable.h:78
class BGSConstructCellBlocksMap;
template BGSConstructCellBlocksMap* const& BSTScatterTableEntry<unsigned int, BGSConstructCellBlocksMap*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14017efc0  bscore/BSTScatterTable.h:78
class BGSConstructCellSubBlocksMap;
template BGSConstructCellSubBlocksMap* const& BSTScatterTableEntry<unsigned int, BGSConstructCellSubBlocksMap*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14017efd0  bscore/BSTScatterTable.h:78
class BGSConstructCellsMap;
template BGSConstructCellsMap* const& BSTScatterTableEntry<unsigned int, BGSConstructCellsMap*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14017efe0  bscore/BSTScatterTable.h:78
template BGSConstructFormsMap* const& BSTScatterTableEntry<unsigned int, BGSConstructFormsMap*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14017eff0  bscore/BSTScatterTable.h:78
template const ConstructFormData& BSTScatterTableEntry<unsigned int, ConstructFormData, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14017f000  bscore/BSTScatterTable.h:78
class BGSConstructFormsInFileMap;
template BGSConstructFormsInFileMap* const& BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14017f010  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
class BGSConstructCellBlocksMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableBase::Rehash();

// @f4 0x14017f120  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
class BGSConstructCellSubBlocksMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableBase::Rehash();

// @f4 0x14017f230  bscore/BSTScatterTable.h:916
class BGSConstructCellsMap;
template void BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableBase::Rehash();

// @f4 0x14017f340  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
template void BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableBase::Rehash();

// @f4 0x14017f450  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
template void BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableBase::Rehash();

// @f4 0x14017f560  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
class BGSConstructFormsInFileMap;
template void BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableBase::Rehash();

// @f4 0x14017f670  bscore/BSTArray.inl:451
template bool BSTArray<ConstructFormData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

// @f4 0x14017f6b0  shared/misc/BGSConstructFormsInAllFilesMap.h:194
namespace ns_BGSConstructedForms_SetAllocSize {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);


// A BSTArray<ConstructFormData, BSTArrayHeapAllocator>.
struct Unknown_Array {
    void SetAllocSize(uint32_t aiSize)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, aiSize, sizeof(ConstructFormData));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 BGSConstructedForms
class BGSConstructedForms {
public:
    void SetAllocSize(uint32_t aiSize);

    Unknown_Array FormsArray[3];
};

// Sets the block size of each of the three form arrays.  src: PC_PDB_2019 0x14017f6b0
void BGSConstructedForms::SetAllocSize(uint32_t aiSize)
{
    for (uint32_t i = 0; i < 3; ++i) {
        FormsArray[i].SetAllocSize(aiSize);
    }
}
}   // namespace ns_BGSConstructedForms_SetAllocSize

// @f4 0x14017f7b0  bscore/BSTScatterTable.h:370
class BGSConstructCellBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableEntry*);

// @f4 0x14017f900  bscore/BSTScatterTable.h:370
class BGSConstructCellSubBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableEntry*);

// @f4 0x14017fa50  bscore/BSTScatterTable.h:370
class BGSConstructCellsMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableEntry*);

// @f4 0x14017fba0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableEntry*);

// @f4 0x14017fcf0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableEntry*);

// @f4 0x14017fe80  bscore/BSTScatterTable.h:370
class BGSConstructFormsInFileMap;
template bool BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableKernel::SetAt(BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry*, unsigned int, BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableEntry*);

// @f4 0x14017ffd0  bscore/BSTScatterTable.h:1077
class BGSConstructCellBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellBlocksMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructCellBlocksMap* const&);

// @f4 0x140180060  bscore/BSTScatterTable.h:1077
class BGSConstructCellSubBlocksMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellSubBlocksMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructCellSubBlocksMap* const&);

// @f4 0x1401800f0  bscore/BSTScatterTable.h:1077
class BGSConstructCellsMap;
template bool BSTDefaultScatterTable<unsigned int, BGSConstructCellsMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructCellsMap* const&);

// @f4 0x140180180  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned int, BGSConstructFormsMap*>::TableBase::SetAtImpl(const unsigned int&, BGSConstructFormsMap* const&);

// @f4 0x140180210  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<unsigned int, ConstructFormData>::TableBase::SetAtImpl(const unsigned int&, const ConstructFormData&);

// @f4 0x1401802a0  bscore/BSTScatterTable.h:1077
class BGSConstructFormsInFileMap;
template bool BSTDefaultScatterTable<TESFile*, BGSConstructFormsInFileMap*>::TableBase::SetAtImpl(TESFile* const&, BGSConstructFormsInFileMap* const&);

// @f4 0x1429ad660  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad690  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSConstructFormsInAllFilesMap {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSConstructFormsInAllFilesMap(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad700  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSConstructFormsInAllFilesMap {
extern float DEG_1_BGSConstructFormsInAllFilesMap;
extern float DEG_15_BGSConstructFormsInAllFilesMap;

// Derives one global setting from another at startup.
void init_DEG_15_BGSConstructFormsInAllFilesMap()
{
    DEG_15_BGSConstructFormsInAllFilesMap = DEG_1_BGSConstructFormsInAllFilesMap * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad720  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSConstructFormsInAllFilesMap;
extern float DEG_1_BGSConstructFormsInAllFilesMap;

void init_DEG_1_BGSConstructFormsInAllFilesMap()
{
    DEG_1_BGSConstructFormsInAllFilesMap = DEG_TO_RAD_BGSConstructFormsInAllFilesMap;
}

// @f4 0x1429ad740  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSConstructFormsInAllFilesMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSConstructFormsInAllFilesMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSConstructFormsInAllFilesMap, 0);
}

// @f4 0x1429ad750  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConstructFormsInAllFilesMap {
extern float fHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
extern float fBS2HkScaleSC_BGSConstructFormsInAllFilesMap;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSConstructFormsInAllFilesMap()
{
    fBS2HkScaleSC_BGSConstructFormsInAllFilesMap = 1.0f / fHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad770  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap {
extern float DEG_15_BGSConstructFormsInAllFilesMap;
extern float fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap()
{
    fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap = DEG_15_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad790  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap {
extern float DEG_15_BGSConstructFormsInAllFilesMap;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap = DEG_15_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad7b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSConstructFormsInAllFilesMap {
extern float DEG_1_BGSConstructFormsInAllFilesMap;
extern float fSmallAngleS_BGSConstructFormsInAllFilesMap;

void init_Movement_Constants_fSmallAngleS_BGSConstructFormsInAllFilesMap()
{
    fSmallAngleS_BGSConstructFormsInAllFilesMap = DEG_1_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad7d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap {
extern float DEG_1_BGSConstructFormsInAllFilesMap;
extern float fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap;

void init_Movement_Constants_fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap()
{
    fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap = DEG_1_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad7f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConstructFormsInAllFilesMap {
extern "C" float fBS2HkScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vBS2HkScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSConstructFormsInAllFilesMap;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSConstructFormsInAllFilesMap;

// Original: dynamic initializer for 'bhkConvert::vBS2HkScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSConstructFormsInAllFilesMap()
{
    float v = fBS2HkScaleSC_BGSConstructFormsInAllFilesMap;
    vBS2HkScaleSC_BGSConstructFormsInAllFilesMap = v;
    vBS2HkScaleSC_m128_f32_1_BGSConstructFormsInAllFilesMap = v;
    vBS2HkScaleSC_m128_f32_2_BGSConstructFormsInAllFilesMap = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad820  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConstructFormsInAllFilesMap {
extern "C" float fHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSConstructFormsInAllFilesMap;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSConstructFormsInAllFilesMap;

// Original: dynamic initializer for 'bhkConvert::vHk2BSScaleSC'. src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSConstructFormsInAllFilesMap()
{
    float v = fHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
    vHk2BSScaleSC_BGSConstructFormsInAllFilesMap = v;
    vHk2BSScaleSC_m128_f32_1_BGSConstructFormsInAllFilesMap = v;
    vHk2BSScaleSC_m128_f32_2_BGSConstructFormsInAllFilesMap = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConstructFormsInAllFilesMap

// @f4 0x142b58880
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap

// @f4 0x142b588e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSConstructFormsInAllFilesMap

// @f4 0x142b588f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSConstructFormsInAllFilesMap

// @f4 0x142b58900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSConstructFormsInAllFilesMap

// @f4 0x142b58910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSConstructFormsInAllFilesMap

// @f4 0x142b58920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSConstructFormsInAllFilesMap

// @f4 0x142b58930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSConstructFormsInAllFilesMap
