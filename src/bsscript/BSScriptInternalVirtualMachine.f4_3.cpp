// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <memory>

// @f4 0x142733220
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_VirtualMachine_GetChildStructTypes {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x142742f40 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types)

extern __declspec(thread) unsigned int etMemContextS_2;

// src: PDB 1.10.155 (enumeration MEM_CONTEXT: the enumerators)
enum MEM_CONTEXT
{
    MC_VM_SYSTEM = 0x12,
    MC_VM_OBJECT = 0x14,
    MC_VM_TYPES = 0x15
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
        iOldMemContext = (MEM_CONTEXT)etMemContextS_2;
        etMemContextS_2 = (unsigned int)memContext;
    }

    void Leave() { etMemContextS_2 = (unsigned int)iOldMemContext; }

    ~AutoMemContext() { Leave(); }

    MEM_CONTEXT iOldMemContext;
};

namespace BSStringPool
{
    class Entry;
}

// src: PC_PDB_2019 0x141b41d40, 0x141b41e60, 0x141b41ed0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        RefCountPolicy<T>::Acquire(aRhs.pPtr);
        pPtr = aRhs.pPtr;
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, begin, end, operator[],
// AddUninitialized, Add, Clear with its parameter and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};


namespace BSContainer
{
    enum ForEachResult;
}
namespace BSJobs
{
    class JobList;
}
struct BSTObjectArenaScrapAlloc;
class BSStorage;
template <class T0> class BSScrapArray;
template <class T0> class BSTEventSink;
template <class T0, class T1, unsigned int I2> class BSTObjectArena;
template <class T0> struct BSTScatterTableDefaultHashPolicy;
template <class T0, class T1> class BSTScrapHashMap;
template <class T0, template <class> class T1> class BSTSet;
template <class T0> class BSTThreadScrapFunction;
class BSScrapArrayAllocator;

namespace BSScript
{
    class Array;
    class BoundScript;
    class ICachedErrorMessage;
    class IFunction;
    struct IHandleReaderWriter;
    struct ILoader;
    struct IObjectHandlePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class ITypeLinkedCallback;
    class IVMDebugInterface;
    struct IVMObjectBindInterface;
    class IVMSaveLoadInterface;
    struct LogEvent;
    class ObjectBindPolicy;
    class Stack;
    struct StatsEvent;
    class Struct;

    // src: PDB 1.10.155 (enumeration Severity: the values)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };

    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Variable;

    // src: PDB 1.10.155 (enumeration RawType: the values)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12
        };

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (base, the size, 0x30, members)
    class Array : public BSIntrusiveRefCounted
    {
    public:
        Array(const TypeInfo& akElementType, unsigned int auiElementCount);
        static const unsigned int uiMaxArraySizeC;
        ~Array();

        TypeInfo ElementType;
        BSSpinLock ElementsLock;
        BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
    };

    // src: PDB 1.10.155 (base, the size, 0x10, virtual slots)
    class IStackCallbackFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IStackCallbackFunctor();
        virtual void CallQueued() = 0;
        virtual void CallCanceled() = 0;
        virtual void StartMultiDispatch() = 0;
        virtual void EndMultiDispatch() = 0;
        virtual void operator()(Variable) = 0;
        virtual bool CanSave() const;
    };

    // src: PDB 1.10.155 (members, the size, 0x30)
    class Object
    {
    public:
        ~Object();
        unsigned int DecRef();

        unsigned int bConstructed : 1;
        unsigned int bInitialized : 1;
        unsigned int bValid : 1;
        unsigned int uiRemainingPropsToInit : 29;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pType;
        BSFixedString sCurrentState;
        void* pLockStructure;
        unsigned __int64 hHandle;
        unsigned int uiRefCountAndHandleLock;
    };

    // src: PDB 1.10.155 (member, the size, 0x8)
    class AutoMultiDispatchCallback
    {
    public:
        AutoMultiDispatchCallback(const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& aspCallback) : spCallback(aspCallback)
        {
            if (spCallback) spCallback->StartMultiDispatch();
        }

        ~AutoMultiDispatchCallback()
        {
            if (spCallback) spCallback->EndMultiDispatch();
        }

        BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> spCallback;
    };

    // src: PDB 1.10.155 (base BSIntrusiveRefCounted, the destructor, virtual slots 0 to 61)
class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(BSScript::ILoader*) = 0;
        virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, BSScript::Variable>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(BSScript::TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const BSScript::TypeInfo&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(BSScript::IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl (BSScript::Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool GetVariableValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, const BSScript::Variable&) = 0;
        virtual BSScript::ErrorLogger& GetErrorLogger() const = 0;
        virtual const BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const BSScript::ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual BSScript::ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, BSScript::ErrorLogger::Severity) const = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, unsigned int, BSScript::ErrorLogger::Severity) const = 0;
    };

}

// src: PC_PDB_2019 0x141b10830, 0x141b107a0
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its size)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& arKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        return uiCRC;
    }
};

template <>
inline unsigned int BSTScatterTableDefaultHashPolicy<BSFixedString>::Hash(const BSFixedString& arKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
    return uiCRC;
}

// src: PDB 1.10.155 (struct templates: the entry and its storage, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    unsigned int uiAllocSize;
};

template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    unsigned int HashToIndex(unsigned int auiHash) const { return auiHash & (uiSize - 1); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const;

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage<TLookup, TStored>, THashPolicy<TLookup>,
                                      TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage<TLookup, TStored> > >, uiMinSize> >
{
};

template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy,
                                      BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    template <class TFunctor>
    void ForEachImpl(const TFunctor& aFunctor) const { TTraits::TableType::ForEachImpl(aFunctor); }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAllocBase: the member)
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (struct BSTObjectArenaScrapAlloc: the base, Deallocate)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
    void Deallocate(void* apBlock) const;
};

// src: PDB 1.10.155 (class template BSTObjectArena: the base, the nested Page with its members, Clear with its parameter, QSize)
template <class T, class TAllocator, unsigned int PageItems>
class BSTObjectArena : public TAllocator
{
public:
    struct Page
    {
        char cBuffer[256];
        Page* pNext;
    };

    void Clear(bool abFreeMemory)
    {
        if (Size != 0)
        {
            Page** ppArenaLink = &pHead;
            while (Size != 0)
            {
                reinterpret_cast<T*>(pCurrHeadPos)->~T();
                Page* pPage = *ppArenaLink;
                pCurrHeadPos += sizeof(T);
                if (pCurrHeadPos >= reinterpret_cast<char*>(&pPage->pNext))
                {
                    Page* pNextPage = pPage->pNext;
                    if (pPage == pCurr)
                    {
                        pCurrAddPos = 0;
                        pCurrHeadPos = 0;
                        ppTail = ppArenaLink;
                        pCurr = 0;
                    }
                    else
                        pCurrHeadPos = reinterpret_cast<char*>(pNextPage);
                    if (abFreeMemory)
                        this->Deallocate(pPage);
                    else
                    {
                        pPage->pNext = pAvail;
                        pAvail = pPage;
                    }
                    *ppArenaLink = pNextPage;
                }
                --Size;
            }
        }
        Page** ppArenaLink2 = &pHead;
        while (*ppArenaLink2)
        {
            Page* pNextPage = (*ppArenaLink2)->pNext;
            Page* pPage = *ppArenaLink2;
            if (pPage == pCurr)
            {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = ppArenaLink2;
                pCurr = 0;
            }
            else
                pCurrHeadPos = reinterpret_cast<char*>(pNextPage);
            if (abFreeMemory)
                this->Deallocate(pPage);
            else
            {
                pPage->pNext = pAvail;
                pAvail = pPage;
            }
            *ppArenaLink2 = pNextPage;
        }
        ppTail = &pHead;
        pCurr = 0;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        if (abFreeMemory)
        {
            while (pAvail)
            {
                Page* pNextPage = pAvail->pNext;
                this->Deallocate(pAvail);
                pAvail = pNextPage;
            }
        }
    }

    unsigned int QSize() const { return Size; }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: PDB 1.10.155 (struct CollectStructsFunctor: its members)
struct CollectStructsFunctor
{
    const BSFixedString& asParentObjectName;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arStructTypesA;
};

// ForEachImpl of the struct-type map, instantiated for the collecting callback (captures the parent name and the output arena)
void BSTScatterTableBase_ForEachImpl_lambda_c6b68e8a(const void* apStructTypeMap, const CollectStructsFunctor& aFunctor);


namespace BSScript
{
    namespace Internal
    {
        // src: PDB 1.10.155 (base, the lock and the struct-type map at their offsets, the size, 0xc080)
        class VirtualMachine : public IVirtualMachine
        {
        public:
            virtual bool GetChildStructTypes(const BSFixedString& asParentObjectName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arStructTypesA) const;

            uint8_t unknown000[0xb0];
            BSSpinLock kTypeInfoLock;
            uint8_t unknown0c8[0xd8];
            BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > > kStructTypeMap;
            uint8_t unknown01c8[0xbec8];
        };
    }
}

// src: PC_PDB_2019 0x142733220 (function name, parameters)
bool BSScript::Internal::VirtualMachine::GetChildStructTypes(const BSFixedString& asParentObjectName, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arStructTypesA) const
{
    arStructTypesA.Clear(true);
    BSAutoLock<BSSpinLock> lock(const_cast<BSSpinLock&>(kTypeInfoLock));
    CollectStructsFunctor functor = { asParentObjectName, arStructTypesA };
    BSTScatterTableBase_ForEachImpl_lambda_c6b68e8a(&kStructTypeMap, functor);
    return arStructTypesA.QSize() > 0;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetChildStructTypes
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142743ea0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSScript_Internal_VirtualMachine_PreSave {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x142743ea0 (function name, the local)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, virtual function and template argument
// names, the layouts, the sizes and the virtual slots of the stand-in types; untouched ranges are gaps named by their offset)

class BSFixedString;
struct BSTObjectArenaScrapAlloc;
template <class T0> class BSScrapArray;
template <class T0> class BSTEventSink;
template <class T0, class T1, int I2> class BSTObjectArena;
template <class T0> struct BSTScatterTableDefaultHashPolicy;
template <class T0, class T1> class BSTScrapHashMap;
template <class T0, template <class> class T1> class BSTSet;
template <class T0> class BSTThreadScrapFunction;
namespace BSJobs
{
    class JobList;
}
namespace BSStringPool
{
    class Entry;
}

namespace BSContainer
{
    // src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41e60; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace BSScript
{
    class Array;
    class BoundScript;
    class ErrorLogger;
    class ICachedErrorMessage;
    class IClientVM;
    class IComplexType;
    class IFunction;
    struct IHandleReaderWriter;
    struct ILoader;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class IProfilePolicy;
    class ISavePatcherInterface;
    class IStackCallbackFunctor;
    class IStackCallbackSaveInterface;
    class ITypeLinkedCallback;
    struct LogEvent;
    class IVMDebugInterface;
    struct IVMObjectBindInterface;
    class IVMSaveLoadInterface;
    class IVirtualMachine;
    class Object;
    class ObjectBindPolicy;
    class ObjectTypeInfo;
    class Stack;
    struct StatsEvent;
    class Struct;
    class StructTypeInfo;
    class TypeInfo;
    class Variable;

    // src: PDB 1.10.155 (class, virtual slot 2)
    class IClientVM
    {
    public:
        virtual ~IClientVM();
        virtual bool IsVMFrozen() const = 0;
        virtual void PreSave() = 0;
    };

    // src: PDB 1.10.155 (base, the size, 0x8)
    class TypeInfo
    {
    public:
        enum RawType;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (members, PreSave with its parameter)
    class Variable
    {
    public:
        void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const;

        BSScript::TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    // src: PDB 1.10.155 (members, PreSave with its parameters)
    class Object
    {
    public:
        void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const;
    };

    // src: PDB 1.10.155 (members, PreSave with its parameter)
    class Struct
    {
    public:
        void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const;
    };

    // src: PDB 1.10.155 (members, PreSave with its parameter)
    class Array
    {
    public:
        void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const;
    };

    // src: PDB 1.10.155 (members, PreSave with its parameters)
    class Stack
    {
    public:
        void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface, const BSScript::IVirtualMachine& akVM) const;
    };

    namespace Internal
    {
        class CodeTasklet;
        class IFuncCallQuery;
        class ReadableStringTable;
        class ReadableTypeTable;
        class VirtualMachine;
        class WritableStringTable;
        class WritableTypeTable;

        // src: PDB 1.10.155 (base, the destructor, virtual slot 1, PreSave with its parameter, the size, 0x10)
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            enum CallType;

            virtual ~IFuncCallQuery();
            virtual bool GetFunctionCallInfo(BSScript::Internal::IFuncCallQuery::CallType&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&, BSFixedString&, BSScript::Variable&, BSScrapArray<BSScript::Variable>&) const = 0;
            void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const;
        };

        // src: PDB 1.10.155 (struct, the enumeration and its enumerators, the members at their offsets, the size, 0x18, PreSave with its parameter)
        struct FunctionMessage
        {
            enum Type
            {
                MSG_INVALID = 0,
                MSG_CALL = 1,
                MSG_RETURN = 2,
                MSG_MAX = 3
            };

            void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const
            {
                if (pFuncQuery.GetPtr()) pFuncQuery->PreSave(akSaveLoadInterface);
            }

            BSScript::Internal::FunctionMessage::Type eType;
            BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
        };

        // src: PDB 1.10.155 (struct, members at their offsets, the size, 0x10, PreSave with its parameter)
        struct SuspendedStack
        {
            void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const
            {
                if (pFuncCallQuery.GetPtr()) pFuncCallQuery->PreSave(akSaveLoadInterface);
            }

            BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<BSScript::Internal::IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncCallQuery;
        };

        // src: PDB 1.10.155 (class template, the size, 0x8)
        template <class T, unsigned int FlagCount>
        class BSTPointerAndFlags
        {
        public:
            void* pPtrStorage;
        };

        // src: PDB 1.10.155 (base, the size, 0x8)
        class AttachedScript : public BSTPointerAndFlags<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, 1>
        {
        public:
            BSScript::Object* QPtr() const { return static_cast<BSScript::Object*>(pPtrStorage); }
            BSScript::Object* operator->() const { return QPtr(); }
        };
    }
}

// src: PDB 1.10.155 (struct template BSTSmallSharedArray: the members, QSize and QPtr)
template <class T>
class BSTSmallSharedArray
{
public:
    unsigned int QSize() const { return uiSize; }
    const T* QPtr() const { return uiSize > 1 ? pExternalStorage : &InternalStorage.kLocal; }
    T* QPtr() { return uiSize > 1 ? pExternalStorage : &InternalStorage.kLocal; }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        const T* pData = QPtr();
        for (unsigned int uiIndex = 0; uiIndex < uiSize && eResult == BSContainer::Continue; ++uiIndex)
            eResult = arFunctor(pData[uiIndex]);
        return eResult;
    }

    unsigned int uiSize;
    union
    {
        T* pExternalStorage;
        struct
        {
            T kLocal;
        } InternalStorage;
    };
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, the constructor, the destructor, operator!=, operator* and operator++)
template <class T> class BSTArrayConstIterator;
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the destructor, begin, end, QSize, operator[] and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    ~BSTArray() {}

    unsigned int QSize() const { return size; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(TFunctor& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayConstIterator<T> iter = begin();
        BSTArrayConstIterator<T>* pIt = &iter;
        BSTArrayConstIterator<T> iterEnd = end();
        for (; *pIt != iterEnd; ++(*pIt))
        {
            eResult = functor(**pIt);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, pNext, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator)
template <class TEntry>
class BSTScatterTableScrapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename TTraits::EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, QSizeImpl, ReserveImpl and the member template ForEachImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
protected:
    unsigned int QSizeImpl() const { return uiSize - uiFree; }
    void ReserveImpl(unsigned int auiSize);

    struct const_iterator
    {
        const typename TTraits::EntryType* pCurrent;
        const typename TTraits::EntryType* pEnd;
        const_iterator(const typename TTraits::EntryType* apCurr, const typename TTraits::EntryType* apEnd) : pCurrent(apCurr), pEnd(apEnd) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        __forceinline const_iterator& operator++()
        {
            do { ++pCurrent; } while (pCurrent < pEnd && pCurrent->pNext == 0);
            return *this;
        }
    };

    __forceinline const_iterator begin() const
    {
        const typename TTraits::EntryType* pCurrent = 0;
        const typename TTraits::EntryType* pEnd = 0;
        if (pTable)
        {
            pCurrent = pTable;
            pEnd = pTable + uiSize;
            for (bool b = true; b;)
            {
                if (pCurrent < pEnd && pCurrent->pNext == 0)
                    ++pCurrent;
                else
                    b = false;
            }
        }
        return const_iterator(pCurrent, pEnd);
    }

    __forceinline const_iterator end() const
    {
        const typename TTraits::EntryType* pEnd = pTable ? (pTable + uiSize) : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class TFunctor>
    __forceinline void ForEachImpl(TFunctor& aFunctor) const
    {
        const_iterator iter = begin();
        const_iterator iterEnd = end();
        while (iter != iterEnd)
        {
            if (aFunctor(iter.pCurrent->QKey(), iter.pCurrent->QValue()) != BSContainer::Continue)
                break;
            ++iter;
        }
    }

private:
    typename TTraits::EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScrapScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableScrapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, Reserve, QSize and the member template ForEach)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    void Reserve(unsigned int auiSize) { this->TableType::ReserveImpl(auiSize); }
    unsigned int QSize() const { return this->QSizeImpl(); }

    template <class TFunctor>
    __forceinline void ForEach(TFunctor& aFunctor) const { this->TableType::ForEachImpl(aFunctor); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: base)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTMessageQueue: the destructor, virtual slots 1 to 4, the size, 0x8)
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arObject) = 0;
    virtual bool TryPush(const T& arObject) = 0;
    virtual bool Pop(T& arObject) = 0;
    virtual bool TryPop(T& arObject) = 0;
};

// src: PDB 1.10.155 (class template BSTCommonMessageQueue: the base, the members at their offsets, the size, 0x10, TryLock and Unlock)
template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T>
{
public:
    virtual bool Push(const T& arObject);
    virtual bool TryPush(const T& arObject);
    virtual bool Pop(T& arObject);
    virtual bool TryPop(T& arObject);
    virtual bool DoTryPush(const T& arObject) = 0;
    virtual bool DoTryPop(T& arObject) = 0;

    bool TryLock() const { bool b = (_InterlockedCompareExchange(const_cast<long*>(reinterpret_cast<const long*>(&uiLock)), 1, 0) == 0); if (b) _mm_mfence(); return b; }
    void Unlock() const
    {
        _mm_mfence();
        _InterlockedCompareExchange(const_cast<long*>(reinterpret_cast<const long*>(&uiLock)), 0, 1);
    }

    unsigned int uiLock;
};

// src: PDB 1.10.155 (struct template BSTFreeListElem: the members at their offsets, the size, 0x20, Elem)
template <class T>
struct BSTFreeListElem
{
    const T& Elem() const { return *reinterpret_cast<const T*>(RawElem); }
    T& Elem() { return *reinterpret_cast<T*>(RawElem); }

    unsigned char RawElem[sizeof(T)];
    BSTFreeListElem* pNext;
};

template <class T> class BSTFreeList;

namespace BSTLocklessQueue
{
    template <class T, int QueueSize, int I> class PtrMultiProdCons;
    template <class T, int QueueSize, int I>
    class ObjMultiProdCons;
}

// src: PDB 1.10.155 (class template BSTCommonLLMessageQueue: the base, the members at their offsets, the size, 0x28, the member template ForEach)
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T>
{
public:
    template <class TFunctor>
    void ForEach(TFunctor& akFunctor) const
    {
        while (!this->TryLock())
        {
        }
        for (BSTFreeListElem<T>* pElem = pHead; pElem; pElem = pElem->pNext)
            akFunctor(pElem->Elem());
        this->Unlock();
    }

    virtual bool DoTryPush(const T& arObject);
    virtual bool DoTryPop(T& arObject);

    BSTFreeList<T>* pFreeList;          // 10
    BSTFreeListElem<T>* pHead;          // 18
    BSTFreeListElem<T>** ppTail;        // 20
};

// src: PDB 1.10.155 (class template BSTCommonStaticMessageQueue: the base, the members at their offsets, the size, 0x1d00, the member template ForEach)
template <class T, int QueueSize>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
public:
    template <class TFunctor>
    void ForEach(TFunctor& akFunctor) const;

    char QueueBuffer[7168];                                       // 0080
    BSTLocklessQueue::ObjMultiProdCons<T, QueueSize, 0>* pLLQueue;  // 1c80
};

// src: PDB 1.10.155 (class template BSTEventSource, members)
template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    uint8_t unknown051[0x7];
};

namespace BSScript
{
    // src: PDB 1.10.155 (class, the enumeration Severity and its enumerators, the size, 0xa0)
    class ErrorLogger
    {
    public:
        enum Severity
        {
            ERR_INFO = 0,
            ERR_WARNING = 1,
            ERR_ERROR = 2,
            ERR_FATAL = 3,
            ERR_COUNT = 4
        };
    };
}

namespace BSScript
{
    // src: PDB 1.10.155 (base, the destructor, virtual slots 1 to 61 (overload groups in descending slot order), the size, 0x10)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(BSScript::ILoader*) = 0;
        virtual void SetLinkedCallback(BSScript::ITypeLinkedCallback*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int, const char*) = 0;
        virtual bool GetScriptObjectType(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString&, unsigned int&) const = 0;
        virtual void GetScriptObjectsWithATypeID(BSScrapArray<BSFixedString>&) const = 0;
        virtual bool GetParentNativeType(const BSFixedString&, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool TypeIsValid(const BSFixedString&) = 0;
        virtual bool ReloadType(const char*) = 0;
        virtual void TasksToJobs(BSJobs::JobList&) = 0;
        virtual void CalculateFullReloadList(const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>&, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>&) const = 0;
        virtual bool GetScriptStructType(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool GetChildStructTypes(const BSFixedString&, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>&) const = 0;
        virtual bool CreateObject(const BSFixedString&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateObject(const BSFixedString&, const BSTScrapHashMap<BSFixedString, BSScript::Variable>&, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateStruct(const BSFixedString&, BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(BSScript::TypeInfo::RawType, const BSFixedString&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool CreateArray(const BSScript::TypeInfo&, unsigned int, BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool BindNativeMethod(BSScript::IFunction*) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, bool) = 0;
        virtual void SetCallableFromTasklets(const char*, const char*, const char*, bool) = 0;
        virtual void ForEachBoundObject(unsigned __int64, const BSTThreadScrapFunction<enum BSContainer::ForEachResult __cdecl (BSScript::Object*)>&) = 0;
        virtual bool FindBoundObject(unsigned __int64, const char*, bool, BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, bool) const = 0;
        virtual void MoveBoundObjects(unsigned __int64, unsigned __int64) = 0;
        virtual void ResetAllBoundObjects(unsigned __int64) = 0;
        virtual bool CastObject(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool SetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetPropertyValue(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const char*, const BSScript::Variable&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool GetVariableValue(unsigned __int64, const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool GetVariableValue(const BSFixedString&, unsigned int, BSScript::Variable&) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64, const BSFixedString&) const = 0;
        virtual bool AddEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveEventRelay(unsigned __int64, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void RemoveAllEventRelays(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual void SendEvent(unsigned __int64, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTThreadScrapFunction<bool __cdecl (BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchStaticCall(const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTThreadScrapFunction<bool __cdecl (BSScrapArray<BSScript::Variable>&)>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchMethodCall(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&, const BSFixedString&, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64, const BSFixedString&, const BSFixedString&, const BSTSmartPointer<BSScript::BoundScript, BSTSmartPointerIntrusiveRefCount>&, const BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>&) = 0;
        virtual bool IsWaitingOnLatent(unsigned int) const = 0;
        virtual void ReturnFromLatent(unsigned int, const BSScript::Variable&) = 0;
        virtual BSScript::ErrorLogger& GetErrorLogger() const = 0;
        virtual const BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() const = 0;
        virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
        virtual const BSScript::ObjectBindPolicy& GetObjectBindPolicy() const = 0;
        virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy() = 0;
        virtual BSScript::ISavePatcherInterface& GetSavePatcherInterface() = 0;
        virtual void RegisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void UnregisterForLogEvent(BSTEventSink<BSScript::LogEvent>*) = 0;
        virtual void RegisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void UnregisterForStatsEvent(BSTEventSink<BSScript::StatsEvent>*) = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, BSScript::ErrorLogger::Severity) const = 0;
        virtual void PostCachedErrorToLogger(const BSScript::ICachedErrorMessage&, unsigned int, BSScript::ErrorLogger::Severity) const = 0;
    };

    // src: PDB 1.10.155 (the other bases, their destructors and sizes)
    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
    };

    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (enum StringIndexSize; the enumerator is ours)
        enum StringIndexSize
        {
            kStringIndexSize16
        };

        // src: PDB 1.10.155 (class, members at their offsets, the size, 0x18, Clear and AddToStringTable with their parameters)
        class WritableStringTable
        {
        public:
            void AddToStringTable(const BSFixedString& aString);
            void Clear();

            std::unique_ptr<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> > spStringTable;
            std::unique_ptr<BSTScrapHashMap<BSFixedString, unsigned int> > spStrReferenceMap;
            const BSScript::Internal::StringIndexSize IndexSize;
        };

        // src: PDB 1.10.155 (class, members at their offsets, the size, 0x10, Clear, GetObjMap and GetStructMap)
        class WritableTypeTable
        {
        public:
            void Clear();
            void ReserveObjTypes(unsigned int auiReserveSize) { GetObjMap().Reserve(auiReserveSize); }
            void ReserveStructTypes(unsigned int auiReserveSize) { GetStructMap().Reserve(auiReserveSize); }

            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pObjTypeMap;
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >* pStructTypeMap;

        private:
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetObjMap();
            BSTScrapHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> >& GetStructMap();
        };

        // src: PDB 1.10.155 (struct, base, members at their offsets, the size, 0x18, the destructor)
        namespace VirtualMachineDetail
        {
        }
        class EventRelay;
    }
}

namespace BSScript { namespace Internal
{
    // src: PDB 1.10.155 (class, PreSave with its parameter; the size, 0x38)
    class EventRelay : public BSIntrusiveRefCounted
    {
    public:
        void PreSave(BSScript::IVMSaveLoadInterface& akSaveLoadInterface) const;
    };

}}

namespace BSScript { namespace Internal
{
    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
    namespace
    {
        // src: PDB 1.10.155 (class, members, the constructor with its parameters, the call operators and the count accessors)
        class PreSaveFunctor
        {
        public:
            PreSaveFunctor(BSScript::IVMSaveLoadInterface& arSaveLoadInterface, const BSScript::IVirtualMachine& aVM)
                : rSaveLoadInterface(arSaveLoadInterface), TheVM(aVM), uiObjectCount(0), uiStructCount(0), uiArrayCount(0)
            {
            }

            unsigned int QObjectCount() const { return uiObjectCount; }
            unsigned int QStructCount() const { return uiStructCount; }
            unsigned int QArrayCount() const { return uiArrayCount; }

            BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& akObj)
            {
                if (akObj.GetPtr()) akObj->PreSave(rSaveLoadInterface);
                return BSContainer::Continue;
            }

            BSContainer::ForEachResult operator()(const AttachedScript& akScript)
            {
                ++uiObjectCount;
                if (akScript.QPtr()) akScript->PreSave(rSaveLoadInterface);
                return BSContainer::Continue;
            }

            BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmallSharedArray<AttachedScript>& akList)
            {
                return akList.ForEach(*this);
            }

            BSContainer::ForEachResult operator()(unsigned int akStackID, const BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>& akStack)
            {
                if (akStack.GetPtr()) akStack->PreSave(rSaveLoadInterface, TheVM);
                return BSContainer::Continue;
            }

            BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>& akStruct)
            {
                ++uiStructCount;
                if (akStruct.GetPtr()) akStruct->PreSave(rSaveLoadInterface);
                return BSContainer::Continue;
            }

            BSContainer::ForEachResult operator()(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>& akArray)
            {
                ++uiArrayCount;
                if (akArray.GetPtr()) akArray->PreSave(rSaveLoadInterface);
                return BSContainer::Continue;
            }

            BSContainer::ForEachResult operator()(const FunctionMessage& akMessage)
            {
                akMessage.PreSave(rSaveLoadInterface);
                return BSContainer::Continue;
            }

            BSContainer::ForEachResult operator()(const SuspendedStack& akStack)
            {
                akStack.PreSave(rSaveLoadInterface);
                return BSContainer::Continue;
            }

            BSContainer::ForEachResult operator()(unsigned __int64 akHandle, const BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>& akRelay)
            {
                if (akRelay.GetPtr()) akRelay->PreSave(rSaveLoadInterface);
                return BSContainer::Continue;
            }

            BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
            const BSScript::IVirtualMachine& TheVM;
            unsigned int uiObjectCount;
            unsigned int uiStructCount;
            unsigned int uiArrayCount;
        };
    }


extern __declspec(noalias) void BSTScatterTableBase_ForEachImpl_BSScriptInternalVirtualMachine_3(const void* apTable, void* apFunctor);
void BSTCommonStaticMessageQueue_ForEach_BSScript_Internal_PreSaveFunctor(const BSTCommonStaticMessageQueue<SuspendedStack, 128>* apQueue, PreSaveFunctor* apFunctor)
{
    const SuspendedStack* pBase = reinterpret_cast<const SuspendedStack*>(apQueue->QueueBuffer);
    unsigned int uiHead = *reinterpret_cast<const unsigned int*>(apQueue->QueueBuffer);
    unsigned int uiTail = *reinterpret_cast<const unsigned int*>(apQueue->QueueBuffer + 4);
    for (unsigned int i = uiHead; i != uiTail; i = (i + 1) & 127)
    {
        if (pBase[i].pFuncCallQuery.GetPtr())
            pBase[i].pFuncCallQuery->PreSave(apFunctor->rSaveLoadInterface);
        if (pBase[i].pStack.GetPtr())
            pBase[i].pStack->PreSave(apFunctor->rSaveLoadInterface, apFunctor->TheVM);
        if (pBase[(i + 1) & 127].pFuncCallQuery.GetPtr())
            pBase[(i + 1) & 127].pFuncCallQuery->PreSave(apFunctor->rSaveLoadInterface);
        if (pBase[(i + 2) & 127].pFuncCallQuery.GetPtr())
            pBase[(i + 2) & 127].pFuncCallQuery->PreSave(apFunctor->rSaveLoadInterface);
        if (pBase[(i + 3) & 127].pFuncCallQuery.GetPtr())
            pBase[(i + 3) & 127].pFuncCallQuery->PreSave(apFunctor->rSaveLoadInterface);
        if (pBase[(i + 4) & 127].pFuncCallQuery.GetPtr())
            pBase[(i + 4) & 127].pFuncCallQuery->PreSave(apFunctor->rSaveLoadInterface);
    }
}

    // src: PC_PDB_2019 0x142743ea0; src: PDB 1.10.155 (class, bases, members at their offsets, the size, 0xc080, ForceFullGarbageCollection and PreSave)
    class VirtualMachine : public BSScript::IVirtualMachine, public BSScript::IVMObjectBindInterface, public BSScript::IVMSaveLoadInterface,
                           public BSScript::IVMDebugInterface, private BSTEventSource<BSScript::StatsEvent>
    {
    public:
        // src: PDB 1.10.155 (struct, members at their offsets, the size, 0x18)
        struct PendingLatentReturn
        {
            unsigned int StackID;
            BSScript::Variable ReturnValue;
        };

    private:
        void ForceFullGarbageCollection();
        void PreSave();

        BSScript::ErrorLogger& rkErrorLogger;   // 80
        uint8_t unknown088[0x18];
        BSScript::IClientVM& rkClientVM;        // a0
        uint8_t unknown0a8[0x18];
        BSSpinLock kTypeInfoLock;               // c0
        uint8_t unknown0c8[0xa0];
        BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kObjectTypeMap;   // 168
        BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kStructTypeMap;   // 198
        uint8_t unknown1c8[0x78];
        BSSpinLock kFuncQueueLock;              // 240
        uint8_t unknown248[0x8018];
        BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;   // 8260
        BSTArray<FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;   // 8288
        uint8_t unknown82a0[0x3a90];
        BSSpinLock kSuspendQueueLock;           // bd30
        BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;              // bd38
        BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToResumeOverflow;        // bd40
        BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;              // bd48
        BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToSuspendOverflow;       // bd50
        BSSpinLock kRunningStacksLock;          // bd58
        BSTHashMap<unsigned int, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kAllRunningStacks;   // bd60
        uint8_t unknownbd90[0x34];
        BSSpinLock kFrozenStacksLock;           // bdc4
        uint8_t unknownbdcc[0x4];
        BSTArray<std::unique_ptr<VirtualMachine::PendingLatentReturn>, BSTArrayHeapAllocator> PendingLatentReturns;   // bdd0
        uint8_t unknownbde8[0x10];
        BSSpinLock kAttachedScriptsLock;        // bdf8
        BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;   // be00
        uint8_t unknownbe30[0x10];
        BSTArray<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kDetachedScripts;   // be40
        BSSpinLock StructsLock;                 // be58
        uint8_t unknownbe60[0x8];
        BSTArray<BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> AllStructs;   // be68
        BSSpinLock kArraysLock;                 // be80
        uint8_t unknownbe88[0x8];
        BSTArray<BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kArrays;   // be90
        uint8_t unknownbea8[0x108];
        BSSpinLock kEventRelayLock;             // bfb0
        BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventRelays;   // bfb8
        uint8_t unknownbfe8[0x4];
        unsigned int uiSaveObjectCount;         // bfec
        unsigned int uiSaveStructCount;         // bff0
        unsigned int uiSaveArrayCount;          // bff4
        WritableStringTable kWritableStringTable;    // bff8
        uint8_t unknownc010[0x18];
        WritableTypeTable kWritableTypeTable;        // c028
        uint8_t unknownc038[0x48];
    };

    // src: PC_PDB_2019 0x142743ea0
    void VirtualMachine::PreSave()
    {
        uiSaveStructCount = 0;
        uiSaveArrayCount = 0;
        uiSaveObjectCount = 0;
        kWritableStringTable.Clear();
        kWritableTypeTable.Clear();
        ForceFullGarbageCollection();
        kWritableStringTable.AddToStringTable(BSShaderDataEmptyPath());

        {
            BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
            kWritableTypeTable.ReserveObjTypes(kObjectTypeMap.QSize());
            kWritableTypeTable.ReserveStructTypes(kStructTypeMap.QSize());
        }

        PreSaveFunctor kpresaveFunctor(*this, *this);

        {
            BSAutoLock<BSSpinLock> attachedScriptsLock(kAttachedScriptsLock);
            BSAutoLock<BSSpinLock> runningStacksLock(kRunningStacksLock);
            BSTScatterTableBase_ForEachImpl_BSScriptInternalVirtualMachine_3(reinterpret_cast<const char*>(&kAttachedScripts) + 8, &kpresaveFunctor);
            kDetachedScripts.ForEach(kpresaveFunctor);
            kAllRunningStacks.ForEach(kpresaveFunctor);
            uiSaveObjectCount = kpresaveFunctor.QObjectCount();
        }

        {
            BSAutoLock<BSSpinLock> lock(StructsLock);
            AllStructs.ForEach(kpresaveFunctor);
            uiSaveStructCount = kpresaveFunctor.QStructCount();
        }

        {
            BSAutoLock<BSSpinLock> lock(kArraysLock);
            kArrays.ForEach(kpresaveFunctor);
            uiSaveArrayCount = kpresaveFunctor.QArrayCount();
        }

        {
            BSAutoLock<BSSpinLock> lock(kFuncQueueLock);
            kFuncMsgQueue.ForEach(kpresaveFunctor);
            kOverflowFuncMsgArray.ForEach(kpresaveFunctor);
        }

        {
            BSAutoLock<BSSpinLock> lock(kSuspendQueueLock);
            BSTCommonStaticMessageQueue_ForEach_BSScript_Internal_PreSaveFunctor(pStacksToSuspend, &kpresaveFunctor);
            pStacksToSuspendOverflow->ForEach(kpresaveFunctor);
            BSTCommonStaticMessageQueue_ForEach_BSScript_Internal_PreSaveFunctor(pStacksToResume, &kpresaveFunctor);
            pStacksToResumeOverflow->ForEach(kpresaveFunctor);
        }

        {
            BSAutoLock<BSSpinLock> lock(kFrozenStacksLock);
            BSTArrayConstIterator<std::unique_ptr<VirtualMachine::PendingLatentReturn> > iter = PendingLatentReturns.begin();
            BSTArrayConstIterator<std::unique_ptr<VirtualMachine::PendingLatentReturn> >* pIt = &iter;
            BSTArrayConstIterator<std::unique_ptr<VirtualMachine::PendingLatentReturn> > iterEnd = PendingLatentReturns.end();
            for (; *pIt != iterEnd; ++(*pIt))
            {
                if (**pIt) (**pIt)->ReturnValue.PreSave(*this);
            }
        }

        {
            BSAutoLock<BSSpinLock> lock(kEventRelayLock);
            kEventRelays.ForEach(kpresaveFunctor);
        }

        rkClientVM.PreSave();
    }
}}
}   // namespace ns_BSScript_Internal_VirtualMachine_PreSave
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
