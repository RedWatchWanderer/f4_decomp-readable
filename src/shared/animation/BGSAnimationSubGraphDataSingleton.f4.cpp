// Functions of shared/animation/BGSAnimationSubGraphDataSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <type_traits>
#include <new>

// @f4 0x140030140
namespace ns_BGSAnimationSubGraphDataSingleton_ctor {
class BGSAnimationSubGraphDataSingleton;
extern BGSAnimationSubGraphDataSingleton* BSTSingletonSDMBase_pinstanceS_12;

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T, template <class> class Storage>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T>>>
{
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <>
inline BGSAnimationSubGraphDataSingleton*&
BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>::Instance()
{
    return BSTSingletonSDMBase_pinstanceS_12;
}

struct BSTScatterTableDefaultKVStorage {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Key, class Value, class Storage, class Hash> struct BSTScatterTableTraits {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

typedef BSTScatterTableEntry<unsigned, unsigned, BSTScatterTableDefaultKVStorage> SubGraphIndexEntry;
extern const SubGraphIndexEntry BSTScatterTableKernel_deadbeef_4;

class SubGraphIndexKernel
    : BSTScatterTableTraits<unsigned, unsigned, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned>>,
      BSTScatterTableDefaultHashPolicy<unsigned>
{
protected:
    explicit SubGraphIndexKernel(const SubGraphIndexEntry* sentinel)
        : capacity(0), freeCount(0), lastFree(0), endEntry(sentinel) {}

private:
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    const SubGraphIndexEntry* endEntry;
};

class SubGraphIndexTable : SubGraphIndexKernel
{
public:
    SubGraphIndexTable() : SubGraphIndexKernel(&BSTScatterTableKernel_deadbeef_4), entries(nullptr) {}

private:
    BSTScatterTableHeapAllocator<SubGraphIndexEntry> allocator;
    SubGraphIndexEntry* entries;
};

struct SubGraphIndexMap : BSTScatterTableDefaultKVStorage, SubGraphIndexTable {};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

class ListTable;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase elements;
};

class BSReadWriteLock
{
public:
    BSReadWriteLock();

private:
    unsigned writerThread;
    volatile unsigned lockState;
};

class BGSAnimationSubGraphDataSingleton
    : public BSTSingletonSDM<BGSAnimationSubGraphDataSingleton, BSTSingletonSDMOpStaticBuffer>
{
public:
    BGSAnimationSubGraphDataSingleton();

private:
    SubGraphIndexMap raceIndex;
    BSTArray<ListTable> raceSubGraphs;
    BSReadWriteLock lock;
};

// src: PDB 1.10.155
BGSAnimationSubGraphDataSingleton::BGSAnimationSubGraphDataSingleton()
    : raceIndex(), raceSubGraphs(), lock(BSReadWriteLock())
{}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ctor

// @f4 0x140030420
namespace ns_BGSAnimationSubGraphDataSingleton_AddMatchedRace {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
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

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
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

// @f4-second-body 0x1400345a0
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

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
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

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class RaceSubGraphData {
public:
    void RemoveDataForRace(unsigned int auiRaceFormID);
    void DecrementUseCount();
    void IncrementUseCount() { ++cUseCount; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint8_t cUseCount;
};

class BGSAnimationSubGraphDataSingleton {
public:
    bool AddMatchedRace(unsigned int auiRaceFormID, unsigned int auiRaceToMatch);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abCreate);

    uint64_t unk00;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    RaceSubGraphData* pRaceSubGraphData;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t uiRaceSubGraphDataCount;
    uint32_t unk4C;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030420
bool BGSAnimationSubGraphDataSingleton::AddMatchedRace(unsigned int auiRaceFormID, unsigned int auiRaceToMatch)
{
    AutoMemContext context(0x73);
    BSAutoWriteLock lock(DataLock);

    unsigned int uiindexToWrite = GetOrCreateSubGraphIndex(auiRaceToMatch, false);
    unsigned int uiindex;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiindex) && uiindex < uiRaceSubGraphDataCount) {
        pRaceSubGraphData[uiindex].RemoveDataForRace(auiRaceFormID);
        pRaceSubGraphData[uiindex].DecrementUseCount();
    }

    if (uiindexToWrite != 0xffffffff) {
        RaceToSubGraphDataIndexMap.SetAt(auiRaceFormID, uiindexToWrite);
        pRaceSubGraphData[uiindexToWrite].IncrementUseCount();
    }
    return uiindexToWrite != 0xffffffff;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_AddMatchedRace

// @f4 0x140030600
namespace ns_BGSAnimationSubGraphDataSingleton_ClearSubGraphData {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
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

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    template <class T>
    bool GetAndRemoveAt(Entry* table, unsigned int hash, const Key& key, T& value)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        value = entry->GetValue();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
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

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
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

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class RaceSubGraphData {
public:
    void RemoveDataForRace(unsigned int auiRaceFormID);
    void DecrementUseCount();
    void IncrementUseCount() { ++cUseCount; }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint8_t cUseCount;
};

class BGSAnimationSubGraphDataSingleton {
public:
    void ClearSubGraphData(unsigned int aRaceFormIDC);

private:
    unsigned int GetOrCreateSubGraphIndex(unsigned int auiRaceFormID, bool abCreate);

    uint64_t unk00;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> RaceToSubGraphDataIndexMap;
    RaceSubGraphData* pRaceSubGraphData;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t uiRaceSubGraphDataCount;
    uint32_t unk4C;
    BSReadWriteLock DataLock;
};

// src: PC_PDB_2019 0x140030600
void BGSAnimationSubGraphDataSingleton::ClearSubGraphData(unsigned int aRaceFormIDC)
{
    AutoMemContext context(0x73);
    BSAutoWriteLock lock(DataLock);

    unsigned int uiindex;
    if (RaceToSubGraphDataIndexMap.RemoveAt(aRaceFormIDC, uiindex) && uiindex < uiRaceSubGraphDataCount) {
        pRaceSubGraphData[uiindex].RemoveDataForRace(aRaceFormIDC);
        pRaceSubGraphData[uiindex].DecrementUseCount();
    }
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ClearSubGraphData

// @f4 0x1400307b0
namespace ns_BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData {
struct Slot {
    uint32_t key;
    uint32_t index;
    Slot* next;
};

struct Element {
    uint8_t unk00[0x200];
};

struct LockedTable {
    uint8_t unk00[0x14];
    uint32_t size;
    uint64_t unk18;
    Slot* end;
    uint64_t unk28;
    Slot* slots;
    Element* elements;
    uint64_t unk40;
    uint32_t maxIndex;
    uint32_t unk4c;
    uint64_t lock;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
bool RaceSubGraphData_GetBestMatch(Element* element, void* arg1, void* arg2, void* arg3, uint8_t flag, uint64_t value1, uint64_t value2, uint64_t value3);

static inline bool Find(LockedTable* table, uint32_t key, uint32_t* index)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);

    Slot* found = 0;
    if (table->slots) {
        Slot* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }
    bool any = found != 0;
    if (any)
        *index = found->index;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

bool BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData(LockedTable* table, uint32_t key, void* arg1, void* arg2, void* arg3, uint8_t flag, uint64_t value1, uint64_t value2, uint64_t value3)
{
    bool result = false;
    ReadGuard guard(&table->lock);
    uint32_t index;
    if (Find(table, key, &index)) {
        if (index < table->maxIndex) {
            Element* element = &table->elements[index];
            result = RaceSubGraphData_GetBestMatch(element, arg1, arg2, arg3, flag, value1, value2, value3);
        }
    }
    return result;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_GetMatchedSubGraphData

// @f4 0x1400309c0
namespace ns_BGSAnimationSubGraphDataSingleton_HasSubgraphData_u_int_BGSAnimationSubGraphDataSingleton_Role_bool {
struct Object {
    uint8_t unk00[0x10];
    uint32_t count;
    uint8_t unk14[0x1c];
};

struct Block {
    Object entries[10];
    uint8_t unk1e0[0x20];
};

struct Slot {
    uint32_t key;
    uint32_t index;
    Slot* next;
};

struct Table {
    uint8_t unk00[0x14];
    uint32_t size;
    uint8_t unk18[8];
    Slot* end;
    uint8_t unk28[8];
    Slot* slots;
    Block* dataBase;
    uint8_t unk40[8];
    uint32_t limit;
    uint8_t unk4c[4];
    uint64_t lock;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

static inline bool Find(Table* table, uint32_t key, uint32_t* indexOut)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);

    Slot* found = 0;
    if (table->slots) {
        Slot* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *indexOut = found->index;
    return any;
}

bool BGSAnimationSubGraphDataSingleton_HasSubgraphData_u_int_BGSAnimationSubGraphDataSingleton_Role_bool(Table* table, uint32_t key, uint32_t* valuePtr, bool flag)
{
    bool result = false;
    ReadGuard guard(&table->lock);
    uint32_t index;
    if (Find(table, key, &index)) {
        if (index < table->limit) {
            uint32_t value = *valuePtr;
            uint64_t combined = (uint64_t)(value * 2) | (uint64_t)flag;
            result = table->dataBase[index].entries[combined].count > 0;
        }
    }
    return result;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_HasSubgraphData_u_int_BGSAnimationSubGraphDataSingleton_Role_bool

// @f4 0x140030b50
namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_BGSAnimationSubGraphDataSingleton_2 {
// Looks up the animation subgraph data of a race and identifier under the singleton's read lock; when found, copies
// its graph name out and appends its animation paths to the caller's array, and answers whether it was found.
// Class, function and member names from the PDB (src: PDB 1.10.155); the lock scope after CommonLibF4 BSLock.h
// (BSAutoReadLock); the types are private stand-ins with offset names for the ranges this function does not touch.

struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }

private:
    BSReadWriteLock* lock;
};

class BSFixedString
{
public:
    BSFixedString& BSFixedString_operator_assign_BSFixedString(const BSFixedString& other);   // BSFixedString::operator= (src: PDB 1.10.155)

    uint8_t unknown000[8];
};

template <class T> class BSScrapArray;

// The subgraph's array of animation paths.
class AnimationPathArray
{
public:
    bool BSTArray_AppendTo_BSTArray_BSFixedString_BSScrapArrayAllocator(BSScrapArray<BSFixedString>& destination) const;   // AppendTo (src: PDB 1.10.155)

    uint8_t unknown000[0x18];
};

struct SubgraphIdentifier;   // src: PDB 1.10.155

// src: PDB 1.10.155 (type and member names)
struct SubGraphData
{
    uint8_t            unknown000[0x38];
    AnimationPathArray AnimationPathA;   // 38
    uint8_t            unknown050[0x8];
    BSFixedString      GraphName;        // 58
};

// src: PDB 1.10.155 (class, function and member names)
class BGSAnimationSubGraphDataSingleton
{
public:
    bool RetrieveSubGraphData(uint32_t raceFormID, const SubgraphIdentifier& identifier, BSFixedString& graphName,
                              BSScrapArray<BSFixedString>& animationPaths) const;

    // RetrieveSubGraphDataHelper (src: PDB 1.10.155)
    const SubGraphData* BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(uint32_t raceFormID, const SubgraphIdentifier& identifier) const;

    uint8_t                 unknown000[0x50];
    mutable BSReadWriteLock DataLock;   // 50
};

bool BGSAnimationSubGraphDataSingleton::RetrieveSubGraphData(uint32_t raceFormID, const SubgraphIdentifier& identifier,
                                                             BSFixedString& graphName,
                                                             BSScrapArray<BSFixedString>& animationPaths) const
{
    bool found = false;
    BSAutoReadLock lock(&DataLock);
    const SubGraphData* data = BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(raceFormID, identifier);
    if (data)
    {
        found = true;
        graphName.BSFixedString_operator_assign_BSFixedString(data->GraphName);
        data->AnimationPathA.BSTArray_AppendTo_BSTArray_BSFixedString_BSScrapArrayAllocator(animationPaths);
    }
    return found;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_BGSAnimationSubGraphDataSingleton_2

// @f4 0x140030bf0
namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_u_int_SubgraphIdentifier_SubGraphData {
struct BSReadWriteLock {
    uint32_t data[2];
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct ScopedReadLock {
    BSReadWriteLock* m_lock;
    explicit ScopedReadLock(BSReadWriteLock* lock) : m_lock(lock) {
        BSReadWriteLock_LockForRead(m_lock);
    }
    ~ScopedReadLock() {
        if (m_lock) {
            BSReadWriteLock_UnlockRead(m_lock);
        }
    }
};

struct Obj0030bf0 {
    uint8_t unk00[0x50];
    BSReadWriteLock lock50;
};

extern void* BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(Obj0030bf0* self, uint32_t a2, void* a3);
extern void SubGraphData_operator_assign(void* a4, void* p);

// src: PC_PDB_2019 0x140030bf0
bool fn_140030bf0(Obj0030bf0* self, uint32_t a2, void* a3, void* a4) {
    bool ok = false;
    ScopedReadLock guard(&self->lock50);
    void* p = BGSAnimationSubGraphDataSingleton_RetrieveSubGraphDataHelper(self, a2, a3);
    if (p) {
        SubGraphData_operator_assign(a4, p);
        ok = true;
    }
    return ok;
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_RetrieveSubGraphData_u_int_SubgraphIdentifier_SubGraphData

// @f4 0x140030c80
namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_u_int_IRaceSubGraphDataFunctor {
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;          // 00
        V value;        // 04
        Entry* pNext;   // 08
    };
    bool GetAt(const K& arKey, V& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        Entry* pFound = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        bool bFound = pFound != 0;
        if (bFound)
            arValue = pFound->value;
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;    // 0c
    uint32_t uiFree;        // 10
    uint32_t uiGood;        // 14
    Entry* pSentinel;       // 18
    uint64_t unk20;
    Entry* pEntries;        // 28
};

class IRaceSubGraphDataFunctor {
public:
    virtual ~IRaceSubGraphDataFunctor();
};

class RaceSubGraphData {
public:
    void ForEachData(IRaceSubGraphDataFunctor& arFunctor) const;   // RaceSubGraphData::ForEachData
    uint64_t unk00;
    uint64_t unk08;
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
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BGSAnimationSubGraphDataSingleton {
public:
    void ForEachDataOfRace(uint32_t auiRaceFormID, IRaceSubGraphDataFunctor& arFunctor) const;

    uint64_t unk00;
    BSTHashMap<uint32_t, uint32_t> RaceToSubGraphDataIndexMap;   // 08
    BSTArray<RaceSubGraphData> RaceSubGraphDataA;                // 38
    mutable BSReadWriteLock DataLock;                            // 50
};

// src: PC_PDB_2019 0x140030c80
void BGSAnimationSubGraphDataSingleton::ForEachDataOfRace(uint32_t auiRaceFormID, IRaceSubGraphDataFunctor& arFunctor) const {
    BSAutoReadLock lock(&DataLock);
    uint32_t uiIndex;
    if (RaceToSubGraphDataIndexMap.GetAt(auiRaceFormID, uiIndex) && uiIndex < RaceSubGraphDataA.size)
        RaceSubGraphDataA[uiIndex].ForEachData(arFunctor);
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_u_int_IRaceSubGraphDataFunctor

// @f4 0x140030d50
namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_u_int_u_int_IRaceSubGraphDataFunctor {
class BSReadWriteLock {
public:
    unsigned __int64 state;
    void LockForRead();
    void UnlockRead();
};
template<class T> struct BSAutoReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};
namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned int, unsigned int); }
template<class T, class A = BSTArrayHeapAllocator> class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};
class SubGraphData;
class SubGraphDataArray : public BSTArray<SubGraphData> {
    BSTArray<unsigned int> ActorKeywordCountStartIndexA;
};
class SmallRaceArrayAllocator {
    std::aligned_storage<16,8>::type ExtendedBuffer;
};
class RaceSubGraphData {
public:
    SubGraphDataArray SubGraphDataArrayA[10];
    BSTArray<unsigned int,SmallRaceArrayAllocator> OwnedRaceA;
    unsigned char ucUseCount;
};
class IRaceSubGraphDataFunctor;
struct RaceFunctorClosure { IRaceSubGraphDataFunctor* functor; };
// src: PC_PDB_2019 RaceSubGraphData::ForEachSubGraphData, specialized for this callback.
extern "C" void RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3(const RaceSubGraphData*, unsigned int, const RaceFunctorClosure*);
struct RaceIndexEntry {
    unsigned int key, value;
    RaceIndexEntry* pNext;
};
class RaceMapTraits {};
class RaceScatterTraits {};
class RaceHashPolicy {};
class RaceScatterAllocator {};
class RaceScatterKernel : public RaceScatterTraits, public RaceHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    RaceIndexEntry* pTerminator;
};
class RaceScatterTable : public RaceScatterKernel, public RaceScatterAllocator {
public:
    RaceIndexEntry* pTable;
};
class RaceIndexMap : public RaceMapTraits, public RaceScatterTable {
    const RaceIndexEntry* GetEntry(const unsigned int& key) const {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        RaceIndexEntry* result = 0;
        if (pTable) {
            RaceIndexEntry* entry = pTable + (hash & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

public:
    bool GetAt(const unsigned int& key, unsigned int& index) const {
        const RaceIndexEntry* entry = GetEntry(key);
        const bool found = entry != 0;
        if (found) index = entry->value;
        return found;
    }
};
class SingletonStorage { unsigned __int64 singletonState; };
class BGSAnimationSubGraphDataSingleton : public SingletonStorage {
public:
    RaceIndexMap RaceToSubGraphDataIndexMap;
    BSTArray<RaceSubGraphData> RaceSubGraphDataA;
    mutable BSReadWriteLock DataLock;
    void ForEachDataOfRace(unsigned int aRaceFormID, unsigned int aAddedRaceFilterID,
        IRaceSubGraphDataFunctor& arFunctor) const;
};

// src: PC_PDB_2019 0x140030d50
void BGSAnimationSubGraphDataSingleton::ForEachDataOfRace(unsigned int aRaceFormID,
    unsigned int aAddedRaceFilterID, IRaceSubGraphDataFunctor& arFunctor) const {
    BSAutoLock<BSReadWriteLock,BSAutoReadLockPolicy> guard(DataLock);
    unsigned int index;
    if (RaceToSubGraphDataIndexMap.GetAt(aRaceFormID, index) && index < RaceSubGraphDataA.size) {
        RaceFunctorClosure callback = { &arFunctor };
        RaceSubGraphData_ForEachSubGraphData_lambda_2b465da3(&RaceSubGraphDataA[index], aAddedRaceFilterID, &callback);
    }
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_u_int_u_int_IRaceSubGraphDataFunctor

// @f4 0x140030e20
namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_BGSAnimationSubGraphDataSingleton {
struct Slot {
    uint32_t key;
    uint32_t index;
    Slot* next;
};

struct Table {
    uint8_t unk00[0x14];
    uint32_t size;
    uint8_t unk18[8];
    Slot* end;
    uint8_t unk28[8];
    Slot* slots;
    uint8_t* base;
    uint8_t unk40[8];
    uint32_t count;
    uint8_t unk4c[4];
    uint8_t lock[8];
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);
void BSTArray_ForEach_IRaceSubGraphDataFunctor(void* ptr, void* extra);

static inline bool Find(Table* table, uint32_t key, uint32_t* index)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);

    Slot* found = 0;
    if (table->slots) {
        Slot* slot = &table->slots[hash & (table->size - 1)];
        if (slot && slot->next) {
            do {
                if (slot->key == key) {
                    found = slot;
                    break;
                }
                slot = slot->next;
                if (!slot)
                    break;
            } while (slot != table->end);
        }
    }

    bool any = found != 0;
    if (any)
        *index = found->index;
    return any;
}

struct ReadGuard {
    void* lock;
    explicit ReadGuard(void* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};

void BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_BGSAnimationSubGraphDataSingleton(Table* table, uint32_t key, uint32_t* values, bool flag, void* extra)
{
    ReadGuard guard(table->lock);
    uint32_t index;
    if (Find(table, key, &index)) {
        if (index < table->count) {
            uint32_t v = *values;
            uint64_t selector = (uint64_t)(v + v) | (uint64_t)flag;
            uint8_t* ptr = table->base + (selector * 48 + (uint64_t)index * 512);
            BSTArray_ForEach_IRaceSubGraphDataFunctor(ptr, extra);
        }
    }
}
}   // namespace ns_BGSAnimationSubGraphDataSingleton_ForEachDataOfRace_BGSAnimationSubGraphDataSingleton

// @f4 0x140031830
namespace ns_RaceSubGraphData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ObjectList;
void BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(ObjectList* list, uint32_t first, uint32_t count);

// A heap array whose items need destroying.
struct ObjectList : BSTArrayHeapAllocator, BSTArrayBase {
    ~ObjectList() {
        if (data) {
            BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems(this, 0, size);
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// A heap array of plain items.
struct PlainList : BSTArrayHeapAllocator, BSTArrayBase {
    ~PlainList() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ListPair {
    ObjectList objects;
    PlainList plain;
};

struct SmallArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);

// The block of a small array: a few items live inside it, more go to the heap.  src: modding community (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineItems[8];
    };

    void* GetData() { return local ? static_cast<void*>(inlineItems) : heap; }
};

struct SmallList {
    ~SmallList() {
        if (allocator.GetData()) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    SmallArrayAllocator allocator;
    BSTArrayBase base;
};

// Ten list pairs and a small list.  src: reasoned name (what it holds)
struct ListTable {
    ~ListTable();

    ListPair pairs[10];
    SmallList small;
};

// The members do all the work: the small list goes first, then the pairs from last to first.
ListTable::~ListTable() {
}
}   // namespace ns_RaceSubGraphData_dtor

// @f4 0x140032cc0
namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32 {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class ScrapHeap;

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// Objects kept in pages of PageSize.  src: PC_PDB_2019 BSTObjectArena<BSFixedString,BSTObjectArenaScrapAlloc,32>
template <class T, class Allocator, uint32_t PageSize>
class BSTObjectArena : public Allocator {
public:
    // src: PC_PDB_2019 BSTObjectArena<...>::Page
    struct Page {
        char cBuffer[PageSize * sizeof(T)];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(char* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        const T& operator*() const { return *reinterpret_cast<const T*>(pPos); }
        const_iterator& operator++()
        {
            char* pEnd = pPage->cBuffer + PageSize * sizeof(T);
            pPos += sizeof(T);
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        char* pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + PageSize * sizeof(T)) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// A BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >.  src: PC_PDB_2019 0x140032cc0
class Unknown_Array {
public:

    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSFixedString));
    }

    // Builds the array from the strings of an arena.
    Unknown_Array* BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& aCopy);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& aCopy)
{
    allocator.capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.Size);
    for (BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::const_iterator it = aCopy.begin(), last = aCopy.end(); it != last; ++it) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(BSFixedString));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSFixedString* pData;
            if (allocator.capacityAndFlag & 0x80000000) {
                pData = reinterpret_cast<BSFixedString*>(&local);
            } else {
                pData = static_cast<BSFixedString*>(heap);
            }
            new (&pData[index]) BSFixedString(*it);
        }
    }
    return this;
}
}   // namespace ns_BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32

// @f4 0x1400330c0
namespace ns_BSTArray_AppendTo_BGSAnimationSubGraphDataSingleton {
// src: PC_PDB_2019 0x1400330c0

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arSource);

    void* pData;
};

struct BSTObjectArenaScrapAlloc {
    void* Allocate(unsigned int auiSize) const;

    void* pHeap;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        Page() : pNext(0) {}

        char data[N * sizeof(T)];
        Page* pNext;
    };

    __forceinline Page* AllocatePage()
    {
        Page* pMem = pAvail;
        if (pMem)
            pAvail = pMem->pNext;
        else
            pMem = static_cast<Page*>(this->Allocate(sizeof(Page)));
        Page* pPage = new (pMem) Page;
        if (pPage) {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void Add(const T& arValue)
    {
        if (!pCurr || pCurrAddPos == pCurr->data + sizeof(pCurr->data)) {
            Page* pPage = AllocatePage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++uiSize;
        pCurrAddPos = pPos + sizeof(T);
        new (pPos) T(arValue);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* QBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(local) : pHeap; }
    __forceinline const void* QBuffer() const
    {
        if (uiCapacity & 0x80000000)
            return local;
        else
            return pHeap;
    }

    unsigned int uiCapacity;
    union {
        void* pHeap;
        char local[N];
    };
};

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline T* data() { return static_cast<T*>(this->QBuffer()); }
    __forceinline const T* data() const { return static_cast<const T*>(this->QBuffer()); }

    template <class U, class Alloc, int N>
    bool AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const;

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return const_cast<BSTArray*>(this)->data();
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return data() + size;
    }
};

template <class T, class Allocator>
template <class U, class Alloc, int N>
bool BSTArray<T, Allocator>::AppendTo(BSTObjectArena<U, Alloc, N>& arDestObjectArena) const
{
    for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        arDestObjectArena.Add(*it);
    return true;
}

template bool BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::AppendTo<BSFixedString, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const;
}   // namespace ns_BSTArray_AppendTo_BGSAnimationSubGraphDataSingleton

// @f4 0x1400339b0
namespace ns_BSTArray_ConditionalRemove_lambda_4a7cacd2_bool {
struct Item { uint8_t pad00[0x18]; uint8_t flags; };
struct Ctx {
    int operator()(Item* const& e, bool& remove) const {
        uint8_t inv = static_cast<uint8_t>(~(e->flags));
        remove = ((inv & 1) != 0);
        return 1;
    }
};

struct ScrapAlloc {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};
struct Array : public ScrapAlloc, public BSTArrayBase {
    Item** Data() const { return static_cast<Item**>(data); }

    struct Iter {
        Item** ptr;
        Iter(Item** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates scrap array entries and removes items whose active flag bit is clear.
// src: PC_PDB_2019 0x1400339b0
void Array::ForEachRemovable(Ctx& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Item*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_4a7cacd2_bool

// @f4 0x140033b00
namespace ns_BSTArray_ConditionalRemove_lambda_cc347b25_bool {
struct Item { uint8_t pad00[0x18]; uint8_t flags; };
struct Ctx {
    int operator()(Item* const& e, bool& remove) const {
        uint8_t inv = static_cast<uint8_t>(~(e->flags));
        remove = ((inv & 1) != 0);
        return 1;
    }
};

struct ScrapAlloc {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};
struct Array : public ScrapAlloc, public BSTArrayBase {
    Item** Data() const { return static_cast<Item**>(data); }

    struct Iter {
        Item** ptr;
        Iter(Item** p) : ptr(p) {}
        ~Iter() {}
        bool operator!=(const Iter& o) const { return ptr != o.ptr; }
    };

    Iter begin() const { return Iter(size == 0 ? 0 : Data()); }
    Iter end() const { return Iter(size == 0 ? 0 : Data() + size); }

    void ForEachRemovable(Ctx& ctx, bool fastRemove);
};

// Iterates scrap array entries and removes items whose active flag bit is clear.
// src: PC_PDB_2019 0x140033b00
void Array::ForEachRemovable(Ctx& ctx, bool fastRemove) {
    Iter it = begin();
    int res = 1;
    while (it != end() && res == 1) {
        bool remove = false;
        res = ctx(*it.ptr, remove);
        if (remove) {
            uint32_t idx = static_cast<uint32_t>(it.ptr - Data());
            if (fastRemove) {
                uint32_t count = 1;
                uint32_t remain = size - idx - 1;
                if (remain < count) {
                    count = remain;
                }
                MoveItems(data, idx, size - count, count, sizeof(Item*));
                it.ptr = (--size == 0) ? 0 : (Data() + idx);
            } else {
                if (size == 1) {
                    if (data) {
                        size = 0;
                        it.ptr = 0;
                        continue;
                    }
                } else {
                    MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Item*));
                    --size;
                }
                it.ptr = (size == 0) ? 0 : (Data() + idx);
            }
        } else {
            ++it.ptr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_cc347b25_bool

// @f4 0x140033e20
namespace ns_BSTArray_ConstructItems_BGSAnimationSubGraphDataSingleton {
class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};
class BGSKeyword;
class BSFixedString;
struct SubgraphIdentifier;
template<class T> class BSScrapArray;
template<class T, unsigned N> class BSTSmallArray;
struct BSTObjectArenaScrapAlloc;
template<class T, class A, unsigned N> class BSTObjectArena;
typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> AnimationPaths;
typedef BSScrapArray<const BGSKeyword*> Keywords;

extern void SubgraphIdentifier_ctor_void(SubgraphIdentifier*);
extern void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_BGSKeyword_BSScrapArrayAllocator(BSTSmallArray<const BGSKeyword*, 1>*, const Keywords&);
extern void BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32(BSTSmallArray<BSFixedString, 1>*, const AnimationPaths&);
extern void BSFixedString_ctor_BSFixedString(BSFixedString*, const BSFixedString&);
extern const char* BSFixedString_QString(const BSFixedString* self);
extern bool BSSubBehaviorUtils_CreateID_BSSubBehaviorUtils(const char* apGraphFilename, const AnimationPaths& arAnimationPathA,
                          SubgraphIdentifier& arIdentifier);
extern unsigned CalculateKeywordArrayRank_BSTSmallArray_BGSKeyword_1(const BSTSmallArray<const BGSKeyword*, 1>& arKeywordA);

struct SubgraphIdentifier {
    unsigned __int64 identifier;
    SubgraphIdentifier() { SubgraphIdentifier_ctor_void(this); }
};

class BSFixedString {
    const char* data;
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_BSFixedString(this, other); }
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q, class R, class S, class U>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0, Q aP1, R aP2, S aP3, U aP4);
};

template<class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>> {
public:
    explicit BSTSmallArray(const BSScrapArray<T>& other) { BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ctor_BSTArray_BGSKeyword_BSScrapArrayAllocator(this, other); }
    explicit BSTSmallArray(const AnimationPaths& other) { BSTArray_BSFixedString_BSTSmallArrayHeapAllocator_8_ctor_BSTObjectArena_BSFixedString_BSTObjectArenaScrapAlloc_32(this, other); }
};

struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA, TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned uiRank, uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;

    SubGraphData(const BGSAnimationSubGraphDataSingleton::Role& areRole,
                 const Keywords& arActorKeywordA, const Keywords& arTargetKeywordA,
                 const BSFixedString& arGraphName, const AnimationPaths& arAnimationPathA)
        : ActorKeywordA(arActorKeywordA), TargetKeywordA(arTargetKeywordA), AnimationPathA(arAnimationPathA),
          eRole(areRole), GraphName(arGraphName), uiRank(0), uiOrder(0), bFirst(false)
    {
        BSSubBehaviorUtils_CreateID_BSSubBehaviorUtils(BSFixedString_QString(&GraphName), arAnimationPathA, Identifier);
        uiRank = CalculateKeywordArrayRank_BSTSmallArray_BGSKeyword_1(ActorKeywordA);
    }
};

typedef BGSAnimationSubGraphDataSingleton::Role Role;
template<> template<>
// src: PC_PDB_2019 0x140033e20
void BSTArray<SubGraphData, BSTArrayHeapAllocator>::ConstructItems<const Role&, const Keywords&, const Keywords&,
                                                                  const BSFixedString&, const AnimationPaths&>(
    unsigned aiStartIndex, unsigned aiCount, const Role& aP0, const Keywords& aP1, const Keywords& aP2,
    const BSFixedString& aP3, const AnimationPaths& aP4)
{
    SubGraphData* next = static_cast<SubGraphData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SubGraphData(aP0, aP1, aP2, aP3, aP4);
}
}   // namespace ns_BSTArray_ConstructItems_BGSAnimationSubGraphDataSingleton

// @f4 0x140033f20
namespace ns_BSTArray_ConstructItems_u_int_u_int_u_int {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator() and BSTArrayBase::BSTArrayBase().  src: symbol map
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray {
public:
    Unknown_HeapArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The sub-graph data of one race and one set of keywords.  src: PC_PDB_2019 SubGraphDataArray
class SubGraphDataArray {
public:
    Unknown_HeapArray SubGraphDataA;
    Unknown_HeapArray ActorKeywordCountStartIndexA;
};

// A BSTSmallArray<unsigned int, 2>.  src: PC_PDB_2019 BSTSmallArray<unsigned int,2>
class Unknown_SmallArray {
public:
    Unknown_SmallArray()
    {
        allocator.capacityAndFlag = 0x80000000;
        BSTArrayBase_ctor(&base);
    }

    uint32_t* Data()
    {
        uint32_t* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<uint32_t*>(local);
        } else {
            pData = static_cast<uint32_t*>(heap);
        }
        return pData;
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            uint32_t* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        void* heap;
        uint8_t local[8];
    };
    BSTArrayBase base;
};

// The animation sub-graph data shared by some races.  src: PC_PDB_2019 RaceSubGraphData
class RaceSubGraphData {
public:
    explicit RaceSubGraphData(uint32_t auiRace) : ucUseCount(0) { OwnedRaceA.Add(auiRace); }

    SubGraphDataArray SubGraphDataArrayA[10];
    Unknown_SmallArray OwnedRaceA;
    uint8_t ucUseCount;
};

// A BSTArray<RaceSubGraphData> on the heap allocator.  src: PC_PDB_2019 BSTArray<RaceSubGraphData,BSTArrayHeapAllocator>
class Unknown : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // ConstructItems<unsigned int>: builds aiCount items from aiStartIndex on, each from aP0.
    void BSTArray_ConstructItems_u_int_u_int_u_int(uint32_t aiStartIndex, uint32_t aiCount, uint32_t aP0);
};

// src: PC_PDB_2019 0x140033f20
void Unknown::BSTArray_ConstructItems_u_int_u_int_u_int(uint32_t aiStartIndex, uint32_t aiCount, uint32_t aP0)
{
    RaceSubGraphData* item = static_cast<RaceSubGraphData*>(data) + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (item) RaceSubGraphData(aP0);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_u_int

// @f4 0x140035180
namespace ns_SubGraphData_dtor {
// src: PC_PDB_2019 0x140035180
// SubGraphData::~SubGraphData() (Shared/Animation/BGSAnimationSubGraphDataSingleton.cpp).

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// Defined out of line in the game (0x14002d770).
template <>
BSTArray<BSFixedString, BSTSmallArrayHeapAllocator<8> >::~BSTArray();

class BGSKeyword;

// src: PC_PDB_2019 (SubgraphIdentifier, reduced)
struct SubgraphIdentifier
{
    uint64_t uiID;
};

// src: PC_PDB_2019 (SubGraphData)
struct SubGraphData
{
    ~SubGraphData();

    SubgraphIdentifier Identifier;                     // 00
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA; // 08
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;// 20
    BSTSmallArray<BSFixedString, 1> AnimationPathA;    // 38
    uint32_t eRole;                                    // 50
    BSFixedString GraphName;                           // 58
    unsigned int uiRank;                               // 60
    unsigned int uiOrder;                              // 64
    unsigned short OwnedRaceIndex;                     // 68
    bool bFirst;                                       // 6a
};

SubGraphData::~SubGraphData()
{
}
}   // namespace ns_SubGraphData_dtor

// @f4 0x140035ce0
namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems {
class BSTSmallArrayHeapAllocatorCore;
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* self);

class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class BSTSmallArrayHeapAllocatorCore {
    unsigned uiAllocSize : 31;
    unsigned uiUsingInternalBuffer : 1;
    union {
        void* heap;
        unsigned char local[sizeof(void*)];
    } Buffer;
public:
    void* GetBuffer() { return uiUsingInternalBuffer ? Buffer.local : Buffer.heap; }
};
template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() {
        if (GetBuffer()) {
            unsigned count = size;
            T* item = static_cast<T*>(GetBuffer());
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~T();
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class BGSKeyword;
class BGSAnimationSubGraphDataSingleton {
public:
    enum Role : int;
};
struct SubgraphIdentifier { unsigned __int64 identifier; };
struct SubGraphData {
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA, TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned uiRank, uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140035ce0
void BSTArray<SubGraphData, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    SubGraphData* item = static_cast<SubGraphData*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~SubGraphData();
}
}   // namespace ns_BSTArray_SubGraphData_BSTArrayHeapAllocator_DestructItems
