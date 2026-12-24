// Functions of shared/misc/BGSConstructFormsInAllFilesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x140176400
namespace ns_lambda_3917b636_operator_call_BGSConstructFormsInAllFilesMap {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSConstructFormsInAllFilesMap(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSConstructFormsInAllFilesMap

// @f4 0x140176450
namespace ns_lambda_4b841932_operator_call_BGSConstructFormsInAllFilesMap {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSConstructFormsInAllFilesMap(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSConstructFormsInAllFilesMap

// @f4 0x1401764d0
namespace ns_BGSConstructFormsMap_dtor {
extern "C" void BSTScatterTableKernel_NoOpFunctor_u_int_ConstructFormData(void* entry, void* value);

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

extern "C" void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_5(ConstructFormMapBase* base);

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
                    BSTScatterTableKernel_NoOpFunctor_u_int_ConstructFormData(slot, &slot->value);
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
    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_5(scatter);
}
}   // namespace ns_BGSConstructFormsMap_dtor

// @f4 0x1401766b0
namespace ns_BGSConstructCellsMap_dtor {
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(list); }
}   // namespace ns_BGSConstructCellsMap_dtor

// @f4 0x1401766e0
namespace ns_BGSConstructCellsMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_31[];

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

class TESObjectREFR;
class TESWorldSpace;

class TESForm {
public:
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0A0();
    virtual void unk0A8();
    virtual void unk0B0();
    virtual void unk0B8();
    virtual void unk0C0();
    virtual void unk0C8();
    virtual void unk0D0();
    virtual void unk0D8();
    virtual void unk0E0();
    virtual void unk0E8();
    virtual void unk0F0();
    virtual void unk0F8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual TESObjectREFR* unk198();   // the form as a reference, or none

    bool GetTemporary() const { return (sInGameFormFlags & 2) != 0; }

    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;
    unsigned short sInGameFormFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetPermanentlyPersistent() const;
};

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
    BGSConstructFormsMap() : BSTHashMap<unsigned int, TESForm*>(BSTScatterTableKernel_deadbeef_31), iFlags(0) {}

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
}   // namespace ns_BGSConstructCellsMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int

// @f4 0x140176aa0
namespace ns_BGSConstructCellSubBlocksMap_dtor {
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(list); }
}   // namespace ns_BGSConstructCellSubBlocksMap_dtor

// @f4 0x140176e70
namespace ns_BGSConstructCellBlocksMap_dtor {
void BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(list); }
}   // namespace ns_BGSConstructCellBlocksMap_dtor

// @f4 0x140177370
namespace ns_BGSConstructCellBlocksMap_GetFormMapFlag {
struct MaskSearch {
  uint32_t mask;
  bool found;
};
extern void BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap(void *entries, MaskSearch *search);
// src: reasoned search for any requested flag in the cached entry or collection.
bool HasAnyRequestedEntryFlag(void *owner, uint32_t mask) {
  uint8_t *data = static_cast<uint8_t *>(owner);
  const uint8_t *entry = *reinterpret_cast<const uint8_t *const *>(data + 0x30);
  if (entry && (*reinterpret_cast<const uint32_t *>(entry + 0x30) & mask))
    return true;
  MaskSearch search = {mask, false};
  BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap(data + 8, &search);
  return search.found;
}
}   // namespace ns_BGSConstructCellBlocksMap_GetFormMapFlag

// @f4 0x1401773e0
namespace ns_BGSConstructWorldSpacesMap_dtor {
void BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap(void* list, void* out, bool flag);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap(void* list);
void FlushList(char* self) { char* list = self + 8; { char tmp[8]; BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap(list, tmp, true); } BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap(list); }
}   // namespace ns_BGSConstructWorldSpacesMap_dtor

// @f4 0x1401777a0
namespace ns_BGSConstructFormsInFileMap_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BGSConstructFormsInFileMap;
struct Object2;
struct Object3;

struct BGSConstructFormsInFileMap
{
    ~BGSConstructFormsInFileMap();
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x27];
    Object2* m30; // +0x30
    Object3* m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap(void*, void*, unsigned char);
void* BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(void*, void*, unsigned char);
void* BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap(void*);
void* BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(void*);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

// src: PC_PDB_2019 0x1401777a0
BGSConstructFormsInFileMap::~BGSConstructFormsInFileMap()
{
    {
        __int64 tmp;
        BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(&this->m8, &tmp, 1);
        void* value7 = this->m30;
        if (this->m30 != 0)
        {
            Object2* value2 = this->m30;
            BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(&this->m30->m8, &tmp, 1);
            BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(&value2->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value2, 0);
            value7 = value2;
        }
        void* value13 = this->m38;
        if (this->m38 != 0)
        {
            Object3* value8 = this->m38;
            BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap(&this->m38->m8, &tmp, 1);
            BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap(&value8->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value8, 0);
            value13 = value8;
        }
    }
    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(&this->m8);
}
}   // namespace ns_BGSConstructFormsInFileMap_dtor

// @f4 0x140177c30
namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern uint32_t BSTScatterTableKernel_deadbeef_34;
extern uint32_t BSTScatterTableKernel_deadbeef_35;

struct Unknown_Arg {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint8_t flags;
};

struct Unknown_Second {
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    Unknown_Second() : unk0C(0), unk10(0), unk14(0), unk18(&BSTScatterTableKernel_deadbeef_35), unk28(0) {}
    explicit Unknown_Second(uint32_t* table) : unk0C(0), unk10(0), unk14(0), unk28(0) { unk18 = table; }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t* unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// The extra state of the first collector.
struct Unknown_FirstState {
    Unknown_FirstState() : unk00(0), unk08(false) {}

    uint64_t unk00;
    bool unk08;
};

struct Unknown_First : public Unknown_Second {
    Unknown_First() : Unknown_Second(&BSTScatterTableKernel_deadbeef_34) {}

    Unknown_FirstState unk30;
};

void BGSConstructCellBlocksMap_AddCellForm(Unknown_First* first, Unknown_Arg* arg, void* data, uint32_t arg3, uint32_t arg4);
void BGSConstructWorldSpacesMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int(Unknown_Second* second, Unknown_Arg* arg, void* data, uint32_t arg3, uint32_t arg4);

class Unknown {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    Unknown_First* unk30;
    Unknown_Second* unk38;
    uint32_t unk40;

    void BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int(Unknown_Arg* arg, void* data, uint32_t arg3, uint32_t arg4);
};

// Hands the entry to the first or the second collector by its flag, creating the collector on first use.
void Unknown::BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int(Unknown_Arg* arg, void* data, uint32_t arg3, uint32_t arg4)
{
    if (arg->flags & 1) {
        if (!unk30) {
            unk30 = new Unknown_First;
        }
        BGSConstructCellBlocksMap_AddCellForm(unk30, arg, data, arg3, arg4);
    } else {
        if (!unk38) {
            unk38 = new Unknown_Second;
        }
        BGSConstructWorldSpacesMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int(unk38, arg, data, arg3, arg4);
    }
    ++unk40;
}
}   // namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int

// @f4 0x140177d80
namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int {
struct Entry;
struct EntrySource;
struct EntryContext;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern Entry BSTScatterTableKernel_deadbeef_35;

struct EntryIndex
{
    void* allocatorContext;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeSlots;
    uint32_t nextFree;
    Entry* sentinel;
    void* allocator;
    Entry* buckets;

    EntryIndex() throw()
        : capacity(0), freeSlots(0), nextFree(0), sentinel(&BSTScatterTableKernel_deadbeef_35), buckets(0)
    {
    }
};

struct EntryRegistry
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    EntryIndex* index;
    uint32_t count;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void BGSConstructWorldSpacesMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int(EntryIndex* index, EntrySource* source, uint32_t first, uint32_t last,
    EntryContext* context, uint32_t flags, uint32_t mode);

inline void* AllocateIndex(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

void BGSConstructFormsInFileMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int(EntryRegistry* registry, EntrySource* source, uint32_t first, uint32_t last,
    EntryContext* context, uint32_t flags, uint32_t mode)
{
    if (!registry->index)
    {
        void* memory = AllocateIndex(sizeof(EntryIndex));
        registry->index = new (memory) EntryIndex;
    }
    BGSConstructWorldSpacesMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int(registry->index, source, first, last, context, flags, mode);
    ++registry->count;
}
}   // namespace ns_BGSConstructFormsInFileMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int

// @f4 0x140178a80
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

// @f4 0x140178ad0
namespace ns_BGSConstructedForms_AddFormData {
extern "C" void BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x18];
    uint8_t unk18[0x18];
    uint8_t unk30[0x8];
};

extern "C" void BGSConstructedForms_AddFormData(Cls* self, void** arg)
{
    void* obj = *arg;
    void* vtable = *static_cast<void**>(obj);
    void* result = reinterpret_cast<void*(*)(void*)>(*reinterpret_cast<void**>(static_cast<uint8_t*>(vtable) + 0x198))(obj);
    if (result != nullptr) {
        BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(self->unk30, arg);
        return;
    }
    uint8_t* inner = static_cast<uint8_t*>(*arg);
    uint8_t type = *reinterpret_cast<uint8_t*>(inner + 0x1a);
    if (type == 0x3f || type == 0x4a) {
        BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(self->unk18, arg);
    } else {
        BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(self, arg);
    }
}
}   // namespace ns_BGSConstructedForms_AddFormData

// @f4 0x140178b50
namespace ns_BGSConstructedForms_FindForm {
extern "C" bool FindFormID_BGSConstructFormsInAllFilesMap(const void* entry, uint32_t value);

struct Entry {
    uint8_t unk00[0x10];
};

struct Sub {
    Entry* data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" bool BGSConstructedForms_FindForm(Sub* self, uint32_t value)
{
    for (uint32_t outer = 0; outer < 3; ++outer) {
        uint32_t count = self->count;
        uint32_t idx = 0xFFFFFFFFU;
        for (uint32_t i = 0; i < count && idx == 0xFFFFFFFFU; ++i) {
            if (FindFormID_BGSConstructFormsInAllFilesMap(&self->data[i], value)) {
                idx = i;
            }
        }
        if (idx != 0xFFFFFFFFU) {
            return true;
        }
        self = reinterpret_cast<Sub*>(reinterpret_cast<uint8_t*>(self) + 0x18);
    }
    return false;
}
}   // namespace ns_BGSConstructedForms_FindForm

// @f4 0x140178be0
namespace ns_BGSConstructFormsInAllFilesMap_ctor {
struct HeapArrayStorage
{
    void* elements;
    uint32_t capacity;
};

struct HeapArraySize
{
    uint32_t count;
};

struct HeapArray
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

struct EntryCollection
{
    EntryIndex index;
    HeapArray groups[3];
    uint32_t flags;
};

extern const HashEntry BSTScatterTableKernel_deadbeef_36;

HeapArrayStorage* BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage);
HeapArraySize* BSTArrayBase_ctor(HeapArraySize* size);

inline void InitializeArray(HeapArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

EntryCollection* BGSConstructFormsInAllFilesMap_ctor(EntryCollection* collection)
{
    collection->index.capacity = 0;
    collection->index.freeSlots = 0;
    collection->index.lastFreeSlot = 0;
    collection->index.chainEnd = &BSTScatterTableKernel_deadbeef_36;
    collection->index.entries = 0;

    HeapArray* group = collection->groups;
    const int groupCount = sizeof(collection->groups) / sizeof(*group);
    for (int remaining = groupCount - 1; remaining >= 0; --remaining, ++group)
        InitializeArray(*group);

    collection->flags = 0;
    return collection;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_ctor

// @f4 0x140178cd0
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
class TESForm;

// src: PC_PDB_2019 (BGSConstructFormsInFileMap)
class BGSConstructFormsInFileMap
{
public:
    ~BGSConstructFormsInFileMap();

    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

// src: PC_PDB_2019 (BSTHashMap<const TESFile*, BGSConstructFormsInFileMap*>: the capacity at 0x0c, the free count at 0x10,
// the last free index at 0x14, the entries at 0x28; an entry owns its map)
class ConstructFormsByFileMap
{
public:
    struct Entry
    {
        const TESFile* pKey;                   // 0x00
        BGSConstructFormsInFileMap* pValue;    // 0x08
        Entry* pNext;                          // 0x10
    };

    char cData00[0x0c];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiLastFree;   // 0x14
    char cData18[0x28 - 0x18];
    Entry* pEntries;           // 0x28
};

// src: PC_PDB_2019 (BGSConstructFormsInAllFilesMap: the maps by file, three form lists at 0x30, a count at 0x78)
class BGSConstructFormsInAllFilesMap
{
public:
    void Clear();

    ConstructFormsByFileMap kFileMaps;       // 0x00
    BSTArray<TESForm*> kForms[3];            // 0x30
    unsigned int uiCount;                    // 0x78
};

// Forgets every file's construct forms.
// src: PC_PDB_2019 0x140178cd0
void BGSConstructFormsInAllFilesMap::Clear()
{
    if (kFileMaps.pEntries)
    {
        ConstructFormsByFileMap::Entry* pEntry = kFileMaps.pEntries;
        unsigned int uiRemaining = kFileMaps.uiCapacity;
        while (uiRemaining--)
        {
            if (pEntry->pNext)
            {
                BGSConstructFormsInFileMap* pMap = pEntry->pValue;
                delete pMap;
                pEntry->pNext = 0;
            }
            ++pEntry;
        }
    }
    else
        kFileMaps.uiCapacity = 0;
    kFileMaps.uiFree = kFileMaps.uiCapacity;
    kFileMaps.uiLastFree = kFileMaps.uiCapacity;
    for (unsigned int i = 0; i < 3; ++i)
        kForms[i].Clear();
    uiCount = 0;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_Clear

// @f4 0x1401791d0
namespace ns_BGSConstructFormsInAllFilesMap_AddReference_TESWorldSpace_int_int_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

extern char BSTScatterTableKernel_deadbeef_32[];   // the end-of-chain marker of every scatter table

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

    BSTScatterTableKernel() : size(0), freeCount(0), lastFree(0), sentinel(reinterpret_cast<Entry*>(BSTScatterTableKernel_deadbeef_32)) {}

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

class TESForm;
class TESObjectCELL;
class TESWorldSpace;

class BGSConstructFormsMap;

class BGSConstructFormsInFileMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructFormsInFileMap() : unk30(0), unk38(0), iCount(0) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    uint64_t unk30;
    uint64_t unk38;
    unsigned int iCount;
};

class BGSConstructFormsInAllFilesMap : public BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> {
public:
    void AddReference(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, unsigned int aiRefID, unsigned int aiFlags);

protected:
    TESFile* GetFileForFormID(unsigned int aiFormID) const;

public:

    uint64_t unk30[9];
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
}   // namespace ns_BGSConstructFormsInAllFilesMap_AddReference_TESWorldSpace_int_int_u_int_u_int

// @f4 0x1401793e0
namespace ns_BGSConstructFormsInAllFilesMap_AddReference_UnloadedRefData_u_int {
class TESForm {
public:
    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad00[0x1a];
    uint8_t formType;   // 0x3f cell, 0x4a worldspace
};

class TESObjectCELL : public TESForm {};
class TESWorldSpace : public TESForm {};

struct UnloadedRefData {
    uint32_t iRefID;
    uint32_t iParentSpaceID;
    uint32_t uiCellKey;   // high 16 bits: cell x, low 16 bits: cell y
};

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
    TESForm* pParent = TESForm::GetFormByNumericID(apUnloadedRefData->iParentSpaceID);
    if (pParent) {
        if (pParent->formType == 0x3f) {
            AddReference(static_cast<TESObjectCELL*>(pParent), apUnloadedRefData->iRefID, aiFlags);
        } else if (pParent->formType == 0x4a) {
            uint32_t uiCellKey = apUnloadedRefData->uiCellKey;
            AddReference(static_cast<TESWorldSpace*>(pParent), static_cast<int16_t>(uiCellKey >> 16), static_cast<int16_t>(uiCellKey),
                         apUnloadedRefData->iRefID, aiFlags);
        }
    }
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_AddReference_UnloadedRefData_u_int

// @f4 0x140179470
namespace ns_BGSConstructFormsInAllFilesMap_ConstructForms {
struct ConstructFormData {
    void* pForm;
    unsigned int iFlags;
};

namespace BSContainer {
enum ForEachResult { CONTINUE, STOP };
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

    BSTArray<ConstructFormData> groups[3];
};

struct ConstructFormsFunctor {
    ConstructFormsFunctor(BGSConstructedForms& forms) : constructedForms(&forms) {}

    BGSConstructedForms* constructedForms;
};

void BSTScatterTableBase_ForEachImpl_ConstructFormsFunctor(void* table, ConstructFormsFunctor& functor);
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
    BSTScatterTableBase_ForEachImpl_ConstructFormsFunctor(table, functor);
    TESDataHandler_bSaveLoad = saved;
    ConstructedForms.ForEach(CallInitItem);
    for (int i = 0; i < 3; ++i) {
        ConstructFormData* it = ConstructedForms.groups[i].begin();
        ConstructFormData* end = ConstructedForms.groups[i].end();
        for (; it != end; ++it)
            InitConstructedForm(*it, abStillLoading);
    }
    if (!wasClear)
        BGSSaveLoadGame_iThreadSpecificFlags.bSkip = true;
    else
        BGSSaveLoadGame_iThreadSpecificFlags.bSkip = false;
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_ConstructForms

// @f4 0x140179780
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

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;  // TESDataHandler::GetSingleton::singleton

class BGSConstructFormsInAllFilesMap {
protected:
    TESFile* GetFileForFormID(uint32_t aiFormID) const;
};

TESFile* BGSConstructFormsInAllFilesMap::GetFileForFormID(uint32_t aiFormID) const
{
    TESForm* form = TESForm::GetFormByNumericID(aiFormID);
    if (form)
        return form->GetFile(-1);

    uint32_t modIndex = aiFormID >> 24;
    if (modIndex == 0) {
        TESFile* tempFile = TESFile::GetFileForTempID(aiFormID);
        if (tempFile)
            return tempFile;
    }

    TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_17;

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

// @f4 0x140179840
namespace ns_lambda_5cd39af8_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5cd39af8_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_5cd39af8_operator_call

// @f4 0x140179870
namespace ns_lambda_404f0cfd_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_404f0cfd_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_404f0cfd_operator_call

// @f4 0x140179890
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

// @f4 0x1401798f0
namespace ns_FindFormID {
struct FindFormID_BGSConstructFormsInAllFilesMap_Data
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

// Reasoned: whether the referenced data has the id.
struct FindFormID_BGSConstructFormsInAllFilesMap_Ref
{
    FindFormID_BGSConstructFormsInAllFilesMap_Data* data;
    bool FindFormID_BGSConstructFormsInAllFilesMap(uint32_t id) const;
};

bool FindFormID_BGSConstructFormsInAllFilesMap_Ref::FindFormID_BGSConstructFormsInAllFilesMap(uint32_t id) const
{
    return data->id == id;
}
}   // namespace ns_FindFormID

// @f4 0x140179910
namespace ns_CallInitItem {
uint64_t TESForm_InitItem(uint64_t);

uint32_t CallInitItem(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 3)) & 1) != 0) {
        return 1;
    }
    TESForm_InitItem(value1);
    return 1;
}
}   // namespace ns_CallInitItem

// @f4 0x140179950
namespace ns_lambda_3f062803_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3f062803_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3f062803_operator_call

// @f4 0x1401799d0
namespace ns_lambda_d99692b1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d99692b1_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_d99692b1_operator_call

// @f4 0x140179a60
namespace ns_lambda_72f7b464_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_72f7b464_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_72f7b464_operator_call

// @f4 0x140179a80
namespace ns_lambda_72f7b464_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_72f7b464_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_72f7b464_helper_func_cdecl

// @f4 0x140179b10
namespace ns_lambda_985cba07_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_985cba07_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_985cba07_operator_call

// @f4 0x140179b60
namespace ns_lambda_985cba07_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_985cba07_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_985cba07_helper_func_cdecl

// @f4 0x140179c00
namespace ns_lambda_1de65e9d_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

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
}   // namespace ns_lambda_1de65e9d_operator_call

// @f4 0x140179c40
namespace ns_lambda_ae8c45bd_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_ae8c45bd_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_ae8c45bd_operator_call

// @f4 0x140179c80
namespace ns_lambda_05e086ff_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_05e086ff_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_05e086ff_operator_call

// @f4 0x140179cb0
namespace ns_GetFlagFunctor_operator_call_u_int_BGSConstructCellSubBlocksMap {
struct FlaggedObject
{
    uint8_t  unk00;
    uint8_t  unk01;
    uint8_t  unk02;
    uint8_t  unk03;
    uint8_t  flag;
};

void BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2(void* arg, FlaggedObject* self);

bool GetFlagFunctor_operator_call_u_int_BGSConstructCellSubBlocksMap(FlaggedObject* self, void* unusedTag, void* source)
{
    char* data = (char*)source + 8;
    BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2(data, self);

    uint8_t value = self->flag;
    return value == 0;
}
}   // namespace ns_GetFlagFunctor_operator_call_u_int_BGSConstructCellSubBlocksMap

// @f4 0x140179ce0
namespace ns_GetFlagFunctor_operator_call_u_int_BGSConstructCellsMap {
struct FlaggedObject
{
    uint8_t  unk00;
    uint8_t  unk01;
    uint8_t  unk02;
    uint8_t  unk03;
    uint8_t  flag;
};

void BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_3(void* arg, FlaggedObject* self);

bool GetFlagFunctor_operator_call_u_int_BGSConstructCellsMap(FlaggedObject* self, void* unusedTag, void* source)
{
    char* data = (char*)source + 8;
    BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_3(data, self);

    uint8_t value = self->flag;
    return value == 0;
}
}   // namespace ns_GetFlagFunctor_operator_call_u_int_BGSConstructCellsMap

// @f4 0x140179d10
namespace ns_BSCRC32_CRC_TESFile_TESFile_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESFile_TESFile_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESFile_TESFile_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESFile_TESFile_u_int

// @f4 0x140179d30
namespace ns_BSCRC32_CRC_TESFile_TESFile_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESFile_TESFile_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_TESFile_TESFile_u_int_BSIntToType_8

// @f4 0x140179ef0
namespace ns_Find_BGSConstructFormsInAllFilesMap {
struct Container {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

extern "C" int32_t Find_BGSConstructFormsInAllFilesMap(Container* self, void* key, uint32_t start, bool (*pred)(void*, uint32_t))
{
    uint32_t count = self->count;
    int32_t result = -1;
    uint32_t i = start;
    if (i < count) {
        do {
            if (result != -1) break;
            uint32_t value = *reinterpret_cast<uint32_t*>(key);
            void* element = reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(i) << 4);
            if (pred(element, value)) {
                result = static_cast<int32_t>(i);
            }
            ++i;
        } while (i < count);
    }
    return result;
}
}   // namespace ns_Find_BGSConstructFormsInAllFilesMap

// @f4 0x140179f60
namespace ns_BSTArray_ForEach_BSContainer_ForEachResult_ConstructFormData {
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

    int BSTArray_ForEach_BSContainer_ForEachResult_ConstructFormData(int (*visitor)(Item*));
};

int ItemArray::BSTArray_ForEach_BSContainer_ForEachResult_ConstructFormData(int (*visitor)(Item*))
{
    Item* it = begin();
    Item* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visitor(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_BSContainer_ForEachResult_ConstructFormData

// @f4 0x140179fd0
namespace ns_BGSConstructedForms_ForEach {
struct ConstructFormData {
    uint64_t a;
    uint64_t b;
};

template <class T>
struct BSTArray_ForEach : BSTArrayHeapAllocator {
    BSTArrayBase base;
    uint32_t pad14;
    T* begin() { return base.size == 0 ? 0 : (T*)data; }
    T* end() { return base.size == 0 ? 0 : (T*)data + base.size; }
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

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
            if (arFunctor(*it) != BSContainer::kContinue)
                break;
        }
    }
}
}   // namespace ns_BGSConstructedForms_ForEach

// @f4 0x14017a0a0
namespace ns_BSTArray_ForEach_InitReconstructedFormFunctor {
struct Element
{
    uint8_t unknown000[0x10];
};

void BGSConstructFormsInAllFilesMap_InitConstructedForm(Element* element, uint8_t value);

struct ElementArray
{
    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_InitReconstructedFormFunctor(const ElementArray* array, const uint8_t* value)
{
    uint32_t count = array->count;
    Element* last = 0;
    Element* first = last;
    if (count != 0)
    {
        first = array->data;
        last = first + count;
    }
    for (Element* element = first; element != last; ++element)
        BGSConstructFormsInAllFilesMap_InitConstructedForm(element, *value);
    return 1;
}
}   // namespace ns_BSTArray_ForEach_InitReconstructedFormFunctor

// @f4 0x14017a100
namespace ns_BGSConstructedForms_ForEach_InitReconstructedFormFunctor {
struct ObjectReference;
struct UpdateContext;

struct ReferenceEntry
{
    ObjectReference* reference;
    UpdateContext* context;
};

struct ReferenceStorage
{
    ReferenceEntry* entries;
    uint32_t capacity;
};

struct ReferenceArray
{
    ReferenceStorage storage;
    uint32_t count;

    ReferenceEntry* Begin() const
    {
        return count == 0 ? 0 : storage.entries;
    }

    ReferenceEntry* End() const
    {
        return count == 0 ? 0 : storage.entries + count;
    }
};

void BGSConstructFormsInAllFilesMap_InitConstructedForm(ReferenceEntry* entry, bool enabled);

struct ReferenceGroups
{
    ReferenceArray groups[3];

    void BGSConstructedForms_ForEach_InitReconstructedFormFunctor(const bool& enabled);
};

void ReferenceGroups::BGSConstructedForms_ForEach_InitReconstructedFormFunctor(const bool& enabled)
{
    for (size_t index = 0; index < 3; ++index)
    {
        ReferenceArray* group = &groups[index];
        ReferenceEntry* entry = group->Begin();
        ReferenceEntry* end = group->End();
        for (; entry != end; ++entry)
            BGSConstructFormsInAllFilesMap_InitConstructedForm(entry, enabled);
    }
}
}   // namespace ns_BGSConstructedForms_ForEach_InitReconstructedFormFunctor

// @f4 0x14017a190
namespace ns_BSTScatterTableBase_ForEachImpl_ConstructFormsFunctor {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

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
        TESFile* key;
        BGSConstructFormsInFileMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::ConstructFormsFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_ConstructFormsFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Constructs the forms of each file.  src: modding community (Buffout 4 PDB, name)
struct ConstructFormsFunctor {
    BSContainer::ForEachResult operator()(TESFile*& file, BGSConstructFormsInFileMap*& map)
    {
        BGSConstructFormsInFileMap* fileMap = map;
        fileMap->ConstructForms(file->GetThreadSafeFile(0x4000), forms);
        return BSContainer::kContinue;
    }

    BGSConstructedForms* forms;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void FileMapTable::BSTScatterTableBase_ForEachImpl_ConstructFormsFunctor<ConstructFormsFunctor>(ConstructFormsFunctor& functor)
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
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ConstructFormsFunctor

// @f4 0x14017a240
namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
struct GetFlagFunctor;
}

// The cells to construct in one sub-block.  src: modding community (Buffout 4 PDB, name)
class BGSConstructCellsMap;

// A hash table: ids to cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CellsTable {
public:
    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    void BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2(GetFlagFunctor& functor);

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
        uint32_t key;
        BGSConstructCellSubBlocksMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Looks for a flag in the cell maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t& id, BGSConstructCellSubBlocksMap*& subBlocks)
    {
        subBlocks->cells.BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2(*this);
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t flag;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void SubBlockTable::BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap<GetFlagFunctor>(GetFlagFunctor& functor)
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
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap

// @f4 0x14017a2f0
namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2 {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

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
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (entry != stop && result == BSContainer::kContinue) {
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
        uint32_t key;
        BGSConstructCellsMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Looks for a flag in the form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t id, BGSConstructCellsMap* cells)
    {
        cells->forms.ForEachImpl(*this);
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSContainer::ForEachResult operator()(uint32_t id, BGSConstructFormsMap* forms)
    {
        found = (flag & forms->flags) != 0;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t flag;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void CellsTable::BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2<GetFlagFunctor>(GetFlagFunctor& functor)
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
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017a420
namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_3 {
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The forms one file builds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (flags at +0x30)
class BGSConstructFormsMap {
public:
    uint8_t pad00[0x30];
    uint32_t flags;
};

// A hash table: file indexes to construct-form maps.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ConstructFormsTable {
public:
    struct Entry {
        uint32_t key;
        BGSConstructFormsMap* value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::GetFlagFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_3(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Finds out whether a map has one of some flags.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetFlagFunctor {
    BSContainer::ForEachResult operator()(uint32_t& fileIndex, BGSConstructFormsMap*& map)
    {
        found = (map->flags & mask) != 0;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }

    uint32_t mask;
    bool found;
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void ConstructFormsTable::BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_3<GetFlagFunctor>(GetFlagFunctor& functor)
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
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017a4b0
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap

// @f4 0x14017a520
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017a590
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_3 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017a600
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_4 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017a670
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_5 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_5(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017a740
namespace ns_IsInArray_BGSConstructFormsInAllFilesMap {
struct Item {
    uint64_t first;
    uint64_t second;
};

struct ItemArray {
    Item* items;
    uint64_t unk08;
    uint32_t size;
};

bool IsInArray_BGSConstructFormsInAllFilesMap(ItemArray* array, uint32_t* value, bool (*predicate)(Item* item, uint32_t value))
{
    uint32_t size = array->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        Item* item = &array->items[i];
        if (predicate(item, *value))
            index = i;
        ++i;
    }
    return index != UINT32_MAX;
}
}   // namespace ns_IsInArray_BGSConstructFormsInAllFilesMap

// @f4 0x14017a7c0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellBlocksMap_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellBlocksMap_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellBlocksMap_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017a880
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellSubBlocksMap_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellSubBlocksMap_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellSubBlocksMap_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017a940
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellsMap_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellsMap_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructCellsMap_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017aa00
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructFormsMap_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_u_int_BGSConstructFormsMap_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_BGSConstructFormsMap_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017aac0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_u_int_ConstructFormData_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_u_int_ConstructFormData_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 32) {
            void*& next = *reinterpret_cast<void**>(entry + 24);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_ConstructFormData_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017ab80
namespace ns_BSTScatterTableBase_KillTable_void_TESFile_BGSConstructFormsInFileMap_bool {
// BSTScatterTableBase_KillTable_void_TESFile_BGSConstructFormsInFileMap_bool: clears a hash map. Every occupied entry is passed to a_visitor and unlinked.
// When a_release is set the entry block goes back to the pool. The free and good counts are
// reset to the remaining capacity.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct NameKey
{
    void* data;
};

struct NameEntry
{
    void* value;
    NameKey key;
    NameEntry* next;
};

typedef void (*EntryVisitor)(NameEntry* a_entry, NameKey* a_key);

struct NameMap
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    void* sentinel;
    void* unk18;
    NameEntry* entries;
};

void BSTScatterTableBase_KillTable_void_TESFile_BGSConstructFormsInFileMap_bool(NameMap* a_map, EntryVisitor a_visitor, bool a_release)
{
    NameEntry* entry = a_map->entries;
    if (entry) {
        unsigned int remaining = a_map->capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_visitor(entry, &entry->key);
                entry->next = 0;
            }
            ++entry;
        }
        if (a_release) {
            NameEntry* block = a_map->entries;
            if (MemoryManager_Instance_uiinitFence.state != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            a_map->capacity = 0;
            a_map->entries = 0;
        }
    } else {
        a_map->capacity = 0;
    }
    a_map->free = a_map->capacity;
    a_map->good = a_map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_TESFile_BGSConstructFormsInFileMap_bool

// @f4 0x14017ac40
namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap {
// BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap: clears a hash map whose values own a nested hash map.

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
void BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}

void BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap(HashMapBase* map, ClearScratch* scratch, bool freeEntries)
{
    MapEntry* e = (MapEntry*)map->entries;
    if (e)
    {
        uint32_t n = map->capacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                NestedValue* v = e->value;
                if (v)
                {
                    ClearScratch inner;
                    BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(&v->map, &inner, true);
                    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(&v->map);
                    FreeBlock(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap

// @f4 0x14017ad50
namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2 {
// BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2: clears a hash map whose values own a nested hash map.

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
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}

void BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(HashMapBase* map, ClearScratch* scratch, bool freeEntries)
{
    MapEntry* e = (MapEntry*)map->entries;
    if (e)
    {
        uint32_t n = map->capacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                NestedValue* v = e->value;
                if (v)
                {
                    ClearScratch inner;
                    BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(&v->map, &inner, true);
                    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(&v->map);
                    FreeBlock(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017ae60
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool {
// BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool: clears a hash map whose values own a nested hash map.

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
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(HashMapBase* map, ClearScratch* scratch, bool freeEntries);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(HashMapBase* map);

inline void FreeBlock(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}

void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(HashMapBase* map, ClearScratch* scratch, bool freeEntries)
{
    MapEntry* e = (MapEntry*)map->entries;
    if (e)
    {
        uint32_t n = map->capacity;
        while (n)
        {
            --n;
            if (e->next)
            {
                NestedValue* v = e->value;
                if (v)
                {
                    ClearScratch inner;
                    BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(&v->map, &inner, true);
                    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(&v->map);
                    FreeBlock(v);
                }
                e->next = 0;
            }
            ++e;
        }
        if (freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool

// @f4 0x14017af70
namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BGSConstructFormsMap_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BGSConstructFormsMap_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool

// @f4 0x14017b070
namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_3 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BGSConstructFormsInFileMap_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_3(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BGSConstructFormsInFileMap_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017b170
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap

// @f4 0x14017b2e0
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_2 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_2(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017b450
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_3 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017b5c0
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_4 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017b730
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_5 {
typedef uint32_t _Key_14017b730;
struct _Val_14017b730 { uint64_t a; uint64_t b; };
struct _Entry_14017b730 { _Key_14017b730 key; uint32_t pad04; _Val_14017b730 val; _Entry_14017b730* next; };

extern "C" {
    _Entry_14017b730* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_5(void* table, _Entry_14017b730* entries);
    void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, _Key_14017b730 key, uint32_t seed);
}

static inline void FillEntry(_Entry_14017b730* dst, _Key_14017b730 key, const _Val_14017b730& val, _Entry_14017b730* nxt) {
    dst->key = key;
    dst->val = val;
    dst->next = nxt;
}

struct _Table_14017b730 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _Entry_14017b730* sentinel;

    // Inserts key-value entry into scatter table, resolving bucket collisions via free-list.
    // src: reasoned name
    bool Insert(_Entry_14017b730* entries, uint32_t hash, const _Key_14017b730& key, const _Val_14017b730& val);
};

bool _Table_14017b730::Insert(_Entry_14017b730* entries, uint32_t hash, const _Key_14017b730& key, const _Val_14017b730& val) {
    bool inserted = false;
    if (entries) {
        _Entry_14017b730* slot = &entries[(capacity - 1) & hash];
        _Key_14017b730 k = key;
        if (!slot->next) {
            FillEntry(slot, k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            _Entry_14017b730* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                _Entry_14017b730* spare = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_5(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&homeHash, slot->key, 0);
                    _Entry_14017b730* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        FillEntry(spare, key, val, slot->next);
                        slot->next = spare;
                    } else {
                        _Entry_14017b730* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(_Entry_14017b730), slot, sizeof(_Entry_14017b730));
                        prev->next = spare;
                        FillEntry(slot, key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017b8d0
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017ba40
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap

// @f4 0x14017bad0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_2 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_2(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017bb60
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_3 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017bbf0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_4 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_4(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017bc80
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_5 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_5(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_5(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_5(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017bd10
namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_6 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_6(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_6(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017bda0
namespace ns_BSScrapArray_OffsetData_ctor {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSScrapArray_OffsetData_ctor(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup(object, count, flags);
    return object;
}
}   // namespace ns_BSScrapArray_OffsetData_ctor

// @f4 0x14017bdf0
namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ConstructFormData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_ctor

// @f4 0x14017be10
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_ctor {
struct ScrapHeap;
struct ArrayEntry;

struct BSTArrayCount
{
    uint32_t count;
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

ScrapArray* BSTArray_OffsetData_BSScrapArrayAllocator_ctor(ScrapArray* array, uint32_t minimumCapacity, uint32_t initialCount)
{
    array->heap = 0;
    array->entries = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->count);
    BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup(array, minimumCapacity, initialCount);
    return array;
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_ctor

// @f4 0x14017c4a0
namespace ns_BGSConstructedForms_ctor {
// BGSConstructedForms_ctor: sets up the three arrays of a set: each array's allocator and then its count.

struct ArrayAllocator
{
    void* data;
    unsigned int capacity;
};

struct ArrayCount
{
    unsigned int size;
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

struct ArraySet
{
    ArraySet* BGSConstructedForms_ctor();

    SimpleArray arrays[3];
};

ArraySet* ArraySet::BGSConstructedForms_ctor()
{
    SimpleArray* array = arrays;
    for (int remaining = 2; remaining >= 0; --remaining) {
        array->Init();
        ++array;
    }
    return this;
}
}   // namespace ns_BGSConstructedForms_ctor

// @f4 0x14017c4f0
namespace ns_BGSOffsetDataArray_ctor {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BGSOffsetDataArray_ctor(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((arg1 + 0x18));
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0;
    localState1.value2 = arg1;
    BSTArrayBase_InitialReserve(arg1 + 0x18, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x20), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x10));
    return arg1;
}
}   // namespace ns_BGSOffsetDataArray_ctor

// @f4 0x14017c610
namespace ns_BSScrapArray_OffsetData_dtor {
struct OffsetData;  // OffsetData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<OffsetData, BSScrapArrayAllocator>
struct OffsetDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_OffsetData_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void OffsetDataArrayScrap::BSScrapArray_OffsetData_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_OffsetData_dtor

// @f4 0x14017c640
namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_dtor {
struct ConstructFormData;  // ConstructFormData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ConstructFormData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ConstructFormDataArray::BSTArray_ConstructFormData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_dtor

// @f4 0x14017c680
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_OffsetData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_OffsetData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_dtor

// @f4 0x14017c840
namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellBlocksMap(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellBlocksMap(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap

// @f4 0x14017c900
namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScatterEntry;
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellSubBlocksMap(ScatterEntry* entry, uint64_t* value);

struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* chain;

    void Clear()
    {
        if (chain)
        {
            BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellSubBlocksMap(this, &value);
            chain = 0;
        }
    }
};

struct ScatterCounts
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorState;
    ScatterCounts counts;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2();
};

inline void ReleaseEntries(ScatterEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = counts.capacity;
        while (remaining)
        {
            --remaining;
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(entries);
        counts.capacity = counts.freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        counts.capacity = counts.freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017c9c0
namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// One 24-byte slot of the table: key, value, then the chain link (null while free).
struct MapEntry
{
    uint64_t key;
    uint64_t value;  // 0x08
    MapEntry* next;  // 0x10
};

// Scatter table on the game heap (BSTHashMap layout).
struct HeapHashMap
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeIndex;  // 0x0c
    void* sentinel;      // 0x10
    uint64_t allocator;  // 0x18
    MapEntry* entries;   // 0x20

    void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3();
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellsMap(uint64_t* key, uint64_t* value);

// Destroys every used slot, frees the slot storage and leaves the table empty.
void HeapHashMap::BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3()
{
    if (entries)
    {
        MapEntry* entry = entries;
        uint32_t remaining = capacity;
        while (remaining--)
        {
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellsMap(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        GameHeapFree(entries);
        capacity = 0;
        freeCount = 0;
        entries = 0;
        freeIndex = 0;
    }
    else
    {
        capacity = 0;
        freeCount = 0;
        freeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017ca80
namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructFormsMap(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructFormsMap(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017cb40
namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_5 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_u_int_ConstructFormData(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_5(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 0x18)) {
                BSTScatterTableKernel_NoOpFunctor_u_int_ConstructFormData(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 0x18) = nullptr;
            }
            entries += 0x20;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017cc00
namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_6 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESFile_BGSConstructFormsInFileMap(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESFile_BGSConstructFormsInFileMap(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017cdf0
namespace ns_BGSConstructedForms_dtor {
uint64_t BSTArrayBase_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_dtor(uint64_t);
uint64_t BSTArrayHeapAllocator_Deallocate(uint64_t);

void BGSConstructedForms_dtor(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x48;
    uint32_t loopValue2 = 2;
    for (;;) {
        loopValue1 = (loopValue1 - 0x18);
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value361 == static_cast<uint64_t>(0))) {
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
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BGSOffsetDataArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BGSOffsetDataArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BGSOffsetDataArray_dtor

// @f4 0x14017d040
namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellBlocksMap {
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
void BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(void*, void*, unsigned char);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(void*);
void MemoryManager_UpdateInitState(void*, void*);

unsigned int BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellBlocksMap(void*, void*, Arg2* apArg2)
{
	Local18 kLocal18;
	if (apArg2)
	{
	BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(&apArg2->k8, &kLocal18, 1);
	BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(&apArg2->k8);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(apArg2, false);
	}
	return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellBlocksMap

// @f4 0x14017d0b0
namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellSubBlocksMap {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(void* table, void** deleter, bool value);
extern "C" void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(void* table);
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
        BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(&apItem->scatterTable, &apItema, true);
        BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(&apItem->scatterTable);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(reinterpret_cast<char*>(MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apItem, false);
    }
    return 1;
}
}  // namespace BSContainer
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellSubBlocksMap

// @f4 0x14017d120
namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellsMap {
extern "C" {
void BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(void* a, void* b, bool c);
void BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(void* a);
void MemoryManager_Deallocate(void* a, void* b, bool c);
void MemoryManager_UpdateInitState(void* a, void* b);
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
}

int BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellsMap(void* a1, void* a2, unsigned char* a3)
{
    if (!a3)
        return 1;
    unsigned char scratch;
    BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(a3 + 8, &scratch, true);
    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(a3 + 8);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a3, false);
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructCellsMap

// @f4 0x14017d190
namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructFormsMap {
// BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructFormsMap: deleter callback: tears down the given object and returns its block to the
// small-block pool; always reports success.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct PooledEntry
{
    void BGSConstructFormsMap_dtor();
};

unsigned int BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructFormsMap(void* a_context, void* a_key, PooledEntry* a_entry)
{
    if (a_entry) {
        a_entry->BGSConstructFormsMap_dtor();
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, a_entry, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_u_int_BGSConstructFormsMap

// @f4 0x14017d1e0
namespace ns_BSContainer_HashMapDeleter_operator_call_TESFile_BGSConstructFormsInFileMap {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSConstructFormsInFileMap_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_operator_call_TESFile_BGSConstructFormsInFileMap(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BGSConstructFormsInFileMap_dtor(apArg3, apArg2, apArg3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_TESFile_BGSConstructFormsInFileMap

// @f4 0x14017d230
namespace ns_ConstructFormsFunctor_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 TESFile_GetThreadSafeFile(unsigned __int64, unsigned int);
void BGSConstructFormsInFileMap_ConstructForms(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int ConstructFormsFunctor_operator_call(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	unsigned __int64 r0 = TESFile_GetThreadSafeFile(auiArg1, 0x4000);
	BGSConstructFormsInFileMap_ConstructForms(auiArg2, r0, apThis->u0);
	return 1;
}
}   // namespace ns_ConstructFormsFunctor_operator_call

// @f4 0x14017d290
namespace ns_InitReconstructedFormFunctor_operator_call {
struct Arg;
void BGSConstructFormsInAllFilesMap_InitConstructedForm(Arg* arg, uint8_t key);

// Hands the argument the captured key; always continues.
int InitReconstructedFormFunctor_operator_call(const uint8_t* key, Arg* arg)
{
    BGSConstructFormsInAllFilesMap_InitConstructedForm(arg, *key);
    return 1;
}
}   // namespace ns_InitReconstructedFormFunctor_operator_call

// @f4 0x14017d2b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap {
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
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellBlocksMapEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellBlocksMapEntry* UintBGSConstructCellBlocksMapEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap

// @f4 0x14017d300
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_2 {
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
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellSubBlocksMapEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_2(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellSubBlocksMapEntry* UintBGSConstructCellSubBlocksMapEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_2(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017d350
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_3 {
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
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellsMapEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructCellsMapEntry* UintBGSConstructCellsMapEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017d3a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_4 {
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
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSConstructFormsMapEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_4(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSConstructFormsMapEntry* UintBGSConstructFormsMapEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_4(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017d3f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_5 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field18;
};

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_5(Object* apObject, unsigned char apArg2)
{
    apObject->field18 = 0;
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017d440
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_6 {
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
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESFileBGSConstructFormsInFileMapEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_6(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESFileBGSConstructFormsInFileMapEntry* TESFileBGSConstructFormsInFileMapEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_6(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017d490
namespace ns_AIProcess_scalar_deleting_dtor {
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
}   // namespace ns_AIProcess_scalar_deleting_dtor

// @f4 0x14017d4f0
namespace ns_BGSConstructCellBlocksMap_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructCellBlocksMap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap_2(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_2(&apArg1->m8);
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
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructCellSubBlocksMap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructCellsMap_bool(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_3(&apArg1->m8);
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
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructCellsMap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BSContainer_HashMapDeleter_u_int_BGSConstructFormsMap_bool(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_4(&apArg1->m8);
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
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap(void*, void*, unsigned char);
void* BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSConstructWorldSpacesMap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int tmp;
    BSTScatterTableBase_KillTable_BGSConstructFormsInAllFilesMap(&apArg1->m8, &tmp, 1);
    BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap(&apArg1->m8);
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

// @f4 0x14017d7b0
namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_Add

// @f4 0x14017d820
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_Add {
// OffsetData
struct OffsetData {
    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<OffsetData, BSScrapArrayAllocator>
struct OffsetDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const OffsetData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t OffsetDataArrayScrap::Add(const OffsetData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(OffsetData));
    if (index != (uint32_t)-1) {
        new (&static_cast<OffsetData*>(data)[index]) OffsetData(item);
    }
    return index;
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_Add

// @f4 0x14017d890
namespace ns_BGSOffsetDataArray_AddOffset {
// addr: 0x14017d890
// src: reasoned name

class BSScrapArrayAllocator;

struct Element {
    uint32_t first;
    void* second;
};

struct Array {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

void BGSOffsetDataArray_AddOffset(Array* self, uint32_t first, void* second)
{
    Element item;
    item.first = first;
    item.second = second;

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
        reinterpret_cast<BSScrapArrayAllocator*>(self));
    uint32_t index = self->base.AddUninitialized(functor, self->capacity, sizeof(Element));
    if (index != 0xffffffff) {
        Element* slot = &static_cast<Element*>(self->data)[index];
        if (slot != NULL) {
            *slot = item;
        }
    }
}
}   // namespace ns_BGSOffsetDataArray_AddOffset

// @f4 0x14017d900
namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_AddUninitialized {
struct ConstructFormData;  // ConstructFormData

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ConstructFormDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(ConstructFormData) */);
}
}   // namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14017d940
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_AddUninitialized {
struct OffsetData;  // OffsetData
class ScrapHeap;

// BSTArray<OffsetData, BSScrapArrayAllocator>
struct OffsetDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t OffsetDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(OffsetData) */);
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14017d980
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>>
struct UintBGSConstructCellBlocksMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellBlocksMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructCellBlocksMapEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap

// @f4 0x14017d9d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_2 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>>
struct UintBGSConstructCellSubBlocksMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_2(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellSubBlocksMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_2(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructCellSubBlocksMapEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017da20
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_3 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructCellsMap*>>
struct UintBGSConstructCellsMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_3(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructCellsMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructCellsMapEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017da70
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_4 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSConstructFormsMap*>>
struct UintBGSConstructFormsMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_4(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSConstructFormsMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_4(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSConstructFormsMapEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017dac0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_5 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_5(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 32, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017db10
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_6 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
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
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>>
struct TESFileBGSConstructFormsInFileMapEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_6(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFileBGSConstructFormsInFileMapEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_6(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESFileBGSConstructFormsInFileMapEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017dc60
namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_Clear {
struct ConstructFormData;  // ConstructFormData

// BSTArray<ConstructFormData, BSTArrayHeapAllocator>
struct ConstructFormDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ConstructFormDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_Clear

// @f4 0x14017dc90
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_Clear {
struct ScrapBuffer14035 {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

extern void BSScrapArrayAllocator_Deallocate(ScrapBuffer14035* buffer);

// src: reasoned name (empties the buffer, optionally releasing its storage)
void BSTArray_OffsetData_BSScrapArrayAllocator_Clear(ScrapBuffer14035* buffer, bool release)
{
    if (buffer->data) {
        if (release)
            BSScrapArrayAllocator_Deallocate(buffer);
        buffer->size = 0;
    }
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_Clear

// @f4 0x14017de10
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap

// @f4 0x14017de50
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017de90
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017ded0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_4(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017df10
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_5(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017df50
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_6(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017e140
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_6 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_6(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017e1a0
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_7 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_7(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_7(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_7

// @f4 0x14017e200
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_8 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_8

// @f4 0x14017e260
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_9 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_9(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_9(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_9

// @f4 0x14017e310
namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_10 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_10(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_10(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSConstructFormsInAllFilesMap_10

// @f4 0x14017e370
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellBlocksMap {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellBlocksMap(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellBlocksMap

// @f4 0x14017e400
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellSubBlocksMap {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellSubBlocksMap(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellSubBlocksMap

// @f4 0x14017e490
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellsMap {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellsMap(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructCellsMap

// @f4 0x14017e520
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructFormsMap {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_u_int_BGSConstructFormsMap(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BGSConstructFormsMap

// @f4 0x14017e5b0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_ConstructFormData {
// Computes the hash of a 32-bit key into an out parameter.
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);

// One slot of the hash table: a 4-byte key, a 16-byte value and the next
// slot in the same bucket.
struct HashEntry {
    uint32_t key;        // +0x00
    uint32_t hash;       // +0x04
    void*    first;      // +0x08
    void*    second;     // +0x10
    HashEntry* next;     // +0x18
};

struct HashTable {
    uint32_t size;       // +0x00
    uint32_t capacity;   // +0x04
    uint32_t freeCount;  // +0x08
    uint32_t unk0C;      // +0x0C
    HashEntry* end;      // +0x10
    uint32_t unk18;      // +0x18
    uint32_t unk1C;      // +0x1C
    HashEntry* entries;  // +0x20
};

struct HashValue {
    void* first;
    void* second;
};

bool BSTScatterTableBase_GetAtImpl_u_int_ConstructFormData(HashTable* table, const uint32_t& key, HashValue* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool ok = found != 0;
    if (ok) {
        out->first = found->first;
        out->second = found->second;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_ConstructFormData

// @f4 0x14017e650
namespace ns_BSTScatterTableBase_GetAtImpl_TESFile_BGSConstructFormsInFileMap {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TESFile_BGSConstructFormsInFileMap(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESFile_BGSConstructFormsInFileMap

// @f4 0x14017e720
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap {
// BSTScatterTableEntry<uint, BGSConstructCellBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellBlocksMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellBlocksMap*: the counts of a hash table.
struct UintBGSConstructCellBlocksMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellBlocksMapEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap(UintBGSConstructCellBlocksMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellBlocksMapEntry* UintBGSConstructCellBlocksMapEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap(UintBGSConstructCellBlocksMapEntry* entries)
{
    UintBGSConstructCellBlocksMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap

// @f4 0x14017e780
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2 {
// BSTScatterTableEntry<uint, BGSConstructCellSubBlocksMap*>: one slot of the hash table.
struct UintBGSConstructCellSubBlocksMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellSubBlocksMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellSubBlocksMap*: the counts of a hash table.
struct UintBGSConstructCellSubBlocksMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellSubBlocksMapEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2(UintBGSConstructCellSubBlocksMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellSubBlocksMapEntry* UintBGSConstructCellSubBlocksMapEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2(UintBGSConstructCellSubBlocksMapEntry* entries)
{
    UintBGSConstructCellSubBlocksMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017e7e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3 {
// BSTScatterTableEntry<uint, BGSConstructCellsMap*>: one slot of the hash table.
struct UintBGSConstructCellsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructCellsMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructCellsMap*: the counts of a hash table.
struct UintBGSConstructCellsMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructCellsMapEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3(UintBGSConstructCellsMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructCellsMapEntry* UintBGSConstructCellsMapEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3(UintBGSConstructCellsMapEntry* entries)
{
    UintBGSConstructCellsMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017e840
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4 {
// BSTScatterTableEntry<uint, BGSConstructFormsMap*>: one slot of the hash table.
struct UintBGSConstructFormsMapEntry {
    uint32_t key;
    void* value;
    UintBGSConstructFormsMapEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSConstructFormsMap*: the counts of a hash table.
struct UintBGSConstructFormsMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSConstructFormsMapEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4(UintBGSConstructFormsMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSConstructFormsMapEntry* UintBGSConstructFormsMapEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4(UintBGSConstructFormsMapEntry* entries)
{
    UintBGSConstructFormsMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017e8a0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_5 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_5(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017e8f0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6 {
// BSTScatterTableEntry<TESFile*, BGSConstructFormsInFileMap*>: one slot of the hash table.
struct TESFileBGSConstructFormsInFileMapEntry {
    void* key;
    void* value;
    TESFileBGSConstructFormsInFileMapEntry* next;
};

// BSTScatterTableKernel for keys TESFile* and values BGSConstructFormsInFileMap*: the counts of a hash table.
struct TESFileBGSConstructFormsInFileMapEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFileBGSConstructFormsInFileMapEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6(TESFileBGSConstructFormsInFileMapEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFileBGSConstructFormsInFileMapEntry* TESFileBGSConstructFormsInFileMapEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6(TESFileBGSConstructFormsInFileMapEntry* entries)
{
    TESFileBGSConstructFormsInFileMapEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017ea00
namespace ns_BSTScatterTableDefaultHashPolicy_TESFile_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_TESFile_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESFile_Hash

// @f4 0x14017ec00
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_InitialReserve {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_OffsetData_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_InitialReserve

// @f4 0x14017ec40
namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup {
// src: PDB 1.10.155

extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" bool BSTArrayBase_InitialReserve(void* arrBase, BSTArrayBase::IAllocatorFunctor& func, uint32_t cap, uint32_t itemSize);

struct LocalFunc {
    void* vftable;
    void* allocator;
};

struct Elem {
    uint32_t f00;
    uint32_t unk04;
    uint64_t f08;
    Elem() : f00(0), f08(0) {}
};

struct ScrapArr {
    void* scrapHeap;
    Elem* pData;
    uint32_t uiCapacity;
    uint32_t unk14;
    uint32_t uiSize;

    bool InitialSetup(uint32_t initCap, uint32_t initSize);
};

bool ScrapArr::InitialSetup(uint32_t initCap, uint32_t initSize) {
    uiSize = 0;
    uint32_t allocCap = (initCap > initSize) ? initCap : initSize;
    LocalFunc func;
    func.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    func.allocator = this;
    bool ok = BSTArrayBase_InitialReserve(&uiSize, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), allocCap, sizeof(Elem));
    if (ok && initSize) {
        Elem* p = pData;
        for (uint32_t i = 0; i < initSize; ++i) {
            ::new (&p[i]) Elem();
        }
        uiSize = initSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_OffsetData_BSScrapArrayAllocator_InitialSetup

// @f4 0x14017edb0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellBlocksMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellBlocksMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellBlocksMap

// @f4 0x14017edc0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellSubBlocksMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellSubBlocksMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellSubBlocksMap

// @f4 0x14017edd0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellsMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellsMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructCellsMap

// @f4 0x14017ede0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructFormsMap {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructFormsMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BGSConstructFormsMap

// @f4 0x14017edf0
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_ConstructFormData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_ConstructFormData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_ConstructFormData

// @f4 0x14017ee00
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESFile_BGSConstructFormsInFileMap {
void BSTScatterTableKernel_NoOpFunctor_TESFile_BGSConstructFormsInFileMap()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESFile_BGSConstructFormsInFileMap

// @f4 0x14017ee10
namespace ns_TESDataHandler_QCompiledFiles {
struct Obj { char m_pad[1]; };
Obj* TESDataHandler_QCompiledFiles(Obj* self) { return (Obj*)((char*)self + 0xfc0); }
}   // namespace ns_TESDataHandler_QCompiledFiles

// @f4 0x14017ee20
namespace ns_TESObjectREFR_QForcedPersistent {
struct Flags
{
	char pad00[0x18];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool TESObjectREFR_QForcedPersistent(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_TESObjectREFR_QForcedPersistent

// @f4 0x14017ee30
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSConstructFormsInAllFilesMap {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSConstructFormsInAllFilesMap(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSConstructFormsInAllFilesMap

// @f4 0x14017ee40
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSConstructFormsInAllFilesMap_2 {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BGSConstructFormsInAllFilesMap_2(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017ee50
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructCellsMap_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructCellsMap_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructCellsMap_QKey

// @f4 0x14017ee60
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructFormsMap_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructFormsMap_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructFormsMap_QKey

// @f4 0x14017ee70
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ConstructFormData_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_ConstructFormData_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ConstructFormData_QKey

// @f4 0x14017ee80
namespace ns_BSTScatterTableDefaultKVStorage_TESFile_BGSConstructFormsInFileMap_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESFile_BGSConstructFormsInFileMap_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESFile_BGSConstructFormsInFileMap_QKey

// @f4 0x14017ee90
namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap

// @f4 0x14017eea0
namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_2 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_2(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017eeb0
namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_3 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_3(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017eec0
namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_4 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_4(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017eed0
namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_5 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_5(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017eee0
namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_6 {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_6(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017eef0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_35[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap()
{
    return BSTScatterTableKernel_deadbeef_35;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap

// @f4 0x14017ef00
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_2 {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_34[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_2()
{
    return BSTScatterTableKernel_deadbeef_34;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017ef10
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_3 {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_33[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_3()
{
    return BSTScatterTableKernel_deadbeef_33;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017ef20
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_4 {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_32[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_4()
{
    return BSTScatterTableKernel_deadbeef_32;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017ef30
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_5 {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_31[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_5()
{
    return BSTScatterTableKernel_deadbeef_31;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017ef40
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_6 {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_36[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_6()
{
    return BSTScatterTableKernel_deadbeef_36;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017ef50
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap

// @f4 0x14017ef60
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017ef70
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructCellsMap_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructCellsMap_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructCellsMap_QValue

// @f4 0x14017ef80
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructFormsMap_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructFormsMap_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSConstructFormsMap_QValue

// @f4 0x14017ef90
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ConstructFormData_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_ConstructFormData_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_ConstructFormData_QValue

// @f4 0x14017efa0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017efb0
namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap

// @f4 0x14017efc0
namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_2

// @f4 0x14017efd0
namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017efe0
namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_4

// @f4 0x14017eff0
namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_5

// @f4 0x14017f000
namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSConstructFormsInAllFilesMap_6

// @f4 0x14017f010
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_7(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_7(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f120
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_2 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_8(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_2(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_8(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_2
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f230
namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3 {
struct MemoryManager;
extern "C" void  MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" uint32_t      MemoryManager_Instance_uiinitFence;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_9(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(MemoryManager_Allocate(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_9(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3

// @f4 0x14017f340
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_4 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_10(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_4(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_10(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_4
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f450
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_5 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_11(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_5(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 24> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_11(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_5
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f560
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_6 {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_12(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_6(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_12(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_6
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14017f670
namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_ConstructFormData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_ConstructFormData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace ns_BSTArray_ConstructFormData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14017f6b0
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

class TESForm;

// A constructed form record.  src: PC_PDB_2019 ConstructFormData (16 bytes)
struct ConstructFormData {
    TESForm* pForm;
    uint32_t iFlags;
};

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

// @f4 0x14017f7b0
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_7 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_7

// @f4 0x14017f900
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_8 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_8

// @f4 0x14017fa50
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_9 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_9

// @f4 0x14017fba0
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_10 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_10

// @f4 0x14017fcf0
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_11 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_11(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_11

// @f4 0x14017fe80
namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_12 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_12(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSConstructFormsInAllFilesMap_6(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_12

// @f4 0x14017ffd0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellBlocksMap {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellBlocksMap(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellBlocksMap

// @f4 0x140180060
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellSubBlocksMap {
struct TableEntry;
struct Value;

struct ScatterTable
{
    void* allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_2(ScatterTable* table);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_2(ScatterTable* table, TableEntry* entries, uint32_t hash,
                   const uint32_t* key, const Value* value, bool* inserted);

void BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellSubBlocksMap(ScatterTable* table, const uint32_t& key, const Value& value)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&computedHash, key, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_2(table, table->entries, hash, &key, &value, &inserted))
    {
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_2(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellSubBlocksMap

// @f4 0x1401800f0
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellsMap {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellsMap(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_3(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructCellsMap

// @f4 0x140180180
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructFormsMap {
void BSCRC32_GenerateCRC_u_int_u_int_u_int( uint32_t* outHash, uint32_t key, uint32_t seed );
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_4( void* table, void* entries, uint32_t hash, const uint32_t* key, const void* value, bool* outInserted );
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_4( void* table );

struct ScatterTable  // src: reasoned
{
	uint64_t header[4];
	void* entries;

	__forceinline void InsertWithHash( uint32_t hash, const uint32_t* key, const void* value )
	{
		bool inserted;
		while ( !BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_4( this, entries, hash, key, value, &inserted ) )
		{
			BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_4( this );
		}
	}

	void BSTScatterTableBase_SetAtImpl_u_int_BGSConstructFormsMap( const uint32_t* key, const void* value );  // src: reasoned
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_u_int_BGSConstructFormsMap( const uint32_t* key, const void* value )
{
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int( &hash, *key, 0 );
	InsertWithHash( hash, key, value );
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_BGSConstructFormsMap

// @f4 0x140180210
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_ConstructFormData {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_5(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_5(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_ConstructFormData(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_5(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_5(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_ConstructFormData

// @f4 0x1401802a0
namespace ns_BSTScatterTableBase_SetAtImpl_TESFile_BGSConstructFormsInFileMap {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_6(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESFile_BGSConstructFormsInFileMap(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSConstructFormsInAllFilesMap_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSConstructFormsInAllFilesMap_6(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFile_BGSConstructFormsInFileMap

// @f4 0x1429ad660
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSConstructFormsInAllFilesMap {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSConstructFormsInAllFilesMap(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad6b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2

// @f4 0x1429ad6c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3

// @f4 0x1429ad6d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4

// @f4 0x1429ad6e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5

// @f4 0x1429ad6f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6

// @f4 0x1429ad700
namespace ns_init_DEG_15_BGSConstructFormsInAllFilesMap {
extern float DEG_1_BGSConstructFormsInAllFilesMap;
extern float DEG_15_BGSConstructFormsInAllFilesMap;

// Derives one global setting from another at startup.
void init_DEG_15_BGSConstructFormsInAllFilesMap()
{
    DEG_15_BGSConstructFormsInAllFilesMap = DEG_1_BGSConstructFormsInAllFilesMap * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad720
namespace ns_init_DEG_1_BGSConstructFormsInAllFilesMap {
extern float DEG_TO_RAD_BGSConstructFormsInAllFilesMap;
extern float DEG_1_BGSConstructFormsInAllFilesMap;

void init_DEG_1_BGSConstructFormsInAllFilesMap()
{
    DEG_1_BGSConstructFormsInAllFilesMap = DEG_TO_RAD_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_DEG_1_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad740
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSConstructFormsInAllFilesMap {
extern unsigned char EmptyIdentifierSC_BGSConstructFormsInAllFilesMap[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSConstructFormsInAllFilesMap()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSConstructFormsInAllFilesMap, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad750
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConstructFormsInAllFilesMap {
extern float fHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
extern float fBS2HkScaleSC_BGSConstructFormsInAllFilesMap;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSConstructFormsInAllFilesMap()
{
    fBS2HkScaleSC_BGSConstructFormsInAllFilesMap = 1.0f / fHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad770
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap {
extern float DEG_15_BGSConstructFormsInAllFilesMap;
extern float fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap()
{
    fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap = DEG_15_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad790
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap {
extern float DEG_15_BGSConstructFormsInAllFilesMap;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap = DEG_15_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad7b0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSConstructFormsInAllFilesMap {
extern float DEG_1_BGSConstructFormsInAllFilesMap;
extern float fSmallAngleS_BGSConstructFormsInAllFilesMap;

void init_Movement_Constants_fSmallAngleS_BGSConstructFormsInAllFilesMap()
{
    fSmallAngleS_BGSConstructFormsInAllFilesMap = DEG_1_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad7d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap {
extern float DEG_1_BGSConstructFormsInAllFilesMap;
extern float fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap;

void init_Movement_Constants_fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap()
{
    fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap = DEG_1_BGSConstructFormsInAllFilesMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad7f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConstructFormsInAllFilesMap {
extern "C" float fBS2HkScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vBS2HkScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSConstructFormsInAllFilesMap;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSConstructFormsInAllFilesMap;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSConstructFormsInAllFilesMap()
{
    float v = fBS2HkScaleSC_BGSConstructFormsInAllFilesMap;
    vBS2HkScaleSC_BGSConstructFormsInAllFilesMap = v;
    vBS2HkScaleSC_m128_f32_1_BGSConstructFormsInAllFilesMap = v;
    vBS2HkScaleSC_m128_f32_2_BGSConstructFormsInAllFilesMap = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSConstructFormsInAllFilesMap

// @f4 0x1429ad820
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSConstructFormsInAllFilesMap {
extern "C" float fHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vHk2BSScaleSC_BGSConstructFormsInAllFilesMap;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSConstructFormsInAllFilesMap;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSConstructFormsInAllFilesMap;

// src: reasoned name - copies the source float into the three component globals.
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

// src: reasoned name from releasing every object reference in the global handle table.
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap

// @f4 0x142b588f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_2

// @f4 0x142b58900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_3

// @f4 0x142b58910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_4

// @f4 0x142b58920
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_5

// @f4 0x142b58930
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSConstructFormsInAllFilesMap_6
