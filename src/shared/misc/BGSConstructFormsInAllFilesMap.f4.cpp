// Functions of shared/misc/BGSConstructFormsInAllFilesMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1401768e0
namespace ns_BGSConstructCellsMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int {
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
    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

// src: PC_PDB_2019 0x1401768e0
void BGSConstructCellsMap::AddCellForm(TESWorldSpace*, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    BGSConstructFormsMap* pformsMap;
    if (!GetAt(CellKey(aiCellX, aiCellY), pformsMap)) {
        pformsMap = new BGSConstructFormsMap;
        SetAt(CellKey(aiCellX, aiCellY), pformsMap);
    }
    pformsMap->AddForm(apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructCellsMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int

// @f4 0x140176ad0
namespace ns_BGSConstructCellSubBlocksMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_32[];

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

    bool IsValid(const Entry* entry) const { return entry && entry != sentinel; }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && !entry->IsEmpty()) {
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        found = entry;
                        break;
                    }
                    entry = entry->GetNext();
                } while (IsValid(entry));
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

// @f4-second-body 0x14017b450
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
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::Entry* entry = this->Find(this->entries, hash, key);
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
    uint32_t unk14;
    unsigned short sInGameFormFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetPermanentlyPersistent() const;
};

class TESObjectCELL : public TESForm {
public:
    unsigned int GetGroupBlockKey();
    unsigned int GetGroupSubBlockKey();
};

class BGSConstructFormsMap;

class BGSConstructCellsMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructCellsMap() : BSTHashMap<unsigned int, BGSConstructFormsMap*>(BSTScatterTableKernel_deadbeef_32) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

class BGSConstructCellSubBlocksMap : public BSTHashMap<unsigned int, BGSConstructCellsMap*> {
public:
    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

// src: PC_PDB_2019 0x140176ad0
void BGSConstructCellSubBlocksMap::AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    unsigned int isubBlock = apCell->GetGroupSubBlockKey();
    BGSConstructCellsMap* pcellsMap;
    if (!GetAt(isubBlock, pcellsMap)) {
        pcellsMap = new BGSConstructCellsMap;
        SetAt(isubBlock, pcellsMap);
    }
    pcellsMap->AddCellForm(apCell, apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructCellSubBlocksMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int

// @f4 0x140176c80
namespace ns_BGSConstructCellSubBlocksMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_32[];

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

// @f4-second-body 0x14017b450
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
    uint32_t unk14;
    unsigned short sInGameFormFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetPermanentlyPersistent() const;
};

unsigned int TESObjectCELL_CalcExtGroupSubBlockKey(int cellX, int cellY);   // the key of a cell's sub-block

class BGSConstructFormsMap;

class BGSConstructCellsMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructCellsMap() : BSTHashMap<unsigned int, BGSConstructFormsMap*>(BSTScatterTableKernel_deadbeef_32) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

class BGSConstructCellSubBlocksMap : public BSTHashMap<unsigned int, BGSConstructCellsMap*> {
public:
    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

// src: PC_PDB_2019 0x140176c80
void BGSConstructCellSubBlocksMap::AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    unsigned int isubBlock = TESObjectCELL_CalcExtGroupSubBlockKey(aiCellX, aiCellY);
    BGSConstructCellsMap* pcellsMap;
    if (!GetAt(isubBlock, pcellsMap)) {
        pcellsMap = new BGSConstructCellsMap;
        SetAt(isubBlock, pcellsMap);
    }
    pcellsMap->AddCellForm(apWorldSpace, aiCellX, aiCellY, apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructCellSubBlocksMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int

// @f4 0x140176ea0
namespace ns_BGSConstructCellBlocksMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_31[];
extern char BSTScatterTableKernel_deadbeef_33[];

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

// @f4-second-body 0x14017b2e0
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
    uint32_t unk14;
    unsigned short sInGameFormFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetPermanentlyPersistent() const;
};

class TESObjectCELL : public TESForm {
public:
    unsigned int GetGroupBlockKey();
};

class BGSConstructFormsMap : public BSTHashMap<unsigned int, TESForm*> {
public:
    BGSConstructFormsMap() : BSTHashMap<unsigned int, TESForm*>(BSTScatterTableKernel_deadbeef_31), unk30(0) {}

    void AddForm(TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    unsigned int unk30;
};

class BGSConstructCellSubBlocksMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructCellSubBlocksMap() : BSTHashMap<unsigned int, BGSConstructFormsMap*>(BSTScatterTableKernel_deadbeef_33) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

class BGSConstructCellBlocksMap : public BSTHashMap<unsigned int, BGSConstructCellSubBlocksMap*> {
public:
    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    BGSConstructFormsMap* pPersistentCell;
    bool bExteriors;
};

// src: PC_PDB_2019 0x140176ea0
void BGSConstructCellBlocksMap::AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    if (bExteriors && apForm) {
        TESObjectREFR* reference = apForm->unk198();
        if (reference && reference->GetPermanentlyPersistent() && !reference->GetTemporary()) {
            if (!pPersistentCell)
                pPersistentCell = new BGSConstructFormsMap;
            pPersistentCell->AddForm(apForm, aiFormID, aiFlags);
            return;
        }
    }

    unsigned int iblock = apCell->GetGroupBlockKey();
    BGSConstructCellSubBlocksMap* pcellSubBlocksMap;
    if (!GetAt(iblock, pcellSubBlocksMap)) {
        pcellSubBlocksMap = new BGSConstructCellSubBlocksMap;
        SetAt(iblock, pcellSubBlocksMap);
    }
    pcellSubBlocksMap->AddCellForm(apCell, apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructCellBlocksMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int

// @f4 0x1401770f0
namespace ns_BGSConstructCellBlocksMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_31[];
extern char BSTScatterTableKernel_deadbeef_33[];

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

// @f4-second-body 0x14017b2e0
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
    uint32_t unk14;
    unsigned short sInGameFormFlags;
};

class TESObjectREFR : public TESForm {
public:
    bool GetPermanentlyPersistent() const;
};

unsigned int TESObjectCELL_CalcExtGroupBlockKey(int cellX, int cellY);   // the key of a cell's block

class BGSConstructFormsMap : public BSTHashMap<unsigned int, TESForm*> {
public:
    BGSConstructFormsMap() : BSTHashMap<unsigned int, TESForm*>(BSTScatterTableKernel_deadbeef_31), unk30(0) {}

    void AddForm(TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    unsigned int unk30;
};

class BGSConstructCellSubBlocksMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructCellSubBlocksMap() : BSTHashMap<unsigned int, BGSConstructFormsMap*>(BSTScatterTableKernel_deadbeef_33) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

class BGSConstructCellBlocksMap : public BSTHashMap<unsigned int, BGSConstructCellSubBlocksMap*> {
public:
    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    BGSConstructFormsMap* pPersistentCell;
    bool bExteriors;
};

// src: PC_PDB_2019 0x1401770f0
void BGSConstructCellBlocksMap::AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    if (apForm) {
        TESObjectREFR* reference = apForm->unk198();
        if (reference && reference->GetPermanentlyPersistent() && !reference->GetTemporary()) {
            if (!pPersistentCell)
                pPersistentCell = new BGSConstructFormsMap;
            pPersistentCell->AddForm(apForm, aiFormID, aiFlags);
            return;
        }
    }

    unsigned int iblock = TESObjectCELL_CalcExtGroupBlockKey(aiCellX, aiCellY);
    BGSConstructCellSubBlocksMap* pcellSubBlocksMap;
    if (!GetAt(iblock, pcellSubBlocksMap)) {
        pcellSubBlocksMap = new BGSConstructCellSubBlocksMap;
        SetAt(iblock, pcellSubBlocksMap);
    }
    pcellSubBlocksMap->AddCellForm(apWorldSpace, aiCellX, aiCellY, apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructCellBlocksMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int

// @f4 0x140177410
namespace ns_BGSConstructWorldSpacesMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_34[];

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
                    if (!entry)
                        break;
                } while (entry != sentinel);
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

// @f4-second-body 0x14017b170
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

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
public:
    bool IsInterior() const { return sCellFlags & 1; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    uint64_t unk20[4];
    unsigned short sCellFlags;
    uint64_t unk48[16];
    TESWorldSpace* pWorldSpace;
};

class BGSConstructFormsMap;

class BGSConstructCellBlocksMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructCellBlocksMap(bool exteriors) : BSTHashMap<unsigned int, BGSConstructFormsMap*>(BSTScatterTableKernel_deadbeef_34), pPersistentCell(0), bExteriors(exteriors) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    BGSConstructFormsMap* pPersistentCell;
    bool bExteriors;
};

class BGSConstructWorldSpacesMap : public BSTHashMap<unsigned int, BGSConstructCellBlocksMap*> {
public:
    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

// src: PC_PDB_2019 0x140177410
void BGSConstructWorldSpacesMap::AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    unsigned int iworldSpaceID = apCell->GetWorldSpace()->iFormID;
    BGSConstructCellBlocksMap* pcellBlocksMap;
    if (!GetAt(iworldSpaceID, pcellBlocksMap)) {
        pcellBlocksMap = new BGSConstructCellBlocksMap(true);
        SetAt(iworldSpaceID, pcellBlocksMap);
    }
    pcellBlocksMap->AddCellForm(apCell, apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructWorldSpacesMap_AddCellForm_TESObjectCELL_TESForm_u_int_u_int

// @f4 0x1401775c0
namespace ns_BGSConstructWorldSpacesMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain markers of the tables below.
extern char BSTScatterTableKernel_deadbeef_34[];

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

// @f4-second-body 0x14017b170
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

class TESWorldSpace : public TESForm {
};

class BGSConstructFormsMap;

class BGSConstructCellBlocksMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructCellBlocksMap(bool exteriors) : BSTHashMap<unsigned int, BGSConstructFormsMap*>(BSTScatterTableKernel_deadbeef_34), pPersistentCell(0), bExteriors(exteriors) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    BGSConstructFormsMap* pPersistentCell;
    bool bExteriors;
};

class BGSConstructWorldSpacesMap : public BSTHashMap<unsigned int, BGSConstructCellBlocksMap*> {
public:
    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
};

// src: PC_PDB_2019 0x1401775c0
void BGSConstructWorldSpacesMap::AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags)
{
    unsigned int iworldSpaceID = apWorldSpace->iFormID;
    BGSConstructCellBlocksMap* pcellBlocksMap;
    if (!GetAt(iworldSpaceID, pcellBlocksMap)) {
        pcellBlocksMap = new BGSConstructCellBlocksMap(true);
        SetAt(iworldSpaceID, pcellBlocksMap);
    }
    pcellBlocksMap->AddCellForm(apWorldSpace, aiCellX, aiCellY, apForm, aiFormID, aiFlags);
}
}   // namespace ns_BGSConstructWorldSpacesMap_AddCellForm_TESWorldSpace_int_int_TESForm_u_int_u_int

// @f4 0x140177890
namespace ns_BGSConstructFormsInFileMap_AddForm {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// The end-of-chain marker of the table below.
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

    bool IsValid(const Entry* entry) const { return entry && entry != sentinel; }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && !entry->IsEmpty()) {
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        found = entry;
                        break;
                    }
                    entry = entry->GetNext();
                } while (IsValid(entry));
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
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::Entry* entry = this->Find(this->entries, hash, key);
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

class TESForm;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;

bool GetLocationCellOrWorld(TESForm* apForm, TESObjectCELL*& apCell, TESWorldSpace*& apWorld);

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
    virtual int GetFormType() const;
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

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm {
public:
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual void unk1D8();
    virtual void unk1E0();
    virtual void unk1E8();
    virtual void unk1F0();
    virtual void unk1F8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual bool GetEditorLocation(NiPoint3& loc, NiPoint3& angle, TESForm*& locationForm, TESForm* unk) const;

    TESWorldSpace* GetWorldspace();
    TESObjectCELL* GetParentCell() const { return pParentCell; }
    const NiPoint3& GetLocation() const { return location; }

    uint64_t unk20[19];
    TESObjectCELL* pParentCell;
    uint64_t unkC0[2];
    NiPoint3 location;
};

class TESWorldSpace : public TESForm {
};

class TESObjectCELL : public TESForm {
public:
    int GetDataX() const;
    int GetDataY() const;
    bool IsInterior() const { return sCellFlags & 1; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }

    uint64_t unk20[4];
    unsigned short sCellFlags;
    uint64_t unk48[16];
    TESWorldSpace* pWorldSpace;
};

TESObjectCELL* NavMesh_GetParentCell(TESForm* navMesh);

class BGSConstructFormsMap : public BSTHashMap<unsigned int, TESForm*> {
public:
    BGSConstructFormsMap() : BSTHashMap<unsigned int, TESForm*>(BSTScatterTableKernel_deadbeef_31), iFlags(0) {}

    void AddForm(TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    unsigned int iFlags;
};

class BGSConstructCellBlocksMap;
class BGSConstructWorldSpacesMap;

class BGSConstructFormsInFileMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    void AddForm(TESForm* apForm, unsigned int aiFlags);
    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);
    void AddCellForm(TESWorldSpace* apWorldSpace, int aiCellX, int aiCellY, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    BGSConstructCellBlocksMap* pInteriorCells;
    BGSConstructWorldSpacesMap* pWorldSpaces;
    unsigned int iCount;
};

struct FormTypeInfo {
    unsigned int iformString;
    uint32_t unk04;
    uint64_t unk08[2];
};
extern FormTypeInfo formEnumString_0_iFormString[];

inline int Floor(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (value - whole >= 0.0f)
        return static_cast<int>(whole);
    whole -= 1.0f;
    return static_cast<int>(whole);
}

// src: PC_PDB_2019 0x140177890
void BGSConstructFormsInFileMap::AddForm(TESForm* apForm, unsigned int aiFlags)
{
    int formType = apForm->GetFormType();
    TESObjectREFR* preference = apForm->unk198();
    if (preference) {
        NiPoint3 loc;
        NiPoint3 angle;
        TESForm* plocationForm = 0;
        TESObjectCELL* pcell = 0;
        TESWorldSpace* pworld = 0;

        if (preference->GetEditorLocation(loc, angle, plocationForm, 0)) {
            GetLocationCellOrWorld(plocationForm, pcell, pworld);
        } else {
            pworld = preference->GetWorldspace();
            if (pworld)
                loc = preference->GetLocation();
            else
                pcell = preference->GetParentCell();
        }

        if (pworld) {
            int icellX = Floor(loc.x) >> 12;
            int icellY = Floor(loc.y) >> 12;
            AddCellForm(pworld, icellX, icellY, apForm, 0, aiFlags);
        } else if (pcell) {
            AddCellForm(pcell, apForm, 0, aiFlags);
        }
    } else if (formType == 0x4C) {
        TESObjectCELL* pcell = NavMesh_GetParentCell(apForm);
        if (pcell) {
            TESWorldSpace* pworld = pcell->GetWorldSpace();
            if (pworld)
                AddCellForm(pworld, pcell->GetDataX(), pcell->GetDataY(), apForm, 0, aiFlags);
            else
                AddCellForm(pcell, apForm, 0, aiFlags);
        }
    } else if (formType == 0x3F) {
        AddCellForm(static_cast<TESObjectCELL*>(apForm), apForm, 0, aiFlags);
    } else if (formType != 0x4A) {
        unsigned int iformString = formEnumString_0_iFormString[apForm->GetFormType()].iformString;
        BGSConstructFormsMap* pformsMap;
        if (!GetAt(iformString, pformsMap)) {
            pformsMap = new BGSConstructFormsMap;
            SetAt(iformString, pformsMap);
        }
        pformsMap->AddForm(apForm, 0, aiFlags);
        ++iCount;
    }
}
}   // namespace ns_BGSConstructFormsInFileMap_AddForm

// @f4 0x140178c50
namespace ns_BGSConstructFormsInAllFilesMap_dtor {
// Destructor: runs the cleanup of its own state, releases three arrays in reverse order,
// then the base part that sits after the first word.

void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BGSConstructFormsInAllFilesMap_Clear(void* self) throw();

class Base_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_6 {
public:
    ~Base_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_6() throw();
    uint8_t unk[0x28];
};

struct CueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    ~CueArray() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class Holder {
public:
    ~Holder() throw();
    uint64_t unk00;
    Base_BSTScatterTableBase_dtor_BGSConstructFormsInAllFilesMap_6 part;  // +0x08
    CueArray arrays[3];       // +0x30
};

Holder::~Holder() throw()
{
    BGSConstructFormsInAllFilesMap_Clear(this);
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_dtor

// @f4 0x140178db0
namespace ns_BGSConstructFormsInAllFilesMap_AddForm {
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

// Files the thread's allocations under one memory context while it lives.
class AutoMemContext {
public:
    AutoMemContext(unsigned int context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    unsigned int previous;
};

class TESFile;

class TESForm {
public:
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
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual TESFile* unkB8();   // the file the form comes from
};

class BGSConstructFormsMap;

class BGSConstructFormsInFileMap : public BSTHashMap<unsigned int, BGSConstructFormsMap*> {
public:
    BGSConstructFormsInFileMap() : unk30(0), unk38(0), iCount(0) {}

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddForm(TESForm* apForm, unsigned int aiFlags);

    uint64_t unk30;
    uint64_t unk38;
    unsigned int iCount;
};

class BGSConstructFormsInAllFilesMap : public BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> {
public:
    void AddForm(TESForm* apForm, unsigned int aiFlags);

    uint64_t unk30[9];
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140178db0
void BGSConstructFormsInAllFilesMap::AddForm(TESForm* apForm, unsigned int aiFlags)
{
    if (apForm) {
        TESFile* pfile = apForm->unkB8();
        if (pfile) {
            BGSConstructFormsInFileMap* pformsInFileMap;
            if (!GetAt(pfile, pformsInFileMap)) {
                AutoMemContext context(0x56);
                pformsInFileMap = new BGSConstructFormsInFileMap;
                SetAt(pfile, pformsInFileMap);
            }
            pformsInFileMap->AddForm(apForm, aiFlags);
            ++iCount;
        }
    }
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_AddForm

// @f4 0x140178fd0
namespace ns_BGSConstructFormsInAllFilesMap_AddReference_TESObjectCELL_u_int_u_int {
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

    bool IsValid(const Entry* entry) const { return entry && entry != sentinel; }

    Entry* Find(Entry* table, unsigned int hash, const Key& key)
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && !entry->IsEmpty()) {
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        found = entry;
                        break;
                    }
                    entry = entry->GetNext();
                } while (IsValid(entry));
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
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::Entry* entry = this->Find(this->entries, hash, key);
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

    void AddCellForm(TESObjectCELL* apCell, TESForm* apForm, unsigned int aiFormID, unsigned int aiFlags);

    uint64_t unk30;
    uint64_t unk38;
    unsigned int iCount;
};

class BGSConstructFormsInAllFilesMap : public BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> {
public:
    void AddReference(TESObjectCELL* apParentCell, unsigned int aiRefID, unsigned int aiFlags);

protected:
    TESFile* GetFileForFormID(unsigned int aiFormID) const;

public:

    uint64_t unk30[9];
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140178fd0
void BGSConstructFormsInAllFilesMap::AddReference(TESObjectCELL* apParentCell, unsigned int aiRefID, unsigned int aiFlags)
{
    if (apParentCell) {
        TESFile* pfile = GetFileForFormID(aiRefID);
        if (pfile) {
            BGSConstructFormsInFileMap* pformsInFileMap;
            if (!GetAt(pfile, pformsInFileMap)) {
                pformsInFileMap = new BGSConstructFormsInFileMap;
                SetAt(pfile, pformsInFileMap);
            }
            pformsInFileMap->AddCellForm(apParentCell, 0, aiRefID, aiFlags);
            ++iCount;
        }
    }
}
}   // namespace ns_BGSConstructFormsInAllFilesMap_AddReference_TESObjectCELL_u_int_u_int
