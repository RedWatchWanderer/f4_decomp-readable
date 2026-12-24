// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <stdlib.h>
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include "Setting.h"

// @f4 0x1405d76e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESQuest_ResetQuest {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apCur) { pCur[0] = apCur; }
        T& operator*() const { return *pCur[0]; }
        iterator& operator++() { ++pCur[0]; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur[0] != arOther.pCur[0]; }
        T* pCur[1];
    };
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(this->data); return iterator(p); }
    iterator end() { T* p; if (!size) p = 0; else { T* d = static_cast<T*>(this->data); p = d + size; } return iterator(p); }
};

template <class K, class V>
class BSTHashMapStub {
public:
    struct Entry {
        K first;        // 00
        V second;       // 08
        Entry* pNext;   // 10
    };
    class iterator {
    public:
        iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd) {}
        Entry& operator*() const { return *pCur; }
        iterator& operator++()
        {
            do {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
        Entry* pCur;
        Entry* pEnd;
    };
    iterator begin() { Entry* p = 0; Entry* e = 0; if (pEntries) { p = pEntries; e = pEntries + uiCapacity; for (bool b = true; b; ) { if (p < e && !p->pNext) ++p; else b = false; } } return iterator(p, e); }
    iterator end() { Entry* p; if (pEntries) p = pEntries + uiCapacity; else p = 0; return iterator(p, p); }

    unsigned int unk00;       // 00
    unsigned int unk04;       // 04
    unsigned int unk08;       // 08
    unsigned int uiCapacity;  // 0c
    unsigned int uiFree;      // 10
    unsigned int uiGood;      // 14
    Entry* pSentinel;         // 18
    void* pAllocator;         // 20
    Entry* pEntries;          // 28
};

class TESTopic {
public:
    void ClearSaidOnceInfos();
};

class TESQuest;

struct TESQuestStage {
    char unk00[0x1a];
    unsigned char cFlags;   // 1a
};

struct BGSQuestObjective {
    char unk00[0x1f];
    bool bDisplayed;        // 1f
};

namespace TESQuestEvent {
struct Event {
    unsigned int eType;     // 00
    TESQuest* pQuest;       // 08
};
}

template <class Event>
class BSTEventSink;

struct BSSpinLockInit : BSSpinLock {
    BSSpinLockInit() { owningThread = 0; lockCount = 0; }
};

template <class Event>
class BSTEventSource {
public:
    BSTEventSource() : bNotifying(false) {}
    ~BSTEventSource();
    void Notify(const Event& arEvent);

    BSSpinLockInit kLock;                                     // 00
    BSTArray<BSTEventSink<Event>*> SinksA;                  // 08
    BSTArray<BSTEventSink<Event>*> PendingRegisterA;        // 20
    BSTArray<BSTEventSink<Event>*> PendingUnregisterA;      // 38
    bool bNotifying;                                        // 50
};

struct QUEST_DATA {
    float fQuestDelayTime;          // 00
    unsigned short usFlags;         // 04
    char cPriority;                 // 06
    char cQuestType;                // 07
};

class TESQuest : public TESForm {
public:
    void ResetQuest();

    char unk20[0xf0 - 0x20];
    QUEST_DATA data;                                                    // f0
    unsigned int uiEventID;                                             // f8
    BSTArray<TESQuestStage*> m_listStages;                              // 100
    BSTArray<BGSQuestObjective*> m_listObjectives;                      // 118
    char unk130[0x1a0 - 0x130];
    BSTHashMapStub<void*, BSTArray<TESTopic*>*> BranchedDialogueA[2];   // 1a0
    BSTArray<TESTopic*> TopicsA[6];                                     // 200
    char unk290[0x2b4 - 0x290];
    unsigned short usCurrentStage;                                      // 2b4
    bool bAlreadyRun;                                                   // 2b6
    char unk2b7[0x2e8 - 0x2b7];
};

// Q14: the function-local static event source, its guard and its atexit destructor have no names in the symbol map
extern BSTEventSource<TESQuestEvent::Event> evtSource_TESQuest_2;
extern unsigned int S4_TESQuest;
void atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource();

static __forceinline void ClearSaidOnce(BSTArray<TESTopic*>* apTopicsA)
{
    if (apTopicsA) {
        for (TESTopic* pTopic : *apTopicsA)
            pTopic->ClearSaidOnceInfos();
    }
}

// src: PC_PDB_2019 0x1405d76e0
void TESQuest::ResetQuest()
{
    for (TESQuestStage* pStage : m_listStages)
        pStage->cFlags &= ~1;
    usCurrentStage = 0;
    for (BGSQuestObjective* pObjective : m_listObjectives)
        pObjective->bDisplayed = false;
    for (unsigned int i = 0; i < 2; ++i) {
        for (auto& entry : BranchedDialogueA[i])
            ClearSaidOnce(entry.second);
    }
    for (unsigned int i = 0; i < 6; ++i)
        ClearSaidOnce(&TopicsA[i]);
    if (data.usFlags & 2) {
        data.usFlags &= ~2;
        AddChange(2);
    }
    TESQuestEvent::Event evt;
    evt.eType = 1;
    evt.pQuest = this;
    if (!(S4_TESQuest & 1)) {
        S4_TESQuest |= 1;
        new (&evtSource_TESQuest_2) BSTEventSource<TESQuestEvent::Event>();
        atexit(atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource);
    }
    evtSource_TESQuest_2.Notify(evt);
    if (data.usFlags & 0x40) {
        data.usFlags &= ~0x40;
        AddChange(2);
    }
    data.usFlags &= ~0x20;
}
}   // namespace ns_TESQuest_ResetQuest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405f49d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSBaseAlias_LinkToAlias {
// BGSBaseAlias::LinkToAlias (0x1405f49d0): records this alias among the ones linked to another alias.
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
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
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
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
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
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

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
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


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                                public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                                   BSTScatterTableDefaultHashPolicy<Key>,
                                                                                   BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                                   8> >
{
};

template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public Table<Key, Value>
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual void V08();
    virtual void V10();
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();     // 30: refresh after the links change

    void LinkToAlias(BGSBaseAlias* apAlias);

    char cPad08[0x20];
};

// the aliases linked to each alias
extern BSTHashMap<const BGSBaseAlias*, BSTArray<BGSBaseAlias*>*, BSTDefaultScatterTable> BGSBaseAlias_AllLinkedExternalMap;

// src: PC_PDB_2019 0x1405f49d0
void BGSBaseAlias::LinkToAlias(BGSBaseAlias* apAlias)
{
    if (!apAlias)
        return;
    BSTArray<BGSBaseAlias*>* plinks = 0;
    BGSBaseAlias_AllLinkedExternalMap.GetValue(apAlias, plinks);
    if (!plinks)
    {
        plinks = new BSTArray<BGSBaseAlias*>;
        BGSBaseAlias_AllLinkedExternalMap.SetAt(apAlias, plinks);
    }
    AddUnique(*plinks, this);
    V30();
}
}   // namespace ns_BGSBaseAlias_LinkToAlias
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405f71d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_QueuedPromoteQuestTask_Run {
#define BSTARRAY_SPECIAL_MEMBERS


enum MEM_CONTEXT { MC_QUEST = 0x64 };
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT memContext) { iOldMemContext = static_cast<MEM_CONTEXT>(etMemContextS_2); etMemContextS_2 = memContext; }
    ~AutoMemContext() { etMemContextS_2 = iOldMemContext; }
    MEM_CONTEXT iOldMemContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray() {
        if (Allocator::data) {
            Allocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
    uint32_t Add(const T& item) {
        uint32_t uiIndex = BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(Allocator::data)[uiIndex]) T(item);
        return uiIndex;
    }
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }
    uint32_t QSize() const { return BSTArrayBase::size; }
};

struct UnloadedRefData {
    uint32_t uiRefID;
    uint32_t uiCellID;
    uint32_t uiFlags;
};

class BGSLocation {
public:
    bool LoadPersistentRefChunk(BSTArray<UnloadedRefData, BSTArrayHeapAllocator>& arArray);
};

struct BGSLocationReferenceIDArray {
    BGSLocation* pLocation;
    BSTArray<uint32_t, BSTArrayHeapAllocator> kRefIDs;
};

class TESQuest {
public:
    void LoadAllChildData();
    char cPad[0xf4];
    uint16_t usFlags;
    bool QB() const { return ((usFlags >> 14) & 1) != 0; }
};

class QueuedPromoteReferencesTask {
public:
    virtual ~QueuedPromoteReferencesTask();
    virtual void Run();
    char cPad[0x38];
    BSTArray<UnloadedRefData, BSTArrayHeapAllocator> PromoteRefArray;
    char cPad2[0x78 - 0x58];
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    virtual void Run();
    TESQuest* pQuest;
    BSTArray<BGSLocationReferenceIDArray, BSTArrayHeapAllocator> LocationReferencesArray;
};

// src: PC_PDB_2019 0x1405f71d0
void QueuedPromoteQuestTask::Run()
{
    AutoMemContext kScope(MC_QUEST);
    for (uint32_t i = 0; i < LocationReferencesArray.QSize(); ++i) {
        BGSLocation* pLocation = LocationReferencesArray[i].pLocation;
        BSTArray<UnloadedRefData, BSTArrayHeapAllocator> unloadedDataArray;
        pLocation->LoadPersistentRefChunk(unloadedDataArray);
        uint32_t uiUnloaded = unloadedDataArray.QSize();
        uint32_t uiIDs = LocationReferencesArray[i].kRefIDs.QSize();
        for (uint32_t j = 0; j < uiIDs; ++j) {
            uint32_t uiID = LocationReferencesArray[i].kRefIDs[j];
            bool bFound = false;
            for (uint32_t k = 0; k < uiUnloaded && !bFound; ++k) {
                if (unloadedDataArray[k].uiRefID == uiID) {
                    UnloadedRefData* pD = (UnloadedRefData*)unloadedDataArray.data;
                    PromoteRefArray.Add(pD[k]);
                    bFound = true;
                }
            }
        }
    }
    QueuedPromoteReferencesTask::Run();
    if (!pQuest->QB()) pQuest->LoadAllChildData();
}
}   // namespace ns_QueuedPromoteQuestTask_Run
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405f7ec0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_SetSize_TESQuest {
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
template<unsigned int, unsigned int> class BSUntypedPointerHandle;
template<class, class> class BSPointerHandle;
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t allocSize : 31;
    uint32_t internal : 1;
    void* heap;
    void Deallocate();
};

template<class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    ~BSTSmallArray() {
        if (internal ? static_cast<void*>(&heap) : heap) {
            Deallocate();
            size = 0;
        }
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);
private:
    void ConstructDefaultItems(unsigned int start, unsigned int count);
    void DestructItems(unsigned int start, unsigned int count);
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Handle;
typedef BSTSmallArray<Handle, 1> Item;

// src: PC_PDB_2019 0x1405f7ec0
template<>
bool BSTArray<Item, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            uint32_t count = size;
            if (count != 0) {
                for (size_t remaining = count; remaining; --remaining, ++item)
                    item->~Item();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0)
            result = Allocate(aiNewSize, sizeof(Item));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(Item));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_SetSize_TESQuest
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
