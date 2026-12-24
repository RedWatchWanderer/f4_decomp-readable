// Functions of shared/ai/BGSProcedureRange in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include <float.h>
#include <new>

// @f4 0x140019f20
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSRangeFormationsSingleton_Update {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }

    long refCount;
};

class TESFormBase {
public:
    virtual ~TESFormBase();

    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
};

class Actor : public TESFormBase, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        T* previous = m_pObject;
        if (previous != object) {
            T* incoming = object;
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
            object->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

// The table of live handles.
struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index) {
            handle.handle = 0;
            smartPointer = 0;
        }
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}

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

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }

    iterator end() { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }

    void clear()
    {
        if (this->data)
            this->size = 0;
    }

    iterator erase(const iterator& arIt)
    {
        uint32_t uiIndex = static_cast<uint32_t>(arIt.pEntry - static_cast<T*>(this->data));
        if (this->size == 1)
            clear();
        else {
            MoveItems(this->data, uiIndex, uiIndex + 1, this->size - uiIndex - 1, sizeof(T));
            --this->size;
        }
        if (!this->size)
            return iterator(0);
        return iterator(static_cast<T*>(this->data) + uiIndex);
    }
};

template <class K, class V>
struct BSTScatterTableEntry {
    K first;
    V second;
    BSTScatterTableEntry* next;
    bool IsEmpty() const { return !next; }
};

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apEntry, E* apLast) : entry(apEntry), last(apLast) {}

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }

    E* entry;
    E* last;
};

template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V> Entry;
    typedef BSTScatterTableIterator<Entry> iterator;

    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key.handle, 0);
        return hash;
    }

    static bool IsValidEntry(const Entry* e, const Entry* l) { return e >= l || !e->IsEmpty(); }
    iterator begin() const
    {
        Entry* entry = 0;
        Entry* last = 0;
        if (entries) {
            entry = entries;
            last = entries + size;
            while (!IsValidEntry(entry, last))
                ++entry;
        }
        return iterator(entry, last);
    }
    iterator end() const { Entry* e = entries ? entries + size : 0; return iterator(e, e); }
    void GetAt(const iterator& aIter, K& aKey, V& aValue) const
    {
        if (aIter.entry) {
            aKey = aIter.entry->first;
            aValue = aIter.entry->second;
        }
    }

    __forceinline void RemoveAt(iterator& it)
    {
        Entry* entry = it.entry;
        Entry* next = entry;
        if (entry) {
            Entry* victim = entry->next;
            if (victim) {
                if (victim == sentinel) {
                    Entry* home = entries + (Hash(entry->first) & (size - 1));
                    if (home != entry) {
                        while (home->next != entry)
                            home = home->next;
                        home->next = sentinel;
                    }
                    victim = entry;
                    next = entry + 1;
                } else {
                    entry->first = victim->first;
                    entry->second = victim->second;
                    entry->next = victim->next;
                    if (victim < entry)
                        next = entry + 1;
                }
                victim->next = 0;
                ++free;
            }
            while (!IsValidEntry(next, it.last))
                ++next;
        }
        it.entry = next;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
};

extern float AITimer_fTimer;   // the AI clock's current time

class AITimeStamp {
public:
    float GetTimeLeft() const { return fTime - AITimer_fTimer; }

    float fTime;
};

class RangeFollowerInfo;

class RangeLeaderInfo {
public:
    friend class BGSRangeFormationsSingleton;

public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

private:
    void Regroup(BSPointerHandle<Actor> ahLeader);

public:
    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

class BGSRangeFormationsSingleton;

struct UpdateFollowersFunctor {
    BGSRangeFormationsSingleton* pthis;
    bool& bremoveLeader;
    bool& bremovedAny;

    BSContainer::ForEachResult lambda_53988c36_operator_call(BSPointerHandle<Actor>& ahFollower, bool& abRemove) const;
};

class BGSRangeFormationsSingleton {
public:
    void Update();

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*> LeaderInfoMap;
};

// src: PC_PDB_2019 0x140019f20
void BGSRangeFormationsSingleton::Update()
{
    BSAutoWriteLock lock(MapsLock);

    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*>::iterator itL = LeaderInfoMap.begin();
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*>::iterator& iter = itL;   // Q14: the walk goes through a reference
    while (iter != LeaderInfoMap.end()) {
        BSPointerHandle<Actor> hleader;
        RangeLeaderInfo* pleader = 0;
        LeaderInfoMap.GetAt(iter, hleader, pleader);
        bool bremoveLeader = false;
        bool bremovedAny = false;
        if (pleader) {
            {
                NiPointer<Actor> spleader;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hleader, spleader);
                bremoveLeader = !spleader || spleader->IsDisabled() || spleader->IsDeleted() || !(pleader->fExpiration.GetTimeLeft() > 0.0f);

                BSTArray<BSPointerHandle<Actor> >& rfollowers = pleader->FollowersA;
                UpdateFollowersFunctor functor = { this, bremoveLeader, bremovedAny };
                BSTArray<BSPointerHandle<Actor> >::iterator it = rfollowers.begin();
                BSContainer::ForEachResult result = BSContainer::kContinue;
                BSTArray<BSPointerHandle<Actor> >::iterator& iterF = it;   // Q14: the walk goes through a reference
                while (iterF != rfollowers.end() && result == BSContainer::kContinue) {
                    bool bremove = false;
                    result = functor.lambda_53988c36_operator_call(*iterF, bremove);
                    if (bremove)
                        iterF = rfollowers.erase(iterF);
                    else
                        ++iterF;
                }
            }
            if (bremoveLeader) {
                delete pleader;
                LeaderInfoMap.RemoveAt(iter);
                continue;
            }
            if (bremovedAny)
                pleader->Regroup(hleader);
        }
        ++iter;
    }
}
}   // namespace ns_BGSRangeFormationsSingleton_Update
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14001a930
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSRangeFormationsSingleton_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetRefCount() const { return NiRefObject::GetRefCount() & 0x3ff; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;   // the null handle

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

class HandleManager;
template <class T, class Handle>
class BSPointerHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* object);
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() { this->handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    static BSPointerHandle Make(T* object)
    {
        if (object && object->BSHandleRefObject::GetRefCount() == 0)
            return BSPointerHandle();
        return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(object);
    }
    BSPointerHandle(T* object)
    {
        BSPointerHandle created = Make(object);
        this->handle = created.handle;
    }

    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        this->handle = other.handle;
        return *this;
    }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }

    bool SetSize(uint32_t auiSize);
};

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
        BSCRC32::GenerateCRC(hash, key.handle, 0);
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

    Entry* GetNewEntry(Entry* table)
    {
        Entry* found = 0;
        if (freeCount) {
            do {
                lastFree = (lastFree - 1) & (size - 1);
                Entry* entry = &table[lastFree];
                if (entry->IsEmpty())
                    found = entry;
            } while (!found);
            --freeCount;
        }
        return found;
    }

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14001e370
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

        Entry* fresh = GetNewEntry(table);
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

// TESForm::GetFormByNumericID (not in the shared TESForm)
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);

class BGSLoadGameBuffer {
public:
    unsigned int LoadVariableSizedValue();
    bool LoadFormID(unsigned int& arFormID);
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiEndianSize);
};

class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fTime;
};

class RangeFollowerInfo {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    RangeFollowerInfo() : iGroup(0), fRelativeRowSpacing(0.0f), fAbsoluteRowSpacing(0.0f), fNormalizedSideOffset(1.0f) {}

    AITimeStamp fExpiration;
    int iGroup;
    float fRelativeRowSpacing;
    float fAbsoluteRowSpacing;
    float fNormalizedSideOffset;
};

class RangeLeaderInfo {
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    AITimeStamp fExpiration;
    BSTArray<BSPointerHandle<Actor> > FollowersA;
};

class BSReadWriteLock {
public:
    uint32_t writerThread;
    uint32_t lockCount;
};

class BGSRangeFormationsSingleton {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    char cSingleton;
    BSReadWriteLock MapsLock;
    BSTHashMap<BSPointerHandle<Actor>, RangeFollowerInfo*, BSTDefaultScatterTable> FollowerInfoMap;
    BSTHashMap<BSPointerHandle<Actor>, RangeLeaderInfo*, BSTDefaultScatterTable> LeaderInfoMap;
};

inline BSPointerHandle<Actor> LoadActorHandle(BGSLoadGameBuffer* apLoadGameBuffer)
{
    unsigned int uiformID = 0;
    apLoadGameBuffer->LoadFormID(uiformID);
    return BSPointerHandle<Actor>(dynamic_cast<Actor*>(TESForm_GetFormByNumericID(uiformID)));
}

// src: PC_PDB_2019 0x14001a930
// Reads the formation data of every follower and leader from a save.
void BGSRangeFormationsSingleton::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    AutoMemContext kContext(0x6d);
    unsigned int uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uicount; ++i) {
        RangeFollowerInfo* pinfo = new RangeFollowerInfo;
        BSPointerHandle<Actor> hactor = LoadActorHandle(apLoadGameBuffer);
        pinfo->fExpiration.LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&pinfo->iGroup, sizeof(pinfo->iGroup), sizeof(pinfo->iGroup));
        apLoadGameBuffer->LoadDataEndian(&pinfo->fRelativeRowSpacing, sizeof(pinfo->fRelativeRowSpacing), sizeof(pinfo->fRelativeRowSpacing));
        apLoadGameBuffer->LoadDataEndian(&pinfo->fAbsoluteRowSpacing, sizeof(pinfo->fAbsoluteRowSpacing), sizeof(pinfo->fAbsoluteRowSpacing));
        apLoadGameBuffer->LoadDataEndian(&pinfo->fNormalizedSideOffset, sizeof(pinfo->fNormalizedSideOffset), sizeof(pinfo->fNormalizedSideOffset));
        FollowerInfoMap.SetAt(hactor, pinfo);
    }

    uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uicount; ++i) {
        RangeLeaderInfo* pinfo = new RangeLeaderInfo;
        BSPointerHandle<Actor> hactor = LoadActorHandle(apLoadGameBuffer);
        pinfo->fExpiration.LoadGame(apLoadGameBuffer);
        unsigned int uifollowers = apLoadGameBuffer->LoadVariableSizedValue();
        pinfo->FollowersA.SetSize(uifollowers);
        for (unsigned int j = 0; j < uifollowers; ++j)
        {
            BSPointerHandle<Actor>& rhandle = pinfo->FollowersA[j];
            unsigned int uiformID = 0;
            apLoadGameBuffer->LoadFormID(uiformID);
            rhandle = BSPointerHandle<Actor>(dynamic_cast<Actor*>(TESForm_GetFormByNumericID(uiformID)));
        }
        LeaderInfoMap.SetAt(hactor, pinfo);
    }
}
}   // namespace ns_BGSRangeFormationsSingleton_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
