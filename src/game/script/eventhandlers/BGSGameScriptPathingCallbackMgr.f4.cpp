// Functions of game/script/eventhandlers/BGSGameScriptPathingCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include <cstdint>
#include <string.h>
#include "shared/AlwaysMatch.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/NoOpFunctor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "shared/SmartPtr.h"
#include "shared/RefObj.h"

// @f4 0x14133fb80  game/script/eventhandlers/BGSGameScriptPathingCallbackMgr.cpp:69
namespace ns_GameScript_Internal_LatentPathingCallback_ResumeLatent {
namespace BSScript
{
class TypeInfo
{
public:
    enum RawType
    {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    TypeInfo(RawType aeType) : uiData(0) { eRawType = aeType; }
    RawType GetRawType() const;

    union
    {
        RawType eRawType;
        uintptr_t uiData;
    };
};

class Variable
{
public:
    Variable(const TypeInfo& arType) : kType(arType) { kValue.u = 0; }
    ~Variable() { Cleanup(); }
    void SetBool(bool abValue)
    {
        if (kType.GetRawType() == TypeInfo::kBool)
            kValue.u = abValue ? 1 : 0;
    }

private:
    void Cleanup();

    TypeInfo kType;
    union
    {
        uint64_t u;
        int32_t i;
        float f;
        bool b;
    } kValue;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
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
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void CreateStruct();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void BindNativeMethod();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent(uint32_t auiStackID, const Variable& arValue);   // slot 49
};
}

template <class T>
class BSTSmartPointer
{
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace GameScript
{
namespace Internal
{
class LatentPathingCallback
{
public:
    void ResumeLatent(bool abResult) const;

    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

// src: PC_PDB_2019 0x14133fb80
void LatentPathingCallback::ResumeLatent(bool abResult) const
{
    BSScript::IVirtualMachine* pVM = spVM;
    if (pVM)
    {
        BSScript::TypeInfo kType(BSScript::TypeInfo::kBool);
        BSScript::Variable kResult(kType);
        kResult.SetBool(abResult);
        pVM->ReturnFromLatent(uiStackID, kResult);
    }
}
}
}
}   // namespace ns_GameScript_Internal_LatentPathingCallback_ResumeLatent

// @f4 0x14133fd50  game/script/eventhandlers/BGSGameScriptPathingCallbackMgr.cpp:104
namespace ns_GameScript_PathingCallbackMgr_ctor {
// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

// Sets the thread's memory context for the allocations made while it is in scope.
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

struct BSPathEvent;

template <class Event>
class BSTEventSource;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, BSTEventSource<Event>* apSource) = 0;
};

template <class Event>
class BSTEventSource
{
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct BSTScatterTableSentinel
{
};

extern const BSTScatterTableSentinel BSTScatterTableKernel_deadbeef_LatentPathingCallback;   // the end marker every empty scatter table points at

// An empty hash map (the scatter table's fields as the modding community names them).
class PathingCallbackMap
{
public:
    PathingCallbackMap() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(&BSTScatterTableKernel_deadbeef_LatentPathingCallback), pEntries(0) {}
    unsigned __int64 uiPad00;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const BSTScatterTableSentinel* pSentinel;
    unsigned __int64 uiAllocator;
    void* pEntries;
};

namespace GameScript
{
class PathingCallbackMgr;
}

extern GameScript::PathingCallbackMgr* BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr;   // BSTSingletonSDM<PathingCallbackMgr>::spInstance

class PathingCallbackMgrSingleton
{
public:
    PathingCallbackMgrSingleton();
    char cUnk00;
};

class PathingEventOwner
{
public:
    char cUnk00[0x10];
    BSTEventSource<BSPathEvent> kPathEventSource;
};

extern PathingEventOwner* BSTSingletonSDMBase_pinstanceS_BSPathEventManager;

namespace GameScript
{
class PathingCallbackMgr : public BSTEventSink<BSPathEvent>, public PathingCallbackMgrSingleton
{
public:
    PathingCallbackMgr();
    virtual int ProcessEvent(const BSPathEvent& arEvent, BSTEventSource<BSPathEvent>* apSource);

    InitializedSpinLock kLatentCallsLock;      // +0x0C
    PathingCallbackMap LatentCalls;  // +0x18
};
}

inline PathingCallbackMgrSingleton::PathingCallbackMgrSingleton()
{
    BSTSingletonSDMBase_pinstanceS_PathingCallbackMgr = static_cast<GameScript::PathingCallbackMgr*>(this);
}

namespace GameScript
{
// src: PC_PDB_2019 0x14133fd50
PathingCallbackMgr::PathingCallbackMgr()
{
    MemoryContextScope kContext(0x12);
    if (BSTSingletonSDMBase_pinstanceS_BSPathEventManager)
        BSTSingletonSDMBase_pinstanceS_BSPathEventManager->kPathEventSource.RegisterSink(this);
}
}
}   // namespace ns_GameScript_PathingCallbackMgr_ctor

// @f4 0x14133fe70  game/script/eventhandlers/BGSGameScriptPathingCallbackMgr.cpp:126
namespace ns_GameScript_PathingCallbackMgr_AddLatent {
struct IVirtualMachine {
    virtual void* Release(unsigned int flags);
    long uiRefCount;
};

struct GameScript_Internal_LatentPathingCallback {
    unsigned int uiStackID;
    unsigned int pad;
    IVirtualMachine* spVM;
    GameScript_Internal_LatentPathingCallback(unsigned int id, IVirtualMachine* m) : uiStackID(id), spVM(m) { _InterlockedIncrement(&spVM->uiRefCount); }
    ~GameScript_Internal_LatentPathingCallback() {
        if (spVM) {
            if (_InterlockedDecrement(&spVM->uiRefCount) == 0) spVM->Release(1);
        }
    }
};

struct ScatterTable {
    char pad[0x20];
    void* pTable;
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

extern __declspec(thread) int etMemContextS;
struct ContextScope {
    ContextScope() : saved(etMemContextS) { etMemContextS = 0x12; }
    ~ContextScope() { etMemContextS = saved; }
    int saved;
};

extern void BSCRC32_GenerateCRC_2(unsigned int* out, unsigned int value, unsigned int seed);
extern bool BSTScatterTableKernel_SetAt_GameScript_Internal_LatentPathingCallback_NoOpPreviousValueFunctor(ScatterTable* t, void* storage, unsigned int hash, const unsigned int* key, GameScript_Internal_LatentPathingCallback* value, NoOpFunctor* fn);
extern void BSTScatterTableBase_Rehash_LatentPathingCallback(ScatterTable* t);

struct PathingCallbackMgr {
    char pad0[0xc];
    BSSpinLock kLatentCallsLock;
    char pad14[0xc];
    ScatterTable table;
    bool AddLatent(unsigned int uniqueID, IVirtualMachine* vm, unsigned int stackID);
};

bool PathingCallbackMgr::AddLatent(unsigned int auiUniqueID, IVirtualMachine* vm, unsigned int auiStackID)
{
    LockGuard guard(&kLatentCallsLock);
    bool ok = false;
    if (vm) {
        ContextScope scope;
        GameScript_Internal_LatentPathingCallback value(auiStackID, vm);
        ScatterTable* t = &table;
        unsigned int hash;
        BSCRC32_GenerateCRC_2(&hash, auiUniqueID, 0);
        const unsigned int h = hash;
        NoOpFunctor fn;
        ok = BSTScatterTableKernel_SetAt_GameScript_Internal_LatentPathingCallback_NoOpPreviousValueFunctor(t, t->pTable, h, &auiUniqueID, &value, &fn);
        while (!ok) {
            BSTScatterTableBase_Rehash_LatentPathingCallback(t);
            ok = BSTScatterTableKernel_SetAt_GameScript_Internal_LatentPathingCallback_NoOpPreviousValueFunctor(t, t->pTable, h, &auiUniqueID, &value, &fn);
        }
    }
    return ok;
}
}   // namespace ns_GameScript_PathingCallbackMgr_AddLatent

// @f4 0x141340230  game/script/eventhandlers/BGSGameScriptPathingCallbackMgr.cpp:159
namespace ns_GameScript_PathingCallbackMgr_LoadGame {

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            Manager::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }

    T* pPtr;
};


class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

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
        new (&entry.first) K(key);
        new (&entry.second) V(value);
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

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x141340c20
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

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript {
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};
}

class GameVM {
public:
    uint8_t unk00[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

namespace GameScript {
namespace Internal {
class LatentPathingCallback {
public:
    LatentPathingCallback() : uiStackID(0) { spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM; }

    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
}

class PathingCallbackMgr {
public:
    bool LoadGame(const BSStorage& akStorage);

    void* unk00;
    uint32_t unk08;
    BSSpinLock kLatentCallsLock;
    uint32_t unk14;
    BSTHashMap<unsigned int, Internal::LatentPathingCallback, BSTDefaultScatterTable> LatentCalls;
};

// src: PC_PDB_2019 0x141340230
bool PathingCallbackMgr::LoadGame(const BSStorage& akStorage)
{
    BSAutoLock<BSSpinLock> kLock(kLatentCallsLock);
    unsigned int uicount = 0;
    bool bResult = ReadValue(akStorage, uicount);
    unsigned int uiid = 0;
    for (unsigned int uicurCallback = 0; uicurCallback < uicount && bResult; ++uicurCallback) {
        bResult = ReadValue(akStorage, uiid);
        if (bResult) {
            Internal::LatentPathingCallback kcallback;
            bResult = ReadValue(akStorage, kcallback.uiStackID);
            if (bResult)
                LatentCalls.SetAt(uiid, kcallback);
        }
    }
    return bResult;
}
}
}   // namespace ns_GameScript_PathingCallbackMgr_LoadGame

// @f4 0x141340430  game/script/eventhandlers/BGSGameScriptPathingCallbackMgr.cpp:180
namespace ns_GameScript_PathingCallbackMgr_DropAllRunningData {
extern "C" __declspec(thread) uint32_t etMemContextS;

struct TLSAutoTag {
    uint32_t prev;
    inline TLSAutoTag(uint32_t tag) {
        prev = etMemContextS;
        etMemContextS = tag;
    }
    inline ~TLSAutoTag() {
        etMemContextS = prev;
    }
};

struct IVirtualMachine {
    virtual void v0(int);
    volatile long refCount;
};

struct Entry {
    uint64_t m_00;
    uint64_t m_08;
    IVirtualMachine* m_10;
    uint64_t pNext;
};

extern "C" {
    void __fastcall BSTScatterTableKernel_NoOpFunctor_LatentPathingCallback(Entry* e, uint64_t* p);
}

struct PathingCallbackMgr {
    uint8_t unk0[0xc];
    BSSpinLock kLatentCallsLock;
    uint8_t unk1[0x10];
    uint32_t LatentCalls_uiSize;
    uint32_t LatentCalls_uiFree;
    uint32_t LatentCalls_uiLastFree;
    uint8_t unk2[0x10];
    Entry* LatentCalls_pTable;

    void DropAllRunningData();
};

// src: PC_PDB_2019 0x141340430
void PathingCallbackMgr::DropAllRunningData() {
    TLSAutoTag tag(0x12);
    BSAutoLock<BSSpinLock> klock(kLatentCallsLock);
    Entry* e = LatentCalls_pTable;
    if (e) {
        uint32_t n = LatentCalls_uiSize;
        while (n != 0) {
            --n;
            if (e->pNext) {
                BSTScatterTableKernel_NoOpFunctor_LatentPathingCallback(e, &e->m_08);
                IVirtualMachine* r = e->m_10;
                e->pNext = 0;
                if (r && _InterlockedDecrement(&r->refCount) == 0) {
                    r->v0(1);
                }
            }
            ++e;
        }
    } else {
        LatentCalls_uiSize = 0;
    }
    LatentCalls_uiFree = LatentCalls_uiSize;
    LatentCalls_uiLastFree = LatentCalls_uiSize;
}
}   // namespace ns_GameScript_PathingCallbackMgr_DropAllRunningData

// @f4 0x141340540  game/script/eventhandlers/BGSGameScriptPathingCallbackMgr.cpp:191
namespace ns_GameScript_PathingCallbackMgr_ProcessEvent {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed);
}

// A reference count kept inside the object.
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
            delete pPtr;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        if (pPtr != arRHS.pPtr) {
            T* pNew = arRHS.pPtr;
            T* pOld = pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript
{
    // The type of a script value; the low dword holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool
        };

        TypeInfo(RawType eType) { uiData = 0; eRawType = eType; }

        RawType GetRawType() const;

        union
        {
            RawType eRawType;
            uint64_t uiData;   // the whole word; the complex types keep a pointer here
        };
    };

    // A script value.
    class Variable
    {
    public:
        explicit Variable(const TypeInfo& arType) : kType(arType) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        void SetBool(bool abValue)
        {
            if (kType.GetRawType() == TypeInfo::kBool)
                kValue.i = abValue ? 1 : 0;
        }

        TypeInfo kType;
        union
        {
            int64_t i;
        } kValue;   // the value union; only the integer view is used here

    private:
        void Cleanup();
    };

    // The script virtual machine. Only the slot this function uses is named.
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        // Slots 1 to 48 are not used here.
        virtual void SetLoader(); virtual void SetLinkedCallback(); virtual void Update(); virtual void UpdateTasklets();
        virtual void SetOverstressed(); virtual void IsCompletelyFrozen(); virtual void RegisterObjectType(); virtual void Unknown08();
        virtual void Unknown09(); virtual void Unknown10(); virtual void Unknown11(); virtual void GetTypeIDForScriptObject();
        virtual void GetScriptObjectsWithATypeID(); virtual void GetParentNativeType(); virtual void TypeIsValid(); virtual void ReloadType();
        virtual void TasksToJobs(); virtual void CalculateFullReloadList(); virtual void GetScriptStructType(); virtual void GetScriptStructTypeNoLoad();
        virtual void GetChildStructTypes(); virtual void Unknown22(); virtual void Unknown23(); virtual void CreateStruct();
        virtual void Unknown25(); virtual void Unknown26(); virtual void BindNativeMethod(); virtual void Unknown28();
        virtual void Unknown29(); virtual void ForEachBoundObject(); virtual void FindBoundObject(); virtual void MoveBoundObjects();
        virtual void ResetAllBoundObjects(); virtual void CastObject(); virtual void SetPropertyValue(); virtual void GetPropertyValue();
        virtual void Unknown37(); virtual void Unknown38(); virtual void HandleImplementsEvent(); virtual void AddEventRelay();
        virtual void RemoveEventRelay(); virtual void RemoveAllEventRelays(); virtual void SendEvent(); virtual void DispatchStaticCall();
        virtual void Unknown45(); virtual void Unknown46(); virtual void DispatchUnboundMethodCall(); virtual void IsWaitingOnLatent();
        // src: modding community (slot 0x31)
        virtual void ReturnFromLatent(uint32_t uiStackID, const Variable& kValue);
    };
}

namespace GameScript
{
    namespace Internal
    {
        // A latent script call that waits for a path to finish. Field names are guesses.
        class LatentPathingCallback
        {
        public:
            uint32_t uiStackID;
            BSTSmartPointer<BSScript::IVirtualMachine> spVM;
        };
    }
}

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
        bool operator()(const value_type&) { return true; }
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey) const
    {
        const entry_type* pFound = 0;
        if (apTable) {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, V& arValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    template <class Predicate>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey,
                             Predicate& arFunctor);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> kernel_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

protected:
    bool GetAtImpl(const key_type& arKey, value_type& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return this->GetAt(pTable, uiHash, arKey, arValue);
    }

    bool RemoveAtImpl(const key_type& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        typename kernel_type::AlwaysMatchFunctor kFunctor;
        return this->ConditionalRemoveAt(pTable, uiHash, arKey, kFunctor);
    }

    typename Traits::allocator_type kAllocator;
    entry_type* pTable;
};

class BSTDefaultScatterTable;

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
};

template <class Key, class Value, class Table>
class BSTHashMap : public BSTHashMapTraits<Key, Value, Table>, public BSTScatterTableBase<BSTScatterTableTraits<Key, Value,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    bool GetAt(const Key& arKey, Value& arValue) const { return this->GetAtImpl(arKey, arValue); }
    bool RemoveAt(const Key& arKey) { return this->RemoveAtImpl(arKey); }
};

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

enum BSEventNotifyControl
{
    Continue,
    Stop
};



struct BSPathEvent
{
    unsigned int iEventId;
    bool bResult;
};

template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

namespace GameScript
{
    class PathingCallbackMgr : public BSTSingletonSDM<PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer>,
                               public BSTEventSink<BSPathEvent>
    {
    private:
        virtual BSEventNotifyControl ProcessEvent(const BSPathEvent& arEvent, BSTEventSource<BSPathEvent>*);

        BSSpinLock kLatentCallsLock;
        BSTHashMap<unsigned int, Internal::LatentPathingCallback, BSTDefaultScatterTable> LatentCalls;
    };

    // src: PC_PDB_2019 0x141340540
    BSEventNotifyControl PathingCallbackMgr::ProcessEvent(const BSPathEvent& arEvent, BSTEventSource<BSPathEvent>*)
    {
        BSAutoLock<BSSpinLock> lock(kLatentCallsLock);
        Internal::LatentPathingCallback callback;
        if (LatentCalls.GetAt(arEvent.iEventId, callback)) {
            bool bResult = arEvent.bResult;
            if (callback.spVM) {
                const BSScript::TypeInfo kBoolType(BSScript::TypeInfo::kBool);
                BSScript::Variable kResult(kBoolType);
                kResult.SetBool(bResult);
                callback.spVM->ReturnFromLatent(callback.uiStackID, kResult);
            }
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
            LatentCalls.RemoveAt(arEvent.iEventId);
        }
        return Continue;
    }
}
}   // namespace ns_GameScript_PathingCallbackMgr_ProcessEvent

// @f4 0x141340740  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_LatentPathingCallback {


struct LatentPathingCallback {
    uint64_t unk00;
    SmartPtr ptr;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    LatentPathingCallback Value;
    BSTScatterTableEntry* pNext;
    __forceinline ~BSTScatterTableEntry() { pNext = 0; }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool ConditionalRemoveAt(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x141340740
bool ScatterTable::ConditionalRemoveAt(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == sentinel) {
                        if (pprev) pprev->pNext = sentinel;
                        pentry->~BSTScatterTableEntry();
                    } else {
                        pentry->~BSTScatterTableEntry();
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry), pfree, sizeof(BSTScatterTableEntry));
                        pfree->pNext = 0;
                    }
                    ++freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_LatentPathingCallback

// @f4 0x1413410e0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_LatentPathingCallback {
// Destroys the scatter table that maps latent pathing requests to their script callbacks: releases every used
// entry, returns the entry block to the engine heap and empties the table.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f6b0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    uint32_t DecRef()
    {
        return _InterlockedDecrement(&refCount);
    }

    long refCount;
};

namespace BSScript {

// src: PC_PDB_2019 (class name)
class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

}  // namespace BSScript

// src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = pointer;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    T* pointer;
};

namespace GameScript {
namespace Internal {

// Resumes the script stack that is waiting for a pathing request.  src: PC_PDB_2019 (class name)
class LatentPathingCallback {
public:
    uint32_t stackID;                                 // src: reasoned name
    BSTSmartPointer<BSScript::IVirtualMachine> vm;    // src: reasoned name
};

}  // namespace Internal
}  // namespace GameScript

// src: PC_PDB_2019 (class name)
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }

    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019 (class name)
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* entries) { MemoryManager::Instance().Deallocate(entries, false); }

    uint64_t unk00;
};

// src: PC_PDB_2019 (class name)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Allocator AllocatorType;
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    // src: PC_PDB_2019 (symbol name)
    static void NoOpFunctor(const KeyType& key, const ValueType& value);

    uint32_t unk00;
    uint32_t capacity;          // src: reasoned name
    uint32_t free;              // src: reasoned name
    uint32_t lastFree;          // src: reasoned name
    const EntryType* sentinel;  // src: reasoned name
};

// src: PC_PDB_2019 (class name)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType EntryType;

protected:
    ~BSTScatterTableBase();

public:
    typename Traits::AllocatorType allocator;  // src: reasoned name
    EntryType* pTable;                         // src: reasoned name
};

typedef BSTScatterTableTraits<uint32_t, GameScript::Internal::LatentPathingCallback, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<
                                  uint32_t, GameScript::Internal::LatentPathingCallback,
                                  BSTScatterTableDefaultKVStorage> >,
                              8>
    LatentPathingCallbackTableTraits;

// src: PC_PDB_2019 0x1413410e0
template <>
BSTScatterTableBase<LatentPathingCallbackTableTraits>::~BSTScatterTableBase()
{
    if (pTable) {
        EntryType* entry = pTable;
        uint32_t count = this->capacity;
        while (count) {
            --count;
            if (entry->next) {
                NoOpFunctor(entry->key, entry->value);
                entry->next = 0;
                entry->~EntryType();
            }
            ++entry;
        }
        allocator.Deallocate(pTable);
        this->capacity = 0;
        pTable = 0;
    } else {
        this->capacity = 0;
    }
    this->free = this->capacity;
    this->lastFree = this->capacity;
}
}   // namespace ns_BSTScatterTableBase_dtor_LatentPathingCallback
