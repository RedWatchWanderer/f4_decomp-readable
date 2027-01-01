// Functions of game/script/BGSGameScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Setting.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <memory>
#include <new>
#include "NiRefObject.h"
#include "shared/BSStorage.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableEntry.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "types/BGSBaseAlias.h"
#include "types/ScrapHeap.h"
#include "TESObjectREFR.h"
#include "types/BaseExtraList.h"
#include "enums/EXTRA_DATA_TYPE.h"

// @f4 0x14131bee0  game/script/BGSGameScriptObjectBindPolicy.cpp:639
namespace ns_GameScript_ObjectBindPolicy_InitScripts {
// A 16-byte item that needs destruction.
struct Entry {
    void* pkChildScript;
    void* pkParentScript;
};

void BSScript_MergedBoundScript_dtor(Entry* entry);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// Files the thread's allocations under another memory context while it lives.
struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

// A BSTArray of entries on the scrap heap.
struct EntryArray {
    EntryArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    ~EntryArray()
    {
        if (allocator.data) {
            Entry* items = static_cast<Entry*>(allocator.data);
            const uint32_t size = base.size;
            for (uint32_t i = 0; i < size; ++i) {
                BSScript_MergedBoundScript_dtor(items);
                ++items;
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct Owner;

void BSScript_ObjectBindPolicy_GetBoundInfoImpl(Owner* owner, void* key, void* filter, EntryArray* entries);
void GameScript_ObjectBindPolicy_InitScriptsImpl(Owner* owner, void* key, EntryArray* entries, bool flag);

void GameScript_ObjectBindPolicy_InitScripts(Owner* owner, void* auiCObjHandle)
{
    ContextScope context(22);
    EntryArray kboundInfo;
    BSScript_ObjectBindPolicy_GetBoundInfoImpl(owner, auiCObjHandle, 0, &kboundInfo);
    GameScript_ObjectBindPolicy_InitScriptsImpl(owner, auiCObjHandle, &kboundInfo, true);
}
}   // namespace ns_GameScript_ObjectBindPolicy_InitScripts

// @f4 0x14131bfd0  game/script/BGSGameScriptObjectBindPolicy.cpp:655
namespace ns_GameScript_ObjectBindPolicy_InitInventoryItemScripts {
void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();

extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

namespace BSScript
{
    class MergedBoundScript
    {
    public:
        ~MergedBoundScript() throw();
        char pad[0x10];
    };
}

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    BSScrapArray() throw()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                size_t i = count;
                do
                {
                    items->~T();
                    items++;
                    i--;
                } while (i != 0);
            }
            Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayBase base;          // 0x18
};

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript { class ObjectBindPolicy; }

namespace BSScript
{
    class ObjectBindPolicy
    {
    private:
        friend class GameScript::ObjectBindPolicy;
        void GetBoundInfoImpl(unsigned __int64 auiObj, bool abFlag, BSScrapArray<MergedBoundScript>& akInfo) const;
    };
}

namespace GameScript
{
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void InitInventoryItemScripts(unsigned __int64 auiInventoryObj, unsigned __int64 auiBaseObj);
    private:
        void InitScriptsImpl(unsigned __int64 auiObj, const BSScrapArray<BSScript::MergedBoundScript>& akInfo, bool abFlag);
    };

    // src: PC_PDB_2019 0x14131bfd0
    void ObjectBindPolicy::InitInventoryItemScripts(unsigned __int64 auiInventoryObj, unsigned __int64 auiBaseObj)
    {
        ScopedMemoryContext memoryContext(0x16);
        BSScrapArray<BSScript::MergedBoundScript> kboundInfo;
        GetBoundInfoImpl(auiBaseObj, false, kboundInfo);
        InitScriptsImpl(auiInventoryObj, kboundInfo, true);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_InitInventoryItemScripts

// @f4 0x14131c0c0  game/script/BGSGameScriptObjectBindPolicy.cpp:668
namespace ns_GameScript_ObjectBindPolicy_ResolveScriptProperties {
// src: PC_PDB_2019 0x14131c0c0

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};

template <class T>
class BSTSmallSharedArray
{
public:
    T* QData() { return uiSize > 1 ? pHeap : reinterpret_cast<T*>(&pHeap); }

    unsigned int uiSize;
    unsigned int uiPad04;
    union {
        T* pHeap;
        char cLocal[sizeof(T)];
    };
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};


template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::entry_type entry_type;

    struct iterator
    {
        iterator(entry_type* apEntries, unsigned int auiCapacity) : pCurrent(0), pLimit(0)
        {
            if (apEntries) {
                pLimit = apEntries + auiCapacity;
                pCurrent = apEntries;
                bool bDone = false;
                do {
                    if (pCurrent < pLimit && !pCurrent->pNext)
                        ++pCurrent;
                    else
                        bDone = true;
                } while (!bDone);
            }
        }
        iterator(entry_type* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pLimit && !pCurrent->pNext);
            return *this;
        }
        entry_type& operator*() const { return *pCurrent; }
        entry_type* pCurrent;
        entry_type* pLimit;
    };

    iterator begin() { return iterator(pEntries, uiCapacity); }
    iterator end() { return iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class F>
    void Clear(F& arFunctor) { KillTable(arFunctor, true); }

private:
    template <class F>
    void KillTable(F& arFunctor, bool abDeallocate);

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;      // +0x04
    unsigned int uiFree;          // +0x08
    unsigned int uiLastFree;      // +0x0c
    entry_type* pSentinel;        // +0x10
    void* pAllocPad;              // +0x18
    entry_type* pEntries;         // +0x20
};

namespace BSScript
{
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void InitializeProperties(unsigned __int64 auiHandle, void* const& arpObject, const void* apScript,
            bool abQueue);

        char pad08[0x48];
    };
}

namespace GameScript
{
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        struct QueuedObject
        {
            struct ScriptData
            {
                bool IsSet() const { return pScript || pData; }
                void* pScript;
                void* pData;
            };
            void* pObject;
            ScriptData kScript;
        };
        struct ClearQueuedObjects {};

        typedef BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<unsigned __int64>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
            8> QueuedTraits;

        struct AliasArray
        {
            struct iterator
            {
                iterator(unsigned __int64* apItem) : pItem(apItem) {}
                bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
                iterator& operator++() { ++pItem; return *this; }
                unsigned __int64& operator*() const { return *pItem; }
                unsigned __int64* pItem;
            };
            iterator begin() const { unsigned __int64* p = 0; if (iSize) p = static_cast<unsigned __int64*>(kAlloc.data); return iterator(p); }
            iterator end() const { return iterator(!iSize ? 0 : static_cast<unsigned __int64*>(kAlloc.data) + iSize); }

            void clear()
            {
                if (kAlloc.data) {
                    kAlloc.Deallocate();
                    iSize = 0;
                }
            }

            BSTArrayHeapAllocator kAlloc;
            unsigned int iSize;
        };

        void InitScripts(unsigned __int64 auiHandle);
        void ResolveScriptProperties();

        BSSpinLock kQueueLock;                         // +0x50
        bool bResolveCalled;                           // +0x58
        bool bIgnoringClear;                           // +0x59
        bool bInitialLoadDone;                         // +0x5a
        char pad5b[0x68 - 0x5b];
        BSTScatterTableBase<QueuedTraits> kQueuedObjects;   // +0x68
        AliasArray kQueuedAliases;                     // +0x90
    };
}

namespace GameScript {
struct InitFunctor
{
    __forceinline InitFunctor(ObjectBindPolicy::AliasArray::iterator& arIter) : rIter(arIter) {}
    __forceinline void operator()(ObjectBindPolicy* apThis) const { apThis->InitScripts(*rIter); }
    ObjectBindPolicy::AliasArray::iterator& rIter;
};
}

void GameScript::ObjectBindPolicy::ResolveScriptProperties()
{
    MemoryContextScope kContext(0x14);
    BSAutoLock<BSSpinLock> kautoLock(kQueueLock);
    bResolveCalled = true;
    bInitialLoadDone = true;

    for (AliasArray::iterator it = kQueuedAliases.begin(), itEnd = kQueuedAliases.end(); it != itEnd; ++it) {
        InitFunctor kInit(it);
        kInit(this);
    }
    kQueuedAliases.clear();

    for (BSTScatterTableBase<QueuedTraits>::entry_type& kEntry : kQueuedObjects) {
        const unsigned __int64 uiHandle = kEntry.key;
        BSTSmallSharedArray<QueuedObject>& kArray = kEntry.value;
        QueuedObject* pObjects = kArray.QData();
        for (unsigned int i = 0; i < kArray.uiSize; ++i) {
            QueuedObject& kObject = pObjects[i];
            if (kObject.pObject && kObject.kScript.IsSet())
                InitializeProperties(uiHandle, kObject.pObject, &kObject.kScript, false);
        }
    }

    {
        ClearQueuedObjects kclearFunctor;
        kQueuedObjects.Clear(kclearFunctor);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ResolveScriptProperties

// @f4 0x14131c4c0  game/script/BGSGameScriptObjectBindPolicy.cpp:720
namespace ns_GameScript_ObjectBindPolicy_DropAllRunningData {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript { class ObjectBindPolicy; }

template <class T> class BSTSmallSharedArray {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
    friend class GameScript::ObjectBindPolicy;

    template <class F>
    void KillTable(F& a_functor, bool a_freeMemory);

public:
    uint8_t unk00[0x28];
};

struct PendingArray {
    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            count.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

namespace GameScript {
class ObjectBindPolicy {
public:
    struct QueuedObject;
    struct ClearQueuedObjects {};

    typedef BSTScatterTableBase<BSTScatterTableTraits<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<uint64_t>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >, 8> > QueueTable;

    void DropAllRunningData();

    uint8_t unk00[0x50];
    BSSpinLock kQueueLock;           // +0x50
    uint8_t unk58[0x10];
    QueueTable queuedObjects;       // +0x68
    PendingArray kQueuedAliases; // +0x90
};
}

// src: PC_PDB_2019 0x14131c4c0
// Empties the queued-object table and frees the pending array, under the queue lock, with memory context 0x16.
void GameScript::ObjectBindPolicy::DropAllRunningData()
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(kQueueLock);
    ClearQueuedObjects kclearFunctor;
    queuedObjects.KillTable(kclearFunctor, true);
    kQueuedAliases.Free();
}
}   // namespace ns_GameScript_ObjectBindPolicy_DropAllRunningData

// @f4 0x14131c6f0  game/script/BGSGameScriptObjectBindPolicy.cpp:756
namespace ns_GameScript_ObjectBindPolicy_HandleObjectDeletion {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct IVMObjectBindInterface {
    virtual void vf0();
    virtual void GetBoundHandle();
    virtual void TypeCanBeBound();
    virtual void BindObject();
    virtual void HandleLoadedBinding();
    virtual void RemoveAllBoundObjects();
    virtual void RemoveAllDiskLoadedBoundObjects();
    virtual void HandleCObjectDeletion();
};

struct BSTScatterTableEntry {
    void* Item;
    BSTScatterTableEntry* pNext;
};

struct ObjectBindPolicy {
    uint8_t unk0[0x10];
    IVMObjectBindInterface* pBindInterface;
    uint8_t unk18[0x50 - 0x18];
    BSSpinLock kQueueLock;
    uint8_t unk58[0xb4 - 0x58];
    uint32_t kInitiallyLoadedObjects_uiSize;
    uint64_t unkB8;
    BSTScatterTableEntry* kInitiallyLoadedObjects_pTerminator;
    uint64_t unkC8;
    BSTScatterTableEntry* kInitiallyLoadedObjects_pTable;
    void HandleObjectDeletion(void* key);
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* out, void* key, uint32_t seed);
extern void BSScript_ObjectBindPolicy_ClearBoundInfo(ObjectBindPolicy* self, void* key);

void ObjectBindPolicy::HandleObjectDeletion(void* auiCObjHandle) {
    pBindInterface->HandleCObjectDeletion();
    LockGuard guard(&kQueueLock);
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, auiCObjHandle, 0);
    if (kInitiallyLoadedObjects_pTable) {
        BSTScatterTableEntry* e = &kInitiallyLoadedObjects_pTable[h & (kInitiallyLoadedObjects_uiSize - 1)];
        if (e && e->pNext) {
            do {
                if (e->Item == auiCObjHandle) {
                    return;
                }
                e = e->pNext;
            } while (e && e != kInitiallyLoadedObjects_pTerminator);
        }
    }
    BSScript_ObjectBindPolicy_ClearBoundInfo(this, auiCObjHandle);
}
}   // namespace ns_GameScript_ObjectBindPolicy_HandleObjectDeletion

// @f4 0x14131cbc0  game/script/BGSGameScriptObjectBindPolicy.cpp:847
namespace ns_GameScript_ObjectBindPolicy_ClearBoundInfoImpl {
// src: PC_PDB_2019 0x14131cbc0

// Forgets everything queued for an object handle that is being cleared: its queued objects and its alias entry.

// The current thread's memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// The memory context scope: switches the thread's context id and restores it on exit.
struct MemoryContextGuard {
    MemoryContextGuard(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextGuard() { etMemContextS = uiSaved; }
    uint32_t uiSaved;
};

struct MemoryContextScope {
    void Enter(uint32_t auiContext)
    {
        uiSaved = etMemContextS;
        etMemContextS = auiContext;
    }
    void Leave() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aValue, unsigned int auiStart);
}

namespace BSScript {
// src: PC_PDB_2019 (class name)
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiType, unsigned __int64 auiHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 auiHandle, uint32_t& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
    virtual unsigned __int64 GetHandleForObject(uint32_t auiType, const void* apObject) const = 0;
    virtual bool HasParent(unsigned __int64 auiHandle) const = 0;
};

// src: PC_PDB_2019 (class name); only the slots used here are named.
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void unk22();
    virtual void unk23();
    virtual void CreateStruct();
    virtual void unk25();
    virtual void unk26();
    virtual void BindNativeMethod();
    virtual void unk28();
    virtual void unk29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void unk37();
    virtual void unk38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void unk45();
    virtual void unk46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy();
};

// src: PC_PDB_2019 (class name)
class ObjectBindPolicy {
public:
    virtual ~ObjectBindPolicy();

    IVirtualMachine* pVM;
    uint8_t unk10[0x40];
};
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1) {
            reinterpret_cast<T*>(&kLocal)->~T();
        }
    }

    void Clear();

    uint32_t uiSize;
    union {
        T* pHeap;
        uint64_t kLocal[2];
    };
};

// src: PC_PDB_2019 (class name)
template <class K>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const K& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};


// src: PC_PDB_2019 (class name)
template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef Hash hasher;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    // Moves the removed entry's value out.
    struct AlwaysMatchExtractValueFunctor {
        mapped_type* pValueStore;
    };

    template <class F>
    __declspec(noalias) bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, F& aFunctor);

    void* unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    uint32_t unk14;
    entry_type* pSentinel;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
struct BSTScatterTable : BSTScatterTableKernel<Traits> {
    typedef BSTScatterTableKernel<Traits> kernel_type;

    bool RemoveAndExtract(const typename kernel_type::key_type& aKey, typename kernel_type::mapped_type& aValue)
    {
        const unsigned int uiHash = typename Traits::hasher()(aKey);
        typename kernel_type::AlwaysMatchExtractValueFunctor kFunctor = { &aValue };
        return this->ConditionalRemoveAt(pEntries, uiHash, aKey, kFunctor);
    }

    typename kernel_type::entry_type* pEntries;
};

// The word in front of the table.
struct BSTScatterTableHeader {
    void* unk00;
};

// src: PC_PDB_2019 (class name)
template <class K, class V>
class BSTHashMap : public BSTScatterTableHeader, public BSTScatterTable<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
                                  BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8>
        traits_type;

};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return static_cast<T*>(this->data); }

    uint32_t Find(const T& item)
    {
        uint32_t count = size;
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
            if (begin()[i] == item) {
                found = i;
            }
        }
        return found;
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (this->data) {
                size = 0;
            }
        } else {
            MoveItems(this->data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

namespace GameScript {
// src: PC_PDB_2019 (class name)
class ObjectBindPolicy : public BSScript::ObjectBindPolicy {
public:
    struct QueuedObject {
        ~QueuedObject();

        void* unk00;
        void* unk08;
    };

    virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);

    BSSpinLock kQueueLock;  // +0x50
    bool bResolveCalled;    // +0x58
    bool bIgnoringClear;    // +0x59
    bool bInitialLoadDone;  // +0x5a
    typedef BSTHashMap<unsigned __int64, BSTSmallSharedArray<QueuedObject> > QueuedObjectMap;
    QueuedObjectMap kQueuedObjects;  // +0x60
    BSTArray<unsigned __int64> kQueuedAliases;                                        // +0x90
};

// src: PC_PDB_2019 0x14131cbc0
void ObjectBindPolicy::ClearBoundInfoImpl(unsigned __int64 auiCObjHandle)
{
    const unsigned __int64 uiHandle = auiCObjHandle;
    MemoryContextGuard kContext(0x16);
    BSScript::IObjectHandlePolicy& robjHandlePolicy = pVM->GetObjectHandlePolicy();
    {
        BSAutoLock<BSSpinLock> kLock(kQueueLock);
        if (uiHandle != robjHandlePolicy.EmptyHandle() && !robjHandlePolicy.HasParent(uiHandle)) {
            BSTSmallSharedArray<QueuedObject> queuedArray;
            if (kQueuedObjects.RemoveAndExtract(auiCObjHandle, queuedArray)) {
                queuedArray.Clear();
            }
        }
        const uint32_t uiIndex = kQueuedAliases.Find(uiHandle);
        if (uiIndex != 0xFFFFFFFF) {
            kQueuedAliases.RemoveAt(uiIndex);
        }
    }
}
}
}   // namespace ns_GameScript_ObjectBindPolicy_ClearBoundInfoImpl

// @f4 0x14131cd70  game/script/BGSGameScriptObjectBindPolicy.cpp:872
namespace ns_GameScript_ObjectBindPolicy_ClearDiskLoadedBoundInfoImpl {
// src: PC_PDB_2019 0x14131cd70

extern "C" __declspec(thread) int etMemContextS;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~MemoryContextScope() { etMemContextS = iOld; }
    int iOld;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


class TESQuest
{
public:
    virtual ~TESQuest();
    char pad08[0x70 - 0x08];
    BSTArrayHeapAllocator kAliasAlloc;   // +0x70
    BSTArrayBase kAliasBase;             // +0x80

    struct AliasIterator
    {
        AliasIterator(BGSBaseAlias** apItem) : pItem(apItem) {}
        bool operator!=(const AliasIterator& arOther) const { return pItem != arOther.pItem; }
        AliasIterator& operator++() { ++pItem; return *this; }
        BGSBaseAlias*& operator*() const { return *pItem; }
        BGSBaseAlias** pItem;
    };
    AliasIterator AliasBegin() { BGSBaseAlias** p = 0; if (kAliasBase.size) p = static_cast<BGSBaseAlias**>(kAliasAlloc.data); return AliasIterator(p); }
    AliasIterator AliasEnd() { return AliasIterator(!kAliasBase.size ? 0 : static_cast<BGSBaseAlias**>(kAliasAlloc.data) + kAliasBase.size); }
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const;
        virtual void GetHandleType();
        virtual void IsHandleLoaded();
        virtual void IsHandleObjectAvailable();
        virtual void ShouldAttemptToCleanHandle();
        virtual unsigned __int64 EmptyHandle() const;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;
        virtual bool HasParent(unsigned __int64 auiHandle) const;
        virtual void GetParentHandle();
        virtual void GetHandleScriptsMovedFrom();
        virtual void GetSaveRemappedHandle();
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 auiHandle) const;
    };

    class IVirtualMachine
    {
    public:
        virtual void Unk00();
        virtual void SetLoader();
        virtual void SetLinkedCallback();
        virtual void Update();
        virtual void UpdateTasklets();
        virtual void SetOverstressed();
        virtual void IsCompletelyFrozen();
        virtual void RegisterObjectType();
        virtual void Unk08();
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void GetTypeIDForScriptObject();
        virtual void GetScriptObjectsWithATypeID();
        virtual void GetParentNativeType();
        virtual void TypeIsValid();
        virtual void ReloadType();
        virtual void TasksToJobs();
        virtual void CalculateFullReloadList();
        virtual void GetScriptStructType();
        virtual void GetScriptStructTypeNoLoad();
        virtual void GetChildStructTypes();
        virtual void Unk16();
        virtual void Unk17();
        virtual void CreateStruct();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void BindNativeMethod();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void ForEachBoundObject();
        virtual void FindBoundObject();
        virtual void MoveBoundObjects();
        virtual void ResetAllBoundObjects();
        virtual void CastObject();
        virtual void SetPropertyValue();
        virtual void GetPropertyValue();
        virtual void Unk25();
        virtual void Unk26();
        virtual void HandleImplementsEvent();
        virtual void AddEventRelay();
        virtual void RemoveEventRelay();
        virtual void RemoveAllEventRelays();
        virtual void SendEvent();
        virtual void DispatchStaticCall();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void DispatchUnboundMethodCall();
        virtual void IsWaitingOnLatent();
        virtual void ReturnFromLatent();
        virtual void GetErrorLogger();
        virtual IObjectHandlePolicy* GetObjectHandlePolicy();
    };

    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);

        void ClearDiskLoadedBoundInfo(unsigned __int64 auiCObjHandle);

        IVirtualMachine* pVM;    // +0x08
        char pad10[0x50 - 0x10];
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void ClearFragments(unsigned int auiFormID);
    };
}

class GameVM
{
public:
    char pad00[0x368];
    GameScript::FragmentSystem kFragments;   // +0x368
};
extern "C" GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

template <class K> struct BSTScatterTableDefaultHashPolicy {};



template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(value_type& arValue) : pValueStore(&arValue) {}
        value_type* pValueStore;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, F& arFunctor);

    bool Extract(const key_type& arKey, key_type aKey, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        AlwaysMatchExtractValueFunctor kFunctor(arValue);
        return ConditionalRemoveAt(pEntries, uiHash, arKey, kFunctor);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;      // +0x04
    unsigned int uiFree;          // +0x08
    unsigned int uiLastFree;      // +0x0c
    entry_type* pSentinel;        // +0x10
    void* pAllocPad;              // +0x18
    entry_type* pEntries;         // +0x20
};

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(&pHeap)->~T();
    }
    void Clear();

    unsigned int uiSize;
    unsigned int uiPad04;
    union {
        T* pHeap;
        char cLocal[sizeof(T)];
    };
};

namespace GameScript
{
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        struct QueuedObject
        {
            ~QueuedObject();
            void* pObject;
            void* pScript;
            void* pData;
        };

        typedef BSTScatterTableTraits<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<unsigned __int64>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >,
            8> QueuedTraits;
        typedef BSTScatterTableKernel<QueuedTraits> QueuedKernel;

        struct QueuedMap
        {
            bool RemoveAt(const unsigned __int64& arKey, unsigned __int64 auiKey, BSTSmallSharedArray<QueuedObject>& arValue)
            {
                return kKernel.Extract(arKey, auiKey, arValue);
            }
            void* pHashPad;           // +0x00
            QueuedKernel kKernel;     // +0x08
        };

        struct AliasArray
        {
            int Find(const unsigned __int64& arItem) const
            {
                int iIndex = -1;
                for (int i = 0; static_cast<unsigned int>(i) < kBase.size && iIndex == -1; ++i) {
                    if (static_cast<unsigned __int64*>(kAlloc.data)[i] == arItem)
                        iIndex = i;
                }
                return iIndex;
            }
            void RemoveAt(unsigned int auiIndex)
            {
                if (kBase.size == 1) {
                    if (kAlloc.data)
                        kBase.size = 0;
                } else {
                    kBase.MoveItems(kAlloc.data, auiIndex, auiIndex + 1, kBase.size - auiIndex - 1, 8);
                    --kBase.size;
                }
            }
            void Remove(const unsigned __int64& arItem)
            {
                int iIndex = Find(arItem);
                if (iIndex != -1)
                    RemoveAt(iIndex);
            }
            BSTArrayHeapAllocator kAlloc;
            BSTArrayBase kBase;
        };

    protected:
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);

    public:
        BSSpinLock kQueueLock;                         // +0x50
        bool bResolveCalled;                           // +0x58
        bool bIgnoringClear;                           // +0x59
        bool bInitialLoadDone;                         // +0x5a
        char pad5b[0x60 - 0x5b];
        QueuedMap kQueuedObjects;                      // +0x60
        AliasArray kQueuedAliases;                     // +0x90
    };

    struct ClearAliasFunctor
    {
        __forceinline ClearAliasFunctor(TESQuest::AliasIterator& arIter) : rIter(arIter) {}
        __forceinline void operator()(ObjectBindPolicy* apThis, BSScript::IObjectHandlePolicy* apPolicy) const
        {
            if (*rIter)
                apThis->ClearDiskLoadedBoundInfo(apPolicy->GetHandleForObject(0xa0, *rIter));
        }
        TESQuest::AliasIterator& rIter;
    };
}

void GameScript::ObjectBindPolicy::ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle)
{
    const unsigned __int64 uiHandle = auiCObjHandle;
    BSScript::IObjectHandlePolicy* pPolicy = pVM->GetObjectHandlePolicy();
    if (pPolicy->HandleIsType(0, uiHandle)) {
        TESForm* pform = static_cast<TESForm*>(pPolicy->GetObjectForHandle(0, uiHandle));
        if (pform)
            BSTSingletonSDMBase_pinstanceS_GameVM->kFragments.ClearFragments(pform->iFormID);
    }
    if (pPolicy->HandleIsType(0x50, uiHandle)) {
        TESQuest* pQuest = static_cast<TESQuest*>(pPolicy->GetObjectForHandle(0x50, uiHandle));
        if (pQuest) {
            for (TESQuest::AliasIterator it = pQuest->AliasBegin(), itEnd = pQuest->AliasEnd(); it != itEnd; ++it) {
                ClearAliasFunctor kClear(it);
                kClear(this, pPolicy);
            }
        }
    }

    MemoryContextScope kContext(0x16);
    BSAutoLock<BSSpinLock> kLock(kQueueLock);
    if (uiHandle != pPolicy->EmptyHandle() && !pPolicy->HasParent(uiHandle)) {
        BSTSmallSharedArray<QueuedObject> queuedArray;
        if (kQueuedObjects.RemoveAt(auiCObjHandle, uiHandle, queuedArray))
            queuedArray.Clear();
    }
    kQueuedAliases.Remove(uiHandle);
}
}   // namespace ns_GameScript_ObjectBindPolicy_ClearDiskLoadedBoundInfoImpl

// @f4 0x14131cff0  game/script/BGSGameScriptObjectBindPolicy.cpp:916
namespace ns_GameScript_ObjectBindPolicy_ClearAllBoundInfoImpl {
extern __declspec(thread) uint32_t etMemContextS;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS) { etMemContextS = a_context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

namespace GameScript { class ObjectBindPolicy; }

template <class T> class BSTSmallSharedArray {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase {
    friend class GameScript::ObjectBindPolicy;

    template <class F>
    void KillTable(F& a_functor, bool a_freeMemory);

public:
    uint8_t unk00[0x28];
};

struct PendingArray {
    void Free()
    {
        if (allocator.data) {
            allocator.Deallocate();
            count.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

namespace GameScript {
class ObjectBindPolicy {
public:
    struct QueuedObject;
    struct ClearQueuedObjects {};

    typedef BSTScatterTableBase<BSTScatterTableTraits<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<uint64_t>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint64_t, BSTSmallSharedArray<QueuedObject>, BSTScatterTableDefaultKVStorage> >, 8> > QueueTable;


protected:
    virtual void ClearAllBoundInfoImpl();

public:
    uint8_t unk08[0x48];
    BSSpinLock kQueueLock;           // +0x50
    uint8_t unk58[0x10];
    QueueTable queuedObjects;       // +0x68
    PendingArray kQueuedAliases; // +0x90
};
}

// src: PC_PDB_2019 0x14131cff0
// Empties the queued-object table and frees the pending array, under the queue lock, with memory context 0x16.
void GameScript::ObjectBindPolicy::ClearAllBoundInfoImpl()
{
    MemoryContextScope context(0x16);
    BSAutoLock<BSSpinLock> guard(kQueueLock);
    ClearQueuedObjects kclearFunctor;
    queuedObjects.KillTable(kclearFunctor, true);
    kQueuedAliases.Free();
}
}   // namespace ns_GameScript_ObjectBindPolicy_ClearAllBoundInfoImpl

// @f4 0x14131d590  game/script/BGSGameScriptObjectBindPolicy.cpp:1221
namespace ns_GameScript_ObjectBindPolicy_ConvertProperties_BSTSmartPointer {
extern __declspec(thread) unsigned etMemContextS;
class BSFixedString {
  const char *pData;

public:
  ~BSFixedString();
};
namespace BSScript {
class Variable {
public:
  size_t type, value;

private:
  void Cleanup();

public:
  ~Variable() { Cleanup(); }
};
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
};
class BoundScript {
public:
  char refState[8];
  BSFixedString typeName;
  unsigned countAndFlags;
  unsigned propertyState;
  struct Property {
    BSFixedString name;
    char simpleValue[24];
  } properties[1];
};
} // namespace BSScript
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->refCount))
      delete held;
  }
};
extern void BSTScatterTableKernel_NoOpFunctor_Variable(const BSFixedString &, const BSScript::Variable &);
template <class K, class V> class BSTScrapHashMap;
using BSScript::Variable;
typedef BSTScrapHashMap<BSFixedString, Variable> PropertyMap;
extern void BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(void *, unsigned);
extern void BSTScatterTableBase_dtor_Variable(void *);
template <class T> void SwapField(T &l, T &r) {
  T x = l;
  l = r;
  r = x;
}
template <class K, class V> class BSTScrapHashMap {
public:
  struct Entry {
    K Key;
    V Value;
    Entry *pNext;
  };
  size_t storageBase;
  unsigned tableState, capacity, freeCount, freeOffset;
  Entry *sentinel;
  ScrapHeap *allocator;
  Entry *entries;
  explicit BSTScrapHashMap(unsigned n) { BSTScatterTableBase_ctor_BSFixedString_BSScript_Variable_BGSGameScriptObjectBindPolicy(&tableState, n); }
  ~BSTScrapHashMap() { BSTScatterTableBase_dtor_Variable(&tableState); }
  void Swap(BSTScrapHashMap &other) {
    SwapField(capacity, other.capacity);
    SwapField(freeCount, other.freeCount);
    SwapField(freeOffset, other.freeOffset);
    SwapField(sentinel, other.sentinel);
    SwapField(entries, other.entries);
  }
};
typedef BSTSmartPointer<BSScript::ObjectTypeInfo> TypePtr;
struct ScriptVM {
  struct Ops {
    void *methods[8];
    bool (*GetType)(ScriptVM *, const BSFixedString &, TypePtr &);
  } *ops;
};
namespace GameScript {
struct ConvertPropertyFunctor {
  unsigned __int64 hCObjHandle;
  TypePtr pObjType;
  ScriptVM *rVM;
  void *pBindInterface;
  PropertyMap *rTargetMap;
  unsigned uiNonConvertedProperties;
  bool bConstOnly;
  ConvertPropertyFunctor(unsigned __int64 ref, const TypePtr &t, ScriptVM *v,
                         void *p, PropertyMap &map, bool c)
      : hCObjHandle(ref), pObjType(t), rVM(v), pBindInterface(p), rTargetMap(&map),
        uiNonConvertedProperties(0), bConstOnly(c) {}
};
extern int GameScript_ConvertPropertyFunctor_operator_call(ConvertPropertyFunctor *, const BSFixedString &,
                         const void *);
class ObjectBindPolicy {
  ScriptVM *pVM;
  void *pBindInterface;

protected:
  virtual void ConvertProperties(unsigned __int64,
                                 const BSTSmartPointer<BSScript::BoundScript> &,
                                 bool, PropertyMap &, unsigned &) const;
};
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned &s) : saved(s) { s = 20; }
  ~MemoryContext() { etMemContextS = saved; }
};
// src: PC_PDB_2019 0x14131d590
void ObjectBindPolicy::ConvertProperties(
    unsigned __int64 auiCObjTarget,
    const BSTSmartPointer<BSScript::BoundScript> &akBoundScript,
    bool abConstOnly, PropertyMap &arkProperties,
    unsigned &aruiNonConvertedProperties) const {
  MemoryContext context(etMemContextS);
  {
    TypePtr pobjType;
    if (pVM->ops->GetType(pVM, akBoundScript.ptr->typeName, pobjType) &&
        pobjType.ptr) {
      PropertyMap tempProperties(akBoundScript.ptr->countAndFlags >> 3);
      ConvertPropertyFunctor kfunctor(auiCObjTarget, pobjType, pVM, pBindInterface,
                                      tempProperties, abConstOnly);
      const BSScript::BoundScript *script = akBoundScript.ptr;
      unsigned count = script->countAndFlags >> 3;
      int result = 1;
      for (unsigned i = 0; i < count && result == 1; ++i) {
        const BSScript::BoundScript::Property &prop = script->properties[i];
        result = GameScript_ConvertPropertyFunctor_operator_call(&kfunctor, prop.name, prop.simpleValue);
      }
      tempProperties.Swap(arkProperties);
      aruiNonConvertedProperties = kfunctor.uiNonConvertedProperties;
    } else {
      PropertyMap::Entry *p = arkProperties.entries;
      if (p) {
        for (unsigned n = arkProperties.capacity; n--; ++p)
          if (p->pNext) {
            BSTScatterTableKernel_NoOpFunctor_Variable(p->Key, p->Value);
            p->pNext = 0;
            p->~Entry();
          }
        arkProperties.allocator->Deallocate(arkProperties.entries);
        arkProperties.entries = 0;
        arkProperties.capacity = 0;
      } else
        arkProperties.capacity = 0;
      arkProperties.freeCount = arkProperties.freeOffset = 0;
      aruiNonConvertedProperties = 0;
    }
  }
}
} // namespace GameScript
}   // namespace ns_GameScript_ObjectBindPolicy_ConvertProperties_BSTSmartPointer

// @f4 0x14131e200  game/script/BGSGameScriptObjectBindPolicy.cpp:1291
namespace ns_GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo {
// GameScript::ObjectBindPolicy::ReadQuestFragmentExtraInfo (port of the verified ReadTerminalFragmentExtraInfo 0x14131ef10).

extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pPtr;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sType;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetQuestFragment(unsigned int auiFormID, unsigned int auiStage, unsigned int auiLogEntry, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadQuestFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PC_PDB_2019 0x14131e200
void GameScript::ObjectBindPolicy::ReadQuestFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameScript::FragmentSystem& rfragmentSystem = BSTSingletonSDMBase_pinstanceS_GameVM->kFragmentSystem;
    AutoMemContext kContext(0x16);
    unsigned short usCount = 0;
    {
        unsigned short usTmp;
        if (akStorage.Read(2, (unsigned char*)&usTmp) == 0)
            usCount = usTmp;
    }
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rfragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }
    unsigned int uiStage = 0;
    unsigned int uiitemID = 0;
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    for (unsigned short i = 0; i < usCount; ++i)
    {
        unsigned int uiStageTmp;
        if (akStorage.Read(4, (unsigned char*)&uiStageTmp) == 0)
            uiStage = uiStageTmp;
        // __declspec(align(8)): the game gives the log-entry temporary its own 8-byte frame slot
        __declspec(align(8)) unsigned int uiLogTmp;
        if (akStorage.Read(4, (unsigned char*)&uiLogTmp) == 0)
            uiitemID = uiLogTmp;
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rfragmentSystem.SetQuestFragment(auiFormID, uiStage, uiitemID, sobjectName, sfunctionName);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadQuestFragmentExtraInfo

// @f4 0x14131e510  game/script/BGSGameScriptObjectBindPolicy.cpp:1351
namespace ns_GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo {
extern __declspec(thread) uint32_t etMemContextS;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t auiOffset, int aiWhence) const;
    virtual int Read(uint64_t auiBytes, uint8_t* apBuffer) const;

    template <class T>
    bool ReadValue(T& arValue) const
    {
        return Read(sizeof(T), (uint8_t*)&arValue) == 0;
    }

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

namespace BSScript
{
class BoundScript
{
public:
    void ClearProperties();

    ~BoundScript() { ClearProperties(); }

    volatile long iRefCount;
    BSFixedString sClassName;
};
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
};
}

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
        {
            p->~T();
            MemoryManager::Instance().Deallocate(p, false);
        }
    }

    T* pPtr;
};

namespace BSScript
{
class ObjectBindPolicy
{
public:
    virtual ~ObjectBindPolicy();

protected:
    static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
    static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, uint16_t ausHandleVersion,
                              BSTSmartPointer<BoundScript>& apBoundScript);
};
}

namespace GameScript
{
class FragmentSystem
{
public:
    void SetFragmentBoundInfo(uint32_t auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
    void SetTopicInfoBeginFragment(uint32_t auiFormID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);
    void SetTopicInfoEndFragment(uint32_t auiFormID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);
};
}

class GameVM
{
public:
    uint8_t pad00[0x368];
    GameScript::FragmentSystem kFragmentSystem;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript
{
class ObjectBindPolicy : public BSScript::ObjectBindPolicy
{
private:
    static void ReadFragmentNames(const BSStorage& akStorage, BSFixedString& asObjectName, BSFixedString& asFunctionName)
    {
        MemoryContextScope scope(0x16);
        uint8_t ucunused;
        akStorage.ReadValue(ucunused);
        ReadString(akStorage, asObjectName);
        ReadString(akStorage, asFunctionName);
    }
    void ReadTopicInfoFragmentExtraInfo(uint32_t auiFormID, uint8_t ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter,
                                      uint16_t ausHandleVersion, const BSStorage& akStorage);
};
}

void GameScript::ObjectBindPolicy::ReadTopicInfoFragmentExtraInfo(uint32_t auiFormID, uint8_t ucVersion,
                                                                const BSScript::IHandleReaderWriter& akHandleReaderWriter,
                                                                uint16_t ausHandleVersion, const BSStorage& akStorage)
{
    MemoryContextScope scope(0x16);
    FragmentSystem& rfragmentSystem = BSTSingletonSDMBase_pinstanceS_GameVM->kFragmentSystem;

    uint8_t ucflags = 0;
    uint8_t ucread;
    if (akStorage.ReadValue(ucread))
        ucflags = ucread;

    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rfragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }

    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    if (ucflags & 1)
    {
        ReadFragmentNames(akStorage, sobjectName, sfunctionName);
        rfragmentSystem.SetTopicInfoBeginFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucflags & 2)
    {
        ReadFragmentNames(akStorage, sobjectName, sfunctionName);
        rfragmentSystem.SetTopicInfoEndFragment(auiFormID, sobjectName, sfunctionName);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadTopicInfoFragmentExtraInfo

// @f4 0x14131e740  game/script/BGSGameScriptObjectBindPolicy.cpp:1392
namespace ns_GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo {
// GameScript::ObjectBindPolicy::ReadSceneFragmentExtraInfo (port of the verified ReadTerminalFragmentExtraInfo 0x14131ef10).

extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pPtr;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sType;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetSceneBeginFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetSceneEndFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetSceneActionFragment(unsigned int auiFormID, unsigned int auiAction, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetScenePhaseBeginFragment(unsigned int auiFormID, unsigned int auiPhase, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetScenePhaseEndFragment(unsigned int auiFormID, unsigned int auiPhase, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadSceneFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// __declspec(align(8)) on the count, entry-index and skipped-byte temporaries: the game gives each its own 8-byte frame slot.
// src: PC_PDB_2019 0x14131e740
void GameScript::ObjectBindPolicy::ReadSceneFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    AutoMemContext kContext(0x16);
    GameScript::FragmentSystem& rfragmentSystem = BSTSingletonSDMBase_pinstanceS_GameVM->kFragmentSystem;
    unsigned char ucFlags = 0;
    {
        unsigned char ucTmp;
        if (akStorage.Read(1, &ucTmp) == 0)
            ucFlags = ucTmp;
    }
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rfragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    if (ucFlags & 1)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rfragmentSystem.SetSceneBeginFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucFlags & 2)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rfragmentSystem.SetSceneEndFragment(auiFormID, sobjectName, sfunctionName);
    }
    unsigned short usCount = 0;
    {
        __declspec(align(8)) unsigned short usTmp;
        if (akStorage.Read(2, (unsigned char*)&usTmp) == 0)
            usCount = usTmp;
    }
    unsigned char ucType = 0;
    unsigned int uiIndex = 0;
    for (unsigned short i = 0; i < usCount; ++i)
    {
        {
            unsigned char ucTmp;
            if (akStorage.Read(1, &ucTmp) == 0)
                ucType = ucTmp;
        }
        __declspec(align(8)) unsigned int uiTmp;
        if (akStorage.Read(4, (unsigned char*)&uiTmp) == 0)
            uiIndex = uiTmp;
        {
            AutoMemContext kReadContext(0x16);
            __declspec(align(8)) unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        switch (ucType)
        {
        case 0:
            rfragmentSystem.SetSceneActionFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
            break;
        case 1:
            rfragmentSystem.SetScenePhaseBeginFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
            break;
        case 2:
            rfragmentSystem.SetScenePhaseEndFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
            break;
        }
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadSceneFragmentExtraInfo

// @f4 0x14131ea90  game/script/BGSGameScriptObjectBindPolicy.cpp:1460
namespace ns_GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo {
// GameScript::ObjectBindPolicy::ReadPackageFragmentExtraInfo (port of the verified ReadTerminalFragmentExtraInfo 0x14131ef10).

extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pPtr;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sType;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetPackageBeginFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetPackageEndFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
        void SetPackageChangeFragment(unsigned int auiFormID, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadPackageFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PC_PDB_2019 0x14131ea90
void GameScript::ObjectBindPolicy::ReadPackageFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameScript::FragmentSystem& rfragmentSystem = BSTSingletonSDMBase_pinstanceS_GameVM->kFragmentSystem;
    AutoMemContext kContext(0x16);
    unsigned char ucFlags = 0;
    {
        unsigned char ucTmp;
        if (akStorage.Read(1, &ucTmp) == 0)
            ucFlags = ucTmp;
    }
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rfragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    if (ucFlags & 1)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rfragmentSystem.SetPackageBeginFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucFlags & 2)
    {
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rfragmentSystem.SetPackageEndFragment(auiFormID, sobjectName, sfunctionName);
    }
    if (ucFlags & 4)
    {
        {
            AutoMemContext kReadContext(0x16);
            // __declspec(align(8)): the game gives this skipped byte its own 8-byte frame slot
            __declspec(align(8)) unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rfragmentSystem.SetPackageChangeFragment(auiFormID, sobjectName, sfunctionName);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadPackageFragmentExtraInfo

// @f4 0x14131ece0  game/script/BGSGameScriptObjectBindPolicy.cpp:1506
namespace ns_GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x14131ece0 (GameScript::ObjectBindPolicy::ReadPerkFragmentExtraInfo; the name, the parameters
// and the locals sobjectName, sfunctionName, sautoFragmentObj and pfragmentScript)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual
// slots of the stand-in types; untouched ranges are gaps named by their offset)

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41e60; src: PDB 1.10.155 (class, the member, the constructor and the destructor)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (struct, the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (enumeration, the enumerator the code passes)
enum MEM_CONTEXT
{
    MC_VM_BINDING = 0x16
};

// src: PDB 1.10.155 (class AutoMemContext: its member and its guard operations)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = (MEM_CONTEXT)etMemContextS;
        etMemContextS = (uint32_t)memContext;
    }

    void Leave() { etMemContextS = (uint32_t)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStorageDefs
{
    class StreamBuffer;

    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum ErrorCode
    {
        NONE = 0,
        FAILED = 1,
        NOTSUPPORTED = 2
    };

    // src: PDB 1.10.155 (enumeration, the enumerators)
    enum SeekMode
    {
        BEGIN = 0,
        CUR = 1,
        END = 2
    };
}


// src: PDB 1.10.155 (class, the constructor, the destructor, the assignment and the dereference)
template <class TSmartPointerTarget>
struct BSTSmartPointerIntrusiveRefCount
{
    static TSmartPointerTarget* Acquire(TSmartPointerTarget* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(TSmartPointerTarget* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructor, the copy constructor, the destructor, the assignment and the member)
template <class TSmartPointerTarget, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { TRefCountPolicy<TSmartPointerTarget>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { TRefCountPolicy<TSmartPointerTarget>::Release(pPtr); }

    const BSTSmartPointer& operator=(TSmartPointerTarget* apPtr)
    {
        TSmartPointerTarget* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            TRefCountPolicy<TSmartPointerTarget>::Acquire(apPtr);
            pPtr = apPtr;
            TRefCountPolicy<TSmartPointerTarget>::Release(pOldPtr);
        }
        return *this;
    }

    TSmartPointerTarget* pPtr;
};

template <class TMapKey, class TMapValue> class BSTScrapHashMap;

namespace BSScript
{
    // src: PC_PDB_2019 0x1426ff320 (ClearProperties); src: PDB 1.10.155 (class, the base, the members, the destructor)
    class BoundScript : public BSIntrusiveRefCounted
    {
    public:
        ~BoundScript() { ClearProperties(); }

        static void operator delete(void* apMem)
        {
            if (apMem) MemoryManager::Instance().Deallocate(apMem, false);
        }

        void ClearProperties();

        uint8_t unknown004[0x4];
        BSFixedString sType;

        enum DiffType
        {
            DIFF_ADD = 0,
            DIFF_EDIT = 1,
            DIFF_INHERITED = 2,
            DIFF_DELETE = 3
        };

        DiffType eDiffType : 3;
        unsigned int uiPropertyCount : 29;
    };

    struct IHandleReaderWriter;
    class IVirtualMachine;
    class IVMObjectBindInterface;
    class MergedBoundScript;
    class Object;
    struct Variable;

    // src: PDB 1.10.155 (class, the members, ReadString and ReadBoundInfo with their parameters; the other ranges
    // are gaps named by their offset, the virtual slots are named by their offset)
    class ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void EnsureBaseDataLoaded(unsigned __int64) = 0;
        virtual void ObjectNoLongerNeeded(unsigned __int64) = 0;
        virtual void AddBoundInfoImpl(unsigned __int64) = 0;
        virtual void ClearBoundInfoImpl(unsigned __int64) = 0;
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64) = 0;
        virtual void ClearAllBoundInfoImpl() = 0;
        virtual void PostBindObject(unsigned __int64) const = 0;
        virtual unsigned int GetExtraInfoSize(unsigned __int64) const = 0;
        virtual void WriteExtraInfo(unsigned __int64, const BSScript::IHandleReaderWriter&, BSStorage&) const = 0;
        virtual void ReadExtraInfo(unsigned __int64, unsigned short, const BSScript::IHandleReaderWriter&, const BSStorage&) = 0;
        virtual bool IsIgnoringClear() const = 0;
        virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, bool) = 0;
        virtual void ResolveProperties(unsigned __int64, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSScript::MergedBoundScript&, bool) = 0;
        virtual void ConvertProperties(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, bool, BSTScrapHashMap<BSFixedString, BSScript::Variable>&, unsigned int&) const = 0;
        virtual void ConvertProperties(unsigned __int64, const BSScript::MergedBoundScript&, bool, BSTScrapHashMap<BSFixedString, BSScript::Variable>&, unsigned int&) const = 0;

    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& arsStr);
        static bool ReadBoundInfo(const BSStorage& aStorage, const IHandleReaderWriter& aHandleReaderWriter, unsigned short ausHandleVersion,
                                  BSTSmartPointer<BoundScript, BSTSmartPointerIntrusiveRefCount>& arpBoundInfo);

    public:

        IVirtualMachine* pVM;
        IVMObjectBindInterface* pBindInterface;
        BSSpinLock kAttachedScriptsLock;
        unsigned char unknown020[0x30];
    };
}

namespace BSScript
{
    // src: PDB 1.10.155 (struct, the virtual functions with their parameters)
    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual unsigned short GetHandleVersion() const = 0;
        virtual bool WriteHandle(BSStorage& akStorage, unsigned __int64 auiHandle) const = 0;
        virtual bool ReadHandle(const BSStorage& akStorage, unsigned __int64& auiHandle) const = 0;
        virtual bool ReadHandleNoRemap(const BSStorage& akStorage, unsigned __int64& auiHandle) const = 0;
    };
}

namespace GameScript
{
    // src: PDB 1.10.155 (class GameScript::FragmentSystem: its size and the two methods the row calls; the
    // member range the row never reads is one gap named by its offset)
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>& akBoundScript);
        void SetPerkEntryFragment(unsigned int auiPerkFormID, unsigned int auiEntryID, const BSFixedString& asObjectName, const BSFixedString& asFunctionName);

        unsigned char unknown000[0x188];
    };
}

// src: PDB 1.10.155 (class GameVM: its size and the fragment-system member at its offset; the ranges the row
// never reads are gaps named by their offsets)
class GameVM
{
public:
    unsigned char unknown000[0x368];
    GameScript::FragmentSystem kFragmentSystem;
    unsigned char unknown4f0[0x82b8];
};

// The script VM singleton pointer, kept at this address (no shared-map name).
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript
{
    // src: PDB 1.10.155 (base, virtual slots, the extra members at their offsets, the size, 0xd8; ranges no member
    // names are gaps named by their offset)
    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        virtual ~ObjectBindPolicy();
        virtual void EnsureBaseDataLoaded(unsigned __int64 auiCObjHandle);
        virtual void ObjectNoLongerNeeded(unsigned __int64 aCObjHandle);
        virtual void AddBoundInfoImpl(unsigned __int64 auiCObjHandle);
        virtual void ClearBoundInfoImpl(unsigned __int64 auiCObjHandle);
        virtual void ClearDiskLoadedBoundInfoImpl(unsigned __int64 auiCObjHandle);
        virtual void ClearAllBoundInfoImpl();
        virtual void PostBindObject(unsigned __int64 aCObjHandle) const;
        virtual unsigned int GetExtraInfoSize(unsigned __int64) const;
        virtual void WriteExtraInfo(unsigned __int64, const BSScript::IHandleReaderWriter&, BSStorage&) const;
        virtual void ReadExtraInfo(unsigned __int64 auiCObjHandle, unsigned short ausHandleVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, const BSStorage& akStorage);
        virtual bool IsIgnoringClear() const;

    public:
        void InitScripts(unsigned __int64 auiCObjHandle);

    private:
        void ReadPerkFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);

    public:
        BSSpinLock kQueueLock;
        bool bResolveCalled;
        bool bIgnoringClear;
        bool bInitialLoadDone;
        unsigned char unknown05b[0x5];
        unsigned char unknown060[0x30];
        unsigned char unknown090[0x18];
        unsigned char unknown0a8[0x30];
    };
}

// src: PC_PDB_2019 0x14131ece0
void GameScript::ObjectBindPolicy::ReadPerkFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameScript::FragmentSystem& rFragmentSystem = BSTSingletonSDMBase_pinstanceS_GameVM->kFragmentSystem;
    AutoMemContext memContext(MC_VM_BINDING, false, __FILE__, __LINE__);
    if (ucVersion < 3)
    {
        BSFixedString sautoFragmentObj;
        ReadString(akStorage, sautoFragmentObj);
    }
    else
    {
        BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> pfragmentScript;
        ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
        rFragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    }

    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    unsigned short usFragmentCount = 0;
    {
        unsigned short usTmp;
        if (akStorage.Read(2, reinterpret_cast<unsigned char*>(&usTmp)) == BSStorageDefs::NONE)
            usFragmentCount = usTmp;
    }
    unsigned int uiEntryID = 0;
    for (unsigned short uiIndex = 0; uiIndex < usFragmentCount; ++uiIndex)
    {
        // The entry identifier read gets its own eight-byte frame slot.
        __declspec(align(8)) unsigned int uiTmp;
        if (akStorage.Read(4, reinterpret_cast<unsigned char*>(&uiTmp)) == BSStorageDefs::NONE)
            uiEntryID = uiTmp;

        {
            AutoMemContext aFragmentContext(MC_VM_BINDING, false, __FILE__, __LINE__);
            unsigned char ucSkipped; // the skipped byte: the read's destination, discarded
            akStorage.Read(1, &ucSkipped);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        rFragmentSystem.SetPerkEntryFragment(auiFormID, uiEntryID, sobjectName, sfunctionName);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadPerkFragmentExtraInfo

// @f4 0x14131ef10  game/script/BGSGameScriptObjectBindPolicy.cpp:1545
namespace ns_GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo {
// GameScript::ObjectBindPolicy::ReadTerminalFragmentExtraInfo.
// Builds on the frame and call map of an earlier contributor's best_1 (server best attempt, 2026-12-03).

extern __declspec(thread) int etMemContextS;

// inline TLS memory-context guard (same form as verified 0x14005c1d0)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS) { etMemContextS = aiContext; }
    ~AutoMemContext() { etMemContextS = iOld; }
    int iOld;
};

namespace BSStringPool { class Entry; }
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
            delete pOld;
    }
    T* pPtr;
};

namespace BSScript
{
    struct IHandleReaderWriter;

    class BoundScript
    {
    public:
        ~BoundScript() { ClearProperties(); }
        void ClearProperties();
        static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }

        volatile long uiRefCount;   // 00
        BSFixedString sType;   // 08
    };

    class ObjectBindPolicy
    {
    protected:
        static bool ReadString(const BSStorage& akStorage, BSFixedString& asString);
        static bool ReadBoundInfo(const BSStorage& akStorage, const IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, BSTSmartPointer<BoundScript>& apScript);
    };
}

namespace GameScript
{
    class FragmentSystem
    {
    public:
        void SetFragmentBoundInfo(unsigned int auiFormID, BSTSmartPointer<BSScript::BoundScript>& apScript);
        void SetTerminalMenuItemFragment(unsigned int auiFormID, unsigned int auiIndex, const BSFixedString& asObject, const BSFixedString& asFunction);
    };

    class ObjectBindPolicy : public BSScript::ObjectBindPolicy
    {
    public:
        void ReadTerminalFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage);
    };
}

class GameVM
{
public:
    char pad0[0x368];
    GameScript::FragmentSystem kFragmentSystem;   // 368
};

// GameVM* pinstanceS (the singleton pointer the game keeps for the script VM; no decorated name in the symbol map)
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: PC_PDB_2019 0x14131ef10
void GameScript::ObjectBindPolicy::ReadTerminalFragmentExtraInfo(unsigned int auiFormID, unsigned char ucVersion, const BSScript::IHandleReaderWriter& akHandleReaderWriter, unsigned short ausHandleVersion, const BSStorage& akStorage)
{
    GameVM* pVM = BSTSingletonSDMBase_pinstanceS_GameVM;
    AutoMemContext kContext(0x16);
    BSTSmartPointer<BSScript::BoundScript> pfragmentScript;
    ReadBoundInfo(akStorage, akHandleReaderWriter, ausHandleVersion, pfragmentScript);
    pVM->kFragmentSystem.SetFragmentBoundInfo(auiFormID, pfragmentScript);
    BSFixedString sobjectName;
    BSFixedString sfunctionName;
    unsigned short usCount = 0;
    unsigned short usTmp;
    if (akStorage.Read(2, (unsigned char*)&usTmp) == 0)
        usCount = usTmp;
    unsigned int uiIndex = 0;
    for (unsigned short i = 0; i < usCount; ++i)
    {
        // __declspec(align(8)): the game gives the entry-index temporary its own 8-byte frame slot
        __declspec(align(8)) unsigned int uiTmp;
        if (akStorage.Read(4, (unsigned char*)&uiTmp) == 0)
            uiIndex = uiTmp;
        {
            AutoMemContext kReadContext(0x16);
            unsigned char ucUnused;
            akStorage.Read(1, &ucUnused);
            ReadString(akStorage, sobjectName);
            ReadString(akStorage, sfunctionName);
        }
        pVM->kFragmentSystem.SetTerminalMenuItemFragment(auiFormID, uiIndex, sobjectName, sfunctionName);
    }
}
}   // namespace ns_GameScript_ObjectBindPolicy_ReadTerminalFragmentExtraInfo

// @f4 0x14131f2f0  game/script/BGSGameScriptObjectBindPolicy.cpp:176
namespace ns_GameScript_ConvertPropertyFunctor_operator_call {
extern __declspec(thread) uint32_t etMemContextS;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arOther);
    const char* QString() const;
    void* pData;
};

namespace BSContainer
{
    enum ForEachResult { Stop = 0, Continue = 1 };
}

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, unsigned __int64 aData, unsigned int auiSeed);
}

int FormatTextBuffer(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace BSScript
{
    class IComplexType
    {
    public:
        virtual void Destroy(unsigned int auiFlags);
        virtual unsigned int GetRawType() const = 0;
        volatile long refCount;
        unsigned int pad0C;
    };

    class IFunction
    {
    public:
        virtual void Destroy(unsigned int auiFlags);
        volatile long refCount;
    };

    template <class T>
    class SmartPtr
    {
    public:
        SmartPtr() : p(0) {}
        ~SmartPtr() { if (p) Release(p); }
        SmartPtr(T* ap) : p(ap) { if (p) _InterlockedIncrement(&p->refCount); }
        SmartPtr(const SmartPtr& arOther) : p(arOther.p) { if (p) _InterlockedIncrement(&p->refCount); }
        SmartPtr& operator=(const SmartPtr& arOther)
        {
            T* ap = arOther.p;
            T* old = p;
            if (ap != old)
            {
                if (ap) _InterlockedIncrement(&ap->refCount);
                p = ap;
                if (old) Release(old);
            }
            return *this;
        }
        SmartPtr& operator=(T* ap)
        {
            if (ap != p)
            {
                T* old = p;
                p = ap;
                if (ap) _InterlockedIncrement(&ap->refCount);
                if (old) Release(old);
            }
            return *this;
        }
        operator T*() const { return p; }
        T* operator->() const { return p; }
        static void Release(T* ap) { if (_InterlockedDecrement(&ap->refCount) == 0) ap->Destroy(1); }
        T* p;
    };

    class TypeInfo
    {
    public:
        TypeInfo() : data(0) {}
        TypeInfo& operator=(unsigned int auiRaw) { *(unsigned int*)&data = auiRaw; return *this; }
        bool IsArrayRaw(unsigned int v) const { return (v - 0xb) <= 6 || (data & 1) != 0; }
        unsigned int GetRawType() const
        {
            unsigned int v = (unsigned int)data;
            unsigned int result = v;
            if (v >= 0x12)
            {
                IComplexType* pComplex = (IComplexType*)(IsArrayRaw(v) ? (data & ~(unsigned __int64)1) : data);
                result = pComplex->GetRawType() + (IsArrayRaw(v) ? 10 : 0);
            }
            return result;
        }
        unsigned __int64 data;
    };

    class PropertyTypeInfo
    {
    public:
        BSFixedString sParentObjName;
        BSFixedString sPropertyName;
        TypeInfo kType;
        unsigned int ePermissions;
        SmartPtr<IFunction> kGetFunction;
        SmartPtr<IFunction> kSetFunction;
        unsigned int uiAutoVarIndex;
        unsigned int uiUserFlags;
        BSFixedString sDocString;
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        PropertyTypeInfo GetProperty(const BSFixedString& aName, bool abSearchParents) const;
        bool GetVariableIsConst(unsigned int auiIndex, bool abSearchParents) const;
        BSFixedString name;
        SmartPtr<ObjectTypeInfo> parentTypeInfo;
        ObjectTypeInfo* GetParent() const { return parentTypeInfo.p; }
    };

    class Variable
    {
    public:
        Variable() : uiValue(0) { VarType = 0u; }
        ~Variable() { Cleanup(); }
        TypeInfo VarType;
        unsigned __int64 uiValue;
    private:
        void Cleanup();
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T aArg) : arg(aArg) {}
            virtual void GetErrorMsg(BSFixedString& arMessage) const { arMessage = cache; }
            T arg;
            BSFixedString cache;
        };
    }

    class IObjectHandlePolicy
    {
    public:
    virtual void Slot0();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;
    };

    class IVirtualMachine
    {
    public:
    virtual void Slot0();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot22();
    virtual void Slot23();
    virtual void CreateStruct();
    virtual void Slot25();
    virtual void Slot26();
    virtual void BindNativeMethod();
    virtual void Slot28();
    virtual void Slot29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot37();
    virtual void Slot38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot45();
    virtual void Slot46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy() const;
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void GetSavePatcherInterface();
    virtual void RegisterForLogEvent();
    virtual void UnregisterForLogEvent();
    virtual void RegisterForStatsEvent();
    virtual void UnregisterForStatsEvent();
    virtual void Slot60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage* apMessage, unsigned int auiSeverity);
    };

    namespace BoundScript
    {
        class SimpleValue;
    }

}



template <class Key>
struct BSTScatterTableDefaultHashPolicy {};


template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    unsigned __int64 pad00;
    unsigned int pad08;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    const void* sentinel;
    typename Traits::entry_type* entries;
    template <class T> friend class BSTScatterTableKernel;
private:
    void Rehash();
};

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    struct NoOpPreviousValueFunctor {};

    template <class F>
    bool SetAt(typename Traits::entry_type* apEntries, unsigned int auiHash, const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue, F& arFunctor);

    void Rehash() { BSTScatterTableBase<Traits>::Rehash(); }
};

typedef BSTScatterTableTraits<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage> >, 8> VariableTableTraits;

namespace BSScript
{
    typedef BSTScatterTableKernel<VariableTableTraits> VariableTable;

    class ScriptObject
    {
    public:
        unsigned __int64 pad00;
        VariableTable variables;
    };
}

namespace GameScript
{
namespace
{
    class ConvertPropertyFunctor
    {
    public:
        BSContainer::ForEachResult operator()(const BSFixedString& asPropName, const BSScript::BoundScript::SimpleValue& aValue);
    private:
        bool ConvertSimpleValueToVar(const BSScript::BoundScript::SimpleValue& aValue, const BSScript::TypeInfo& aType, const BSFixedString& asName, const char* apLabel, BSScript::Variable& arVar);

        unsigned __int64 mHandle;
        BSScript::ObjectTypeInfo* mpTypeInfo;
        BSScript::IVirtualMachine* mpVM;
        unsigned __int64 pad18;
        BSScript::ScriptObject* mpObject;
        unsigned int mCount;
        bool mbConstOnly;
    };


    class AutoMemContextScope
    {
    public:
        AutoMemContextScope() : uiSaved(etMemContextS) { etMemContextS = 0x14; }
        ~AutoMemContextScope() { etMemContextS = uiSaved; }
        uint32_t uiSaved;
    };

    BSContainer::ForEachResult ConvertPropertyFunctor::operator()(const BSFixedString& asPropName, const BSScript::BoundScript::SimpleValue& aValue) // src: PC_PDB_2019 0x14131f2f0
    {
        if ((*(const unsigned int*)&aValue & 0xffff0000) != 0x30000)
        {
            BSScript::PropertyTypeInfo propType = mpTypeInfo->GetProperty(asPropName, true);
            if (propType.kType.GetRawType() == 0)
            {
                BSScript::SmartPtr<BSScript::ObjectTypeInfo> pParent = mpTypeInfo->parentTypeInfo;
                while (pParent && propType.kType.GetRawType() == 0)
                {
                    propType = pParent->GetProperty(asPropName, true);
                    pParent = pParent->GetParent();
                }
            }

            if (mbConstOnly && (propType.uiAutoVarIndex == 0xffffffffu || !mpTypeInfo->GetVariableIsConst(propType.uiAutoVarIndex, true)))
            {
                ++mCount;
            }
            else
            {
                AutoMemContextScope memScope;
                if (propType.kType.GetRawType() != 0)
                {
                    BSScript::Variable newVar;
                    if (ConvertSimpleValueToVar(aValue, BSScript::TypeInfo(propType.kType), asPropName, "Property", newVar))
                    {
                        BSScript::VariableTable& table = mpObject->variables;
                        uint32_t crc;
                        BSCRC32::GenerateCRC(crc, (unsigned __int64)asPropName.pData, 0);
                        uint32_t hash = crc;
                        BSScript::VariableTable::NoOpPreviousValueFunctor f;
                        while (!table.SetAt(table.entries, hash, asPropName, newVar, f))
                            table.Rehash();
                    }
                    else
                    {
                        ++mCount;
                    }
                }
                else
                {
                    BSFixedString sobjAttachedToString;
                    mpVM->GetObjectHandlePolicy()->ConvertHandleToString(mHandle, sobjAttachedToString);
                    char smsg[0x200];
                    const char* pObjStr = sobjAttachedToString.QString();
                    const char* pTypeName = mpTypeInfo->name.QString();
                    const char* pPropName = asPropName.QString();
                    FormatTextBuffer(smsg, 0x200, "Property %s on script %s attached to %s cannot be initialized because the script no longer contains that property", pPropName, pTypeName, pObjStr);
                    {
                        BSScript::IVirtualMachine* pVM = mpVM;
<<<<<<< HEAD
                        BSScript::Internal::CachedErrorMessageImpl<char*> smsg(buf);
                        pVM->PostCachedErrorToLogger(&smsg, 1);
=======
                        BSScript::Internal::CachedErrorMessageImpl<char*> message(smsg);
                        pVM->PostError(&message, 1);
>>>>>>> merge-2026-12-31
                    }
                    ++mCount;
                }
            }
        }
        else
        {
            ++mCount;
        }
        return BSContainer::Continue;
    }
}
}
}   // namespace ns_GameScript_ConvertPropertyFunctor_operator_call

// @f4 0x141320500  game/script/BGSGameScriptObjectBindPolicy.cpp:258
namespace ns_BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call {

namespace BSScript
{
struct TypeInfo
{
    union {
        uint64_t type;
        uint32_t rawType;
    };

    void SetScalar()
    {
        const uint32_t code = rawType;
        const uint32_t primitiveArrayIndex = code - 11;
        if (primitiveArrayIndex <= 6 || (code >= 18 && (code & 1) != 0)) {
            if (code >= 18) {
                type &= ~uint64_t(1);
            } else {
                uint32_t scalar = code;
                if (primitiveArrayIndex <= 6)
                    scalar -= 10;
                rawType = scalar;
            }
        }
    }
};

class Variable
{
public:
    Variable()
    {
        VarType.type = 0;
        VarType.rawType = 0;
        uiValue = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(const Variable& other)
    {
        Assign(other);
        return *this;
    }

private:
    void Cleanup();
    void Assign(const Variable& other);
    TypeInfo VarType;
    uint64_t uiValue;
};

struct Array
{
    uint64_t unknown00, ElementType, ElementsLock;
    Variable* ElementsA_pBuffer;
};
}

bool GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar(void* context, void* element, BSScript::TypeInfo& elementType,
                   void* property, const char* description, BSScript::Variable& result);

struct PropertyArrayBinding
{
    const BSScript::TypeInfo* aDestType;
    bool* bretVal;
    void* __this;
    void* asPropName;
    BSScript::Array** pnewArray;
    uint32_t* uicurDest;
};

// src: reasoned name; converts and stores an element of a Papyrus property array
int BindPropertyArrayElement(PropertyArrayBinding* binding, void* aElementValue)
{
    const BSScript::TypeInfo* arrayType = binding->aDestType;
    BSScript::Variable newVar;
    BSScript::TypeInfo elementTypeInfo = *arrayType;
    elementTypeInfo.SetScalar();
    *binding->bretVal = GameScript_ConvertPropertyFunctor_ConvertSimpleValueToVar(binding->__this, aElementValue, elementTypeInfo, binding->asPropName,
                                      "Element of array in property", newVar);
    if (*binding->bretVal)
        (*binding->pnewArray)->ElementsA_pBuffer[*binding->uicurDest] = newVar;
    ++*binding->uicurDest;
    return *binding->bretVal ? 1 : 0;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_db77b269_operator_call

// @f4 0x141320c20  game/script/BGSGameScriptObjectBindPolicy.cpp:472
namespace ns_BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call {
class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(); }
    ~BSFixedString();
    BSFixedString& operator=(const char* text);

    void BSFixedString_ctor();
    const char* QString() const;

    void* pData;
};

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct NamedObject
{
    uint8_t unk00[0x10];
    BSFixedString name;  // 10
};

class IObjectHandlePolicy
{
public:
    virtual void Slot00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    virtual void ConvertHandleToString(void* type, BSFixedString& name);  // slot 15
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Slot22();
    virtual void Slot23();
    virtual void CreateStruct();
    virtual void Slot25();
    virtual void Slot26();
    virtual void BindNativeMethod();
    virtual void Slot28();
    virtual void Slot29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Slot37();
    virtual void Slot38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Slot45();
    virtual void Slot46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();  // slot 51
};

struct BindTarget
{
    void* hCObjHandle;                    // 00
    NamedObject* pObjType;           // 08
    IVirtualMachine* rVM;    // 10
};

struct StructBindError
{
    BindTarget* __this;            // 00
    const char** asElementErrorName;             // 08
    BSFixedString* asPropName;   // 10
    NamedObject** pstructType;      // 18

    void BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call(BSFixedString& message) const;
};

// Builds the error text for a struct property that could not be bound.
void StructBindError::BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call(BSFixedString& arsError) const
{
    BSFixedString sobjAttachedToString;
    __this->rVM->GetObjectHandlePolicy()->ConvertHandleToString(__this->hCObjHandle, sobjAttachedToString);
    char smsg[512];
    FormatTextBuffer(smsg, sizeof(smsg), "%s %s on script %s attached to %s cannot be bound because a struct of type %s could not be created",
        *asElementErrorName, asPropName->QString(), __this->pObjType->name.QString(), sobjAttachedToString.QString(),
        (*pstructType)->name.QString());
    arsError = smsg;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_cf21a741_operator_call

// @f4 0x141320e50  game/script/BGSGameScriptObjectBindPolicy.cpp:449
namespace ns_BGSGameScriptObjectBindPolicy_lambda_9ca7a24b_operator_call {
// src: PC_PDB_2019 0x141320e50
// <lambda_2a3a9b346400c5bd9a020d8e08352b72>::operator()
// in Game/Script/BGSGameScriptObjectBindPolicy.cpp
// Builds the "script object attached to" message and stores it in the result string.

// The engine's fixed string (one data pointer).
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    BSFixedString& operator=(const char* str);

private:
    void* pData;
};

// The engine's printf-style message builder.
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The localised message format of the bind policy.

// An object with a BSFixedString name at +0x10.
struct NamedObject {
    void* unk00;
    void* unk08;
    BSFixedString name;
};

struct IObjectHandlePolicy;

// The object whose virtual function 51 hands back the form the object is attached to.
struct IVirtualMachine {
    virtual void v00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void v22();
    virtual void v23();
    virtual void CreateStruct();
    virtual void v25();
    virtual void v26();
    virtual void BindNativeMethod();
    virtual void v28();
    virtual void v29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void v37();
    virtual void v38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void v45();
    virtual void v46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// The form the script object is attached to.
struct IObjectHandlePolicy {
    virtual void f00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    virtual void ConvertHandleToString(void* target, BSFixedString* name);
};

// The script object the lambda walks.
struct ScriptObject {
    void* hCObjHandle;        // +0x00  what the form is attached to
    NamedObject* pObjType;       // +0x08  its name
    IVirtualMachine* rVM;      // +0x10  the object that knows the attached form
};

// The lambda's captured state.
struct BindState {
    ScriptObject** __this;         // +0x00
    const char** asElementErrorName;       // +0x08
    BSFixedString* asPropName;    // +0x10
    BSFixedString* asElementName;     // +0x18
    NamedObject** pstructType;      // +0x20
};

void BGSGameScriptObjectBindPolicy_lambda_9ca7a24b_operator_call(BindState* state, BSFixedString* arsError)
{
    BSFixedString sobjAttachedToString;
    char smsg[0x200];

    IObjectHandlePolicy* form = (*state->__this)->rVM->GetObjectHandlePolicy();
    form->ConvertHandleToString((*state->__this)->hCObjHandle, &sobjAttachedToString);

    FormatTextBuffer(smsg, sizeof(smsg), "warning: %s %s on script %s attached to %s has a value for variable %s on struct %s, but the struct no longer contains that variable. Skipping.",
                     *state->asElementErrorName,
                     state->asPropName->QString(),
                     (*state->__this)->pObjType->name.QString(),
                     sobjAttachedToString.QString(),
                     state->asElementName->QString(),
                     (*state->pstructType)->name.QString());

    *arsError = smsg;
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_9ca7a24b_operator_call

// @f4 0x141321000  game/script/BGSGameScriptObjectBindPolicy.cpp:1109
namespace ns_BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call {
// Real name (PC_PDB_2019 0x141321000): <lambda_ed07b502b210e8c707dedb26a94ba3a4>::operator()
// in Game/Script/BGSGameScriptObjectBindPolicy.cpp; the lambda body is written as a functor struct.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const char* apString);
    const char* QString() const;

    void* data;
};


struct FixedLengthMemoryManagementPol_512
{
    char buffer[512];
};

struct BSStaticStringT_512 : FixedLengthMemoryManagementPol_512
{
    BSStaticStringT_512() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStaticStringT_512() { pString = 0; }
    const char* c_str() const { return pString ? pString : ""; }

    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int BSStringT_char_512_FixedLengthMemoryManagementPol_SPrintF(BSStaticStringT_512* apString, const char* apFormat, ...);   // BSStringT<char,512,...>::SPrintF

class IObjectHandlePolicy
{
public:
    virtual void Slot00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void GetObjectForHandle();
    virtual void PersistHandle();
    virtual void ReleaseHandle();
    virtual void ConvertHandleToString(uint64_t aHandle, BSFixedString& arString) const;   // slot 15 (name guessed)
};

struct BindErrorLambda
{
    IObjectHandlePolicy& rhandlePolicy;
    uint64_t& auiObject;
    const BSFixedString& sscriptType;

    void BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x141321000
void BindErrorLambda::BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call(BSFixedString& arsError) const
{
    BSFixedString sobjName;
    rhandlePolicy.ConvertHandleToString(auiObject, sobjName);
    BSStaticStringT_512 smsg;
    BSStringT_char_512_FixedLengthMemoryManagementPol_SPrintF(&smsg, "Unable to bind script %s to %s because their base types do not match", sscriptType.QString(), sobjName.QString());
    arsError = smsg.c_str();
}
}   // namespace ns_BGSGameScriptObjectBindPolicy_lambda_ed07b502_operator_call

// @f4 0x141323f50  bscore/bstsmallsharedarray.h:126
namespace ns_BSTSmallSharedArray_operator_assign_GameScript {
namespace BSScript { class Object; class BoundScript; }
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    T* pObject;
};

namespace GameScript
{
    class ObjectBindPolicy
    {
    public:
        struct QueuedObject
        {
            QueuedObject(const QueuedObject& arOther);
            ~QueuedObject();

            BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> spObject;       // 0x00
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> spScript;  // 0x08
            BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> spScript2; // 0x10

            QueuedObject& operator=(const QueuedObject& arOther)
            {
                spObject = arOther.spObject;
                spScript = arOther.spScript;
                spScript2 = arOther.spScript2;
                return *this;
            }
        };
    };
}

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther);

    uint32_t uiSize;    // 0x00
    union
    {
        T* pExternalStorage;            // 0x08
        unsigned char InternalStorage[24];
    };
};

// src: PC_PDB_2019 0x141323f50
template <>
BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>& BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>::operator=(const BSTSmallSharedArray<GameScript::ObjectBindPolicy::QueuedObject>& arOther)
{
    typedef GameScript::ObjectBindPolicy::QueuedObject QO;
    if (arOther.uiSize == 1)
    {
        if (uiSize == 1)
            *reinterpret_cast<QO*>(InternalStorage) = *reinterpret_cast<const QO*>(arOther.InternalStorage);
        else
            new (InternalStorage) QO(*reinterpret_cast<const QO*>(arOther.InternalStorage));
    }
    else
    {
        if (uiSize == 1)
            reinterpret_cast<QO*>(InternalStorage)->~QO();
        pExternalStorage = arOther.pExternalStorage;
    }
    uiSize = arOther.uiSize;
    return *this;
}
}   // namespace ns_BSTSmallSharedArray_operator_assign_GameScript

// @f4 0x141324f70  bsscript/bsscripttypetraitsstruct.inl:134
namespace ns_BSScript_TypeTraits_CreateVarFromValue_Struct {
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
	static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
	static void Release(T* apPtr)
	{
		if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
		{
			apPtr->DeleteThis(1);
		}
	}
};

template <class T, template <class> class RM = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		if (pPtr)
		{
			RM<T>::Release(pPtr);
		}
	}
	BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(0)
	{
		T* pNew = aRhs.pPtr;
		if (pNew)
		{
			RM<T>::Acquire(pNew);
			pPtr = pNew;
		}
	}
	T* operator->() const { return pPtr; }
	operator bool() const { return pPtr != 0; }
	T* pPtr;
};

namespace BSScript
{

class StructTypeInfo
{
public:
	virtual void DeleteThis(unsigned int auiFlags);
	volatile long uiRefCount;
};

class Struct
{
public:
	BSSpinLock kStructLock;
	uint32_t uiRefCount;
	uint32_t uiFlags;
	BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;

	BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> GetType() const
	{
		return spType;
	}
};

class IVirtualMachine;

class TypeInfo
{
public:
	enum RawType
	{
		kNone = 0,
		kObject = 1,
		kString = 2,
		kInt = 3,
		kFloat = 4,
		kBool = 5,
		kVar = 6,
		kStruct = 7
	};

	union Data
	{
		RawType eRawType;
		void* pComplexType;
		uintptr_t uiRaw;
	};

	TypeInfo(RawType aeType)
	{
		kData.uiRaw = 0;
		kData.eRawType = aeType;
	}
	TypeInfo(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspType, bool abArray);

	Data kData;
};

class Variable
{
public:
	Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
	void FromStruct(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& aspStruct);

	TypeInfo VarType;
	uint64_t uiValue;
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> >
{
	static Variable CreateVarFromValue(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& aValue, IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x141324f70
Variable TypeTraits<BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> >::CreateVarFromValue(const BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& aValue, IVirtualMachine& arVM)
{
	TypeInfo structType(TypeInfo::kStruct);
	if (aValue)
	{
		BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> ptype(aValue->GetType());
		structType = TypeInfo(ptype, false);
	}
	Variable kResult(structType);
	kResult.FromStruct(aValue);
	return kResult;
}

}
}   // namespace ns_BSScript_TypeTraits_CreateVarFromValue_Struct

// @f4 0x141325100  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSScript_BoundScript {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
class BSFixedString {
    const char* data;
public:
    ~BSFixedString();
};
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
struct BSIntrusiveRefCounted { long refCount; };
namespace BSScript {
class BoundScript;
}
extern void BSScript_BoundScript_ClearProperties(BSScript::BoundScript*);
namespace BSScript {
class BoundScript : public BSIntrusiveRefCounted {
    BSFixedString sType;
    unsigned eDiffType : 3;
    unsigned uiPropertyCount : 29;
public:
    ~BoundScript() { BSScript_BoundScript_ClearProperties(this); }
    static void operator delete(void* ptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(ptr, false);
    }
};
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefPolicy> class BSTSmartPointer {
    T* pPtr;
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && _InterlockedDecrement(&previous->refCount) == 0)
            delete previous;
    }
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};
typedef BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount> BoundScriptPtr;
template<>
// src: PC_PDB_2019 0x141325100
void BSTArray<BoundScriptPtr, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BoundScriptPtr* ploc = static_cast<BoundScriptPtr*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        ploc[i].~BoundScriptPtr();
}
}   // namespace ns_BSTArray_DestructItems_BSScript_BoundScript

// @f4 0x141326740  game/script/BGSGameScriptObjectBindPolicy.cpp:605
namespace ns_GameScript_RemoveUniqueIDAndRefrFunctor_WriteDataImpl {

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};





// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// The reference a handle points to, or null.
inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    return spRef;
}


// src: PC_PDB_2019 (ExtraDataList: the extra list at 0x08, its lock at 0x20)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const throw();

    void* pVTable;
    BaseExtraList ExtraData;    // 0x08
    BSReadWriteLock ExtraRWLock;   // 0x20
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem::Stack: its extra data at 0x18)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char cData[0x18];
        ExtraDataList* pExtra;   // 0x18
    };
};

namespace GameScript
{
    namespace
    {
        // Whether the original reference is gone or may not stay the item's original reference.
        inline bool ShouldRemoveOriginal(const NiPointer<TESObjectREFR>& arspOriginal)
        {
            bool bRemove = !arspOriginal;
            if (!bRemove)
                bRemove = !arspOriginal->GetRefPersists();
            return bRemove;
        }

        // src: PC_PDB_2019 (RemoveUniqueIDAndRefrFunctor)
        class RemoveUniqueIDAndRefrFunctor
        {
        protected:
            virtual void WriteDataImpl(TESBoundObject& arBaseObject, BGSInventoryItem::Stack& arStack);
        };

        // Strips the stack's unique ID, and its original reference when that reference is gone or may not stay.
        // src: PC_PDB_2019 0x141326740
        void RemoveUniqueIDAndRefrFunctor::WriteDataImpl(TESBoundObject&, BGSInventoryItem::Stack& arStack)
        {
            ExtraDataList* rextra = arStack.pExtra;
            {
                BSAutoWriteLock kLock(&rextra->ExtraRWLock);
                rextra->ExtraData.RemoveExtra(EXTRA_UNIQUE_ID);   // the unique ID
            }
            bool bHasOriginal;
            {
                BSAutoReadLock kLock(&rextra->ExtraRWLock);
                bHasOriginal = rextra->ExtraData.HasExtra(EXTRA_REFERENCE_HANDLE);   // the original reference
            }
            if (bHasOriginal)
            {
                NiPointer<TESObjectREFR> sprefr = GetSmartPointer(rextra->GetOriginalReferenceHandle());
                if (ShouldRemoveOriginal(sprefr))
                {
                    BSAutoWriteLock kLock(&rextra->ExtraRWLock);
                    rextra->ExtraData.RemoveExtra(EXTRA_REFERENCE_HANDLE);
                }
            }
        }
    }
}
}   // namespace ns_GameScript_RemoveUniqueIDAndRefrFunctor_WriteDataImpl
