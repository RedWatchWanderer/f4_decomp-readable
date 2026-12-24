// Functions of bsscript/BSScriptInternalVirtualMachine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include <string.h>
#include <type_traits>
#include <functional>
#include <memory>
#include <stdlib.h>
#include <stddef.h>
#include <cstdint>
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include <cstring>

// @f4 0x1427316d0
namespace ns_BSScript_Internal_VirtualMachine_SetLoader {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Sub {
    virtual void vf0();
    virtual void vf8();
    virtual void vf10(void* arg);
};

struct Obj {
    uint8_t unk00[0xc0];
    BSSpinLock lock;
    Sub sub_c8;
};

void BSScript_Internal_VirtualMachine_SetLoader(Obj* self, void* arg) {
    LockGuard guard(&self->lock);
    self->sub_c8.vf10(arg);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SetLoader

// @f4 0x142732100
namespace ns_BSScript_Internal_VirtualMachine_RegisterObjectType {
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


// src: PC_PDB_2019 0x142732100 (function name, parameters and the locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and template argument names; layouts of the stand-in
// types; untouched ranges are gaps named by their offset)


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
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& arString);
    const char* QString() const;
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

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

    const BSTSmartPointer& operator=(T* apPtr);
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (pPtr != aRhs.pPtr)
        {
            RefCountPolicy<T>::Release(pPtr);
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    bool operator==(const BSTSmartPointer& aRhs) const { return pPtr == aRhs.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 0x141b107a0, 0x141b10830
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
inline unsigned int BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(const unsigned int& auiKey) const
{
    unsigned int uiCRC;
    BSCRC32::GenerateCRC(uiCRC, auiKey, 0);
    return uiCRC;
}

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

template <class TLookup, class TStored, template <class, class> class TKVStorage>
struct BSTScatterTableEntry : public TKVStorage<TLookup, TStored>
{
    const TLookup& QKey() const { return TKVStorage<TLookup, TStored>::Key; }
    const TStored& QValue() const { return TKVStorage<TLookup, TStored>::Value; }

    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

template <class TLookup, class TStored, template <class, class> class TKVStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class TFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, const StoredType& aValue,
               TFunctor& arPreviousValueHandler)
    {
        if (!apTable)
            return false;

        EntryType* pBucket = apTable + HashToIndex(auiHashValue);
        if (pBucket->pNext)
        {
            EntryType* pCur = pBucket;
            do
            {
                if (pCur->QKey() == aKey)
                {
                    pCur->Value = aValue;
                    return true;
                }
                pCur = pCur->pNext;
            } while (pCur && pCur != pTerminator);

            if (uiFree == 0)
                return false;

            unsigned int uiIdx = uiLastFree;
            while (apTable[uiIdx].pNext)
            {
                if (uiIdx == 0)
                    uiIdx = uiSize;
                --uiIdx;
            }
            uiLastFree = uiIdx;
            EntryType* pFree = apTable + uiIdx;

            unsigned int uiBucketHash = Hash(pBucket->QKey());
            EntryType* pOwner = apTable + HashToIndex(uiBucketHash);
            if (pOwner == pBucket)
            {
                new (&pFree->Key) LookupType(aKey);
                new (&pFree->Value) StoredType(aValue);
                pFree->pNext = pBucket->pNext;
                pBucket->pNext = pFree;
            }
            else
            {
                while (pOwner->pNext != pBucket)
                    pOwner = pOwner->pNext;
                new (&pFree->Key) LookupType(pBucket->Key);
                new (&pFree->Value) StoredType(pBucket->Value);
                pFree->pNext = pBucket->pNext;
                pOwner->pNext = pFree;
                pBucket->Key = aKey;
                pBucket->Value = aValue;
                pBucket->pNext = pTerminator;
            }
        }
        else
        {
            new (&pBucket->Key) LookupType(aKey);
            new (&pBucket->Value) StoredType(aValue);
            pBucket->pNext = pTerminator;
        }
        --uiFree;
        (void)arPreviousValueHandler;
        return true;
    }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    template <class TValue>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, TValue& aValue) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = apTable + HashToIndex(auiHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->QKey() == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        bool bFound = (pFound != 0);
        if (bFound) aValue = pFound->QValue();
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, Rehash and the GetAt / SetAt wrappers)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
    void Rehash();

public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAtImpl(const LookupType& arKey, StoredType& arOut) const
    {
        return KernelType::GetAt(pTable, Hash(arKey), arKey, arOut);
    }

    __forceinline bool SetAtImpl(const LookupType& arKey, const StoredType& arValue)
    {
        unsigned int uiHash = Hash(arKey);
        typename KernelType::NoOpPreviousValueFunctor functor;
        while (!KernelType::SetAt(pTable, uiHash, arKey, arValue, functor))
            Rehash();
        return true;
    }

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage, THashPolicy<TLookup>,
                                      TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage> >, uiMinSize> >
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

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        return GetAtImpl(arKey, arOut);
    }

    __forceinline bool SetAt(const KeyType& arKey, const ValueType& arValue)
    {
        return SetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

class BSStorage;

namespace BSScript
{
    class ILoader;

    // src: PDB 1.10.155 (base, virtual slots 0 to 7)
    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void SetLoader(ILoader*) = 0;
        virtual void SetLinkedCallback(void*) = 0;
        virtual void Update(float) = 0;
        virtual void UpdateTasklets(float) = 0;
        virtual void SetOverstressed(bool) = 0;
        virtual bool IsCompletelyFrozen() const = 0;
        virtual bool RegisterObjectType(unsigned int auiTypeID, const char* asObjectTypeName) = 0;
    };

    // src: PDB 1.10.155 (struct, the virtual destructor)
    struct IVMObjectBindInterface
    {
        virtual ~IVMObjectBindInterface();
    };

    // src: PDB 1.10.155 (class, the virtual destructor)
    class IVMSaveLoadInterface
    {
    public:
        virtual ~IVMSaveLoadInterface();
    };

    // src: PDB 1.10.155 (class, the virtual destructor)
    class IVMDebugInterface
    {
    public:
        virtual ~IVMDebugInterface();
    };

    namespace Internal
    {
        // src: PDB 1.10.155 (bases, members at their offsets; the size, 0xc080)
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface,
                               public IVMDebugInterface
        {
        public:
            virtual bool RegisterObjectType(unsigned int auiTypeID, const char* asObjectTypeName);

        private:
            uint8_t unknown028[0xc0 - 0x28];

        public:
            BSSpinLock kTypeInfoLock;
        private:
            uint8_t unknown0c8[0x1c8 - 0xc8];
        public:
            BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString> > kTypeIDToObjectType;
            BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int> > kObjectTypeToTypeID;
        };
    }
}

// src: PC_PDB_2019 0x142732100
bool BSScript::Internal::VirtualMachine::RegisterObjectType(unsigned int auiTypeID, const char* asObjectTypeName)
{
    bool bAlreadyRegistered = false;
    AutoMemContext memContext(MC_VM_SYSTEM, true, "", 0);
    BSFixedString stypeName(asObjectTypeName);
    BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
    unsigned int uiExistingID;
    if (kObjectTypeToTypeID.GetAt(stypeName, uiExistingID))
    {
        bAlreadyRegistered = true;
    }
    else if (kTypeIDToObjectType.GetAt(auiTypeID, stypeName))
    {
        bAlreadyRegistered = true;
    }
    else
    {
        BSFixedString ciobjType(asObjectTypeName);
        kObjectTypeToTypeID.SetAt(ciobjType, auiTypeID);
        kTypeIDToObjectType.SetAt(auiTypeID, ciobjType);
    }
    return !bAlreadyRegistered;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_RegisterObjectType

// @f4 0x1427324d0
namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectType_BSScriptInternalVirtualMachine_2 {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t a_context) : saved(etMemContextS_2) { etMemContextS_2 = a_context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager> class BSTSmartPointer { public: T* ptr; };

namespace BSScript {
class ObjectTypeInfo;
namespace Internal {
class VirtualMachine {
public:
    virtual bool GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType);

private:
    bool GetObjectTypeImpl(const BSFixedString& a_name, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& a_type);

public:
    uint8_t unk08[0xb8];
    BSSpinLock typeInfoLock;   // +0xc0
};
}
}

// src: PC_PDB_2019 0x1427324d0
// Looks the script type up under the type lock, with the memory context set to 0x12.
bool BSScript::Internal::VirtualMachine::GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType)
{
    MemoryContextScope context(0x12);
    BSAutoLock<BSSpinLock> guard(typeInfoLock);
    return GetObjectTypeImpl(asName, arObjType);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectType_BSScriptInternalVirtualMachine_2

// @f4 0x142732580
namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectTypeNoLoad_BSScriptInternalVirtualMachine {
// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSStringPool { class Entry; }

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d70, 0x141b41e60, 0x141b41ed0; src: PDB 1.10.155 (its member)
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arString);
    BSStringPool::Entry* pData;
};

bool operator==(const BSFixedString& aLhs, const BSFixedString& aRhs) { return aLhs.pData == aRhs.pData; }

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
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
    BSTSmartPointer(T* apObject) : pPtr(apObject) { RefCountPolicy<T>::Acquire(apObject); }
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    const BSTSmartPointer& operator=(T* apRhs)
    {
        if (apRhs != pPtr)
        {
            T* pOldPtr = pPtr;
            RefCountPolicy<T>::Acquire(apRhs);
            pPtr = apRhs;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOldPtr = pPtr;
            pPtr = RefCountPolicy<T>::Acquire(aRhs.pPtr);
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }
    T* pPtr;
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830, 0x141b107a0
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash and its size)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const;
};

// src: PDB 1.10.155 (the specialization for BSFixedString: Hash)
template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int Hash(const BSFixedString& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aKey), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (the specialization for unsigned int: Hash)
template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int Hash(const unsigned int& aKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, aKey, 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (struct templates: the entry and its storage, the heap allocator, the traits)
template <class TLookup, class TStored>
struct BSTScatterTableDefaultKVStorage
{
    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the key, the value and the link)
template <class TLookup, class TStored, class TKVStorage>
struct BSTScatterTableEntry
{
    TLookup Key;
    TStored Value;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, class TKVStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TKVStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members, HashToIndex and GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;
    typedef typename TTraits::LookupType LookupType;

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return apTable + HashToIndex(auiHashValue);
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const LookupType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    template <class TStoredType>
    bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const LookupType& aKey, TStoredType& aValue) const
    {
        const EntryType* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = (pEntry != 0);
        if (bFound)
            aValue = pEntry->Value;
        return bFound;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::LookupType LookupType;
    typedef typename TTraits::StoredType StoredType;
    typedef typename TTraits::EntryType EntryType;

    bool GetAt(const LookupType& aKey, StoredType& aValue) const
    {
        return GetAtImpl(aKey, aValue);
    }

protected:
    bool GetAtImpl(const LookupType& aKey, StoredType& aValue) const
    {
        unsigned int auiHash = this->Hash(aKey);
        return KernelType::GetAt(pTable, auiHash, aKey, aValue);
    }

public:

    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable over its traits)
template <class TLookup, class TStored, template <class, class> class TKVStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TKVStorage<TLookup, TStored>, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage<TLookup, TStored> > >, uiMinSize> >
{
public:
    typedef typename BSTScatterTableTraits<TLookup, TStored, TKVStorage<TLookup, TStored>, THashPolicy<TLookup>, TAllocator<BSTScatterTableEntry<TLookup, TStored, TKVStorage<TLookup, TStored> > >, uiMinSize>::EntryType EntryType;
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: the base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8> {};

// src: PDB 1.10.155 (class template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::TableType TableType;

    bool GetAt(const KeyType& arKey, ValueType& arOut) const
    {
        return TTraits::TableType::GetAt(arKey, arOut);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap over its base)
template <class TLookup, class TStored, class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable> >
{
};

namespace BSScript
{
    class IComplexType;
    class ObjectTypeInfo;
    class StructTypeInfo;

    namespace Internal
    {
        class VirtualMachine;
    }

    // src: PDB 1.10.155 (class tree: IComplexType from BSIntrusiveRefCounted; GetRawType)
    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    // src: PDB 1.10.155 (class; the size, 0x58; members and QLinked/QValid used)
    class ObjectTypeInfo : public IComplexType
    {
    public:
        bool QLinked() const { return eLinkedValid == 3; }
        bool QValid() const { return eLinkedValid == 2 || eLinkedValid == 3; }

        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParentTypeInfo;
        BSFixedString sDocString;
        uint8_t unknown028[0x18];
        unsigned int eLinkedValid : 2;
        unsigned int bConst : 1;
        unsigned int uiUserFlagCount : 5;
        unsigned int uiVariableCount : 10;
        unsigned int uiVariableUserFlagCount : 6;
        unsigned int uiInitialValueCount : 10;
        unsigned int uiPropertyCount : 10;
        unsigned int uiStaticFunctionCount : 9;
        unsigned int uiEmptyStateMemberFunctionCount : 11;
        unsigned int uiNamedStateCount : 7;
        unsigned int uiInitialState : 7;
        void* pData;
    };

    // src: PDB 1.10.155 (class; the base)
    class StructTypeInfo : public IComplexType
    {
    };
}

namespace BSScript
{
    // src: PDB 1.10.155 (struct; only the type of the virtual machine's reference member, never called here)
    struct IObjectHandlePolicy;

    namespace Internal
    {
        // src: PC_PDB_2019 0x142732580 (function name, parameters and the local)
        // src: PDB 1.10.155 (bases, members at their offsets, the virtual functions this function calls in the PDB's order)
        class VirtualMachine
        {
        public:
            virtual ~VirtualMachine();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual bool GetScriptObjectTypeNoLoad(unsigned int auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const;

            uint8_t unknown008_[0x88];
            BSScript::IObjectHandlePolicy& rkHandlePolicy;
            uint8_t unknown098_[0x28];
            mutable BSSpinLock kTypeInfoLock;
            uint8_t unknown0c8_[0xa0];
            BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > > kObjectTypeMap;
            BSTHashMap<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > > kStructTypeMap;
            BSTHashMap<unsigned int, BSFixedString, BSTDefaultScatterTable<unsigned int, BSFixedString> > kTypeIDToObjectType;
            BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable<BSFixedString, unsigned int> > kObjectTypeToTypeID;
        };

        // src: PC_PDB_2019 0x142732580
        bool VirtualMachine::GetScriptObjectTypeNoLoad(unsigned int auiTypeID, BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const
        {
            arObjType = 0;
            BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
            BSFixedString stypeName;
            if (kTypeIDToObjectType.GetAt(auiTypeID, stypeName))
            {
                if (!kObjectTypeMap.GetAt(stypeName, arObjType) || !arObjType.GetPtr() || !arObjType->QValid() || !arObjType->QLinked())
                    arObjType = 0;
            }
            return arObjType.GetPtr() != 0;
        }
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectTypeNoLoad_BSScriptInternalVirtualMachine

// @f4 0x142732790
namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectTypeNoLoad_BSScriptInternalVirtualMachine_2 {
// BSScript::Internal::VirtualMachine::GetScriptObjectTypeNoLoad (0x142732790): the script object type of a name, but
// only when it is already loaded and linked.

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        enum LinkValidState
        {
            kNotLinked = 0,
            kCurrentlyLinking = 1,
            kLinkedInvalid = 2,
            kLinkedValid = 3
        };

        virtual ~ObjectTypeInfo();

        LinkValidState GetLinkValidState() const { return (LinkValidState)uiLinkValidState; }
        bool IsLinked() const { return GetLinkValidState() == kLinkedInvalid || GetLinkValidState() == kLinkedValid; }

        volatile long uiRefCount;           // 08
        char cPad0c[0x34];
        unsigned int uiLinkValidState : 2;  // 40
    };

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            virtual bool GetScriptObjectTypeNoLoad(const BSFixedString& asObjectTypeName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const;

            char cPad008[0xb8];
            mutable BSSpinLock kTypeInfoLock;                                                           // c0
            char cPad0c8[0xa0];
            BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> > kObjectTypeMap;   // 168
        };
    }
}

// src: PC_PDB_2019 0x142732790
bool BSScript::Internal::VirtualMachine::GetScriptObjectTypeNoLoad(const BSFixedString& asObjectTypeName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arObjType) const
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    if (!kObjectTypeMap.GetAt(asObjectTypeName, arObjType) || !arObjType.pPtr || !arObjType.pPtr->IsLinked() || arObjType.pPtr->GetLinkValidState() != ObjectTypeInfo::kLinkedValid)
        arObjType.Reset();
    return arObjType.pPtr != 0;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetScriptObjectTypeNoLoad_BSScriptInternalVirtualMachine_2

// @f4 0x142732cf0
namespace ns_BSScript_Internal_VirtualMachine_ReloadType {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry)
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }

    void* pData;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pOld = pPtr;
        if (pOld != arRhs.pPtr)
        {
            pPtr = arRhs.pPtr;
            if (pPtr)
                _InterlockedIncrement(&pPtr->uiRefCount);
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks)
struct BSTScatterTableDefaultKVStorage
{
};
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void* pPad00;       // 0x00
    Entry* pEntries;    // 0x08
};
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    // The value stored under the key, if any (kept copy 0x142752690).
    // The entry holding the key, or null (src: reasoned name; GetAt and QContainsKey (e.g. 0x1427aa6a0) share this loop).
    // Q14: a one-exit helper of its own; written inline in GetAt, VS2012 proves the found entry non-null and drops the
    // null test the game keeps on the found path.
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    template <class V>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, V& aValue) const
    {
        const Entry* pFound = FindEntry(apTable, auiHashValue, aKey);
        const bool bFound = pFound != 0;
        if (bFound)
            aValue = pFound->value;
        return bFound;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
};

// src: PC_PDB_2019 (BSTHashMapBase<Traits>: 8 bytes, then the scatter table)
template <class Traits>
class BSTHashMapBase
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef BSTScatterTable<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Table;

    bool GetAt(const Key& aKey, Value& aValue) const
    {
        const unsigned int uiHash = kTable(aKey);
        return kTable.GetAt(kTable.pEntries, uiHash, aKey, aValue);
    }

    void* pPad00;
    Table kTable;   // 0x08
};

// src: PC_PDB_2019 (BSTHashMap<K, V, Table>)
template <class Key, class Value, template <class, class> class Table>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::ObjectTypeInfo: reference counted, its link state in the low bits at 0x40)
class ObjectTypeInfo
{
public:
    enum LinkValidState   // src: reasoned names (the two low bits at 0x40; 3 = linked and valid)
    {
        kNotLinked = 0,
        kCurrentlyLinking = 1,
        kLinkedInvalid = 2,
        kLinkedValid = 3,
    };

    virtual ~ObjectTypeInfo();

    LinkValidState GetLinkValidState() const { return static_cast<LinkValidState>(cLinkFlags & 3); }

    long uiRefCount;        // 0x08
    char cPad0C[0x34];
    unsigned char cLinkFlags;   // 0x40
};

// src: PC_PDB_2019 (BSScript::LinkerProcessor, 160 bytes: VirtualMachine::kLinker)
class LinkerProcessor
{
public:
    virtual ~LinkerProcessor();
    virtual void unresolved_vfunc_01();
    virtual void unresolved_vfunc_02();
    virtual bool Process(const BSFixedString& asClassName);   // slot 3 (+0x18), src: reasoned name

    char cPad08[0x20];
    bool bReloading;        // 0x28, src: reasoned name
    char cPad29[0x77];
};

namespace Internal
{
// src: PC_PDB_2019 (BSScript::Internal::VirtualMachine)
class VirtualMachine
{
public:
    virtual bool ReloadType(char const* asObjectTypeName);

    char cPad08[0xb8];
    BSSpinLock kTypeInfoLock;   // 0xc0
    LinkerProcessor kLinker;    // 0xc8
    BSTHashMap<BSFixedString, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kObjectTypeMap;   // 0x168
};
}
}

// src: PC_PDB_2019 0x142732cf0
bool BSScript::Internal::VirtualMachine::ReloadType(char const* asObjectTypeName)
{
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    kLinker.bReloading = true;
    BSFixedString asName(asObjectTypeName);
    bool bResult;   // Q14: set on both paths (an initial false is hoisted above the linker call; the game clears it only when linking fails)
    if (kLinker.Process(asName))
    {
        MemoryContextScope kContext(0x12);
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
        kObjectTypeMap.GetAt(BSFixedString(asObjectTypeName), spType);
        bResult = spType->GetLinkValidState() == ObjectTypeInfo::kLinkedValid;
    }
    else
    {
        bResult = false;
    }
    kLinker.bReloading = false;
    return bResult;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_ReloadType

// @f4 0x142732ea0
namespace ns_BSScript_Internal_VirtualMachine_CalculateFullReloadList {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class ScrapHeap;

struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase();   // fetches the thread's scrap heap

    ScrapHeap* pHeap;   // name is a guess
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
    void* Allocate(unsigned int auiSize) const;
};

template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy : public A
{
public:
    struct Node
    {
        E Entries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(6), pRoot(0), pAvailNodes(0)
    {
        Node* pNode = static_cast<Node*>(this->Allocate(N));
        pNode->uiUsedEntries = 0;
        pNode->pNodes[0] = 0;
        pRoot = pNode;
    }
    ~BSTBTreePolicy();

    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T Key;
    };

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;   // name is a guess
};

template <class T> struct BSTScatterTableDefaultHashPolicy {};

// Scatter table header shared by the set and the map below.  Field names follow other pdb packs.
template <class E>
class BSTScatterTableBase
{
public:
    unsigned int uiUnknown00;   // meaning unknown (empty bases)
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    E* pTerminator;
    uint64_t uiUnknown18;       // allocator, not used here
    E* pTable;
};

template <class K, template <class> class HashPolicy>
class BSTSet
{
public:
    struct Entry
    {
        K Key;
        Entry* pNext;
    };

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const BSTScatterTableBase<Entry>& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    const Entry* end() const { return kTable.pTable ? kTable.pTable + kTable.uiSize : 0; }

    uint64_t uiUnknown00;   // meaning unknown (empty bases)
    BSTScatterTableBase<Entry> kTable;
};

template <class T, class A, int N>
class BSTObjectArena;

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine;
    }
}

// Scatter table end-of-chain marker shared by all tables.
extern unsigned int BSTScatterTableKernel_deadbeef_423;

void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_4(void* apEntry, void* apValue);   // no-op value callback
void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_4(void* apTable, void (*apCallback)(void*, void*), bool abFreeMemory);

template <class K, class V> struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    struct Entry
    {
        K Key;
        V Value;
        Entry* pNext;
    };

    BSTHashMap()
    {
        kTable.uiSize = 0;
        kTable.uiFree = 0;
        kTable.uiLastFree = 0;
        kTable.pTerminator = reinterpret_cast<Entry*>(&BSTScatterTableKernel_deadbeef_423);
        kTable.pTable = 0;
    }
    ~BSTHashMap() { BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_4(&kTable, BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_4, true); }

    uint64_t uiUnknown00;   // meaning unknown (empty bases)
    BSTScatterTableBase<Entry> kTable;
};

// Name is a guess: collects every script that has to reload with the given set.
struct ReloadListBuildFunctor
{
    ReloadListBuildFunctor(const BSScript::Internal::VirtualMachine& arVM,
        const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& arScriptSet,
        BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arScriptList)
        : pVM(&arVM), rScriptSet(arScriptSet), rScriptList(arScriptList)
    {
    }

    const BSScript::Internal::VirtualMachine* pVM;
    const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& rScriptSet;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& rScriptList;
    BSTScrapSet<BSFixedString> kVisited;   // name is a guess
    // Filled from the machine's object types; the value type is not known here.
    BSTHashMap<BSFixedString, void*, BSTDefaultScatterTable> kTypeMap;   // name is a guess
};

void BSScript_Internal_BuildReloadListFunctor_BuildChildReferenceMap(ReloadListBuildFunctor* apFunctor);
void BSScript_Internal_BuildReloadListFunctor_ProcessType(ReloadListBuildFunctor* apFunctor, const BSFixedString* apScript);

namespace BSScript
{
    class ErrorLogger;
    struct IMemoryPagePolicy;
    struct IObjectHandlePolicy;
    class ObjectBindPolicy;
    struct IClientVM;
    struct IStackCallbackSaveInterface;
    struct IProfilePolicy;
    struct ISavePatcherInterface;

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        unsigned int uiRefCount;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine
        {
        public:
            virtual void CalculateFullReloadList(
                const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptSet,
                BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arkScriptList) const;

            uint64_t uiUnknown10;   // other bases: not used here
            uint64_t uiUnknown18;
            uint64_t uiUnknown20;
            uint64_t uiUnknown28;
            uint64_t uiUnknown30;
            uint64_t uiUnknown38;
            uint64_t uiUnknown40;
            uint64_t uiUnknown48;
            uint64_t uiUnknown50;
            uint64_t uiUnknown58;
            uint64_t uiUnknown60;
            uint64_t uiUnknown68;
            uint64_t uiUnknown70;
            uint64_t uiUnknown78;
            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
            ObjectBindPolicy& rkObjectBindPolicy;
            IClientVM& rkClientVM;
            IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
            IProfilePolicy* pProfilePolicy;
            ISavePatcherInterface& rkSavePatcherInterface;
            mutable BSSpinLock kTypeInfoLock;
        };
    }
}

// src: PC_PDB_2019 0x142732ea0
void BSScript::Internal::VirtualMachine::CalculateFullReloadList(
    const BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy>& akScriptSet,
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arkScriptList) const
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    ReloadListBuildFunctor kbuildFunctor(*this, akScriptSet, arkScriptList);
    BSScript_Internal_BuildReloadListFunctor_BuildChildReferenceMap(&kbuildFunctor);
    typedef BSTSet<BSFixedString, BSTScatterTableDefaultHashPolicy> ScriptSet;
    ScriptSet::Iterator it(akScriptSet.kTable);
    for (const ScriptSet::Entry* pEnd = akScriptSet.end(); it.current != pEnd; ++it)
        BSScript_Internal_BuildReloadListFunctor_ProcessType(&kbuildFunctor, &it.current->Key);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CalculateFullReloadList

// @f4 0x142733100
namespace ns_BSScript_Internal_VirtualMachine_GetScriptStructTypeNoLoad {
// BSScript::Internal::VirtualMachine::GetScriptStructTypeNoLoad (0x142733100): the struct type of a name, but only
// when it is already loaded and linked.

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    class StructTypeInfo
    {
    public:
        enum LinkValidState
        {
            kNotLinked = 0,
            kCurrentlyLinking = 1,
            kLinkedInvalid = 2,
            kLinkedValid = 3
        };

        virtual ~StructTypeInfo();

        bool IsLinked() const { return eLinkedValid == kLinkedInvalid || eLinkedValid == kLinkedValid; }

        volatile long uiRefCount;           // 08
        char cPad0c[0x5c];
        LinkValidState eLinkedValid;        // 68
    };

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            virtual bool GetScriptStructTypeNoLoad(const BSFixedString& asStructTypeName, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arStructType) const;

            char cPad008[0xb8];
            mutable BSSpinLock kTypeInfoLock;                                                           // c0
            char cPad0c8[0xd0];
            BSTHashMap<BSFixedString, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> > kStructTypeMap;   // 198
        };
    }
}

// src: PC_PDB_2019 0x142733100
bool BSScript::Internal::VirtualMachine::GetScriptStructTypeNoLoad(const BSFixedString& asStructTypeName, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arStructType) const
{
    MemoryContextScope kContext(0x12);
    BSAutoLock<BSSpinLock> kLock(kTypeInfoLock);
    if (!kStructTypeMap.GetAt(asStructTypeName, arStructType) || !arStructType.pPtr || !arStructType.pPtr->IsLinked() || arStructType.pPtr->eLinkedValid != StructTypeInfo::kLinkedValid)
        arStructType.Reset();
    return arStructType.pPtr != 0;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetScriptStructTypeNoLoad

// @f4 0x1427334b0
namespace ns_BSScript_Internal_VirtualMachine_CreateStruct {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  explicit MemoryContext(unsigned aId) : saved(etMemContextS_2) { etMemContextS_2 = aId; }
  ~MemoryContext() { etMemContextS_2 = saved; }
};

class BSFixedString;
extern unsigned BSTArray_Add_BSScriptInternalVirtualMachine_3(void *aSelf, const void *aValue);

template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer;

namespace BSScript {
class StructTypeInfo {
public:
  virtual ~StructTypeInfo();
  volatile long refCount;
  char pad[0x24];
  unsigned numVars;
};
class Struct;
namespace Internal {
class VirtualMachine;
}
} // namespace BSScript

template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  void Reset() {
    T *p = pObject;
    if (p) {
      pObject = 0;
      if (_InterlockedDecrement(&p->refCount) == 0)
        delete p;
    }
  }
  const BSTSmartPointer &operator=(T *apObject);
  T *pObject;
};

namespace BSScript {
typedef BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> StructTypeInfoPointer;
typedef BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> StructPointer;

class Struct {
public:
  volatile long refCount;
  BSSpinLock StructLock;
  char pad[4];
  StructTypeInfoPointer pType;
  bool bConstructed;
  bool bValid;

  ~Struct();
  static void *operator new(size_t, const StructTypeInfoPointer &aType) {
    unsigned uiVars = aType.pObject->numVars;
    return MemoryManager::Instance().Allocate((static_cast<unsigned __int64>(uiVars) + 2) << 4, 0, false);
  }
  static void operator delete(void *apMem, const StructTypeInfoPointer &) { MemoryManager::Instance().Deallocate(apMem, false); }
  static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

private:
  friend class Internal::VirtualMachine;
  Struct(const StructTypeInfoPointer &aType);
  void Construct();
};

namespace Internal {
class VirtualMachine {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual bool GetScriptStructType(const BSFixedString &asName, StructTypeInfoPointer &arType);
  virtual bool CreateStruct(const BSFixedString &asStructTypeName, StructPointer &arNewStruct);

  char pad0[0xbe58 - 8];
  BSSpinLock StructsLock;
  char pad1[8];
  char AllStructs[0x18];
};

// src: PC_PDB_2019 0x1427334b0
bool VirtualMachine::CreateStruct(const BSFixedString &asStructTypeName, StructPointer &arNewStruct) {
  MemoryContext context(0x14);
  arNewStruct.Reset();
  StructTypeInfoPointer pstructType;
  bool bSuccess = GetScriptStructType(asStructTypeName, pstructType);
  if (bSuccess) {
    arNewStruct = new (pstructType) Struct(pstructType);
    if (arNewStruct.pObject) {
      arNewStruct.pObject->Construct();
      BSAutoLock<BSSpinLock> lock(StructsLock);
      BSTArray_Add_BSScriptInternalVirtualMachine_3(&AllStructs, &arNewStruct);
    } else {
      bSuccess = false;
    }
  }
  return bSuccess;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateStruct

// @f4 0x142733670
namespace ns_BSScript_Internal_VirtualMachine_CreateArray_BSScriptInternalVirtualMachine {
namespace BSStringPool { class Entry; }

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(&apPtr->iRefCount);
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(&apPtr->iRefCount) == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pold = pPtr;
        if (pold)
            RefManager::Release(pold);
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript {

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    volatile long iRefCount;
};

class StructTypeInfo
{
public:
    virtual ~StructTypeInfo();

    volatile long iRefCount;
};

class Array;

class TypeInfo
{
public:
    // Value names are guesses; the numbers come from the code.
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kStruct = 7
    };

    TypeInfo(RawType aeType) : uiRawType(0) { eRawType = aeType; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& arObjectType, bool abArray);
    TypeInfo(const BSTSmartPointer<StructTypeInfo>& arStructType, bool abArray);

    union
    {
        RawType eRawType;
        uint64_t uiRawType;
    };
};

class IVirtualMachine
{
public:
    // Placeholder slots: this function uses only the two type lookups.
    virtual ~IVirtualMachine();
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo>& arType);
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    // Name inferred: the slot before GetScriptStructTypeNoLoad, like the GetScriptObjectType pair.
    virtual bool GetScriptStructType(const BSFixedString& asTypeName, BSTSmartPointer<StructTypeInfo>& arType);
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual bool CreateArray(TypeInfo::RawType aeElementType, const BSFixedString& asElementObjectTypeName,
                             unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray);
};

namespace Internal {

class VirtualMachine : public IVirtualMachine
{
public:
    virtual bool CreateArray(TypeInfo::RawType aeElementType, const BSFixedString& asElementObjectTypeName,
                             unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray);

private:
    bool CreateArrayImpl(const TypeInfo& akType, unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray);

    // The bases and the members before kArraysLock (pdb offset 0xbe80) are not modelled here.
    char aUnknown08[0xbe80 - 8];
    BSSpinLock kArraysLock;
};

// src: PC_PDB_2019 0x142733670
bool VirtualMachine::CreateArray(TypeInfo::RawType aeElementType, const BSFixedString& asElementObjectTypeName,
                                 unsigned int auiElementCount, BSTSmartPointer<Array>& arNewArray)
{
    TypeInfo newType(aeElementType);
    bool bResult = true;
    if (aeElementType == TypeInfo::kObject)
    {
        BSTSmartPointer<ObjectTypeInfo> pobjType;
        bResult = GetScriptObjectType(asElementObjectTypeName, pobjType) && pobjType;
        if (bResult)
            newType = TypeInfo(pobjType, false);
    }
    else if (aeElementType == TypeInfo::kStruct)
    {
        BSTSmartPointer<StructTypeInfo> pstructType;
        bResult = GetScriptStructType(asElementObjectTypeName, pstructType) && pstructType;
        if (bResult)
            newType = TypeInfo(pstructType, false);
    }
    if (bResult)
    {
        BSAutoLock<BSSpinLock> kLock(kArraysLock);
        bResult = CreateArrayImpl(newType, auiElementCount, arNewArray);
    }
    return bResult;
}

}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateArray_BSScriptInternalVirtualMachine

// @f4 0x142733b30
namespace ns_BSScript_Internal_VirtualMachine_SetCallableFromTasklets_char_char_char_bool {
// src: PC_PDB_2019
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
    bool operator!=(const BSFixedString& other) const { return !(*this == other); }

    const void* entry; // src: reasoned, interned string identity
};

extern "C"
{
    void BSFixedString_ctor_void(BSFixedString* string);
    void BSFixedString_ctor_char(BSFixedString* string, const char* text);
    void BSFixedString_dtor(BSFixedString* string);
    void BSFixedString_operator_shl(BSFixedString* string, const char* text);
    void BSFixedString_operator_assign_BSFixedString(BSFixedString* string, const BSFixedString* other);
}

extern BSFixedString sEmptyStateNameC_BSScriptInternalVirtualMachine;
extern const char string_3267[];
extern const char string_3268[];
extern const char string_3269[];
extern const char string_3270[];

// src: PC_PDB_2019
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

namespace BSCRC32
{
    // src: PC_PDB_2019
    void GenerateCRC(unsigned int& crc, unsigned __int64 key, unsigned int seed);
}

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* pointer)
    {
        _InterlockedIncrement(&pointer->refCount);
    }

    template <class T>
    static void Release(T* pointer)
    {
        if (_InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer // src: PC_PDB_2019
{
public:
    BSTSmartPointer() : pointer(0) {}
    void Release()
    {
        T* value = pointer;
        if (value && _InterlockedDecrement(&value->refCount) == 0)
            delete value;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (pointer != other.pointer)
        {
            if (pointer)
                RefCount::Release(pointer);
            pointer = other.pointer;
            if (pointer)
                RefCount::Acquire(pointer);
        }
        return *this;
    }

    T* get() const { return pointer; }
    T* operator->() const { return pointer; }

private:
    T* pointer; // src: reasoned, managed object
};

namespace BSScript
{
    class IFunction // src: modding community
    {
    public:
        virtual ~IFunction();
        virtual void GetName() const = 0;
        virtual void GetObjectTypeName() const = 0;
        virtual void GetStateName() const = 0;
        virtual void GetReturnType() const = 0;
        virtual void GetParamCount() const = 0;
        virtual void GetParam() const = 0;
        virtual void GetStackFrameSize() const = 0;
        virtual bool GetIsNative() const = 0;
        virtual bool GetIsStatic() const = 0;
        virtual bool GetIsEmpty() const = 0;
        virtual void GetFunctionType() const = 0;
        virtual void GetUserFlags() const = 0;
        virtual void GetDocString() const = 0;
        virtual void InsertLocals() = 0;
        virtual void Call() = 0;
        virtual void GetSourceFilename() const = 0;
        virtual void TranslateIPToLineNumber() const = 0;
        virtual void GetVarNameForStackIndex() const = 0;
        virtual bool CanBeCalledFromTasklets() const = 0;
        virtual void SetCallableFromTasklets(bool callable) = 0;

        long refCount; // src: reasoned, intrusive reference count
    };

    class ObjectTypeInfo // src: PC_PDB_2019
    {
    public:
        virtual ~ObjectTypeInfo();
        bool GetStaticFunction(const BSFixedString& name, BSTSmartPointer<IFunction>& function,
                               bool searchParents) const;
        bool GetStateFunction(const BSFixedString& state, const BSFixedString& name,
                              BSTSmartPointer<IFunction>& function, bool searchParents) const;

        long refCount; // src: reasoned, intrusive reference count
    };

    class ICachedErrorMessage // src: PC_PDB_2019
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
        virtual const BSFixedString& GetErrorMessage() const = 0;
    };

    namespace Internal
    {
        // src: reasoned, lifetime of an interned diagnostic message
        class CachedErrorString : public BSFixedString
        {
        public:
            CachedErrorString() { BSFixedString_ctor_void(this); }
            ~CachedErrorString() { BSFixedString_dtor(this); }
        };

        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage // src: RTTI
        {
        public:
            explicit CachedErrorMessageImpl(T message) : source(message) {}
            virtual const BSFixedString& GetErrorMessage() const;

        private:
            T source; // src: reasoned, source of the cached message
            CachedErrorString cachedMessage; // src: reasoned, interned diagnostic text
        };
    }

    class ErrorLogger // src: PC_PDB_2019
    {
    public:
        enum Severity { Info, Warning, Error }; // src: reasoned, diagnostic levels

        template <class T>
        void PostError(T message, Severity severity)
        {
            const Internal::CachedErrorMessageImpl<T> cached(message);
            PostCachedError(cached, severity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw(); // Q14: nonthrowing logging call
    };

    namespace Internal
    {
        // src: reasoned, scatter table of interned object type names
        struct ObjectTypeMap
        {
            struct Entry
            {
                BSFixedString key;
                BSTSmartPointer<ObjectTypeInfo> value;
                const Entry* next;
            };

            __forceinline const Entry* FindEntry(const BSFixedString& key) const
            {
                unsigned int crc;
                BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key.entry), 0);
                const Entry* found = 0;
                if (entries)
                {
                    const Entry* entry = &entries[(capacity - 1) & crc];
                    if (entry && entry->next)
                    {
                        do
                        {
                            if (entry->key == key)
                            {
                                found = entry;
                                break;
                            }
                            entry = entry->next;
                        } while (entry && entry != end);
                    }
                }
                return found;
            }

            __forceinline bool GetAt(const BSFixedString& key, BSTSmartPointer<ObjectTypeInfo>& value) const
            {
                const Entry* entry = FindEntry(key);
                bool found = entry != 0;
                if (found)
                    value = entry->value;
                return found;
            }

            size_t allocatorState;
            unsigned int freeCount;
            unsigned int capacity;
            unsigned int lastFree;
            const Entry* end;
            size_t allocatorCapacity;
            const Entry* entries;
        };

    }

    // src: PC_PDB_2019, virtual machine interface bases
    class IVirtualMachine
    {
    protected:
        virtual ~IVirtualMachine();
        long referenceCount; // src: reasoned, intrusive reference count
    };

    class IVMObjectBindInterface { public: virtual ~IVMObjectBindInterface(); };
    class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
    class IVMDebugInterface { public: virtual ~IVMDebugInterface(); };

    struct StatsEvent; // src: PC_PDB_2019
    class IMemoryPagePolicy;
    class IObjectHandlePolicy;
    class ObjectBindPolicy;
    class IClientVM;
    class IStackCallbackSaveInterface;
    class IProfilePolicy;
    class ISavePatcherInterface;

}

// src: modding community, event sink lists and pending changes
template <class Event>
class BSTEventSource
{
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
    {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface,
                               public IVMSaveLoadInterface, public IVMDebugInterface,
                               public BSTEventSource<StatsEvent> // src: PC_PDB_2019
        {
        public:
            virtual void SetCallableFromTasklets(const char* asObjectName, const char* asStateName,
                                                 const char* asFunctionName, bool abTaskletCallable);

        private:
            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
            ObjectBindPolicy& rkObjectBindPolicy;
            IClientVM& rkClientVM;
            IStackCallbackSaveInterface& rkStackCallbackSaveInterface;
            IProfilePolicy* pProfilePolicy;
            ISavePatcherInterface& rkSavePatcherInterface;
            BSSpinLock kTypeInfoLock;
            std::aligned_storage<160, 8>::type kLinker; // src: PC_PDB_2019
            ObjectTypeMap kObjectTypeMap;
        };

        // src: PC_PDB_2019 0x142733b30
        void VirtualMachine::SetCallableFromTasklets(const char* asObjectName, const char* asStateName,
                                                     const char* asFunctionName, bool abTaskletCallable)
        {
            BSFixedString sobjFixed;
            BSFixedString_ctor_char(&sobjFixed, asObjectName);
            BSFixedString sstateFixed;
            BSFixedString_ctor_void(&sstateFixed);
            if (asStateName && *asStateName)
                BSFixedString_operator_shl(&sstateFixed, asStateName);
            else
                BSFixedString_operator_assign_BSFixedString(&sstateFixed, &sEmptyStateNameC_BSScriptInternalVirtualMachine);

            BSTSmartPointer<ObjectTypeInfo> objectType;
            {
                BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
                if (kObjectTypeMap.GetAt(sobjFixed, objectType) && objectType.get())
                {
                    BSTSmartPointer<IFunction> pfunc;
                    BSFixedString sfuncFixed;
                    BSFixedString_ctor_char(&sfuncFixed, asFunctionName);
                    if ((sstateFixed == sEmptyStateNameC_BSScriptInternalVirtualMachine &&
                         objectType->GetStaticFunction(sfuncFixed, pfunc, false) && pfunc.get()) ||
                        (objectType->GetStateFunction(sstateFixed, sfuncFixed, pfunc, false) && pfunc.get()))
                    {
                        pfunc->SetCallableFromTasklets(abTaskletCallable);
                    }
                    else
                    {
                        char sbuffer[1024];
                        if (sstateFixed == sEmptyStateNameC_BSScriptInternalVirtualMachine)
                            FormatTextBuffer(sbuffer, sizeof(sbuffer), string_3267, asFunctionName, asObjectName);
                        else
                            FormatTextBuffer(sbuffer, sizeof(sbuffer), string_3268, asFunctionName,
                                             asStateName, asObjectName);
                        rkErrorLogger.PostError(static_cast<char*>(sbuffer), ErrorLogger::Error);
                    }
                    BSFixedString_dtor(&sfuncFixed);
                    pfunc.Release();
                }
                else
                {
                    char sbuffer[1024];
                    if (sstateFixed == sEmptyStateNameC_BSScriptInternalVirtualMachine)
                        FormatTextBuffer(sbuffer, sizeof(sbuffer), string_3269, asObjectName, asFunctionName);
                    else
                        FormatTextBuffer(sbuffer, sizeof(sbuffer), string_3270, asObjectName,
                                         asFunctionName, asStateName);
                    rkErrorLogger.PostError(static_cast<char*>(sbuffer), ErrorLogger::Error);
                }
            }
            objectType.Release();
            BSFixedString_dtor(&sstateFixed);
            BSFixedString_dtor(&sobjFixed);
        }
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SetCallableFromTasklets_char_char_char_bool

// @f4 0x142733eb0
namespace ns_BSScript_Internal_VirtualMachine_ForEachBoundObject {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTThreadScrapFunction: a std::function kept on the thread's scrap heap)
template <class Signature>
class BSTThreadScrapFunction : public std::function<Signature>
{
};

namespace BSScript
{
    // src: PC_PDB_2019 (class BSScript::Object)
    class Object
    {
    public:
        void IncRef();
    };
}

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    const BSTSmartPointer& operator=(T* apObject);

    T* pObject;
};

namespace BSScript
{
    namespace Internal
    {
        // A script attached to a bound object; the low bit of the pointer is a flag.
        // src: PC_PDB_2019 (class BSScript::Internal::AttachedScript)
        class AttachedScript : public BSTSmartPointer<Object>
        {
        public:
            AttachedScript(const AttachedScript& arScript) : BSTSmartPointer<Object>(arScript.GetObject())
            {
                Bits() = arScript.Bits();
            }
            ~AttachedScript();
            void* BSScript_Internal_AttachedScript_scalar_deleting_dtor(unsigned int auiFlags);   // the scalar deleting destructor; 0 only destroys

            AttachedScript& operator=(const AttachedScript& arScript)
            {
                const unsigned __int64 uiBits = arScript.Bits();
                Bits() &= ~static_cast<unsigned __int64>(1);
                BSTSmartPointer<Object>::operator=(reinterpret_cast<Object*>(uiBits & ~static_cast<unsigned __int64>(1)));
                Bits() = uiBits;
                return *this;
            }

            Object* GetObject() const { return reinterpret_cast<Object*>(Bits() & ~static_cast<unsigned __int64>(1)); }

        private:
            unsigned __int64& Bits() { return *reinterpret_cast<unsigned __int64*>(&pObject); }
            const unsigned __int64& Bits() const { return *reinterpret_cast<const unsigned __int64*>(&pObject); }
        };

        // src: PC_PDB_2019 (BSTSmallSharedArray<T>: one element is kept in place, more are shared)
        template <class T>
        class BSTSmallSharedArray
        {
        public:
            BSTSmallSharedArray() : uiSize(0) {}
            ~BSTSmallSharedArray()
            {
                if (uiSize == 1)
                    Single().BSScript_Internal_AttachedScript_scalar_deleting_dtor(0);
            }

            BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arArray)
            {
                if (arArray.uiSize == 1)
                {
                    if (uiSize == 1)
                        Single() = arArray.Single();
                    else
                        new (&Single()) T(arArray.Single());
                }
                else
                {
                    if (uiSize == 1)
                        Single().BSScript_Internal_AttachedScript_scalar_deleting_dtor(0);
                    pData = arArray.pData;
                }
                uiSize = arArray.uiSize;
                return *this;
            }

            unsigned int size() const { return uiSize; }
            const T* data() const { return uiSize > 1 ? pData : &Single(); }

        private:
            T& Single() { return *reinterpret_cast<T*>(&pData); }
            const T& Single() const { return *reinterpret_cast<const T*>(&pData); }

            unsigned int uiSize;   // 0x00
            T* pData;              // 0x08: the shared elements, or the one element itself
        };

        typedef BSTSmallSharedArray<AttachedScript> AttachedScriptArray;

        // src: PC_PDB_2019 (BSTHashMap<VMHandle, BSTSmallSharedArray<AttachedScript>>: the capacity at 0x0c,
        // the end-of-chain entry at 0x18, the entries at 0x28)
        class AttachedScriptMap
        {
        public:
            struct Entry
            {
                unsigned __int64 uiKey;
                AttachedScriptArray kValue;
                Entry* pNext;
            };

            // The entry of the key, or null.
            __forceinline Entry* Find(const unsigned __int64& arKey) const
            {
                unsigned int uiCRC;
                BSCRC32::GenerateCRC(uiCRC, arKey, 0);
                Entry* pFound = 0;
                if (pEntries)
                {
                    Entry* pEntry = &pEntries[uiCRC & (uiCapacity - 1)];
                    if (pEntry && pEntry->pNext)
                    {
                        do
                        {
                            if (pEntry->uiKey == arKey)
                            {
                                pFound = pEntry;
                                break;
                            }
                            pEntry = pEntry->pNext;
                        } while (pEntry && pEntry != pSentinel);
                    }
                }
                return pFound;
            }

            // Copies the key's value to arValue; whether the key is in the map.
            __forceinline bool GetAt(const unsigned __int64& arKey, AttachedScriptArray& arValue) const
            {
                Entry* pEntry = Find(arKey);
                const bool bFound = pEntry != 0;
                if (bFound)
                    arValue = pEntry->kValue;
                return bFound;
            }

            char cData00[0x0c];
            unsigned int uiCapacity;   // 0x0c
            unsigned int uiFree;       // 0x10
            char cData14[0x04];
            Entry* pSentinel;          // 0x18
            char cData20[0x08];
            Entry* pEntries;           // 0x28
        };

        // src: PC_PDB_2019 (class BSScript::Internal::VirtualMachine)
        class VirtualMachine
        {
        public:
            virtual void ForEachBoundObject(unsigned __int64 aCObjHandle,
                const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& aFunctor);

            char cData08[0xbdf8 - 0x08];
            BSSpinLock kAttachedScriptsLock;        // 0xbdf8
            AttachedScriptMap kAttachedScripts;     // 0xbe00
        };
    }
}

// Calls the functor on each object bound to the handle until it returns Stop.
// src: PC_PDB_2019 0x142733eb0
void BSScript::Internal::VirtualMachine::ForEachBoundObject(unsigned __int64 aCObjHandle,
    const BSTThreadScrapFunction<BSContainer::ForEachResult(Object*)>& aFunctor)
{
    BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
    AttachedScriptArray attachedList;
    if (kAttachedScripts.GetAt(aCObjHandle, attachedList))
    {
        const AttachedScript* pScripts = attachedList.data();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (unsigned int i = 0; i < attachedList.size() && eResult == BSContainer::Continue; ++i)
            eResult = aFunctor(pScripts[i].GetObject());
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_ForEachBoundObject

// @f4 0x142734770
namespace ns_BSScript_Internal_VirtualMachine_CastObject {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry, 8 bytes)
class BSFixedString
{
public:
    const char* QString() const;

    const char* pData;   // 0x00
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment kept copy 0x14000d7d0)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    // Q14: the raw-pointer assignment compares before it copies the old pointer and stores before it acquires (the
    // game's order in this function); the smart-pointer assignment above follows its kept copy
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = apPtr;
            RefManager<T>::Acquire(apPtr);
            RefManager<T>::Release(pOld);
        }
        return *this;
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::ObjectTypeInfo: virtual, reference count at 0x08, name, parent type)
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    const BSFixedString& GetName() const { return kName; }
    ObjectTypeInfo* GetParent() const { return pParentTypeInfo; }

    long uiRefCount;                                  // 0x08
    BSFixedString kName;                              // 0x10
    ObjectTypeInfo* pParentTypeInfo;   // 0x18
};

// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef; its type at 0x08)
class Object
{
public:
    ~Object();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void IncRef();
    unsigned int DecRef();
    unsigned __int64 GetHandle() const;
    ObjectTypeInfo* GetTypeInfo() const { return pType; }

    unsigned int uiLockStructure;   // 0x00 (src: reasoned name)
    ObjectTypeInfo* pType;          // 0x08
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy: slot 1 HandleIsType, slot 6 EmptyHandle)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 aHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 aHandle, unsigned int& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 aHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class ObjectBindPolicy
{
public:
    void BindObject(const BSTSmartPointer<Object>& arObject, unsigned __int64 aHandle);
};

// src: PC_PDB_2019 (BSScript::IVirtualMachine; slots 12, 23 and 31 as this function calls them)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& arClassName, unsigned int& auiTypeID) const = 0;   // slot 12
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual bool CreateObject(const BSFixedString& arObjName, BSTSmartPointer<Object>& arNewObj) = 0;   // slot 23
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual bool FindBoundObject(unsigned __int64 aHandle, const char* apObjType, bool abAllowConst, BSTSmartPointer<Object>& arAttachedObj,
        bool abExactMatch) const = 0;   // slot 31
    virtual bool CastObject(const BSTSmartPointer<Object>& apSourceObj, const BSTSmartPointer<ObjectTypeInfo>& apTargetType,
        BSTSmartPointer<Object>& arCastedObj) = 0;

    long uiRefCount;   // 0x08
};

namespace Internal
{
// src: PC_PDB_2019 BSScript::Internal::VirtualMachine (only the members used here)
class VirtualMachine : public IVirtualMachine
{
public:
    virtual bool CastObject(const BSTSmartPointer<Object>& apSourceObj, const BSTSmartPointer<ObjectTypeInfo>& apTargetType,
        BSTSmartPointer<Object>& arCastedObj);

    unsigned char kOtherBases[0x70];          // 0x10: IVMObjectBindInterface, IVMSaveLoadInterface, IVMDebugInterface, BSTEventSource<StatsEvent>
    void* rkErrorLogger;                      // 0x80
    void* rkMemoryPagePolicy;                 // 0x88
    IObjectHandlePolicy& rkHandlePolicy;      // 0x90
    ObjectBindPolicy& rkObjectBindPolicy;     // 0x98
};

// src: PC_PDB_2019 0x142734770
bool VirtualMachine::CastObject(const BSTSmartPointer<Object>& apSourceObj, const BSTSmartPointer<ObjectTypeInfo>& apTargetType,
    BSTSmartPointer<Object>& arCastedObj)
{
    arCastedObj = 0;

    // Q14: declared empty and then assigned (constructing it from the type gives another instruction order)
    BSTSmartPointer<ObjectTypeInfo> spType;
    spType = apSourceObj->GetTypeInfo();
    while (spType && !arCastedObj)
    {
        if (spType == apTargetType)
            arCastedObj = apSourceObj;
        else
            spType = spType->GetParent();
    }

    const unsigned __int64 handle = apSourceObj->GetHandle();
    if (!arCastedObj && handle != rkHandlePolicy.EmptyHandle())
    {
        unsigned int uitypeID = 0;
        const bool bHasTypeID = GetTypeIDForScriptObject(apTargetType->GetName(), uitypeID);
        const char* pTypeName = apTargetType->GetName().QString();   // Q14: a named local (passed inline, the registers differ)
        FindBoundObject(handle, pTypeName, !bHasTypeID, arCastedObj, false);
        if (!arCastedObj && bHasTypeID && rkHandlePolicy.HandleIsType(uitypeID, handle) &&
            CreateObject(apTargetType->GetName(), arCastedObj) && arCastedObj)
            rkObjectBindPolicy.BindObject(arCastedObj, handle);
    }

    return arCastedObj;
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CastObject

// @f4 0x142735000
namespace ns_BSScript_Internal_VirtualMachine_GetPropertyValue {
extern __declspec(thread) unsigned int etMemContextS_2;

class BSFixedString
{
public:
    BSFixedString() throw();
    BSFixedString(const char* s) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    const char* QString() const throw();


    const char* data;
};

extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();
extern const char string_2[];
inline void* operator new(size_t, BSFixedString* p) throw() { return p; }
inline const BSFixedString& BSShaderDataEmptyPath() throw()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString(string_2);
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

extern const char string_3276[];

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* p) throw()
    {
        _InterlockedIncrement(&p->refCount);
    }
};

template <class T, class Manager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(T* p) throw() : pPtr(0)
    {
        if (p)
        {
            Manager::Acquire(p);
            pPtr = p;
        }
    }
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer() throw()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }

    T* pPtr;
};

template <class T>
class BSScrapArray;

template <class T>
class BSTThreadScrapSTLAllocator : public std::allocator<T>
{
public:
    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction(F* f) throw() : std::function<F>(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), f)
    {
    }
    ~BSTThreadScrapFunction() throw() {}
};

namespace BSScript
{
    class Variable;

    bool ZeroFunctionArguments(BSScrapArray<Variable>& args);

    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor() throw();
        virtual void v01();
        virtual void v02();
        virtual void OnBegin() throw();
        virtual void OnEnd() throw();

        long refCount;
    };

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo() throw();

        long refCount;
        char pad0C[4];
        BSFixedString name;
    };

    class Object
    {
    public:
        char pad00[8];
        ObjectTypeInfo* type;
        long refCount;
    };

    class IFunction
    {
    public:
        virtual ~IFunction() throw();

        long refCount;
    };

    class TypeInfo
    {
    public:
        TypeInfo() throw()
        {
            data.complexType = 0;
            data.rawType = 0;
        }

        union
        {
            void* complexType;
            int rawType;
        } data;
    };

    class PropertyTypeInfo
    {
    public:
        PropertyTypeInfo() throw()
            : mode(0), autoVarIndex(0xFFFFFFFFu), userFlags(0), sourceName(BSShaderDataEmptyPath())
        {
        }

        BSFixedString name;
        BSFixedString docString;
        TypeInfo type;
        int mode;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> getFunction;
        BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount> setFunction;
        unsigned int autoVarIndex;
        int userFlags;
        BSFixedString sourceName;
    };

    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage() throw();
        virtual ~ICachedErrorMessage() throw();
    };

    namespace Internal
    {
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) throw() : message(value) {}

            T message;
            BSFixedString text;
        };
    }

    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError
        };

        void PostError(char* message, Severity severity)
        {
            Internal::CachedErrorMessageImpl<char*> cached(message);
            PostCachedError(cached, severity);
        }

    private:
        void PostCachedError(const ICachedErrorMessage& message, Severity severity) throw();
    };

    namespace Internal
    {

        class AutoMemoryContext
        {
        public:
            AutoMemoryContext(unsigned int context) throw() : previous(etMemContextS_2)
            {
                etMemContextS_2 = context;
            }
            ~AutoMemoryContext() throw() { etMemContextS_2 = previous; }

            unsigned int previous;
        };

        class AutoDispatch
        {
        public:
            AutoDispatch(
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& c) throw()
                : callback(c)
            {
                if (callback.pPtr)
                    callback.pPtr->OnBegin();
            }
            ~AutoDispatch() throw()
            {
                if (callback.pPtr)
                    callback.pPtr->OnEnd();
            }

            BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> callback;
        };

        class VirtualMachine
        {
        public:
            virtual bool GetPropertyValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf,
                const char* asPropName,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback);
            __declspec(noalias) bool GetProperty(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& type,
                const char* name, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& owner,
                PropertyTypeInfo& info) const throw();

        private:
            bool DispatchPropCallImpl(bool get,
                const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& self, const BSFixedString& name,
                const BSTThreadScrapFunction<bool(BSScrapArray<Variable>&)>& arguments,
                const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& callback) throw();

            char pad08[0x78];
            ErrorLogger& errorLogger;
        };
    }
}

// src: PC_PDB_2019 0x142735000
bool BSScript::Internal::VirtualMachine::GetPropertyValue(
    const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apSelf, const char* asPropName,
    const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback)
{
    AutoMemoryContext memoryContext(0x12);
    AutoDispatch autoDispatch(akCallback);
    bool result = false;
    struct Z0 { ~Z0() {} };
    if (apSelf.pPtr)
    {
        (void)(apSelf.pPtr ? Z0() : Z0());
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> kactualObjType(apSelf.pPtr->type);
        PropertyTypeInfo kpropInfo;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>* apObj[1] = { &pobjType };
        if (!GetProperty(kactualObjType, asPropName, *apObj[0], kpropInfo))
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), "%s does not have a property named %s.",
                kactualObjType.pPtr->name.QString(), asPropName);
            errorLogger.PostError(serrorText, ErrorLogger::kError);
        }
        else if (kpropInfo.mode == 2)
        {
            char serrorText[1024];
            FormatTextBuffer(serrorText, sizeof(serrorText), string_3276, asPropName,
                kactualObjType.pPtr->name.QString());
            errorLogger.PostError(serrorText, ErrorLogger::kError);
        }
        else
        {
            result = DispatchPropCallImpl(true, apSelf, BSFixedString(asPropName), ZeroFunctionArguments, akCallback);
        }
    }
    else
    {
        char serrorText[1024];
        FormatTextBuffer(serrorText, sizeof(serrorText), "Cannot get property \"%s\" on a None object.",
            asPropName);
        errorLogger.PostError(serrorText, ErrorLogger::kError);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetPropertyValue

// @f4 0x142735830
namespace ns_BSScript_Internal_VirtualMachine_AddEventRelay {
// The running thread's memory context.  src: PDB 1.10.155
extern __declspec(thread) unsigned int etMemContextS_2;

// The marker that ends a chain in an event relay's table.  src: PDB 1.10.155
extern char BSTScatterTableKernel_deadbeef_413[];

// Switches the thread's memory context for its scope.  src: PDB 1.10.155
class AutoMemContext
{
public:
    AutoMemContext(uint32_t aeContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = aeContext; }
    ~AutoMemContext() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

// Keeps the reference count of the object a BSTSmartPointer owns.  src: PDB 1.10.155
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

// The engine's reference-counted handle to an object.  src: PDB 1.10.155
template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        T* object = other.pPtr;
        if (object)
            Manager::Acquire(object);
    }
    BSTSmartPointer(T* object) : pPtr(object)
    {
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
    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (previous != object) {
            if (object)
                Manager::Acquire(object);
            pPtr = object;
            if (previous)
                Manager::Release(previous);
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// The reference count every engine object starts with.  src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : iRefCount(0) {}

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&iRefCount); }

    long iRefCount;
};

namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// A table entry holds the key, the value and the next entry of its chain.  src: PDB 1.10.155
struct BSTScatterTableDefaultKVStorage
{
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
struct BSTScatterTableEntry
{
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
struct BSTScatterTableDefaultHashPolicy
{
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator
{
    BSTScatterTableHeapAllocator() {}

    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    BSTScatterTableKernel(Entry* marker) : uiSize(0), uiFreeCount(0), uiLastFree(0), pTerminator(marker) {}

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (uiSize - 1)); }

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
                } while (entry && entry != pTerminator);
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
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    Entry* pTerminator;
};

// @f4-second-body 0x142756d60
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, pTerminator);
            --uiFreeCount;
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
        } while (current != pTerminator);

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
                entry->Construct(key, value, pTerminator);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    BSTScatterTableBase() : BSTScatterTableKernel<Traits>(reinterpret_cast<typename Kernel::Entry*>(BSTScatterTableKernel_deadbeef_413)) { this->entries = 0; }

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

    // 0x142769240
    void BSTScatterTableBase_Rehash_BSScriptInternalVirtualMachine_7();

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

namespace BSScript
{
class Object;

namespace Internal
{
class EventRelay : public BSIntrusiveRefCounted
{
public:
    class TargetList;

    // The relays' targets, by event name.
    struct TargetMap
    {
        struct Table
        {
            // The kernel's no-op previous-value functor.  0x142767c00
            static void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6(const BSFixedString& akKey, const BSTSmartPointer<TargetList>& akValue);
            // 0x142753550
            void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(void (*apFunctor)(const BSFixedString&, const BSTSmartPointer<TargetList>&), bool abFree);

            Table() : uiSize(0), uiFreeCount(0), uiLastFree(0), pTerminator(reinterpret_cast<void*>(BSTScatterTableKernel_deadbeef_413)) { entries = 0; }
            ~Table() { BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_6(BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_6, true); }

            uint32_t unk00;
            uint32_t uiSize;
            uint32_t uiFreeCount;
            uint32_t uiLastFree;
            void* pTerminator;
            uint64_t unk18;
            void* entries;
        };

        uint64_t unk00;
        Table table;
    };

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    void AddRelay(const BSFixedString& asEventName, const BSTSmartPointer<Object>& apDestObj);   // 0x142795030

    TargetMap kEvents;
};

class VirtualMachine
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual bool HandleImplementsEvent(unsigned __int64 ahObject, const BSFixedString& asEventName);
    virtual bool AddEventRelay(unsigned __int64 ahSourceObject, const BSFixedString& asEventName,
        const BSTSmartPointer<Object>& apDestObj);

    uint8_t pad08[0xbfb0 - 8];
    BSSpinLock kEventRelayLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay>, BSTDefaultScatterTable> kEventRelays;
};

// src: PC_PDB_2019 0x142735830
bool VirtualMachine::AddEventRelay(unsigned __int64 ahSourceObject, const BSFixedString& asEventName,
    const BSTSmartPointer<Object>& apDestObj)
{
    bool bResult = HandleImplementsEvent(ahSourceObject, asEventName);
    if (bResult) {
        AutoMemContext context(0x12);
        BSAutoLock<BSSpinLock> lock(kEventRelayLock);

        BSTSmartPointer<EventRelay> sprelay;
        if (!kEventRelays.GetAt(ahSourceObject, sprelay) || !sprelay) {
            sprelay = new EventRelay;
            kEventRelays.SetAt(ahSourceObject, sprelay);
        }
        sprelay->AddRelay(asEventName, apDestObj);
    }
    return bResult;
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_AddEventRelay

// @f4 0x142735cb0
namespace ns_BSScript_Internal_VirtualMachine_RemoveAllEventRelays {
extern __declspec(thread) uint32_t etMemContextS_2;

struct AllocatorContext
{
    AllocatorContext(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~AllocatorContext() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct BSAutoLock
{
    BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { lock->Lock(); }
    ~BSAutoLock() { if (lock) lock->Unlock(); }

    BSSpinLock* lock;
};

struct UnkEntry;

struct UnkKey
{
    UnkKey(UnkEntry* entry) : entry(entry) {}

    UnkEntry* entry;
};

struct UnkSet
{
    uint64_t unk00;
};

void BSTScatterTableBase_ConditionalRemoveImpl_BSScript_Internal_RemoveAllEventRelaysFunctor(UnkSet* set, const UnkKey& key);

struct UnkManager
{
    void BSScript_Internal_VirtualMachine_RemoveAllEventRelays(UnkEntry* entry);

    uint8_t unk0000[0xbfb0];
    BSSpinLock lock;
    uint64_t unkbfb8;
    UnkSet entries;
};

// Adds the entry to the set under the lock.
void UnkManager::BSScript_Internal_VirtualMachine_RemoveAllEventRelays(UnkEntry* entry)
{
    AllocatorContext context(0x12);
    BSAutoLock guard(lock);
    BSTScatterTableBase_ConditionalRemoveImpl_BSScript_Internal_RemoveAllEventRelaysFunctor(&entries, UnkKey(entry));
}
}   // namespace ns_BSScript_Internal_VirtualMachine_RemoveAllEventRelays

// @f4 0x1427369d0
namespace ns_BSScript_Internal_VirtualMachine_DispatchUnboundMethodCall {
typedef unsigned __int64 Handle;
class BSFixedString {
public:
  void *entry;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class P = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : ptr(r.ptr) {
    if (r.ptr)
      r.ptr->IncRef();
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && p->DecRef() == 0)
      delete p;
  }
  explicit BSTSmartPointer(T *p) : ptr(0) {
    if (p) {
      ptr = p;
      p->IncRef();
    }
  }
  void Set(T *p) {
    T *old = ptr;
    if (p != old) {
      if (p)
        p->IncRef();
      ptr = p;
      if (old && old->DecRef() == 0)
        delete old;
    }
  }
};
template <class T> class BSTThreadScrapFunction;
template <class T> class BSScrapArray;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *),
    MemoryManager_Deallocate(void *, void *, bool);
extern __declspec(thread) unsigned etMemContextS_2;
namespace BSScript {
class Variable;
class RefObject {
public:
  virtual ~RefObject();
  volatile long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
};
class IStackCallbackFunctor : public RefObject {
public:
  virtual void slot1();
  virtual void slot2();
  virtual void StartMultiDispatch();
  virtual void EndMultiDispatch();
};
class ObjectTypeInfo : public RefObject {
public:
  BSFixedString sName;
};
class Object {
public:
  unsigned __int64 flags;
  BSTSmartPointer<ObjectTypeInfo> pType;
  BSTSmartPointer<ObjectTypeInfo> GetType() const {
    return BSTSmartPointer<ObjectTypeInfo>(pType.ptr);
  }
  void IncRef();
  unsigned DecRef();
  Handle GetHandle() const;
  ~Object();
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
  }
};
class BoundScript {
public:
  Handle binding;
  BSFixedString sType;
  unsigned eDiffType : 3;
  unsigned uiPropertyCount : 29;
};
typedef BSTThreadScrapFunction<bool(BSScrapArray<Variable> &)> Arguments;
typedef BSTSmartPointer<IStackCallbackFunctor> Callback;
typedef BSTSmartPointer<Object> ObjectPtr;
class IVMObjectBindInterface {
public:
  virtual void unused0();
  virtual void unused1();
  virtual bool TypeCanBeBound(const BSFixedString &, Handle);
  virtual void BindObject(const ObjectPtr &, Handle, bool);
  virtual void unused4();
  virtual void unused5();
  virtual void unused6();
  virtual void unused7();
  virtual void unused8();
  virtual bool CreateObject(const BSFixedString &, unsigned, ObjectPtr &);
};
class ObjectBindPolicy {
public:
  virtual void u0();
  virtual void u1();
  virtual void u2();
  virtual void u3();
  virtual void u4();
  virtual void u5();
  virtual void u6();
  virtual void u7();
  virtual void u8();
  virtual void u9();
  virtual void u10();
  virtual void u11();
  virtual void u12();
  virtual void ResolveProperties(Handle, const ObjectPtr &,
                                 const BSTSmartPointer<BoundScript> &, bool);
};
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  void *interfaceState;
};
namespace Internal {
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface {
public:
  char interfaces[128];
  ObjectBindPolicy &rkObjectBindPolicy;
  char vmState[0xbf90 - 0xa0];
  BSSpinLock kQueuedUnbindLock;
  struct QueuedUnbindRefs {
    ObjectPtr object;
    unsigned count;
    QueuedUnbindRefs(const ObjectPtr &p) : object(p), count(1) {}
    QueuedUnbindRefs(const QueuedUnbindRefs &r)
        : object(r.object), count(r.count) {}
  };
  struct IteratorBase {
    ~IteratorBase() {}
  };
  struct Iterator : IteratorBase {
    QueuedUnbindRefs *p;
    explicit Iterator(QueuedUnbindRefs *v) : p(v) {}
    bool operator!=(const Iterator &r) const { return p != r.p; }
    void operator++() { ++p; }
    QueuedUnbindRefs &operator*() const { return *p; }
  };
  struct MemoryContext {
    unsigned saved;
    explicit MemoryContext(unsigned context) : saved(etMemContextS_2) {
      etMemContextS_2 = context;
    }
    ~MemoryContext() { etMemContextS_2 = saved; }
  };
  struct Queue : BSTArrayHeapAllocator, BSTArrayBase {
    Iterator begin() {
      return Iterator(size ? static_cast<QueuedUnbindRefs *>(data) : 0);
    }
    Iterator end() {
      return Iterator(!size ? 0 : static_cast<QueuedUnbindRefs *>(data) + size);
    }
    void Append(const QueuedUnbindRefs &item) {
      BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> alloc(this);
      unsigned n = AddUninitialized(alloc, capacity, sizeof(item));
      new (static_cast<QueuedUnbindRefs *>(data) + n) QueuedUnbindRefs(item);
    }
  } kQueuedUnbinds;

private:
  bool DispatchMethodCallImpl(const ObjectPtr &, const BSFixedString &,
                              const Arguments &, const Callback &, bool);

public:
  virtual bool DispatchUnboundMethodCall(Handle,
                                         const BSTSmartPointer<BoundScript> &,
                                         const BSFixedString &,
                                         const Arguments &, const Callback &);
};
struct AutoMultiDispatchCallback {
  Callback callback;
  AutoMultiDispatchCallback(const Callback &c) : callback(c) {
    if (callback.ptr)
      callback.ptr->StartMultiDispatch();
  }
  ~AutoMultiDispatchCallback() {
    if (callback.ptr)
      callback.ptr->EndMultiDispatch();
  }
};
// src: PC_PDB_2019 0x1427369d0
bool VirtualMachine::DispatchUnboundMethodCall(
    Handle aCObjHandle, const BSTSmartPointer<BoundScript> &aspScript,
    const BSFixedString &aFuncName, const Arguments &aArguments,
    const Callback &aspCallback) {
  bool success = false;
  AutoMultiDispatchCallback autoDispatch(aspCallback);
  if (TypeCanBeBound(aspScript.ptr->sType, aCObjHandle)) {
    ObjectPtr spnewObj;
    {
      BSAutoLock<BSSpinLock> guard(kQueuedUnbindLock);
      for (auto &entry : kQueuedUnbinds) {
        if (entry.object.ptr && entry.object.ptr->GetHandle() == aCObjHandle) {
          BSTSmartPointer<ObjectTypeInfo> type = entry.object.ptr->GetType();
          if (type.ptr->sName.entry == aspScript.ptr->sType.entry) {
            spnewObj.Set(entry.object.ptr);
            ++entry.count;
            break;
          }
        }
      }
      if (!spnewObj.ptr &&
          CreateObject(aspScript.ptr->sType, aspScript.ptr->uiPropertyCount,
                       spnewObj)) {
        BindObject(spnewObj, aCObjHandle, true);
        rkObjectBindPolicy.ResolveProperties(aCObjHandle, spnewObj, aspScript,
                                             false);
        MemoryContext context(22);
        kQueuedUnbinds.Append(QueuedUnbindRefs(spnewObj));
      }
    }
    if (spnewObj.ptr)
      success = DispatchMethodCallImpl(spnewObj, aFuncName, aArguments,
                                       aspCallback, true);
  }
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_DispatchUnboundMethodCall

// @f4 0x142737720
namespace ns_BSScript_Internal_VirtualMachine_TypeCanBeBound {
// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        if (aRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    class ErrorLogger;
    struct IMemoryPagePolicy;

    class IComplexType : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IComplexType();
    };

    class ObjectTypeInfo : public IComplexType
    {
    public:
        BSFixedString sName;
        BSTSmartPointer<ObjectTypeInfo> pParentTypeInfo;
    };

    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        // Whether the handle refers to an object of the given type id (name guessed).
        virtual bool HandleMatchesType(uint32_t auiTypeID, unsigned __int64 auiHandle) const = 0;
        virtual void UnknownVirtual10() = 0;   // slots 2-5: not used here
        virtual void UnknownVirtual18() = 0;
        virtual void UnknownVirtual20() = 0;
        virtual void UnknownVirtual28() = 0;
        // The handle value that refers to no object (name guessed).
        virtual unsigned __int64 GetNullHandle() const = 0;
    };

    class IVirtualMachine : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IVirtualMachine();
        virtual void UnknownVirtual08();   // slots 1-7: not used here
        virtual void UnknownVirtual10();
        virtual void UnknownVirtual18();
        virtual void UnknownVirtual20();
        virtual void UnknownVirtual28();
        virtual void UnknownVirtual30();
        virtual void UnknownVirtual38();
        virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo>& arTypeInfo) = 0;
        virtual void UnknownVirtual48();   // slots 9-11: not used here
        virtual void UnknownVirtual50();
        virtual void UnknownVirtual58();
        // Looks the script type name up in the type-id table (name guessed).
        virtual bool GetTypeIDForType(const BSFixedString& asTypeName, uint32_t& auiTypeID) = 0;
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
        virtual void UnknownVirtual08();   // slot 1: not used here
        virtual bool TypeCanBeBound(const BSFixedString& asObjType, unsigned __int64 auiCObjHandle) = 0;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
        {
        public:
            virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo>& arTypeInfo);
            virtual bool GetTypeIDForType(const BSFixedString& asTypeName, uint32_t& auiTypeID);
            virtual bool TypeCanBeBound(const BSFixedString& asObjType, unsigned __int64 auiCObjHandle);

            uint64_t uiUnknown18;   // other bases: not used here
            uint64_t uiUnknown20;
            uint64_t uiUnknown28;
            uint64_t uiUnknown30;
            uint64_t uiUnknown38;
            uint64_t uiUnknown40;
            uint64_t uiUnknown48;
            uint64_t uiUnknown50;
            uint64_t uiUnknown58;
            uint64_t uiUnknown60;
            uint64_t uiUnknown68;
            uint64_t uiUnknown70;
            uint64_t uiUnknown78;
            ErrorLogger& rkErrorLogger;
            IMemoryPagePolicy& rkMemoryPagePolicy;
            IObjectHandlePolicy& rkHandlePolicy;
        };
    }
}

// src: PC_PDB_2019 0x142737720
bool BSScript::Internal::VirtualMachine::TypeCanBeBound(const BSFixedString& asObjType, unsigned __int64 auiCObjHandle)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(22), false, 0, 0);
    bool bCanBind = false;
    if (auiCObjHandle != rkHandlePolicy.GetNullHandle())
    {
        BSTSmartPointer<ObjectTypeInfo> pobjType;
        if (GetScriptObjectType(asObjType, pobjType) && pobjType)
        {
            bool bFound = false;
            while (pobjType && !bFound)
            {
                uint32_t uitypeID = 0;
                if (GetTypeIDForType(pobjType->sName, uitypeID))
                {
                    bFound = true;
                    bCanBind = rkHandlePolicy.HandleMatchesType(uitypeID, auiCObjHandle);
                }
                pobjType = pobjType->pParentTypeInfo;
            }
        }
    }
    else
    {
        bCanBind = true;
    }
    return bCanBind;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_TypeCanBeBound

// @f4 0x1427378a0
namespace ns_BSScript_Internal_VirtualMachine_BindObject {
// src: PC_PDB_2019 0x1427378a0

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct ScopedMemoryContext
{
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->iRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && !_InterlockedDecrement(&pPtr->iRefCount))
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        if (rhs.pPtr != pPtr) {
            T* pOld = pPtr;
            pPtr = rhs.pPtr;
            if (pPtr)
                _InterlockedIncrement(&pPtr->iRefCount);
            if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
                delete pOld;
        }
        return *this;
    }
    operator bool() const { return pPtr != 0; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine;
    }

    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long iRefCount;                                                       // 08
        BSFixedString kName;                                                    // 10
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spParent;  // 18
    };

    class Object
    {
        friend class Internal::VirtualMachine;

        void SetHandle(uint64_t auiHandle);

    public:

        uint32_t uiUnknown00;                                                   // 00
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;    // 08
    };

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t auiTypeID, uint64_t auiHandle) const = 0;
        virtual void VirtualSlot02() = 0;
        virtual void VirtualSlot03() = 0;
        virtual void VirtualSlot04() = 0;
        virtual void VirtualSlot05() = 0;
        virtual uint64_t EmptyHandle() const = 0;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void VirtualSlot03();
        virtual void VirtualSlot04();
        virtual void VirtualSlot05();
        virtual void VirtualSlot06();
        virtual void VirtualSlot07();
        virtual void VirtualSlot08();
        virtual void VirtualSlot09();
        virtual void VirtualSlot10();
        virtual void VirtualSlot11();
        virtual bool GetTypeIDForScriptObject(const BSFixedString& akName, uint32_t& auiTypeID) const;

        long iRefCount;                                                       // 08
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
        virtual void VirtualSlot01();
        virtual void VirtualSlot02();
        virtual void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk) = 0;
        virtual void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk) = 0;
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

    struct StatsEvent;
    class ErrorLogger;
    class IMemoryPagePolicy;
}

// The sinks of an event source (layout of BSTArray<BSTEventSink<T>*>).
struct EventSinkArrayAllocator
{
    void* pBuffer;          // 00
    uint32_t uiCapacity;    // 08
};

struct EventSinkArray
{
    EventSinkArrayAllocator kAllocator;     // 00
    uint32_t uiSize;                        // 10
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock kLock;                       // 00
    EventSinkArray kSinks;                  // 08
    EventSinkArray kPendingRegisters;       // 20
    EventSinkArray kPendingUnregisters;     // 38
    bool bNotifying;                        // 50
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface, public BSTEventSource<StatsEvent>
        {
        public:
            virtual void BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk);
            virtual void HandleLoadedBinding(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk);

            ErrorLogger& rkErrorLogger;                                         // 80
            IMemoryPagePolicy& rkMemoryPagePolicy;                              // 88
            IObjectHandlePolicy& rkHandlePolicy;                                // 90
        };

        void VirtualMachine::BindObject(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObj, uint64_t auiCObjHandle, bool abLoadedFromDisk)
        {
            if (apObj) {
                ScopedMemoryContext kContext(0x16);
                HandleLoadedBinding(apObj, auiCObjHandle, abLoadedFromDisk);

                BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spType;
                spType = apObj->spType;
                bool bBound = false;
                while (spType && !bBound) {
                    uint32_t uitypeID = 0;
                    if (GetTypeIDForScriptObject(spType->kName, uitypeID))
                        bBound = rkHandlePolicy.HandleIsType(uitypeID, auiCObjHandle);
                    spType = spType->spParent;
                }
                if (!bBound)
                    apObj->SetHandle(rkHandlePolicy.EmptyHandle());
            }
        }
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_BindObject

// @f4 0x1427381f0
namespace ns_BSScript_Internal_VirtualMachine_RemoveAllBoundObjects {
// BSScript::Internal::VirtualMachine::RemoveAllBoundObjects (0x1427381f0): unbinds every script attached to a
// native object handle and clears their object references.

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}
        bool operator()(value_type& arValue)
        {
            *pValue = arValue;
            return true;
        }

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline bool RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        return ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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


// Unlinks the key's entry if the functor accepts it.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pEntry = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pEntry->pNext)
        return false;
    entry_type* pPrev = 0;
    while (!(pEntry->kKey == akKey))
    {
        pPrev = pEntry;
        pEntry = pEntry->pNext;
        if (pEntry == this->pSentinel)
            return false;
    }
    if (!arFunctor(pEntry->kValue))
        return false;
    if (pEntry->pNext == this->pSentinel)
    {
        if (pPrev)
            pPrev->pNext = this->pSentinel;
        pEntry->pNext = 0;
    }
    else
    {
        // Pull the next entry of the chain into this bucket, then free its old slot.
        entry_type* pNext = pEntry->pNext;
        entry_type* pHome = &apEntries[typename Traits::hash_policy()(pNext->kKey) & (this->uiCapacity - 1)];
        if (pHome != pEntry)
        {
            entry_type* pWalk = pHome;
            while (pWalk->pNext != pNext)
                pWalk = pWalk->pNext;
            pWalk->pNext = pEntry;
        }
        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
        pNext->pNext = 0;
        if (this->uiGood == (unsigned int)(pNext - apEntries))
            this->uiGood = (unsigned int)(pEntry - apEntries);
    }
    ++this->uiFree;
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine;
    }

    class Object
    {
    private:
        friend class Internal::VirtualMachine;
        void ClearRefVariables();
    };

    namespace Internal
    {
        // A script bound to a native object: the script object, with a flag in the low bit.
        class AttachedScript
        {
        public:
            Object* GetObject() const { return (Object*)(uiData & ~(unsigned __int64)1); }
            void* BSScript_Internal_AttachedScript_scalar_deleting_dtor(unsigned int auiFlags);     // scalar deleting destructor

            unsigned __int64 uiData;
        };
    }
}

// A small array that keeps a single element inline and more on the heap.
template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            kInline.BSScript_Internal_AttachedScript_scalar_deleting_dtor(0);
    }

    unsigned int size() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return (uiSize > 1 ? pHeap : &kInline)[auiIndex]; }
    void Clear();

    unsigned int uiSize;    // 00
    union
    {
        T* pHeap;
        T kInline;
    };                      // 08
};

namespace BSScript
{
    namespace Internal
    {
        class VirtualMachine
        {
        public:
            virtual void RemoveAllBoundObjects(unsigned __int64 auiCObjHandle);

            char cPad0008[0xbde0];
            BSSpinLock kAttachedScriptsLock;                                                // bde8
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;   // bdf0 (table at bdf8)
        };
    }
}

// src: PC_PDB_2019 0x1427381f0
void BSScript::Internal::VirtualMachine::RemoveAllBoundObjects(unsigned __int64 auiCObjHandle)
{
    MemoryContextScope kContext(0x16);
    BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
    BSTSmallSharedArray<AttachedScript> attachedScripts;
    if (kAttachedScripts.RemoveAt(auiCObjHandle, attachedScripts))
    {
        for (unsigned int i = 0; i < attachedScripts.size(); ++i)
        {
            Object* pObject = attachedScripts[i].GetObject();
            if (pObject)
                pObject->ClearRefVariables();
        }
        attachedScripts.Clear();
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_RemoveAllBoundObjects

// @f4 0x142738330
namespace ns_BSScript_Internal_VirtualMachine_RemoveAllDiskLoadedBoundObjects {
typedef unsigned __int64 u64;
extern __declspec(thread) unsigned etMemContextS_2;
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, u64, unsigned);
namespace BSScript {
namespace Internal {
class VirtualMachine;
}
class Object {
public:
  void IncRef();

private:
  void ClearRefVariables();
  friend class Internal::VirtualMachine;
};
namespace Internal {
struct AttachedScript {
  u64 bits;
};
extern void *BSTSmartPointer_operator_assign_BSScript_Object(void *, Object *);
extern void *BSScript_Internal_AttachedScript_scalar_deleting_dtor(void *, unsigned);
struct Scripts {
  unsigned count;
  u64 slot;
  AttachedScript *single() { return reinterpret_cast<AttachedScript *>(&slot); }
  AttachedScript *multiple() const {
    return reinterpret_cast<AttachedScript *>(slot);
  }
  Scripts() : count(0) {}
  ~Scripts() {
    if (count == 1)
      BSScript_Internal_AttachedScript_scalar_deleting_dtor(&slot, 0);
  }
  AttachedScript &operator[](unsigned i) {
    return (count > 1 ? multiple() : single())[i];
  }
  __forceinline void AssignOut(const Scripts &o) {
    if (o.count == 1) {
      if (count == 1) {
        u64 raw = o.slot;
        slot &= ~1ull;
        BSTSmartPointer_operator_assign_BSScript_Object(&slot, reinterpret_cast<Object *>(raw & ~1ull));
        slot = raw;
        count = o.count;
        return;
      }
      Object *p = reinterpret_cast<Object *>(o.slot & ~1ull);
      slot = reinterpret_cast<u64>(p);
      if (p)
        p->IncRef();
    } else if (count == 1) {
      BSScript_Internal_AttachedScript_scalar_deleting_dtor(&slot, 0);
    }
    slot = o.slot;
    count = o.count;
  }
};
extern void BSTSmallSharedArray_BSScript_Internal_AttachedScript_RemoveFast(Scripts *, unsigned);
struct Entry {
  u64 key;
  Scripts value;
  Entry *next;
};
struct AlwaysMatchFunctor {};
struct NoOpPreviousValueFunctor {};
struct ScriptMap;
extern bool BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalVirtualMachine_5(ScriptMap *self, Entry *apTable, unsigned hash,
                          const u64 &key, AlwaysMatchFunctor &functor);
extern bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_6(ScriptMap *self, Entry *apTable, unsigned hash,
                          const u64 &key, const Scripts &value,
                          NoOpPreviousValueFunctor &functor);
extern void BSTScatterTableBase_Rehash_BSScriptInternalVirtualMachine_6(ScriptMap *self);

struct ScriptMap {
  static unsigned Hash(u64 key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
    return hash;
  }
  unsigned tableFlags, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  __forceinline Entry *Find(u64 key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
    Entry *match = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  __forceinline bool Get(u64 key, Scripts &out) {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      out.AssignOut(e->value);
    return hit;
  }
  __forceinline void Erase(unsigned hash, const u64 &key) {
    AlwaysMatchFunctor f;
    BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalVirtualMachine_5(this, entries, hash, key, f);
  }
  __forceinline void SetAt(unsigned hash, const u64 &key,
                           const Scripts &value) {
    NoOpPreviousValueFunctor f;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine_6(this, entries, hash, key, value, f))
      BSTScatterTableBase_Rehash_BSScriptInternalVirtualMachine_6(this);
  }
};

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 22; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class VirtualMachine {
public:
  char vmState[0xbde8 - sizeof(void *)];
  BSSpinLock kAttachedScriptsLock;
  void *mapPolicy;
  ScriptMap kAttachedScripts;
  virtual void RemoveAllDiskLoadedBoundObjects(u64 auiCObjHandle);
};
// src: PC_PDB_2019 0x142738330
void VirtualMachine::RemoveAllDiskLoadedBoundObjects(u64 auiCObjHandle) {
  u64 handle = auiCObjHandle;
  BSAutoLock<BSSpinLock> lock(kAttachedScriptsLock);
  Scripts kscriptList;
  if (kAttachedScripts.Get(handle, kscriptList)) {
    MemoryContext context;
    for (unsigned i = 0; i < kscriptList.count;) {
      if (kscriptList[i].bits & 1) {
        reinterpret_cast<Object *>(kscriptList[i].bits & ~1ull)
            ->ClearRefVariables();
        BSTSmallSharedArray_BSScript_Internal_AttachedScript_RemoveFast(&kscriptList, i);
      } else
        ++i;
    }
    if (kscriptList.count == 0)
      kAttachedScripts.Erase(ScriptMap::Hash(handle), auiCObjHandle);
    else
      kAttachedScripts.SetAt(ScriptMap::Hash(handle), auiCObjHandle,
                             kscriptList);
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_RemoveAllDiskLoadedBoundObjects

// @f4 0x1427385c0
namespace ns_BSScript_Internal_VirtualMachine_HandleCObjectDeletion {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal { class VirtualMachine; }

    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 auiHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 auiHandle, unsigned int& arType) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 auiHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 auiHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 auiHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
    };

    class Object
    {
    public:
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        ~Object();
        unsigned int DecRef();
        bool GetInUse(unsigned int auiRefCount) const;

    private:
        friend class Internal::VirtualMachine;
        void SetHandle(unsigned __int64 auiHandle);
    };

    namespace Internal
    {
        class EventRelay;

        // A bound script: a smart pointer to the script object; the low pointer bit is a flag.
        class AttachedScript : public BSTSmartPointer<Object>
        {
        public:
            ~AttachedScript() { pPtr = reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pPtr) & ~1ull); }
            Object* Get() const { return reinterpret_cast<Object*>(reinterpret_cast<unsigned __int64>(pPtr) & ~1ull); }
        };
    }
}

template <class T>
class BSTSmallSharedArray
{
public:
    BSTSmallSharedArray() : uiSize(0) {}
    ~BSTSmallSharedArray()
    {
        if (uiSize == 1)
            reinterpret_cast<T*>(cLocalBuffer)->~T();
    }

    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arRhs);
    void Clear();

    unsigned int GetSize() const { return uiSize; }
    T& operator[](unsigned int auiIndex) { return (uiSize > 1 ? pHeapBuffer : reinterpret_cast<T*>(cLocalBuffer))[auiIndex]; }

    unsigned int uiSize;
    union
    {
        T* pHeapBuffer;
        char cLocalBuffer[sizeof(T)];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    unsigned int Add(U aValue);
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    ~BSTScatterTableEntry();

    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const K& akKey) const
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, akKey, 0);
        return uiCRC;
    }
};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchFunctor
    {
        bool operator()(value_type&) const { return true; }
    };
    struct AlwaysMatchExtractValueFunctor
    {
        bool operator()(value_type& arValue) const
        {
            *pValueStore = arValue;
            return true;
        }

        value_type* pValueStore;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& afMatch)
    {
        bool bRemoved = false;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry->pNext) {
                entry_type* pPrev = 0;
                do {
                    if (pEntry->key == akKey) {
                        if (afMatch(pEntry->value)) {
                            bRemoved = true;
                            entry_type* pNext = pEntry->pNext;
                            if (pNext == pTerminator) {
                                if (pPrev)
                                    pPrev->pNext = pTerminator;
                                pEntry->~entry_type();
                            } else {
                                pEntry->~entry_type();
                                memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                                pNext->pNext = 0;
                            }
                            ++uiFree;
                        }
                        break;
                    }
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                } while (pEntry != pTerminator);
            }
        }
        return bRemoved;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;

    bool RemoveImpl(const key_type& akKey)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::AlwaysMatchFunctor kMatch;
        return this->ConditionalRemoveAt(pTable, uiHash, akKey, kMatch);
    }

    bool RemoveAtImpl(const key_type& akKey, value_type& arValue)
    {
        const unsigned int uiHash = this->hash_policy_type::operator()(akKey);
        typename BSTScatterTableKernel<Traits>::AlwaysMatchExtractValueFunctor kMatch = { &arValue };
        return this->ConditionalRemoveAt(pTable, uiHash, akKey, kMatch);
    }

    typename Traits::entry_type* pTable;
};

template <class K, class V>
struct BSTDefaultScatterTable
{
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> entry_type;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<entry_type>, 8> > type;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap
{
public:
    bool Remove(const K& akKey) { return kTable.RemoveImpl(akKey); }
    bool RemoveAt(const K& akKey, V& arValue) { return kTable.RemoveAtImpl(akKey, arValue); }

    unsigned __int64 uiUnknown00;
    typename Table<K, V>::type kTable;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();

        unsigned int uiRefCount;
    };

    class IVMObjectBindInterface
    {
    public:
        virtual ~IVMObjectBindInterface();
        virtual void Unknown08();
        virtual void Unknown10();
        virtual void Unknown18();
        virtual void Unknown20();
        virtual void RemoveAllBoundObjects(unsigned __int64 auiCObjHandle) = 0;
        virtual void HandleCObjectDeletion(unsigned __int64 auiCObjHandle) = 0;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
        {
        public:
            virtual void HandleCObjectDeletion(unsigned __int64 auiCObjHandle);

            char cUnmodelled18[0x90 - 0x18];   // the other interface bases, the event source, rkErrorLogger, rkMemoryPagePolicy
            IObjectHandlePolicy& rkHandlePolicy;
            char cUnmodelled98[0xbdf8 - 0x98];   // rkObjectBindPolicy to eFreezeState
            BSSpinLock kAttachedScriptsLock;
            BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript>, BSTDefaultScatterTable> kAttachedScripts;
            unsigned int uiNextObjectToClean;
            unsigned __int64 NextAttachedObjToClean;
            BSTArray<BSTSmartPointer<Object>, BSTArrayHeapAllocator> kDetachedScripts;
            char cUnmodelledBE58[0xbfb0 - 0xbe58];   // StructsLock to kQueuedUnbinds
            BSSpinLock kEventRelayLock;
            BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay>, BSTDefaultScatterTable> kEventRelays;
        };
    }
}

// src: PC_PDB_2019 0x1427385c0
void BSScript::Internal::VirtualMachine::HandleCObjectDeletion(unsigned __int64 auiCObjHandle)
{
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(20), false, 0, 0);
    {
        BSAutoLock<BSSpinLock> kLock(kAttachedScriptsLock);
        BSTSmallSharedArray<AttachedScript> kscriptList;
        if (kAttachedScripts.RemoveAt(auiCObjHandle, kscriptList)) {
            const unsigned __int64 uiEmptyHandle = rkHandlePolicy.EmptyHandle();
            for (unsigned int i = 0; i < kscriptList.GetSize(); ++i) {
                Object* pObject = kscriptList[i].Get();
                if (pObject && pObject->GetInUse(0)) {
                    pObject->SetHandle(uiEmptyHandle);
                    kDetachedScripts.Add(pObject);
                }
            }
            kscriptList.Clear();
        }
    }

    const unsigned long uiThread = GetCurrentThreadId();
    if (kEventRelayLock.owningThread == uiThread) {
        _InterlockedIncrement((long*)&kEventRelayLock.lockCount);
    } else {
        unsigned int uiSpins = 0;
        while (_InterlockedCompareExchange((long*)&kEventRelayLock.lockCount, 1, 0) != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        kEventRelayLock.owningThread = uiThread;
        _mm_mfence();
    }
    kEventRelays.Remove(auiCObjHandle);
    kEventRelayLock.Unlock();
}
}   // namespace ns_BSScript_Internal_VirtualMachine_HandleCObjectDeletion

// @f4 0x142739080
namespace ns_BSScript_Internal_VirtualMachine_CreateObject_BSScriptInternalVirtualMachine_3 {
extern __declspec(thread) int32_t etMemContextS_2;
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }
    int32_t saved;
};

struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); }
};

// src: PC_PDB_2019 0x142739080 BSScript::Internal::VirtualMachine::CreateObject

class BSFixedString;
struct BSTSmartPointerIntrusiveRefCount {};
template<class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        T* p = pPtr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
            delete p;
    }
    const BSTSmartPointer& operator=(T* p) throw();
    T* pPtr;
};

namespace BSScript {
struct IObjectHandlePolicy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual unsigned __int64 EmptyHandle() const throw();
};
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo() throw();
    unsigned int GetVariableCount() const throw();
    volatile long refCount;
};
class Object;
class ObjectBindPolicy {
public:
    void BindObject(const BSTSmartPointer<Object>& arObj, unsigned __int64 aHandle) throw();
};
namespace Internal { class VirtualMachine; }
class Object {
    friend class Internal::VirtualMachine;
    Object(const BSTSmartPointer<ObjectTypeInfo>& arType, IObjectHandlePolicy& arPolicy, unsigned int auiProps) throw();
    void Construct() throw();
public:
    ~Object() throw();
    unsigned int DecRef() throw();
    static void* operator new(size_t, unsigned int auiVars) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(((unsigned __int64)auiVars + 3) << 4, 0, false);
    }
    static void operator delete(void* p) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemAccess::Update();
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};
class IVirtualMachine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool GetScriptObjectType(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& arType) throw();
    volatile unsigned int uiRefCount;
};
class IVMObjectBindInterface {
public:
    virtual bool CreateObject(const BSFixedString& asObjectTypeName, unsigned int auiPropertiesLeftToInit, BSTSmartPointer<Object>& arNewObj) = 0;
};
namespace Internal {
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface {
public:
    virtual bool CreateObject(const BSFixedString& asObjectTypeName, unsigned int auiPropertiesLeftToInit, BSTSmartPointer<Object>& arNewObj);
    char pad[0x90 - 0x18];
    IObjectHandlePolicy* rkHandlePolicy;   // 0x90
    ObjectBindPolicy* rkObjectBindPolicy;  // 0x98
};

bool VirtualMachine::CreateObject(const BSFixedString& asObjectTypeName, unsigned int auiPropertiesLeftToInit, BSTSmartPointer<Object>& arNewObj)
{
    MemoryContextScope scope(0x14);
    if (Object* pOld = arNewObj.pPtr) {
        arNewObj.pPtr = 0;
        if (pOld->DecRef() == 0)
            delete pOld;
    }
    bool result;
    {
        BSTSmartPointer<ObjectTypeInfo> spType;
        result = GetScriptObjectType(asObjectTypeName, spType);
        if (result) {
            arNewObj = new (spType.pPtr->GetVariableCount()) Object(spType, *rkHandlePolicy, auiPropertiesLeftToInit);
            if (arNewObj.pPtr) {
                rkObjectBindPolicy->BindObject(arNewObj, rkHandlePolicy->EmptyHandle());
                arNewObj.pPtr->Construct();
            } else {
                result = false;
            }
        }
    }
    scope.Restore();
    return result;
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateObject_BSScriptInternalVirtualMachine_3

// @f4 0x14273b2d0
namespace ns_BSScript_Internal_VirtualMachine_CleanupLoad {
extern __declspec(thread) int etMemContextS_2;

struct MemoryContextScope
{
    int saved;
    MemoryContextScope(int aContext) : saved(etMemContextS_2) { etMemContextS_2 = aContext; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
};

namespace BSScript
{
class Object;

class Struct
{
public:
    ~Struct();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    volatile long iRefCount;
};

class Array
{
public:
    ~Array();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    volatile long iRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            delete p;
    }

    T* pObject;
};

namespace Internal
{
class ReadableStringTable
{
public:
    void Clear();
    void* pData[3];
};

class ReadableTypeTable
{
public:
    void Clear();
    void* pData[2];
};

struct LoadedArrayEntry
{
    BSTSmartPointer<Array> spArray;
    uint64_t uiData;
};
}
}

void BSTScatterTableKernel_NoOpFunctor_u_int64_u_int64_BSScriptInternalVirtualMachine(const uint64_t& akKey, const uint64_t& akValue);
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_9(const uint64_t& akKey, const BSScript::BSTSmartPointer<BSScript::Struct>& akValue);
void BSTScatterTableKernel_NoOpFunctor_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry(const uint64_t& akKey, const BSScript::Internal::LoadedArrayEntry& akValue);
void BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_8(const uint64_t& akKey, const BSScript::BSTSmartPointer<BSScript::Object>& akValue);

template <class V>
struct ScatterEntry
{
    uint64_t key;
    V value;
    ScatterEntry* pNext;
    ~ScatterEntry() { pNext = 0; }
};

template <class V, void (*Functor)(const uint64_t&, const V&)>
class LoadScatterTable
{
public:
    typedef ScatterEntry<V> Entry;
    __forceinline void Clear()
    {
        Entry* pEntry = pTable;
        if (pEntry)
        {
            uint32_t count = uiSize;
            while (count)
            {
                --count;
                if (pEntry->pNext)
                {
                    Functor(pEntry->key, pEntry->value);
                    pEntry->~Entry();

                }
                ++pEntry;
            }
        }
        else
        {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    uint64_t uiPad00;
    uint32_t uiPad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pTable;
};

class ObjectLoadTableBase
{
public:
    void BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_10(void (*apFunctor)(const uint64_t&, const BSScript::BSTSmartPointer<BSScript::Object>&), bool abRelease);
    uint8_t pData[0x28];
};

class ObjectLoadTable
{
public:
    uint64_t uiPad00;
    ObjectLoadTableBase kBase;
};

namespace BSScript
{
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    uint32_t uiRefCount;
};

class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void CleanupLoad() = 0;
};

class IVMDebugInterface
{
public:
    virtual ~IVMDebugInterface();
};

namespace Internal
{
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface
{
public:
    virtual void CleanupLoad();

private:
    void ForceFullGarbageCollection();

    uint8_t pad28[0xbec8 - 0x28];
    BSSpinLock LoadTableLock;
    ObjectLoadTable LoadTable;
    LoadScatterTable<uint64_t, BSTScatterTableKernel_NoOpFunctor_u_int64_u_int64_BSScriptInternalVirtualMachine> LoadHandlesTable;
    LoadScatterTable<BSTSmartPointer<Struct>, BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_9> StructLoadTable;
    LoadScatterTable<LoadedArrayEntry, BSTScatterTableKernel_NoOpFunctor_u_int64_BSScript_Internal_VirtualMachine_LoadedArrayEntry> ArrayLoadTable;
    uint8_t padbf90[0xc010 - 0xbf90];
    ReadableStringTable kReadableStringTable;
    void* kWritableTypeTable[2];
    ReadableTypeTable kReadableTypeTable;
};
}
}

// src: PC_PDB_2019 0x14273b2d0
void BSScript::Internal::VirtualMachine::CleanupLoad()
{
    MemoryContextScope scope(0x12);
    kReadableStringTable.Clear();
    kReadableTypeTable.Clear();
    {
        BSAutoLock<BSSpinLock> lock(LoadTableLock);
        LoadTable.kBase.BSTScatterTableBase_KillTable_BSScriptInternalVirtualMachine_10(BSTScatterTableKernel_NoOpFunctor_BSScriptInternalVirtualMachine_8, false);
        LoadHandlesTable.Clear();
        StructLoadTable.Clear();
        ArrayLoadTable.Clear();
    }
    ForceFullGarbageCollection();
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CleanupLoad

// @f4 0x14273c3b0
namespace ns_BSScript_Internal_VirtualMachine_GetObjectBySaveHandle_BSScriptInternalVirtualMachine {
namespace BSScript { class Object; namespace Internal { class VirtualMachine; } }

class MemoryManager {
    friend class BSScript::Object;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

namespace BSScript {
class Object {
public:
    ~Object();
    uint32_t DecRef();
    void operator delete(void* a_memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(a_memory, false);
    }

};
}

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (old->DecRef() == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

template <class Traits>
class BSTScatterTableBase {
    friend class BSScript::Internal::VirtualMachine;

protected:
    bool GetAtImpl(const unsigned __int64& a_key, ObjectPtr& a_value) const;

public:
    uint8_t unk00[0x30];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, ObjectPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, ObjectPtr, BSTScatterTableDefaultKVStorage> >, 8> > ObjectTable;

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    virtual bool GetObjectBySaveHandle(unsigned __int64 auiHandle, ObjectPtr& arObj) const;

    uint8_t unk0008[0xbeb0 - 8];
    mutable BSSpinLock objectLock;                 // +0xbeb0
    uint8_t unkbeb8[0xbec0 - 0xbeb8];
    ObjectTable objects;         // +0xbec0
};
} }

// src: PC_PDB_2019 0x14273c3b0
// Looks the object up by its save handle (the result is cleared first), under the object lock.
bool BSScript::Internal::VirtualMachine::GetObjectBySaveHandle(unsigned __int64 auiHandle, ObjectPtr& arObj) const
{
    BSAutoLock<BSSpinLock> guard(objectLock);
    arObj.Reset();
    return objects.GetAtImpl(auiHandle, arObj);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetObjectBySaveHandle_BSScriptInternalVirtualMachine

// @f4 0x14273c490
namespace ns_BSScript_Internal_VirtualMachine_GetObjectBySaveHandle_BSScriptInternalVirtualMachine_2 {
namespace BSStringPool {
class Entry;
}
class BSFixedString {
public:
  BSStringPool::Entry *pData;
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  const char *QString() const;
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, uint64_t, unsigned);
}
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *object = ptr;
    if (object && !object->DecRef())
      delete object;
  }
  const BSTSmartPointer &operator=(const BSTSmartPointer &);
};
namespace BSScript {
class Object {
public:
  unsigned DecRef();
  ~Object();
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
class ObjectTypeInfo {
public:
  uint64_t referenceData[2];
  BSFixedString name;
};
class TypeInfo {
public:
  enum RawType { None, ObjectType };
  RawType GetRawType() const;
  ObjectTypeInfo *GetObjectTypeInfo() const;
};
class IObjectHandlePolicy {
public:
  struct Methods {
    void *beforeEmptyHandle[6];
    uint64_t (*EmptyHandle)(const IObjectHandlePolicy *);
  } *methods;
};
class ICachedErrorMessage;
typedef BSTSmartPointer<Object> ObjectPtr;
class IVirtualMachine {
public:
  virtual ~IVirtualMachine();
  uint64_t refCount;
  virtual void vmSlot1() = 0;
  virtual void vmSlot2() = 0;
  virtual void vmSlot3() = 0;
  virtual void vmSlot4() = 0;
  virtual void vmSlot5() = 0;
  virtual void vmSlot6() = 0;
  virtual void vmSlot7() = 0;
  virtual void vmSlot8() = 0;
  virtual void vmSlot9() = 0;
  virtual void vmSlot10() = 0;
  virtual void vmSlot11() = 0;
  virtual void vmSlot12() = 0;
  virtual void vmSlot13() = 0;
  virtual void vmSlot14() = 0;
  virtual void vmSlot15() = 0;
  virtual void vmSlot16() = 0;
  virtual void vmSlot17() = 0;
  virtual void vmSlot18() = 0;
  virtual void vmSlot19() = 0;
  virtual void vmSlot20() = 0;
  virtual void vmSlot21() = 0;
  virtual void vmSlot22() = 0;
  virtual void vmSlot23() = 0;
  virtual void vmSlot24() = 0;
  virtual void vmSlot25() = 0;
  virtual void vmSlot26() = 0;
  virtual void vmSlot27() = 0;
  virtual void vmSlot28() = 0;
  virtual void vmSlot29() = 0;
  virtual void vmSlot30() = 0;
  virtual bool FindBoundObject(uint64_t, const char *, bool, ObjectPtr &,
                               bool) const = 0;
  virtual void vmSlot32() = 0;
  virtual void vmSlot33() = 0;
  virtual void vmSlot34() = 0;
  virtual void vmSlot35() = 0;
  virtual void vmSlot36() = 0;
  virtual void vmSlot37() = 0;
  virtual void vmSlot38() = 0;
  virtual void vmSlot39() = 0;
  virtual void vmSlot40() = 0;
  virtual void vmSlot41() = 0;
  virtual void vmSlot42() = 0;
  virtual void vmSlot43() = 0;
  virtual void vmSlot44() = 0;
  virtual void vmSlot45() = 0;
  virtual void vmSlot46() = 0;
  virtual void vmSlot47() = 0;
  virtual void vmSlot48() = 0;
  virtual void vmSlot49() = 0;
  virtual void vmSlot50() = 0;
  virtual void vmSlot51() = 0;
  virtual void vmSlot52() = 0;
  virtual void vmSlot53() = 0;
  virtual void vmSlot54() = 0;
  virtual void vmSlot55() = 0;
  virtual void vmSlot56() = 0;
  virtual void vmSlot57() = 0;
  virtual void vmSlot58() = 0;
  virtual void vmSlot59() = 0;
  virtual void vmSlot60() = 0;
  virtual void PostCachedErrorToLogger(const ICachedErrorMessage &,
                                       int) const = 0;
};
class IVMObjectBindInterface {
public:
  virtual ~IVMObjectBindInterface();
};
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
  virtual void saveSlot1() = 0;
  virtual void saveSlot2() = 0;
  virtual void saveSlot3() = 0;
  virtual void saveSlot4() = 0;
  virtual void saveSlot5() = 0;
  virtual void saveSlot6() = 0;
  virtual void saveSlot7() = 0;
  virtual void saveSlot8() = 0;
  virtual void saveSlot9() = 0;
  virtual bool GetObjectBySaveHandle(uint64_t, ObjectPtr &) const = 0;
  virtual bool GetObjectBySaveHandle(uint64_t, const TypeInfo &,
                                     ObjectPtr &) const = 0;
};
extern void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage *);
class ICachedErrorMessage {
public:
  const void *vtable;
  ICachedErrorMessage();

  ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
};
namespace Internal {
class VirtualMachine;
struct SubstitutedObjectMessage {
  const VirtualMachine *vm;
  const uint64_t *objectHandle, *saveHandle;
  const BSFixedString *typeName;
};
extern const char BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_vftable;
class SubstitutionMessageBase : public ICachedErrorMessage {
public:
  SubstitutionMessageBase() { vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_9605dbb6_vftable; }
};
class CachedSubstitutionMessage : public SubstitutionMessageBase {
public:
  const SubstitutedObjectMessage *message;
  BSFixedString cache;
  CachedSubstitutionMessage(const SubstitutedObjectMessage &m) : message(&m) {}
};

struct SaveHandleTable {
  struct Entry {
    uint64_t key, value;
    Entry *next;
  };
  char hashPolicy[12];
  unsigned capacity, free, good;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool GetAt(const uint64_t &key, uint64_t &out) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *slot = entries + (hash & (capacity - 1));
      if (slot && slot->next) {
        do {
          if (slot->key == key) {
            found = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
      }
    }
    Entry *result = 0;
    if (found)
      result = found;
    bool exists = result != 0;
    if (exists)
      out = result->value;
    return exists;
  }
};
class VirtualMachine : public IVirtualMachine,
                       public IVMObjectBindInterface,
                       public IVMSaveLoadInterface {
public:
  char runtimeInterfaces[0x90 - 0x20];
  IObjectHandlePolicy &rkHandlePolicy;
  char runtimeState[0xbec8 - 0x98];
  mutable BSSpinLock LoadTableLock;
  char LoadTable[0x30];
  SaveHandleTable LoadHandlesTable;
  bool GetObjectBySaveHandle(uint64_t, const TypeInfo &, ObjectPtr &) const;
  using IVMSaveLoadInterface::GetObjectBySaveHandle;
};
// src: PC_PDB_2019 0x14273c490
bool VirtualMachine::GetObjectBySaveHandle(uint64_t aHandle,
                                           const TypeInfo &aDesiredType,
                                           ObjectPtr &arObj) const {
  bool found = GetObjectBySaveHandle(aHandle, arObj);
  if (!found && aDesiredType.GetRawType() == TypeInfo::ObjectType) {
    ObjectTypeInfo *type = aDesiredType.GetObjectTypeInfo();
    if (type) {
      uint64_t empty = rkHandlePolicy.methods->EmptyHandle(&rkHandlePolicy);
      uint64_t cobjHandle = empty;
      {
        BSAutoLock<BSSpinLock> lock(LoadTableLock);
        LoadHandlesTable.GetAt(aHandle, cobjHandle);
      }
      if (cobjHandle != empty) {
        BSFixedString typeName(type->name);
        ObjectPtr spsubstituteObj;
        const char *name = typeName.QString();
        if (FindBoundObject(cobjHandle, name, false, spsubstituteObj, false)) {
          found = true;
          arObj = spsubstituteObj;
          SubstitutedObjectMessage message = {this, &cobjHandle, &aHandle,
                                              &typeName};
          CachedSubstitutionMessage error(message);
          PostCachedErrorToLogger(error, 1);
        }
      }
    }
  }
  return found;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_GetObjectBySaveHandle_BSScriptInternalVirtualMachine_2

// @f4 0x14273c740
namespace ns_BSScript_Internal_VirtualMachine_GetStructBySaveHandle {
namespace BSScript { class Struct; namespace Internal { class VirtualMachine; } }

class MemoryManager {
    friend class BSScript::Struct;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

namespace BSScript {
class Struct {
public:
    ~Struct();
    void operator delete(void* a_memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(a_memory, false);
    }

    volatile long refCount;
};
}

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSScript::Struct, BSTSmartPointerIntrusiveRefCount> StructPtr;

template <class Traits>
class BSTScatterTableBase {
    friend class BSScript::Internal::VirtualMachine;

protected:
    bool GetAtImpl(const unsigned __int64& a_key, StructPtr& a_value) const;

public:
    uint8_t unk00[0x30];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, StructPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, StructPtr, BSTScatterTableDefaultKVStorage> >, 8> > StructTable;

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    virtual bool GetStructBySaveHandle(unsigned __int64 auiHandle, StructPtr& arpStruct) const;

    uint8_t unk0008[0xbeb0 - 8];
    mutable BSSpinLock structLock;                 // +0xbeb0
    uint8_t unkbeb8[0xbf20 - 0xbeb8];
    StructTable structs;         // +0xbf20
};
} }

// src: PC_PDB_2019 0x14273c740
// Looks the struct up by its handle (the result is cleared first), under the struct lock.
bool BSScript::Internal::VirtualMachine::GetStructBySaveHandle(unsigned __int64 auiHandle, StructPtr& arpStruct) const
{
    BSAutoLock<BSSpinLock> guard(structLock);
    arpStruct.Reset();
    return structs.GetAtImpl(auiHandle, arpStruct);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetStructBySaveHandle

// @f4 0x14273c830
namespace ns_BSScript_Internal_VirtualMachine_GetArrayBySaveHandle {
// BSScript::Internal::VirtualMachine::GetArrayBySaveHandle (0x14273c830): finds an array loaded from a save by its
// save handle.

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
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

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    // Lets go of the object, deleting it with its last reference.
    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            if (!_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
    }

    BSTSmartPointer() : pPtr(0) {}
    __forceinline ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        T* pNew = arRhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSScript
{
    class Array
    {
    public:
        ~Array();
        long DecRef() { return _InterlockedDecrement(&uiRefCount); }

        void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

        volatile long uiRefCount;   // 00
    };

    namespace Internal
    {
        class VirtualMachine
        {
        public:
            // An array read from a save, waiting to be linked.
            struct LoadedArrayEntry
            {
                LoadedArrayEntry() : uiCount(0) {}

                BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> spArray;  // 00
                unsigned int uiCount;                                               // 08
            };

            virtual bool GetArrayBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arArray) const;

            char cPad0008[0xbea8];
            mutable BSSpinLock LoadTableLock;                                       // beb0
            char cPadbeb8[0x90];
            BSTHashMap<unsigned __int64, LoadedArrayEntry> ArrayLoadTable;          // bf48 (table at bf50)
        };
    }
}

// src: PC_PDB_2019 0x14273c830
bool BSScript::Internal::VirtualMachine::GetArrayBySaveHandle(unsigned __int64 auiHandle, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arArray) const
{
    BSAutoLock<BSSpinLock> kLock(LoadTableLock);
    LoadedArrayEntry arrayEntry;
    const bool bFound = ArrayLoadTable.GetValue(auiHandle, arrayEntry);
    arArray = arrayEntry.spArray;
    return bFound;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetArrayBySaveHandle

// @f4 0x14273c9e0
namespace ns_BSScript_Internal_VirtualMachine_GetStackByID {
namespace BSScript { class Stack; namespace Internal { class VirtualMachine; } }

class MemoryManager {
    friend class BSScript::Stack;

protected:
    static void UpdateInitState(char* a_manager, uint32_t* a_state);

public:
    void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

namespace BSScript {
class Stack {
public:
    ~Stack();
    void operator delete(void* a_memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(a_memory, false);
    }

    volatile long refCount;
};
}

struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S, class H, class A, unsigned N> struct BSTScatterTableTraits;

template <class T, class RefManager>
class BSTSmartPointer {
public:
    void Reset()
    {
        T* old = ptr;
        if (old) {
            ptr = 0;
            if (_InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
    }

    T* ptr;
};

typedef BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> StackPtr;

template <class Traits>
class BSTScatterTableBase {
    friend class BSScript::Internal::VirtualMachine;

protected:
    bool GetAtImpl(const unsigned int& a_key, StackPtr& a_value) const;

public:
    uint8_t unk00[0x30];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, StackPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, StackPtr, BSTScatterTableDefaultKVStorage> >, 8> > StackTable;

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    virtual bool GetStackByID(unsigned int auiStackID, StackPtr& arStack) const;

    uint8_t unk0008[0xbd40 - 8];
    mutable BSSpinLock stackLock;                 // +0xbd40
    uint8_t unkbd48[0xbd50 - 0xbd48];
    StackTable stacks;         // +0xbd50
};
} }

// src: PC_PDB_2019 0x14273c9e0
// Looks the struct up by its handle (the result is cleared first), under the struct lock.
bool BSScript::Internal::VirtualMachine::GetStackByID(unsigned int auiStackID, StackPtr& arStack) const
{
    BSAutoLock<BSSpinLock> guard(stackLock);
    arStack.Reset();
    return stacks.GetAtImpl(auiStackID, arStack);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetStackByID

// @f4 0x14273cb10
namespace ns_BSScript_Internal_VirtualMachine_CreateEmptyTasklet {
extern __declspec(thread) int etMemContextS_2;
struct Context { int previous;Context(int value):previous(etMemContextS_2){etMemContextS_2=value;}~Context(){etMemContextS_2=previous;} };

extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;

struct Created_BSScript_Internal_CodeTasklet_ctor {virtual void Destroy(unsigned);long count;char rest[0x44];Created_BSScript_Internal_CodeTasklet_ctor(void*,void*,void*);static void* operator new(size_t size){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(size,0,false);}};
struct Owner_BSScript_Internal_VirtualMachine_CreateEmptyTasklet {char first[0x68];void* context;bool BSScript_Internal_VirtualMachine_CreateEmptyTasklet(void*,Created_BSScript_Internal_CodeTasklet_ctor**);};
bool Owner_BSScript_Internal_VirtualMachine_CreateEmptyTasklet::BSScript_Internal_VirtualMachine_CreateEmptyTasklet(void* arg,Created_BSScript_Internal_CodeTasklet_ctor** output){Context scope(0x13);Created_BSScript_Internal_CodeTasklet_ctor* result=new Created_BSScript_Internal_CodeTasklet_ctor(arg,reinterpret_cast<char*>(this)-0x18,context);Created_BSScript_Internal_CodeTasklet_ctor* old=*output;if(result!=old){if(result)_InterlockedIncrement(&result->count);*output=result;if(old && !_InterlockedDecrement(&old->count))old->Destroy(1);}return true;}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateEmptyTasklet

// @f4 0x14273d730
namespace ns_BSScript_Internal_VirtualMachine_GetStaticFunction {
// Stand-ins for the engine's smart pointer and its intrusive reference policy (not in the shared headers yet).
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {

class BSFixedString {
public:
    const char* handle;
};

class IFunction {
public:
    virtual ~IFunction();
    volatile long refCount;
};

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    volatile long refCount;
};

namespace Internal {

class VirtualMachine {
public:
    bool GetStaticFunction(const char* asObjectName, const char* asFunctionName,
                           BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObj,
                           BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc);

private:
    char earlierMembers[192];
    BSSpinLock kTypeInfoLock;
};

}  // namespace Internal
}  // namespace BSScript

// The callees: the string constructor returns the address of the string it built.
BSScript::BSFixedString* BSFixedString_ctor_char(BSScript::BSFixedString* self, const char* text);
void BSFixedString_dtor(BSScript::BSFixedString* self);
bool BSScript_Internal_VirtualMachine_GetObjectTypeImpl(BSScript::Internal::VirtualMachine* self, const BSScript::BSFixedString& name,
                   BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObj);
bool BSScript_ObjectTypeInfo_GetStaticFunction(const BSScript::ObjectTypeInfo* self, const BSScript::BSFixedString& name,
                   BSTSmartPointer<BSScript::IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc, bool found);

// src: PC_PDB_2019 0x14273d730
bool BSScript::Internal::VirtualMachine::GetStaticFunction(const char* asObjectName, const char* asFunctionName,
                                                           BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& apObj,
                                                           BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& apFunc)
{
    bool result = true;
    BSAutoLock<BSSpinLock> lock(kTypeInfoLock);
    BSFixedString objectName;
    BSFixedString* objectNameRef = BSFixedString_ctor_char(&objectName, asObjectName);
    bool objectFound = BSScript_Internal_VirtualMachine_GetObjectTypeImpl(this, *objectNameRef, apObj);
    BSFixedString_dtor(&objectName);
    if (objectFound)
    {
        ObjectTypeInfo* typeInfo = apObj.pPtr;
        BSFixedString functionName;
        BSFixedString* functionNameRef = BSFixedString_ctor_char(&functionName, asFunctionName);
        BSScript_ObjectTypeInfo_GetStaticFunction(typeInfo, *functionNameRef, apFunc, result);
        BSFixedString_dtor(&functionName);
        if (apFunc.pPtr == 0)
            result = false;
    }
    else
    {
        ObjectTypeInfo* oldObject = apObj.pPtr;
        if (oldObject != 0)
        {
            apObj.pPtr = 0;
            if (_InterlockedDecrement(&oldObject->refCount) == 0)
                delete oldObject;
        }
        IFunction* oldFunction = apFunc.pPtr;
        if (oldFunction != 0)
        {
            apFunc.pPtr = 0;
            if (_InterlockedDecrement(&oldFunction->refCount) == 0)
                delete oldFunction;
        }
        result = false;
    }
    return result;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_GetStaticFunction

// @f4 0x14273db60
namespace ns_BSScript_Internal_VirtualMachine_QueueFunctionCall {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  explicit MemoryContext(unsigned id) : saved(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() { etMemContextS_2 = saved; }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (ptr)
      ptr->IncRef();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};
namespace BSScript {
class Stack {
public:
  long refCount;
  char pageData[84];
  unsigned uiFrames;
  char frameState[36];
  unsigned uiStackID;
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
  ~Stack();
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
namespace Internal {
class IFuncCallQuery {
  long refCount;

public:
  virtual ~IFuncCallQuery();
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
};
struct FunctionMessage {
  enum Type { Return, Call };
  Type eType;
  BSTSmartPointer<Stack> pStack;
  BSTSmartPointer<IFuncCallQuery> pFuncQuery;
  FunctionMessage(Type t, Stack *stack,
                  const BSTSmartPointer<IFuncCallQuery> &q)
      : eType(t), pStack(stack), pFuncQuery(q) {}
};
struct FuncQueue {
  virtual ~FuncQueue();
  virtual bool Push(const FunctionMessage &);
  char queueState[32];
};
struct FuncArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Push(const FunctionMessage &m) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned i = AddUninitialized(allocator, capacity, sizeof(FunctionMessage));
    new (static_cast<FunctionMessage *>(data) + i) FunctionMessage(m);
  }
};
struct ProfilePolicy {
  virtual ~ProfilePolicy();
  virtual void Queue(unsigned stackID, unsigned frames,
                     const BSTSmartPointer<IFuncCallQuery> &query);
};
class VirtualMachine {
  char runtime[176];
  ProfilePolicy *pProfilePolicy;
  char policies[392];
  BSSpinLock kFuncQueueLock;
  char messages[32792];
  FuncQueue kFuncMsgQueue;
  FuncArray kOverflowFuncMsgArray;
  char tasklets[24];
  unsigned uiWaitingFunctionMessages;

public:
  bool QueueFunctionCall(Stack *, const BSTSmartPointer<IFuncCallQuery> &);
};
// src: PC_PDB_2019 0x14273db60
bool VirtualMachine::QueueFunctionCall(
    Stack *apStack, const BSTSmartPointer<IFuncCallQuery> &akQuery) {
  if (pProfilePolicy)
    pProfilePolicy->Queue(apStack->uiStackID, apStack->uiFrames, akQuery);
  MemoryContext context(18);
  bool result;
  {
    BSAutoLock<BSSpinLock> guard(kFuncQueueLock);
    bool queued = kFuncMsgQueue.Push(
        FunctionMessage(FunctionMessage::Call, apStack, akQuery));
    if (!queued) {
      kOverflowFuncMsgArray.Push(
          FunctionMessage(FunctionMessage::Call, apStack, akQuery));
      queued = true;
    }
    ++uiWaitingFunctionMessages;
    result = queued;
  }

  return result;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_QueueFunctionCall

// @f4 0x14273dde0
namespace ns_BSScript_Internal_VirtualMachine_QueueReturn {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  explicit MemoryContext(unsigned id) : saved(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() { etMemContextS_2 = saved; }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  BSTSmartPointer(const BSTSmartPointer &p) : ptr(p.ptr) {
    if (ptr)
      ptr->IncRef();
  }
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && old->DecRef() == 0)
      delete old;
  }
};
namespace BSScript {
class StackFunction {
public:
  virtual ~StackFunction();
  virtual const void *GetName() const;
  virtual const void *GetObjectTypeName() const;
  virtual const void *GetStateName() const;
  long refs;
  void IncRef() { _InterlockedIncrement(&refs); }
  long DecRef() { return _InterlockedDecrement(&refs); }
};
struct StackFrame {
  char links[16];
  StackFunction *pFunction;
  char frameInfo[16];
  char self;
};
class Stack {
public:
  long refCount;
  char pageData[84];
  unsigned uiFrames;
  StackFrame *pFrame;
  char frameState[24];
  unsigned uiStackID;
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
  ~Stack();
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
namespace Internal {
class IFuncCallQuery {
  long refCount;

public:
  virtual ~IFuncCallQuery();
  void IncRef() { _InterlockedIncrement(&refCount); }
  long DecRef() { return _InterlockedDecrement(&refCount); }
};
struct FunctionMessage {
  enum Type { Call = 1, Return };
  Type eType;
  BSTSmartPointer<Stack> pStack;
  BSTSmartPointer<IFuncCallQuery> pFuncQuery;
  FunctionMessage(Type t, Stack *stack,
                  const BSTSmartPointer<IFuncCallQuery> &q)
      : eType(t), pStack(stack), pFuncQuery(q) {}
};
struct FuncQueue {
  virtual ~FuncQueue();
  virtual bool Push(const FunctionMessage &);
  char queueState[32];
};
struct FuncArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Push(const FunctionMessage &m) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    unsigned i = AddUninitialized(allocator, capacity, sizeof(FunctionMessage));
    new (static_cast<FunctionMessage *>(data) + i) FunctionMessage(m);
  }
};
struct ProfilePolicy {
  virtual ~ProfilePolicy();
  virtual void Enter();
  virtual void Exit();
  virtual void QueueReturn(unsigned, unsigned, const void *, const void *,
                           const void *, const void *);
  virtual void Queue(unsigned stackID, unsigned frames,
                     const BSTSmartPointer<IFuncCallQuery> &query);
};
class VirtualMachine {
  char runtime[176];
  ProfilePolicy *pProfilePolicy;
  char policies[392];
  BSSpinLock kFuncQueueLock;
  char messages[32792];
  FuncQueue kFuncMsgQueue;
  FuncArray kOverflowFuncMsgArray;
  char tasklets[24];
  unsigned uiWaitingFunctionMessages;

public:
  bool QueueReturn(Stack *apStack);
};
// src: PC_PDB_2019 0x14273dde0
bool VirtualMachine::QueueReturn(Stack *apStack) {
  if (pProfilePolicy && apStack->pFrame) {
    StackFrame *frame = apStack->pFrame;
    BSTSmartPointer<StackFunction> function(0);
    if (frame->pFunction) {
      function.ptr = frame->pFunction;
      function.ptr->IncRef();
    }
    unsigned frames = apStack->uiFrames, stackID = apStack->uiStackID;
    pProfilePolicy->QueueReturn(
        stackID, frames - 1, &frame->self, function.ptr->GetObjectTypeName(),
        function.ptr->GetStateName(), function.ptr->GetName());
  }
  MemoryContext context(18);
  bool result;
  {
    BSAutoLock<BSSpinLock> guard(kFuncQueueLock);
    bool queued = kFuncMsgQueue.Push(
        FunctionMessage(FunctionMessage::Return, apStack, nullptr));
    if (!queued) {
      kOverflowFuncMsgArray.Push(
          FunctionMessage(FunctionMessage::Return, apStack, nullptr));
      queued = true;
    }
    ++uiWaitingFunctionMessages;
    result = queued;
  }

  return result;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_QueueReturn

// @f4 0x14273faf0
namespace ns_BSScript_Internal_VirtualMachine_TasksToJobs {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase {
public:
    explicit BSTArrayIterator(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

template <class T>
struct PtrArray {
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return BSTArrayIterator<T>(last);
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    T* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

namespace BSJobs {
class JobList {
public:
    void AddJob(void (*a_job)(void*), void* a_data, const char* a_name);
};
}

void BSScript_Internal_VMProcess(void* a_tasklet);

namespace BSScript { namespace Internal {
class CodeTasklet;

class VirtualMachine {
public:
    virtual void TasksToJobs(BSJobs::JobList& arJobList);

    uint8_t unk0008[0x238];
    BSSpinLock lock;                                    // +0x240
    uint8_t unk0248[0x82a0 - 0x248];
    PtrArray<CodeTasklet*> tasks;             // +0x82a0
};
} }

// src: PC_PDB_2019 0x14273faf0
// Hands every waiting tasklet to the job list as a job, then empties the list, under the lock.
void BSScript::Internal::VirtualMachine::TasksToJobs(BSJobs::JobList& arJobList)
{
    BSAutoLock<BSSpinLock> guard(lock);
    for (CodeTasklet* tasklet : tasks) {
        arJobList.AddJob(BSScript_Internal_VMProcess, tasklet, 0);
    }
    tasks.Clear();
}
}   // namespace ns_BSScript_Internal_VirtualMachine_TasksToJobs

// @f4 0x14273fd10
namespace ns_BSScript_Internal_VirtualMachine_ProcessResetQueue {
class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

class MemoryManager {
public:
    void UpdateInitState(unsigned*);
    void Deallocate(void*, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern float BSPrecisionTimer_fFrequencyMS;
extern __declspec(thread) unsigned etMemContextS_2;

namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned DecRef();
    void BSScript_Object_dtor();

    ~Object() { BSScript_Object_dtor(); }
    static void operator delete(void* object)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
};
}

template<class T>
class BSTSmartPointer {
public:
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && object->DecRef() == 0)
            delete object;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (other.ptr != ptr) {
            T* old = ptr;
            T* p = other.ptr;
            if (p)
                p->IncRef();
            ptr = p;
            if (old && old->DecRef() == 0)
                delete old;
        }
        return *this;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* Data() const { return static_cast<T*>(data); }
    __forceinline void EraseSwap(unsigned index)
    {
        unsigned n = 1;
        unsigned avail = size - index - 1;
        if (avail < n)
            n = avail;
        Data()[index].~BSTSmartPointer<BSScript::Object>();
        MoveItems(data, index, size - n, n, 8);
        --size;
    }
};

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned category) : previous(etMemContextS_2) { etMemContextS_2 = category; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

namespace BSScript { namespace Internal {
class VirtualMachine;
}}
extern bool BSScript_Internal_VirtualMachine_AttemptObjectReset(BSScript::Internal::VirtualMachine*, const BSTSmartPointer<BSScript::Object>&);

namespace BSScript { namespace Internal {
class VirtualMachine {
public:
    void ProcessResetQueue(float afTimeBudget);

    char pad0[0xbea8];
    BSSpinLock kObjectResetLock;
    BSTArray<BSTSmartPointer<Object>, BSTArrayHeapAllocator> kObjectsAwaitingReset;
};

// src: PC_PDB_2019 0x14273fd10
void VirtualMachine::ProcessResetQueue(float afTimeBudget)
{
    MemoryContext context(0x12);
    __int64 start = BSPrecisionTimer::GetTimer();
    __int64 budget = (__int64)(BSPrecisionTimer_fFrequencyMS * afTimeBudget);
    BSAutoLock<BSSpinLock> lock(kObjectResetLock);
    unsigned i = 0;
    bool more;
    do {
        BSTSmartPointer<Object> pobj;
        if (i < kObjectsAwaitingReset.size && BSPrecisionTimer::GetTimer() - start <= budget) {
            more = true;
            pobj = kObjectsAwaitingReset.Data()[i];
            if (pobj.ptr) {
                if (BSScript_Internal_VirtualMachine_AttemptObjectReset(this, pobj)) {
                    kObjectsAwaitingReset.EraseSwap(i);
                } else
                    ++i;
            }
        } else
            more = false;
    } while (more);
}
}}
}   // namespace ns_BSScript_Internal_VirtualMachine_ProcessResetQueue

// @f4 0x142740d60
namespace ns_BSScript_Internal_VirtualMachine_ProcessArrayCleanup {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS_2) { etMemContextS_2 = tag; }
    ~MemTagGuard() { etMemContextS_2 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj {
    uint8_t unk00[0xbe80];
    BSSpinLock lock_be80;
    uint64_t u_be88;
    uint64_t u_be90;

    bool TargetFunc(float budget);
};

extern "C" void* string_2478;

extern "C" bool BSScript_Internal_ProcessCleanup_BSScriptInternalVirtualMachine(float budget, uint64_t*, uint64_t*, uint32_t*, void*, Obj*);

bool Obj::TargetFunc(float budget) {
    MemTagGuard tag(0x14);
    LockGuard guard(&lock_be80);
    uint32_t dummy;
    return BSScript_Internal_ProcessCleanup_BSScriptInternalVirtualMachine(budget, &u_be90, &u_be88, &dummy, &string_2478, this);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_ProcessArrayCleanup

// @f4 0x142740e30
namespace ns_BSScript_Internal_VirtualMachine_ProcessStructCleanup {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS_2) { etMemContextS_2 = tag; }
    ~MemTagGuard() { etMemContextS_2 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj {
    uint8_t unk00[0xbe58];
    BSSpinLock lock_be58;
    uint64_t u_be60;
    uint64_t u_be68;

    bool TargetFunc(float budget);
};

extern "C" void* string_3283;

extern "C" bool BSScript_Internal_ProcessCleanup_BSScriptInternalVirtualMachine_3(float budget, uint64_t*, uint64_t*, uint32_t*, void*, Obj*);

bool Obj::TargetFunc(float budget) {
    MemTagGuard tag(0x14);
    LockGuard guard(&lock_be58);
    uint32_t dummy;
    return BSScript_Internal_ProcessCleanup_BSScriptInternalVirtualMachine_3(budget, &u_be68, &u_be60, &dummy, &string_3283, this);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_ProcessStructCleanup

// @f4 0x142740f00
namespace ns_BSScript_Internal_VirtualMachine_ProcessObjectCleanup {
extern __declspec(thread) uint32_t etMemContextS_2;

struct MemTagGuard {
    uint32_t oldTag;
    explicit MemTagGuard(uint32_t tag) : oldTag(etMemContextS_2) { etMemContextS_2 = tag; }
    ~MemTagGuard() { etMemContextS_2 = oldTag; }
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

struct Obj {
    uint8_t unk00[0xbdf8];
    BSSpinLock lock_bdf8;
    uint8_t unk_be00[0x30];
    uint64_t u_be30;
    uint64_t unk_be38;
    uint64_t u_be40;
    uint64_t unk_be48;
    uint32_t u_be50;

    bool TargetFunc(float budget, uint32_t* outCount);
};

extern "C" void* string_397;

extern "C" bool BSScript_Internal_ProcessCleanup_BSScriptInternalVirtualMachine_2(float budget, uint64_t*, uint64_t*, uint32_t*, void*, Obj*);

bool Obj::TargetFunc(float budget, uint32_t* outCount) {
    MemTagGuard tag(0x14);
    LockGuard guard(&lock_bdf8);
    *outCount = u_be50;
    uint32_t dummy;
    return BSScript_Internal_ProcessCleanup_BSScriptInternalVirtualMachine_2(budget, &u_be40, &u_be30, &dummy, &string_397, this);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_ProcessObjectCleanup

// @f4 0x142741940
namespace ns_BSScript_Internal_VirtualMachine_AttemptObjectReset {
extern uint32_t BSTScatterTableKernel_deadbeef_287;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObj) : pPtr(0)
    {
        if (apObj)
        {
            pPtr = apObj;
            apObj->IncRef();
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(0)
    {
        if (arOther.pPtr)
        {
            pPtr = arOther.pPtr;
            pPtr->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
        {
            if (pPtr->DecRef() == 0)
            {
                delete pPtr;
            }
        }
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator()
        : pScrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
        , pTable(0)
    {
    }

    ScrapHeap* pScrapHeap;
    Entry* pTable;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableKernel
{
public:
    BSTScatterTableKernel()
        : uiSize(0)
        , uiFree(0)
        , uiLastFree(0)
        , pSentinel(&BSTScatterTableKernel_deadbeef_287)
    {
    }

    uint32_t uiPadding;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
};

template <class Traits>
class BSTScatterTableBase;

namespace BSScript
{
    class Variable
    {
    public:
        uint64_t type;
        uint64_t value;
    };
}

typedef BSTScatterTableEntry<BSFixedString, BSScript::Variable, BSTScatterTableDefaultKVStorage>
    PropertyValueEntry;

typedef BSTScatterTableTraits<
    BSFixedString,
    BSScript::Variable,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableScrapAllocator<PropertyValueEntry>,
    8> PropertyValueTraits;

template <>
class BSTScatterTableBase<PropertyValueTraits>
    : public BSTScatterTableKernel<PropertyValueTraits>
    , public BSTScatterTableScrapAllocator<PropertyValueEntry>
{
public:
    uint32_t size() const { return uiSize - uiFree; }

protected:
    ~BSTScatterTableBase();
};

struct BSTScrapHashMapHeader
{
    uint64_t header;
};

template <class Key, class Value>
class BSTScrapHashMap : public BSTScrapHashMapHeader, public BSTScatterTableBase<PropertyValueTraits>
{
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        void IncRef() { _InterlockedIncrement(&refCount); }
        long DecRef() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }

        long refCount;
        uint32_t flags;
        BSFixedString kName;
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    class Object
    {
    public:
        uint64_t GetHandle() const;
        bool IsLockedForReset() const { return (flags18 & ~1ull) != 0; }
        BSTSmartPointer<ObjectTypeInfo> GetTypeInfo() const { return spTypeInfo; }
        void UnlockForReset();

        uint64_t header;
        BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
        uint64_t field10;
        uint64_t flags18;

    private:
        friend class Internal::VirtualMachine;
        void Reset(uint32_t auiNumProperties);
    };

    class ObjectBindPolicy
    {
    public:
        void GetInitialPropertyValues(
            uint64_t aHandle,
            const BSFixedString& arClassName,
            BSTScrapHashMap<BSFixedString, Variable>& arPropertyValues,
            uint32_t& aruiFailedCount) const;
    };

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        uint64_t vmField08;
    };

    class IVMObjectBindInterface
    {
    public:
        virtual void vfunc00() = 0;
        virtual void vfunc08() = 0;
        virtual void vfunc10() = 0;
        virtual void vfunc18() = 0;
        virtual void vfunc20() = 0;
        virtual void vfunc28() = 0;
        virtual void vfunc30() = 0;
        virtual void vfunc38() = 0;
        virtual void vfunc40() = 0;
        virtual void vfunc48() = 0;
        virtual void SetPropertyValues(
            const BSTSmartPointer<Object>& arObject,
            BSTScrapHashMap<BSFixedString, Variable>& arPropertyValues,
            bool abClear,
            bool abReset) = 0;
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface
        {
        public:
            uint64_t field18;
            uint64_t field20;
            uint64_t field28;
            uint64_t field30;
            uint64_t field38;
            uint64_t field40;
            uint64_t field48;
            uint64_t field50;
            uint64_t field58;
            uint64_t field60;
            uint64_t field68;
            uint64_t field70;
            uint64_t field78;
            uint64_t field80;
            uint64_t field88;
            uint64_t field90;
            ObjectBindPolicy* pObjectBindPolicy;

        private:
            bool AttemptObjectReset(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& apObjToReset);
        };
    }
}

void BSScript_Object_UnlockForReset(BSScript::Object* apObject);

// src: PC_PDB_2019 0x142741940
bool BSScript::Internal::VirtualMachine::AttemptObjectReset(
    const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObjToReset)
{
    bool bResult = false;
    if (!apObjToReset->IsLockedForReset())
    {
        uint64_t handle = apObjToReset->GetHandle();
        BSTSmartPointer<ObjectTypeInfo> spTypeInfo(apObjToReset->spTypeInfo);
        BSTScrapHashMap<BSFixedString, Variable> kpropertyValues;
        uint32_t uifailedConversionCount = 0;

        pObjectBindPolicy->GetInitialPropertyValues(
            handle, spTypeInfo->kName, kpropertyValues, uifailedConversionCount);
        apObjToReset->Reset(kpropertyValues.size());
        SetPropertyValues(apObjToReset, kpropertyValues, false, true);
        BSScript_Object_UnlockForReset(apObjToReset.pPtr);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_AttemptObjectReset

// @f4 0x142741d00
namespace ns_BSScript_Internal_VirtualMachine_SuspendStack {
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pObject(arRhs.pObject)
    {
        if (pObject)
            RefManager::Acquire(pObject);
    }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
            RefManager::Release(p);
    }

    T* pObject;
};

template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* data() { return static_cast<T*>(BSTArrayHeapAllocator::data); }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        new (data() + index) T(arItem);
    }
};

namespace BSScript {

class Stack : public BSIntrusiveRefCounted {
public:
    ~Stack();

    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

namespace Internal {

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    virtual ~IFuncCallQuery();
};

struct SuspendedStack {
    SuspendedStack(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& apQuery) : spStack(apStack), spQuery(apQuery) {}

    BSTSmartPointer<Stack> spStack;           // 00
    BSTSmartPointer<IFuncCallQuery> spQuery;  // 08
};

template <class T, uint32_t N>
class BSTCommonStaticMessageQueue {
public:
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T& arMessage);
};

class VirtualMachine {
public:
    bool SuspendStack(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& apQuery);

    char pad0000[0xbd30];
    BSSpinLock kSuspendQueueLock;                                              // bd30
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;         // bd38
    BSTArray<SuspendedStack>* pStacksToResumeOverflow;                         // bd40
    BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;        // bd48
    BSTArray<SuspendedStack>* pStacksToSuspendOverflow;                        // bd50
};

// src: PC_PDB_2019 0x142741d00
bool VirtualMachine::SuspendStack(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& apQuery)
{
    MemoryContextScope scope(0x12);
    BSAutoLock<BSSpinLock> locker(kSuspendQueueLock);
    bool bsuspended = pStacksToSuspend->Push(SuspendedStack(apStack, apQuery));
    if (!bsuspended) {
        pStacksToSuspendOverflow->push_back(SuspendedStack(apStack, apQuery));
        bsuspended = true;
    }
    return bsuspended;
}

}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SuspendStack

// @f4 0x142741f50
namespace ns_BSScript_Internal_VirtualMachine_PopNextStackToResume {
// The thread's memory context (see Setting.h).
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the thread's allocations under a memory context for the lifetime of the object.
class ScopedMemoryContext
{
public:
    ScopedMemoryContext(uint32_t auiContext) : uiOldContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiOldContext; }

    uint32_t uiOldContext;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& back() { return ((T*)data)[size - 1]; }
    T& operator[](uint32_t auiIndex) { return ((T*)data)[auiIndex]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    void RemoveLast();
    void Clear(bool abFreeMemory);
};

template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);
};

template <class T, unsigned int SIZE>
class BSTCommonStaticMessageQueue : public BSTMessageQueue<T>
{
};

namespace BSScript
{
    namespace Internal
    {
        struct SuspendedStack
        {
            SuspendedStack& operator=(const SuspendedStack& arOther);

            void* pStack;
            void* pFuncCallQuery;
        };

        class VirtualMachine
        {
        public:
            bool PopNextStackToResume(SuspendedStack& arkSuspendedStack);

            unsigned char pad0000[0x82bc];
            bool bOverstressed;
            bool bInitialized;
            unsigned char pad82be[0xbd38 - 0x82be];
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToResume;
            BSTArray<SuspendedStack, BSTArrayHeapAllocator>* pStacksToResumeOverflow;
            BSTCommonStaticMessageQueue<SuspendedStack, 128>* pStacksToSuspend;
        };
    }
}

// Takes the next suspended stack to resume: from the queue, else from the overflow array
// (oldest first while overstressed, newest first otherwise).
// src: PC_PDB_2019 0x142741f50
bool BSScript::Internal::VirtualMachine::PopNextStackToResume(SuspendedStack& arkSuspendedStack)
{
    ScopedMemoryContext kContext(0x12);
    bool bResult = pStacksToResume->TryPop(arkSuspendedStack);
    if (!bResult && pStacksToResumeOverflow->size > 0)
    {
        if (bOverstressed)
        {
            arkSuspendedStack = (*pStacksToResumeOverflow)[0];
            pStacksToResumeOverflow->Remove(0, 1);
        }
        else
        {
            arkSuspendedStack = pStacksToResumeOverflow->back();
            pStacksToResumeOverflow->RemoveLast();
        }
        bResult = true;
        if (pStacksToResumeOverflow->size == 0)
            pStacksToResumeOverflow->Clear(true);
    }
    return bResult;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_PopNextStackToResume

// @f4 0x142742070
namespace ns_BSScript_Internal_VirtualMachine_CreateStack_BSScriptInternalVirtualMachine {
void BSTArrayBase_ctor(BSTArrayBase* apBase);
void BSTArrayBase_dtor(BSTArrayBase* apBase);

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pScrapHeap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    void* pScrapHeap;
    void* data;
    uint32_t capacity;
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBasePart {
public:
    BSTArray() {}
    template <class T2, class A2>
    BSTArray(const BSTArray<T2, A2>& arOther);
    ~BSTArray()
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            const uint32_t count = size;
            if (count) {
                uint64_t remaining = count;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const BSFixedString& arOther);
    ~BSFixedString();
    const char* QString() const;
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    bool operator!=(const BSFixedString& arOther) const { return pData != arOther.pData; }
    const char* pData;
};

int FormatTextBuffer(char* apBuffer, size_t aiBufferSize, const char* apFormat, ...);

class MemoryManager {
public:
    void* Allocate(size_t aSize, uint32_t aAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
    static char MemoryManager_Instance_cbuffer[];
    static unsigned int MemoryManager_Instance_uiinitFence;
};

extern __declspec(thread) uint32_t etMemContextS_2;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRef(); }
    template <class T>
    static void Release(T* apObject) { if (apObject->DecRef() == 0) delete apObject; }

};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(nullptr) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { if (pObject) RefManager::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) { if (pObject) RefManager::Acquire(pObject); }
    ~BSTSmartPointer() { T* p = pObject; if (p) RefManager::Release(p); }

    BSTSmartPointer& operator=(T* apObject)
    {
        if (apObject != pObject) {
            T* pOld = pObject;
            if (apObject)
                RefManager::Acquire(apObject);
            pObject = apObject;
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* apObject = arOther.pObject;
        if (apObject != pObject) {
            T* pOld = pObject;
            pObject = apObject;
            if (apObject)
                RefManager::Acquire(apObject);
            if (pOld)
                RefManager::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }
    operator bool() const { return pObject != nullptr; }
    T* pObject;
};

namespace BSScript {

class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

class IFunction {
public:
    virtual ~IFunction();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool GetIsNative() const;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    long uiRefCount;
};

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    bool GetStateFunction(const BSFixedString& arState, const BSFixedString& arName, BSTSmartPointer<IFunction, BSTSmartPointerIntrusiveRefCount>& arspFunction, bool abSearchParents) const;
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    long uiRefCount;
    BSFixedString sName;
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pParent;
};

class Object {
public:
    ~Object();
    uint32_t DecRef();
    void IncRef();
    void ReleaseRef() { if (DecRef() == 0) { this->~Object(); MemoryManager::GetSingleton().Deallocate(this, false); } }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    uint32_t uiFlags;
    uint32_t unk04;
    ObjectTypeInfo* pType;
    BSFixedString sCurrentState;
};

class Stack {
public:
    enum StackType {
        ST_REGULAR = 0,
        ST_EVENT = 2
    };
    ~Stack();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) { this->~Stack(); MemoryManager::GetSingleton().Deallocate(this, false); } }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    long uiRefCount;
};

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    long uiRefCount;
};

class TypeInfo {
public:
    TypeInfo() { uiRawType = 0; eRawType = 0; }
    union {
        uint64_t uiRawType;
        uint32_t eRawType;
    };
};

class Variable {
public:
    Variable() : uiValue(0) {}
    Variable(const Variable& arOther) : uiValue(0) { Assign(arOther); }
    ~Variable() { Cleanup(); }
private:
    void Assign(const Variable& arOther);
    void Cleanup();
    TypeInfo kType;
    uint64_t uiValue;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

template <class T>
struct TypeTraits {
};

template <>
struct TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> > {
    static Variable CreateVarFromValue(const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arValue, IVirtualMachine& arVM);
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
    T Message;
    BSFixedString sCachedMessage;
};

class IFuncCallQuery : public BSIntrusiveRefCounted {
public:
    IFuncCallQuery() : eCallType(0) {}
    virtual ~IFuncCallQuery();
    void ReleaseRef() { if (DecRef() == 0) delete this; }
    uint32_t uiPad0C;
    uint32_t eCallType;
};

class RawFuncCallQuery : public IFuncCallQuery {
public:
    RawFuncCallQuery(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspObjType, const BSFixedString& arFunction, const Variable& arSelf, const BSScrapArray<Variable>& arArgs)
        : spObjType(arspObjType), sFunction(arFunction), kSelf(arSelf), kArgs(arArgs) {}
    virtual ~RawFuncCallQuery();
    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> spObjType;
    BSFixedString sFunction;
    Variable kSelf;
    BSTArray<Variable, BSTArrayHeapAllocator> kArgs;
};

}

class ErrorLogger {
public:
    enum Severity {
        SEVERITY_INFO = 0,
        SEVERITY_WARNING = 1,
        SEVERITY_ERROR = 2
    };
    template <class T>
    void PostError(T aMessage, Severity aeSeverity)
    {
        Internal::CachedErrorMessageImpl<T> kMessage(aMessage);
        PostCachedError(kMessage, aeSeverity);
    }
private:
    void PostCachedError(const ICachedErrorMessage& arMessage, Severity aeSeverity);
};

}

namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiStart);
}

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    static unsigned int Hash(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }

    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pResult = 0;
        if (apTable) {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    bool GetValue(const Key& arKey, Value& arValue) const
    {
        const Entry* pEntry = GetAt(pEntries, Hash(arKey), arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    void* pad00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    void* pAllocatorPad;
    Entry* pEntries;
};

extern "C" const char string_3296[];

namespace BSScript {
namespace Internal {

class VirtualMachine : public IVirtualMachine {
private:
    void CreateStack(Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arNewStack);
    void CreateStack(unsigned int auiStackID, Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arNewStack);

    uint64_t unk08[15];
    ErrorLogger& rkErrorLogger;                 // 80
    uint64_t unk88[(0xbd58 - 0x88) / 8];
    BSSpinLock kRunningStacksLock;              // bd58
    BSTHashMap<unsigned int, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> > kAllRunningStacks;  // bd60
    uint64_t unkbd90[6];
    unsigned int uiNextStackID;                 // bdc0
};

}
}

using namespace BSScript;

// src: PC_PDB_2019 0x142742070
void BSScript::Internal::VirtualMachine::CreateStack(Stack::StackType aeType, const BSTSmartPointer<IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount>& akCallback, const BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& akObjToUnbind, BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>& arNewStack)
{
    BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
    CreateStack(uiNextStackID, aeType, akCallback, akObjToUnbind, arNewStack);
    ++uiNextStackID;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spstack;
    while (kAllRunningStacks.GetValue(uiNextStackID, spstack) && spstack) {
        char swarningString[1024];
        FormatTextBuffer(swarningString, 1024, string_3296, uiNextStackID);
        rkErrorLogger.PostError(swarningString, ErrorLogger::SEVERITY_WARNING);
        ++uiNextStackID;
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateStack_BSScriptInternalVirtualMachine

// @f4 0x1427422c0
namespace ns_BSScript_Internal_VirtualMachine_CreateStack_BSScriptInternalVirtualMachine_2 {
extern __declspec(thread) unsigned etMemContextS_2;
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

struct MemoryContext {
    unsigned saved;
    MemoryContext(unsigned id) : saved(etMemContextS_2) { etMemContextS_2 = id; }
    ~MemoryContext() { etMemContextS_2 = saved; }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
  public:
    T *pPtr;
    BSTSmartPointer(T *p = 0) : pPtr(p) {
        if (pPtr)
            pPtr->IncRef();
    }
    BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
        if (other.pPtr)
            other.pPtr->IncRef();
    }
    __forceinline BSTSmartPointer &operator=(const BSTSmartPointer &other) {
        T *next = other.pPtr;
        T *old = pPtr;
        if (next != old) {
            if (next)
                next->IncRef();
            pPtr = next;
            if (old) {
                long count = old->ReleaseRef();
                if (!count)
                    delete old;
            }
        }
        return *this;
    }
    ~BSTSmartPointer() {
        T *object = pPtr;
        if (object && !object->ReleaseRef())
            delete object;
    }
    BSTSmartPointer &operator=(BSTSmartPointer &&other) {
        if (pPtr != other.pPtr) {
            T *old = pPtr;
            pPtr = other.pPtr;
            other.pPtr = old;
        }
        return *this;
    }
};
namespace BSScript {
struct IMemoryPagePolicy;
class IProfilePolicy;
class IStackCallbackFunctor;
class Object;
class Stack : public BSIntrusiveRefCounted {
    char stackState[0xa4];

  public:
    enum StackType : int;
    Stack(IMemoryPagePolicy &, IProfilePolicy *, unsigned, StackType,
          const BSTSmartPointer<IStackCallbackFunctor> &, const BSTSmartPointer<Object> &);
    ~Stack();
    void IncRef() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    long ReleaseRef() { return _InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)); }
    // Allocation can return null. Only a nonnull result reaches the constructor.
    static void *operator new(size_t n) throw() {
        return MemoryManager::Instance().Allocate(n, 0, false);
    }
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
namespace Internal {
struct StackMap {
    struct Entry {
        unsigned key;
        BSTSmartPointer<Stack> value;
        Entry *next;
        Entry(Entry *link, const unsigned &id, const BSTSmartPointer<Stack> &stack)
            : key(id), value(stack), next(link) {}
    };
    unsigned reserved, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    struct Iterator {
        Entry *entry;
        Iterator(Entry *p = 0) : entry(p) {}
        bool operator!=(const Iterator &other) const { return entry != other.entry; }
    };
    Iterator end() const { return Iterator(); }
    __forceinline Iterator Find(unsigned key) {
        unsigned crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        Entry *match = 0;
        if (entries) {
            Entry *e = entries + (crc & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        match = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return Iterator(match);
    }
    void Insert(const unsigned &, const BSTSmartPointer<Stack> &);
};
struct NoOpPreviousValueFunctor {};
typedef StackMap::Entry StackEntry;
// GetNewEntry and Rehash receive the table kernel in the first argument.
extern StackEntry *BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine(StackMap *self, StackEntry *apTable);
extern void BSTScatterTableBase_Rehash_BSScriptInternalVirtualMachine(StackMap *self);

// SetAt takes the table kernel as its first argument and a previous value handler last.
// @f4-second-body 0x1427562d0
bool BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine(StackMap *self, StackEntry *apTable, unsigned auiHashValue, const unsigned &aKey,
                   const BSTSmartPointer<Stack> &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
    bool inserted = false;
    if (apTable) {
        StackEntry *target = &apTable[auiHashValue & (self->capacity - 1)];
        if (!target->next) {
            new (target) StackEntry(self->sentinel, aKey, aValue);
            --self->freeCount;
            inserted = true;
        } else {
            StackEntry *it = target;
            do {
                if (it->key == aKey) {
                    it->value = aValue;
                    inserted = true;
                    break;
                }
                it = it->next;
            } while (it != self->sentinel);
            if (!inserted) {
                StackEntry *fresh = BSTScatterTableKernel_GetNewEntry_BSScriptInternalVirtualMachine(self, apTable);
                if (fresh) {
                    unsigned crc;
                    BSCRC32::GenerateCRC(crc, target->key, 0);
                    StackEntry *home = &apTable[crc & (self->capacity - 1)];
                    if (target == home) {
                        new (fresh) StackEntry(target->next, aKey, aValue);
                        target->next = fresh;
                    } else {
                        // Relocate the displaced entry and repair its chain before reusing this
                        // bucket.
                        while (home->next != target)
                            home = home->next;
                        memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
                        home->next = fresh;
                        new (target) StackEntry(self->sentinel, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

__forceinline void StackMap::Insert(const unsigned &id, const BSTSmartPointer<Stack> &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, id, 0);
    unsigned hash = crc;
    NoOpPreviousValueFunctor handler;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalVirtualMachine(this, entries, hash, id, value, handler))
        BSTScatterTableBase_Rehash_BSScriptInternalVirtualMachine(this);
}

class VirtualMachine {
    char vmInterfaces[0x88];
    IMemoryPagePolicy &rkMemoryPagePolicy;
    char profileState[0x20];
    IProfilePolicy *pProfilePolicy;
    char runtime[0xbd58 - 0xb8];
    BSSpinLock kRunningStacksLock;
    struct {
        size_t policy;
        StackMap table;
    } kAllRunningStacks;
    void CreateStack(unsigned, Stack::StackType, const BSTSmartPointer<IStackCallbackFunctor> &,
                     const BSTSmartPointer<Object> &, BSTSmartPointer<Stack> &);
};

// src: PC_PDB_2019 0x1427422c0
void VirtualMachine::CreateStack(unsigned auiStackID, Stack::StackType aeType,
                                 const BSTSmartPointer<IStackCallbackFunctor> &akCallback,
                                 const BSTSmartPointer<Object> &akObjToUnbind,
                                 BSTSmartPointer<Stack> &arNewStack) {
    BSAutoLock<BSSpinLock> lock(kRunningStacksLock);
    StackMap::Iterator found = kAllRunningStacks.table.Find(auiStackID);
    const bool exists = found != kAllRunningStacks.table.end();
    {
        BSTSmartPointer<Stack> stack;
        if (exists) {
            stack = found.entry->value;
        }
        if (exists && stack.pPtr)
            return;
    }

    MemoryContext context(0x12);
    arNewStack = BSTSmartPointer<Stack>(new Stack(rkMemoryPagePolicy, pProfilePolicy, auiStackID,
                                                  aeType, akCallback, akObjToUnbind));
    kAllRunningStacks.table.Insert(auiStackID, arNewStack);
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateStack_BSScriptInternalVirtualMachine_2

// @f4 0x142742db0
namespace ns_BSScript_Internal_VirtualMachine_CreateDetachedObject {
extern __declspec(thread) int32_t etMemContextS_2;

struct MemoryContextScope
{
    int32_t previous;

    MemoryContextScope(int32_t aiContext)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = aiContext;
    }

    ~MemoryContextScope()
    {
        etMemContextS_2 = previous;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apObj)
    {
        if (apObj && apObj->DecRef() == 0)
            delete apObj;
    }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        Policy<T>::Release(pPtr);
    }

    const BSTSmartPointer& operator=(T* apObj);

    void Reset()
    {
        T* pOld = pPtr;
        if (pOld)
        {
            pPtr = 0;
            Policy<T>::Release(pOld);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arItem);
};

namespace BSScript
{
struct IObjectHandlePolicy;

namespace Internal
{
class VirtualMachine;
}

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();
    unsigned int GetVariableCount() const;
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    long uiRefCount;
};

class Object
{
    friend class Internal::VirtualMachine;

public:
    ~Object();
    unsigned int DecRef();

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

    static void* operator new(size_t aSize, unsigned int auiVarCount)
    {
        return MemoryManager::Instance().Allocate(aSize + static_cast<size_t>(auiVarCount) * 16, 0, false);
    }

    static void operator delete(void* apMem, unsigned int)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

private:
    Object(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arType,
           IObjectHandlePolicy& arPolicy, unsigned int auiInitialState);
    void Construct();

    unsigned char pad00[0x30];
};

namespace Internal
{
class VirtualMachine
{
public:
    virtual ~VirtualMachine();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool GetScriptObjectType(const BSFixedString& arName,
                                     BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arOut);

    bool CreateDetachedObject(const BSFixedString& asObjectTypeName,
                              BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>& arNewObj);

private:
    unsigned char pad08[0x88];
    IObjectHandlePolicy& rkHandlePolicy;
    unsigned char pad98[0xBE40 - 0x98];
    BSTArray<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> kDetachedObjects;
};
}
}

// src: PC_PDB_2019 0x142742db0
bool BSScript::Internal::VirtualMachine::CreateDetachedObject(
    const BSFixedString& asObjectTypeName,
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& arNewObj)
{
    MemoryContextScope context(0x14);

    arNewObj.Reset();

    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
    bool bResult = GetScriptObjectType(asObjectTypeName, pobjType);
    if (bResult)
    {
        unsigned int uiVarCount = pobjType->GetVariableCount();
        arNewObj = new (uiVarCount) Object(pobjType, rkHandlePolicy, 0);
        if (arNewObj)
        {
            kDetachedObjects.Add(arNewObj);
            arNewObj->Construct();
        }
        else
        {
            bResult = false;
        }
    }

    return bResult;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_CreateDetachedObject

// @f4 0x142743070
namespace ns_BSScript_Internal_VirtualMachine_AllStacksFrozen {
// src: PC_PDB_2019 0x142743070

struct RingQueue {
    uint8_t u00[0x1000];
    volatile uint32_t head;
    uint8_t u1004[0xfc];
    volatile uint32_t tail;

    int size() const {
        uint32_t t = tail;
        uint32_t h = head;
        int32_t hb = static_cast<uint8_t>(h);
        int32_t tb = static_cast<uint8_t>(t);
        if (tb >= hb) {
            return static_cast<uint32_t>(tb - hb);
        }
        return static_cast<uint32_t>(tb - hb + 0x100);
    }
};

struct QueueHolder {
    uint8_t u00[0x1c80];
    RingQueue* q;
};

struct CountHolder {
    uint8_t u00[0x10];
    uint32_t count;
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

namespace BSScript {
namespace Internal {
struct VirtualMachine {
    uint8_t u00[0x240];
    BSSpinLock lock4;
    uint8_t u248[0x82b8 - 0x248];
    uint32_t dw82b8;
    uint8_t u82bc[0xbd30 - 0x82bc];
    BSSpinLock lock3;
    QueueHolder* pbd38;
    CountHolder* pbd40;
    QueueHolder* pbd48;
    CountHolder* pbd50;
    BSSpinLock lock2;
    uint8_t ubd60[0xc];
    uint32_t dwbd6c;
    uint32_t dwbd70;
    uint8_t ubd74[0x28];
    uint32_t dwbd9c;
    uint32_t dwbda0;
    uint8_t ubda4[0x20];
    BSSpinLock lock1;
    uint8_t ubdcc[0x24];
    uint32_t dwbdf0;

    bool AllStacksFrozen() const;
};

bool VirtualMachine::AllStacksFrozen() const {
    LockGuard g1(const_cast<BSSpinLock*>(&lock1));
    LockGuard g2(const_cast<BSSpinLock*>(&lock2));
    LockGuard g3(const_cast<BSSpinLock*>(&lock3));
    LockGuard g4(const_cast<BSSpinLock*>(&lock4));

    uint32_t c1 = pbd38->q->size();
    uint32_t c2 = pbd40->count;
    uint32_t c3 = pbd48->q->size();
    uint32_t frozen = pbd50->count - dwbda0 + dwbdf0 + dwbd9c + dw82b8 + c3;
    return (frozen + c1 + c2) >= (dwbd6c - dwbd70);
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_AllStacksFrozen

// @f4 0x142743240
namespace ns_BSScript_Internal_VirtualMachine_PopNextFunctionMessage {
// src: PC_PDB_2019 0x142743240

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace BSScript {
namespace Internal {
class VirtualMachine;
struct FunctionMessage {
    FunctionMessage& operator=(const FunctionMessage& arkOther);

    uint32_t eType;
    void* pStack;
    void* pFuncQuery;
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    friend class BSScript::Internal::VirtualMachine;
public:
    // Destroys every item and frees the block.
    void ClearAndFree()
    {
        if (Allocator::data) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    // Copies the last item out and removes it.
    void Pop(T& arItem)
    {
        arItem = static_cast<T*>(Allocator::data)[size - 1];
        DestructItems(size - 1, 1);
        --size;
    }

private:
    void DestructItems(uint32_t auiStart, uint32_t auiCount);
};

// A message queue; TryPop takes the oldest message if there is one.
template <class T>
class BSTCommonLLMessageQueue {
public:
    virtual ~BSTCommonLLMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    unsigned char unknown8[0x20];
};

namespace BSScript {
namespace Internal {
class VirtualMachine {
private:
    bool PopNextFunctionMessage(FunctionMessage& arkMessage);

    unsigned char unknown0[0x8260];
    BSTCommonLLMessageQueue<FunctionMessage> kFuncMsgQueue;                    // 0x8260
    BSTArray<FunctionMessage, BSTArrayHeapAllocator> kOverflowFuncMsgArray;    // 0x8288
    BSTArray<void*, BSTArrayHeapAllocator> VMTaskA;                            // 0x82a0
    uint32_t uiWaitingFunctionMessages;                                        // 0x82b8
};

bool VirtualMachine::PopNextFunctionMessage(FunctionMessage& arkMessage)
{
    MemoryContextScope Context(0x12);
    bool bResult = kFuncMsgQueue.TryPop(arkMessage);
    if (!bResult) {
        if (kOverflowFuncMsgArray.size > 0) {
            bResult = true;
            kOverflowFuncMsgArray.Pop(arkMessage);
            if (kOverflowFuncMsgArray.size == 0) {
                kOverflowFuncMsgArray.ClearAndFree();
            }
        }
    }
    if (bResult) {
        --uiWaitingFunctionMessages;
    }
    return bResult;
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_PopNextFunctionMessage

// @f4 0x1427464e0
namespace ns_BSScript_Internal_VirtualMachine_LoadStructTable {
// BSScript::Internal::VirtualMachine::LoadStructTable (0x1427464e0): reads the save's struct handle table and creates
// an empty struct of the named type for every handle.

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && !_InterlockedDecrement(&p->uiRefCount))
            delete p;
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;    // 0x04

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        __declspec(align(8)) T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

// the vftables of the error messages built in LoadStructTable
extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];   // CachedErrorMessageImpl<const char*>
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_vftable[];   // CachedErrorMessageImpl<lambda>: the struct could not be created
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_vftable[];   // CachedErrorMessageImpl<lambda>: the handle is already in use

extern const char string_3306[];         // the read failure text

// the message lambdas: each captures the struct handle
struct StructHandleLambda
{
    explicit StructHandleLambda(const unsigned __int64& arHandle) : rHandle(arHandle) {}

    const unsigned __int64& rHandle;
};

namespace BSScript
{
    class Struct
    {
    public:
        ~Struct();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        volatile long uiRefCount;    // 00
    };

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<const char*>
        class __declspec(novtable) TextMessage : public CachedErrorMessageBase
        {
        public:
            explicit TextMessage(const char* apText) : CachedErrorMessageBase(BSScript_Internal_CachedErrorMessageImpl_char_vftable), pText(apText) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const char* pText;       // +0x08
            BSFixedString sMessage;  // +0x10
        };

        // CachedErrorMessageImpl<lambda>
        class __declspec(novtable) HandleMessage : public CachedErrorMessageBase
        {
        public:
            HandleMessage(const void* const* apVftable, const StructHandleLambda& arFunctor) : CachedErrorMessageBase(apVftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const StructHandleLambda& rFunctor;    // +0x08
            BSFixedString sMessage;                // +0x10
        };

        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& aStorage, BSFixedString& arString) const;

            char cPad00[0x18];
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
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
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual bool CreateStruct(const BSFixedString& asTypeName, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount>& arspNewStruct);    // 0x18
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;    // 0x3d
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine
        {
        private:
            bool LoadStructTable(const BSStorage& aStorage, unsigned int& aruiStructCount, bool& arbDataValid);

        public:
            char cPad0008[0xbec8 - 0x8];
            BSSpinLock LoadTableLock;                                                                                     // bec8
            char cPad0bed0[0xbf30 - 0xbed0];
            BSTHashMap<unsigned __int64, BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> > StructLoadTable;   // bf30
            char cPad0bf60[0xc010 - 0xbf60];
            ReadableStringTable kReadableStringTable;                                                                     // c010
        };

        // src: PC_PDB_2019 0x1427464e0
        bool VirtualMachine::LoadStructTable(const BSStorage& aStorage, unsigned int& aruiStructCount, bool& arbDataValid)
        {
            MemoryContextScope kContext(0x14);
            bool bResult = aStorage.ReadValue(aruiStructCount) == BSStorageDefs::kSuccess;
            unsigned __int64 uiscriptHandle = 0;
            BSFixedString sstructTypeName;
            BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> pnewStruct;
            BSTSmartPointer<Struct, BSTSmartPointerIntrusiveRefCount> spexistingStruct;
            for (unsigned int i = 0; i < aruiStructCount && bResult; ++i)
            {
                bResult = aStorage.ReadValue(uiscriptHandle) == BSStorageDefs::kSuccess && kReadableStringTable.ReadString(aStorage, sstructTypeName);
                if (bResult)
                {
                    if (CreateStruct(sstructTypeName, pnewStruct) && pnewStruct.pPtr)
                    {
                        BSAutoLock<BSSpinLock> kLock(LoadTableLock);
                        if (StructLoadTable.GetValue(uiscriptHandle, spexistingStruct) && spexistingStruct.pPtr)
                        {
                            StructHandleLambda kFunctor(uiscriptHandle);
                            PostError(HandleMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_313bb608_vftable, kFunctor), ErrorLogger::kError);
                            arbDataValid = false;
                        }
                        else
                            StructLoadTable.SetAt(uiscriptHandle, pnewStruct);
                    }
                    else
                    {
                        StructHandleLambda kFunctor(uiscriptHandle);
                        PostError(HandleMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_305d2cc5_vftable, kFunctor), ErrorLogger::kError);
                        arbDataValid = false;
                    }
                }
                else
                    PostError(TextMessage(string_3306), ErrorLogger::kError);
            }
            return bResult;
        }
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadStructTable

// @f4 0x142746990
namespace ns_BSScript_Internal_VirtualMachine_SaveArrayTable {
// src: PC_PDB_2019 0x142746990

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs {
enum ErrorCode {
    kNone = 0
};

struct StreamBuffer {
    void* pBuffer;      // 0x00
    uint64_t uiSize;    // 0x08
    char* pCurrent;     // 0x10
};
}

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
    uint32_t uiPad;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode Write(size_t auiSize, const void* apData); // +0x28

    BSIntrusiveRefCounted kRefCount;             // 0x08
    BSStorageDefs::StreamBuffer* upStreamBuffer; // 0x10
    bool UseStreamBuffer;                        // 0x18

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiSize);

public:
    template <class T>
    BSStorageDefs::ErrorCode Write(T akData) {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kNone) {
                BSStorageDefs::StreamBuffer* pBuf = upStreamBuffer;
                memcpy(pBuf->pCurrent, &akData, sizeof(T));
                pBuf->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), &akData);
        }
        return eResult;
    }
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const_iterator(const T* apPtr) : pPtr(apPtr) {}
        const T& operator*() const { return *pPtr; }
        const_iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const const_iterator& aRhs) const { return pPtr != aRhs.pPtr; }
        const T* pPtr;
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    void ForEach(Functor& akFunctor) const {
        const_iterator kIt = begin();
        const_iterator kEnd = end();
        for (; kIt != kEnd; ++kIt) {
            if (akFunctor(*kIt) != BSContainer::kContinue) {
                break;
            }
        }
    }
};

namespace BSScript {
class Array;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void ConvertToString(BSFixedString& arOut) const = 0;
};

class IVirtualMachine {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void V43();
    virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51();
    virtual void V52(); virtual void V53(); virtual void V54(); virtual void V55();
    virtual void V56(); virtual void V57(); virtual void V58(); virtual void V59();
    virtual void V60();
    virtual void PostError(const ICachedErrorMessage& arMessage, uint32_t aeSeverity) const; // +0x1e8
    uint64_t uiVMPad; // brings size to 16
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMsg) : kMessage(aMsg), kCachedString() {}
    virtual void ConvertToString(BSFixedString& arOut) const;

    T kMessage;                  // 0x08
    BSFixedString kCachedString; // 0x10
};

class VirtualMachine;

class WriteArrayTableFunctor {
public:
    WriteArrayTableFunctor(BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, const VirtualMachine& akVM)
        : rkStorage(akStorage), rkSaveLoad(akSaveLoad), rkVM(akVM), bSuccess(true) {}

    BSContainer::ForEachResult operator()(const BSTSmartPointer<Array>& akArray);

    BSStorage& rkStorage;
    const IVMSaveLoadInterface& rkSaveLoad;
    const VirtualMachine& rkVM;
    bool bSuccess;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
public:
    uint8_t kPadToArrays[0xbe90 - 0x20];
    BSTArray<BSTSmartPointer<Array>> kArrays; // 0xbe90
    uint8_t kPadToCount[0xbff4 - 0xbea8];
    uint32_t uiSaveArrayCount;                // 0xbff4

private:
    bool SaveArrayTable(BSStorage& akStorage) const;
};

// src: PC_PDB_2019 0x142746990
bool VirtualMachine::SaveArrayTable(BSStorage& akStorage) const {
    bool bSuccess = akStorage.Write(uiSaveArrayCount) == BSStorageDefs::kNone;
    if (bSuccess) {
        WriteArrayTableFunctor kwriteFunctor(akStorage, *this, *this);
        kArrays.ForEach(kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
    }
    if (!bSuccess) {
        CachedErrorMessageImpl<const char*> kMessage("Unable to write array table to save game");
        PostError(kMessage, 2);
    }
    return bSuccess;
}

} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveArrayTable

// @f4 0x142746af0
namespace ns_BSScript_Internal_VirtualMachine_LoadArrayTable {
// BSScript::Internal::VirtualMachine::LoadArrayTable (0x142746af0): reads the save's array handle table and creates
// an empty array of the saved element type and size for every handle.

class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& arRhs);

    void* pData;
};

extern __declspec(thread) unsigned int etMemContextS_2;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    unsigned int uiPrevious;
};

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

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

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

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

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

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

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
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRhs) : pPtr(arRhs.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T::Release(pPtr);
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (arRhs.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arRhs.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
                delete pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0
    };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;    // 0x04

    // reads one value; the value is left alone when the read fails
    template <class T>
    BSStorageDefs::ErrorCode ReadValue(T& arValue) const
    {
        __declspec(align(8)) T kValue;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), &kValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kValue;
        return eResult;
    }
};

namespace BSScript
{
    class Array;
}

// the copy assignment of array pointers is not inlined in the game
template <>
__declspec(noalias) const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>& BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>::operator=(const BSTSmartPointer<BSScript::Array, BSTSmartPointerIntrusiveRefCount>& arRhs);

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern const char string_2[];   // ""

// the engine's shared empty string
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(string_2);
    return empty;
}

// the vftables of the error messages built in LoadArrayTable
extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable[];   // CachedErrorMessageImpl<const char*>
extern const void* const BSScript_Internal_CachedErrorMessageImpl_char_vftable_2[];   // CachedErrorMessageImpl<char*>
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_vftable[];   // CachedErrorMessageImpl<lambda>: the array could not be created
extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_vftable[];   // CachedErrorMessageImpl<lambda>: the handle is already in use

// the message lambdas: each captures the array handle
struct ArrayHandleLambda
{
    explicit ArrayHandleLambda(const unsigned __int64& arHandle) : rHandle(arHandle) {}

    const unsigned __int64& rHandle;
};

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();
        static __forceinline void Release(ObjectTypeInfo*& rp) { ObjectTypeInfo* p = rp; if (p && !_InterlockedDecrement(&p->uiRefCount)) delete p; }

        long uiRefCount;    // 08
    };

    class StructTypeInfo
    {
    public:
        virtual ~StructTypeInfo();
        static __forceinline void Release(StructTypeInfo*& rp) { StructTypeInfo* p = rp; if (p && !_InterlockedDecrement(&p->uiRefCount)) delete p; }

        long uiRefCount;    // 08
    };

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
            kStruct = 7,
            kArrayStart = 11,
            kArrayEnd = 17
        };

        TypeInfo() : uiData(0) { SetRawType(kNone); }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType, bool abArray);
        TypeInfo(const BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType, bool abArray);

        static bool IsArrayRawType(unsigned char aucType) { return aucType >= kArrayStart && aucType <= kArrayEnd; }
        static bool IsValidRawType(unsigned char aucType) { return aucType <= kStruct || IsArrayRawType(aucType); }

        void SetRawType(RawType aeType) { *reinterpret_cast<unsigned int*>(&uiData) = aeType; }

        unsigned __int64 uiData;
    };

    class Array
    {
    public:
        ~Array();

        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
        static __forceinline void Release(Array*& rp) { if (rp && !_InterlockedDecrement(&rp->uiRefCount)) { Array* p = rp; p->~Array(); Array::operator delete(p); } }

        unsigned int size() const { return uiSize; }

        long uiRefCount;    // 00
        char cPad04[0x24];
        unsigned int uiSize;         // 28
    };

    // an error message built only when it is shown
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();
        virtual ~ICachedErrorMessage();
        virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
    };

    namespace ErrorLogger
    {
        enum Severity
        {
            kInfo = 0,
            kWarning = 1,
            kError = 2,
            kFatal = 3
        };
    }

    namespace Internal
    {
        // the ICachedErrorMessage whose vftable is set by hand
        class __declspec(novtable) CachedErrorMessageBase : public ICachedErrorMessage
        {
        protected:
            explicit CachedErrorMessageBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
        };

        // CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*>
        class __declspec(novtable) TextMessage : public CachedErrorMessageBase
        {
        public:
            TextMessage(const void* const* apVftable, const char* apText) : CachedErrorMessageBase(apVftable), pText(apText) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const char* pText;       // +0x08
            BSFixedString sMessage;  // +0x10
        };

        // CachedErrorMessageImpl<lambda>
        class __declspec(novtable) HandleMessage : public CachedErrorMessageBase
        {
        public:
            HandleMessage(const void* const* apVftable, const ArrayHandleLambda& arFunctor) : CachedErrorMessageBase(apVftable), rFunctor(arFunctor) {}

            virtual void GetErrorMsg(BSFixedString& arMessage) const;

            const ArrayHandleLambda& rFunctor;    // +0x08
            BSFixedString sMessage;               // +0x10
        };

        class ReadableStringTable
        {
        public:
            bool ReadString(const BSStorage& aStorage, BSFixedString& arString) const;

            char cPad00[0x18];
        };
    }

    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void Unk01();
        virtual void Unk02();
        virtual void Unk03();
        virtual void Unk04();
        virtual void Unk05();
        virtual void Unk06();
        virtual void Unk07();
        virtual bool GetScriptObjectType(const BSFixedString& asTypeName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType);    // 0x08
        virtual void Unk09();
        virtual void Unk0A();
        virtual void Unk0B();
        virtual void Unk0C();
        virtual void Unk0D();
        virtual void Unk0E();
        virtual void Unk0F();
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual bool GetScriptStructType(const BSFixedString& asTypeName, BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount>& arspType);    // 0x13
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk1A();
        virtual void Unk1B();
        virtual void Unk1C();
        virtual void Unk1D();
        virtual void Unk1E();
        virtual void Unk1F();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk2A();
        virtual void Unk2B();
        virtual void Unk2C();
        virtual void Unk2D();
        virtual void Unk2E();
        virtual void Unk2F();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk3A();
        virtual void Unk3B();
        virtual void Unk3C();
        virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;    // 0x3d
    };

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine
        {
        public:
            struct LoadedArrayEntry
            {
                LoadedArrayEntry() : uiElementCount(0) {}
                LoadedArrayEntry(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arspArray, unsigned int auiElementCount) : spArray(arspArray), uiElementCount(auiElementCount) {}
                explicit LoadedArrayEntry(const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arspArray) : spArray(arspArray), uiElementCount(arspArray.pPtr->size()) {}

                BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> spArray;
                unsigned int uiElementCount;
            };

        private:
            __declspec(noalias) bool CreateArrayImpl(const TypeInfo& aElementType, unsigned int auiElementCount, BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& arspNewArray);
            bool LoadArrayTable(const BSStorage& aStorage, unsigned int& aruiArrayCount, bool& arbDataValid);

        public:
            char cPad0008[0xbec8 - 0x8];
            BSSpinLock LoadTableLock;                                                       // bec8
            char cPad0bed0[0xbf60 - 0xbed0];
            BSTHashMap<unsigned __int64, LoadedArrayEntry> ArrayLoadTable;                  // bf60
            char cPad0bf90[0xc010 - 0xbf90];
            ReadableStringTable kReadableStringTable;                                       // c010
        };

        // src: PC_PDB_2019 0x142746af0
        bool VirtualMachine::LoadArrayTable(const BSStorage& aStorage, unsigned int& aruiArrayCount, bool& arbDataValid)
        {
            MemoryContextScope kContext(0x14);
            bool bResult = aStorage.ReadValue(aruiArrayCount) == BSStorageDefs::kSuccess;
            unsigned __int64 uiscriptHandle = 0;
            BSFixedString sobjTypeName;
            BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> newArray;
            unsigned char ucType = 0;
            for (unsigned int i = 0; i < aruiArrayCount && bResult; ++i)
            {
                bool bReadOK = aStorage.ReadValue(uiscriptHandle) == BSStorageDefs::kSuccess && aStorage.ReadValue(ucType) == BSStorageDefs::kSuccess;
                TypeInfo::RawType eType;
                if (TypeInfo::IsValidRawType(ucType))
                    eType = (TypeInfo::RawType)ucType;
                else
                {
                    char serrorString[1024];
                    FormatTextBuffer(serrorString, sizeof(serrorString), "Loaded invalid type %u for array 0x%016I64X", ucType, uiscriptHandle);
                    PostError(TextMessage(BSScript_Internal_CachedErrorMessageImpl_char_vftable_2, serrorString), ErrorLogger::kError);
                    eType = TypeInfo::kNone;
                    arbDataValid = false;
                }

                if (eType == TypeInfo::kObject || eType == TypeInfo::kStruct)
                    bReadOK = bReadOK && kReadableStringTable.ReadString(aStorage, sobjTypeName);
                else
                    sobjTypeName = BSShaderDataEmptyPath();

                unsigned int uiCount;
                bResult = bReadOK && aStorage.ReadValue(uiCount) == BSStorageDefs::kSuccess;
                if (bResult)
                {
                    TypeInfo newType;
                    newType.SetRawType(eType);
                    bool bTypeOK;
                    if (eType == TypeInfo::kObject)
                    {
                        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
                        bTypeOK = GetScriptObjectType(sobjTypeName, pobjType) && pobjType.pPtr;
                        if (bTypeOK)
                            newType = TypeInfo(pobjType, false);
                    }
                    else if (eType == TypeInfo::kStruct)
                    {
                        BSTSmartPointer<StructTypeInfo, BSTSmartPointerIntrusiveRefCount> pstructType;
                        bTypeOK = GetScriptStructType(sobjTypeName, pstructType) && pstructType.pPtr;
                        if (bTypeOK)
                            newType = TypeInfo(pstructType, false);
                    }
                    else
                        bTypeOK = true;

                    if (bTypeOK && CreateArrayImpl(newType, uiCount, newArray) && newArray.pPtr)
                    {
                        BSAutoLock<BSSpinLock> kLock(LoadTableLock);
                        LoadedArrayEntry tempEntry;
                        if (ArrayLoadTable.GetValue(uiscriptHandle, tempEntry) && tempEntry.spArray.pPtr)
                        {
                            ArrayHandleLambda kFunctor(uiscriptHandle);
                            PostError(HandleMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_03937cd3_vftable, kFunctor), ErrorLogger::kError);
                            arbDataValid = false;
                        }
                        else
                            ArrayLoadTable.SetAt(uiscriptHandle, LoadedArrayEntry(newArray));
                    }
                    else
                    {
                        ArrayLoadTable.SetAt(uiscriptHandle, LoadedArrayEntry(BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>(), uiCount));
                        ArrayHandleLambda kFunctor(uiscriptHandle);
                        PostError(HandleMessage(BSScript_Internal_CachedErrorMessageImpl_lambda_9c72b51f_vftable, kFunctor), ErrorLogger::kError);
                        arbDataValid = false;
                    }
                }
                else
                    PostError(TextMessage(BSScript_Internal_CachedErrorMessageImpl_char_vftable, "Unable to load array table entry from save game"), ErrorLogger::kError);
            }
            return bResult;
        }
    }
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadArrayTable

// @f4 0x142747290
namespace ns_BSScript_Internal_VirtualMachine_SaveStackTable {
class BSFixedString;
void BSFixedString_ctor_void(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;
}
void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

struct BSStorage {
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int PrepareStreamBuffer(size_t);
  template <class T> int writeValue(T value) {
    if (!buffered || !buffer)
      return write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    int result = PrepareStreamBuffer(sizeof(T));
    if (result)
      return result;
    Buffer &active = *buffer;
    *reinterpret_cast<T *>(active.cursor) = value;
    active.cursor += sizeof(T);
    return 0;
  }
};

namespace BSScript {
namespace Internal {
class Stack;
struct StackEntry {
  unsigned id;
  Stack *stack;
  StackEntry *next;
};
struct VirtualMachine;
struct WriteStackTableFunctor {
  BSStorage &akStorage;
  const VirtualMachine &vm;
  bool bSuccess;
  int BSScript_Internal_WriteStackTableFunctor_operator_call(unsigned auiStackID, Stack *const *);
};
struct StackIterator {
  enum Position { First, Last };
  StackEntry *current, *limit;
  StackIterator(unsigned capacity, StackEntry *data, Position pos)
      : current(0), limit(0) {
    if (pos == First) {
      if (data) {
        limit = data + capacity;
        current = data;
        while (!atOccupiedOrEnd())
          ++current;
      }
    } else {
      current = data ? data + capacity : 0;
      limit = current;
    }
  }
  bool atOccupiedOrEnd() const { return current >= limit || current->next != 0; }
  StackIterator &operator++() {
    do {
      ++current;
    } while (current < limit && !current->next);
    return *this;
  }
  bool operator!=(const StackIterator &other) const {
    return current != other.current;
  }
};
struct StackTable {
  char allocator[12];
  unsigned capacity;
  unsigned freeCount;
  char rest[20];
  StackEntry *data;
};
struct VirtualMachine {
  struct Methods {
    void *preceding[61];
    void (*PostError)(const VirtualMachine *, const ICachedErrorMessage &,
                      unsigned);
  } *methods;
  char before[0xbd58];
  StackTable kAllRunningStacks;
  char between[0x30];
  unsigned uiNextStackID;
  bool SaveStackTable(BSStorage &akStorage) const;
};
// src: PC_PDB_2019 0x142747290
bool VirtualMachine::SaveStackTable(BSStorage &akStorage) const {
  bool bOK = akStorage.writeValue(uiNextStackID) == 0 &&
             akStorage.writeValue(kAllRunningStacks.capacity -
                                  kAllRunningStacks.freeCount) == 0;
  if (bOK) {
    WriteStackTableFunctor kwriteFunctor = {akStorage, *this, true};
    StackIterator it(kAllRunningStacks.capacity, kAllRunningStacks.data,
                     StackIterator::First);
    StackIterator end(kAllRunningStacks.capacity, kAllRunningStacks.data,
                      StackIterator::Last);
    int action = 1;
    while (it != end && action == 1) {
      action = kwriteFunctor.BSScript_Internal_WriteStackTableFunctor_operator_call(it.current->id, &it.current->stack);
      ++it;
    }
    bOK = kwriteFunctor.bSuccess;
  }
  if (!bOK) {
    CachedErrorMessageImpl<const char *> msg(
        "Unable to write stack table to save game");
    methods->PostError(this, msg, 2);
  }
  return bOK;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveStackTable

// @f4 0x142747e20
#pragma push_macro("VSLOT")
namespace ns_BSScript_Internal_VirtualMachine_SaveObjects {
// BSScript::Internal::VirtualMachine::SaveObjects: writes every attached script object (kAttachedScripts, a
// BSTHashMap of handle -> BSTSmallSharedArray<AttachedScript>, walked by an inlined ForEach whose lambda builds a
// WriteSingleObjectFunctor per handle), then the detached scripts (kDetachedScripts) with the invalid handle, and
// posts "Unable to write objects to save game" on failure. No exception frame in the game: builds without /EHsc.
// Uses __forceinline on the hash-map ForEach and on the closure's operator() (the game inlines both). Builds on the
// layout notes of two earlier contributors' attempts (the hash-map entry and the error-message frame).

class BSStorage;

// src: PC_PDB_2019 (class BSFixedString, 8 bytes); private copy: needs the constructor and destructor
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template<class T> class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* p) : pItem(p) {}
    bool operator!=(const BSTArrayIterator& rhs) const { return pItem != rhs.pItem; }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T* pItem;
};

template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<const T> iterator;
    bool empty() const { return size == 0; }
    iterator begin() const { return iterator(empty() ? 0 : static_cast<const T*>(this->data)); }
    iterator end() const { return iterator(empty() ? 0 : static_cast<const T*>(this->data) + size); }
};

namespace BSContainer {
template <class Container, class Functor>
ForEachResult ForEach(Container& arContainer, Functor& arFunctor) {
    ForEachResult eResult = kContinue;
    for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it) {
        eResult = arFunctor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}

// BSTHashMap<K, V, BSTDefaultScatterTable>: 8-byte head, then the scatter table (capacity +0x0c, free +0x10,
// entries +0x28; entry = key, value, pNext)
template <class K, class V>
class BSTHashMap {
public:
    struct Entry {
        K key;
        V value;
        Entry* pNext;
    };
    static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }

    template <class Functor>
    __forceinline BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const Entry* pCurrent = 0;
        const Entry* pEnd = 0;
        if (pEntries) {
            pCurrent = pEntries;
            pEnd = pEntries + uiCapacity;
            while (!IsEndOrValid(pCurrent, pEnd))
                ++pCurrent;
        }
        const Entry* pStop = pEntries ? pEntries + uiCapacity : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pCurrent != pStop && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pCurrent->key, pCurrent->value);
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }
        return eResult;
    }

    unsigned __int64 uiHead;
    unsigned int uiPad08;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    const Entry* pSentinel;
    unsigned __int64 uiAllocPad;
    Entry* pEntries;
};

// BSTSmallSharedArray<T>: size, then one inline element or the heap block
template <class T>
class BSTSmallSharedArray {
public:
    const T* data() const { return uiSize > 1 ? pHeap : &kLocal; }
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor) const {
        const T* pData = data();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (unsigned int i = 0; i < uiSize && eResult == BSContainer::kContinue; ++i)
            eResult = arFunctor(pData[i]);
        return eResult;
    }
    unsigned int uiSize;
    union {
        T* pHeap;
        T kLocal;
    };
};

namespace BSScript {
class Object;

class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : kMessage(aMessage) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    T kMessage;                            // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

#define VSLOT(n) virtual void VirtualSlot##n();
class IVirtualMachine {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60)
    virtual void PostError(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;   // +0x1e8

    void PostError(const char* apMessage, ErrorLogger::Severity aeSeverity) const {
        PostError(Internal::CachedErrorMessageImpl<const char*>(apMessage), aeSeverity);
    }

    volatile unsigned int uiRefCount;   // 08 (BSIntrusiveRefCounted)
};

class IVMObjectBindInterface { public: virtual ~IVMObjectBindInterface(); };
class IVMSaveLoadInterface { public: virtual ~IVMSaveLoadInterface(); };
class IVMDebugInterface { public: virtual ~IVMDebugInterface(); };

class IObjectHandlePolicy {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5)
    virtual unsigned __int64 EmptyHandle() const;   // +0x30
};

template <class T> class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* pObject;
};

namespace Internal {
class VirtualMachine;

// an attached script: the object pointer with a flag in bit 0
class AttachedScript {
public:
    Object* get() const { return reinterpret_cast<Object*>(uiData & ~static_cast<unsigned __int64>(1)); }
    unsigned __int64 uiData;
};

class WriteSingleObjectFunctor {
public:
    WriteSingleObjectFunctor(BSStorage& arStorage, IObjectHandlePolicy& arHandlePolicy, const IVMSaveLoadInterface& arSaveLoadInterface, const VirtualMachine& arVM, unsigned __int64 auiHandle)
        : rStorage(arStorage), rHandlePolicy(arHandlePolicy), rSaveLoadInterface(arSaveLoadInterface), rVM(arVM), uiHandle(auiHandle), bSuccess(true) {}
    BSContainer::ForEachResult operator()(const AttachedScript& arScript) {
        WriteObjectToDisk(arScript.get());
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Object>& arspObject) {
        WriteObjectToDisk(arspObject.get());
        return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
    }
    void WriteObjectToDisk(const Object* apObject);   // 0x14274b470

    BSStorage& rStorage;                              // 00
    IObjectHandlePolicy& rHandlePolicy;               // 08
    const IVMSaveLoadInterface& rSaveLoadInterface;   // 10
    const VirtualMachine& rVM;                        // 18
    unsigned __int64 uiHandle;                        // 20
    bool bSuccess;                                    // 28
};

// src: PC_PDB_2019 (class BSScript::Internal::VirtualMachine, 0xc080)
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface {
    bool SaveObjects(BSStorage& akStorage) const;
public:
    char pad28[0x90 - 0x28];
    IObjectHandlePolicy& rkHandlePolicy;                                     // 0090
    char pad98[0xbe00 - 0x98];
    BSTHashMap<unsigned __int64, BSTSmallSharedArray<AttachedScript> > kAttachedScripts;   // be00
    unsigned int uiNextObjectToClean;                                         // be30
    unsigned __int64 NextAttachedObjToClean;                                  // be38
    BSTArray<BSTSmartPointer<Object> > kDetachedScripts;                      // be40
};

// the closure SaveObjects hands to kAttachedScripts.ForEach, inlined in the game (__forceinline): its captures are
// taken before the walk (the save/load interface first, so the conversion keeps its null test) and it carries the
// running result, read back after the walk (a bool& capture lets the optimiser thread the empty-map path)
struct AttachedSaver {
    const IVMSaveLoadInterface& rSaveLoadInterface;
    BSStorage& rStorage;
    IObjectHandlePolicy& rHandlePolicy;
    const VirtualMachine& rVM;
    bool bResult;
    __forceinline BSContainer::ForEachResult operator()(const unsigned __int64& auiHandle, const BSTSmallSharedArray<AttachedScript>& arScripts) {
        WriteSingleObjectFunctor kFunctor(rStorage, rHandlePolicy, rSaveLoadInterface, rVM, auiHandle);
        arScripts.ForEach(kFunctor);
        bResult = (bResult && kFunctor.bSuccess) ? true : false;
        return bResult ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// src: PC_PDB_2019 0x142747e20
bool VirtualMachine::SaveObjects(BSStorage& akStorage) const {
    AttachedSaver kSaver = { *this, akStorage, rkHandlePolicy, *this, true };
    kAttachedScripts.ForEach(kSaver);
    bool bResult = kSaver.bResult;
    if (bResult) {
        WriteSingleObjectFunctor kwriteObjFunctor(akStorage, rkHandlePolicy, *this, *this, rkHandlePolicy.EmptyHandle());
        BSContainer::ForEach(kDetachedScripts, kwriteObjFunctor);
        bResult = kwriteObjFunctor.bSuccess;
    }
    if (!bResult)
        PostError("Unable to write objects to save game", ErrorLogger::kError);
    return bResult;
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveObjects
#pragma pop_macro("VSLOT")

// @f4 0x142748070
namespace ns_BSScript_Internal_VirtualMachine_LoadObjects {
struct BSFixedString;
void BSFixedString_ctor_void(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t, unsigned) const = 0;
  virtual unsigned Read(size_t, void *) const = 0;
};
typedef unsigned __int64 ObjectHandle;
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, ObjectHandle, unsigned);
extern int BSsprintf_char_u_int64_char(char *, size_t, const char *, ...);
template <class T> class BSTScrapSet;
extern bool BSTBTreePolicy_SetAtImpl_u_int_u_int(BSTScrapSet<unsigned> *, const unsigned &,
                          const unsigned &);

namespace BSScript {
class Object {
public:
  char typeAndState[0x18];
  void *pLockStructure;
  bool hasLock() const {
    return (reinterpret_cast<size_t>(pLockStructure) & 1) != 0;
  }
  void *lockData() const {
    return reinterpret_cast<void *>(reinterpret_cast<size_t>(pLockStructure) &
                                    ~size_t(1));
  }
  void IncRef();
  unsigned DecRef();
  ~Object();
  static void operator delete(void *memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
  }
};
struct IVMSaveLoadInterface {
  void *methods;
};
namespace Internal {
class VirtualMachine;
struct VMMethods {
  void *operations[61];
  void (*postError)(VirtualMachine *, const ICachedErrorMessage &, unsigned);
};
struct ScopedObject {
  Object *ptr;
  ScopedObject() : ptr(0) {}
  void Set(Object *value) {
    if (value) {
      ptr = value;
      value->IncRef();
    }
  }
  void release() {
    if (ptr && !ptr->DecRef())
      delete ptr;
  }
};
struct ObjectMap {
  struct Entry {
    ObjectHandle key;
    Object *object;
    Entry *next;
  };
  size_t allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool find(ObjectHandle handle, ScopedObject &out) const {

    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, handle, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && entry->key != handle) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out.Set(found->object);
      return true;
    }
    return false;
  }
};
class VirtualMachine {
public:
  VMMethods *methods;
  char interfaces[16];
  IVMSaveLoadInterface saver;
  char runtime[0xbec8 - 0x20];
  BSSpinLock LoadTableLock;
  ObjectMap LoadTable;
  template <class T> void report(T text) {
    CachedErrorMessageImpl<T> error(text);
    methods->postError(this, error, 2);
  }

private:
  bool LoadObjects(const BSStorage &, unsigned, bool &,
                   BSTScrapSet<unsigned> &);
};
} // namespace Internal
} // namespace BSScript
extern bool BSScript_Object_LoadObject(BSScript::Object *, const BSStorage &,
                          const BSScript::IVMSaveLoadInterface *,
                          BSScript::Internal::VirtualMachine *, bool &,
                          unsigned &);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  void restore() { etMemContextS_2 = previous; }
};
struct SpinGuard {
  BSSpinLock *lock;
  explicit SpinGuard(BSSpinLock &value) : lock(&value) { lock->Lock(); }
  ~SpinGuard() {
    if (lock)
      lock->Unlock();
  }
};

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 0x142748070
bool VirtualMachine::LoadObjects(
    const BSStorage &akStorage, unsigned auiObjCount, bool &arbDataValid,
    BSTScrapSet<unsigned> &arkPossiblyDeadlockedStacks) {
  MemoryContext context(20);
  bool success = true;
  ObjectHandle handle = 0;
  {
    SpinGuard guard(LoadTableLock);
    for (unsigned i = 0; i < auiObjCount && success; ++i) {
      ObjectHandle input;
      unsigned result = akStorage.Read(sizeof(input), &input);
      if (!result)
        handle = input;
      success = result == 0;
      if (success) {
        ScopedObject owner;
        LoadTable.find(handle, owner);
        Object *object = owner.ptr;
        bool bobjValid = true;
        unsigned uistackLockedTo = 0;
        success = BSScript_Object_LoadObject(object, akStorage, this ? &saver : 0, this,
                                bobjValid, uistackLockedTo);
        if (object) {
          if (success && bobjValid) {
            if (object->hasLock() && object->lockData())
              BSTBTreePolicy_SetAtImpl_u_int_u_int(&arkPossiblyDeadlockedStacks, uistackLockedTo,
                            uistackLockedTo);
          } else {
            char serrorText[1024];
            BSsprintf_char_u_int64_char(serrorText, sizeof(serrorText),
                          "Unable to load object 0x%016I64X from save game",
                          handle);
            report(serrorText);
            arbDataValid = false;
          }
          owner.release();
        } else {
          char serrorText[1024];
          BSsprintf_char_u_int64_char(serrorText, sizeof(serrorText),
                        "Object 0x%016I64X not found on load", handle);
          report(serrorText);
          arbDataValid = false;
        }
      } else {
        report("Unable to load object handle from save game");
      }
    }
  }
  context.restore();
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadObjects

// @f4 0x142748420
namespace ns_BSScript_Internal_VirtualMachine_SaveStructs {
// BSScript_Internal_VirtualMachine_SaveStructs  // src: PDB 1.10.155 BSScript::Internal::VirtualMachine::SaveStructs

// src: PDB 1.10.155 (the decorated name in the listing is not in the BSScript namespace)
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

namespace Internal {

class Struct;

// The VM's array of script structs that take part in a save game.
struct StructArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Struct** begin() const {
        return base.size == 0 ? 0 : static_cast<Struct**>(allocator.data);
    }

    Struct** end() const {
        return base.size == 0 ? 0 : static_cast<Struct**>(allocator.data) + base.size;
    }
};

// The error object the VM reports when a struct cannot be written.
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T a_message) : message(a_message) {}

    T message;
    BSFixedString string;
};

class VirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void ReportError(ICachedErrorMessage* error, uint32_t type);

    uint8_t unk_0008[0xbe68 - 8];
    StructArray structs;
};

struct StructVisitor {
    VirtualMachine* vm;
    bool* result;
    void* arg;
};

}  // namespace Internal
}  // namespace BSScript

extern uint32_t lambda_2b59ae28_operator_call(BSScript::Internal::StructVisitor* visitor, BSScript::Internal::Struct*& entry);

bool BSScript_Internal_VirtualMachine_SaveStructs(BSScript::Internal::VirtualMachine* vm, void* arg)
{
    bool result = true;

    {
        BSScript::Internal::StructVisitor visitor;
        visitor.vm = vm;
        visitor.result = &result;
        visitor.arg = arg;

        BSScript::Internal::Struct** it = vm->structs.begin();
        BSScript::Internal::Struct** end = vm->structs.end();
        for (; it != end; ++it) {
            if (lambda_2b59ae28_operator_call(&visitor, *it) != 1) {
                break;
            }
        }
    }

    if (!result) {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Unable to write structs to save game");
        vm->ReportError(&error, 2);
    }

    return result;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveStructs

// @f4 0x142748530
namespace ns_BSScript_Internal_VirtualMachine_LoadStructs {
struct BSFixedString;
void BSFixedString_ctor_void(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
struct MessageMethods;
struct ICachedErrorMessage {
  MessageMethods *methods;
};
} // namespace BSScript
extern void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
extern void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
extern BSScript::MessageMethods BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_vftable, BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_vftable, BSScript_Internal_CachedErrorMessageImpl_char_vftable;
namespace BSScript {
namespace Internal {
struct ErrorBase : ICachedErrorMessage {
  ErrorBase(MessageMethods &ops) {
    BSScript_ICachedErrorMessage_ctor(this);
    methods = &ops;
  }
  ~ErrorBase() { BSScript_ICachedErrorMessage_dtor(this); }
};
struct HandleErrorCapture {
  const unsigned __int64 &handle;
};
struct CachedHandleError : ErrorBase {
  const HandleErrorCapture &message;
  BSFixedString cache;
  CachedHandleError(MessageMethods &ops, const HandleErrorCapture &msg)
      : ErrorBase(ops), message(msg) {}
};
} // namespace Internal
} // namespace BSScript
class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t, unsigned) const = 0;
  virtual unsigned Read(size_t, void *) const = 0;
};
typedef unsigned __int64 ObjectHandle;
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, ObjectHandle, unsigned);
namespace BSScript {
class Struct {
public:
  volatile long refs;
  void IncRef() { _InterlockedIncrement(&refs); }
  unsigned DecRef() { return _InterlockedDecrement(&refs); }
  ~Struct();
  static void operator delete(void *memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
  }
};
struct IVMSaveLoadInterface {
  void *methods;
};
namespace Internal {
class VirtualMachine;
struct VMMethods {
  void *operations[61];
  void (*postError)(VirtualMachine *, const ICachedErrorMessage &, unsigned);
};
struct ScopedStruct {
  Struct *ptr;
  ScopedStruct() : ptr(0) {}
  void Set(Struct *value) {
    if (value) {
      ptr = value;
      value->IncRef();
    }
  }
  void release() {
    if (ptr && !ptr->DecRef())
      delete ptr;
  }
};
struct StructMap {
  struct Entry {
    ObjectHandle key;
    Struct *object;
    Entry *next;
  };
  size_t allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool find(const ObjectHandle &handle, ScopedStruct &out) const {

    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, handle, 0);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && entry->key != handle) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel) {
            entry = 0;
            break;
          }
        }
        found = entry;
      }
    }
    if (found) {
      out.Set(found->object);
      return true;
    }
    return false;
  }
};
class VirtualMachine {
public:
  VMMethods *methods;
  char interfaces[16];
  IVMSaveLoadInterface saver;
  char runtime[0xbec8 - 0x20];
  BSSpinLock LoadTableLock;
  char objectAndHandleTables[0x60];
  StructMap StructLoadTable;
  void reportHandle(MessageMethods &methodsForError,
                    const HandleErrorCapture &capture) {
    CachedHandleError msg(methodsForError, capture);
    methods->postError(this, msg, 2);
  }
  void reportText(const char *text) {
    struct TextError : ErrorBase {
      const char *message;
      BSFixedString cache;
      TextError(const char *value) : ErrorBase(BSScript_Internal_CachedErrorMessageImpl_char_vftable), message(value) {}
    } error(text);
    methods->postError(this, error, 2);
  }

private:
  bool LoadStructs(const BSStorage &, unsigned, bool &);
};
} // namespace Internal
} // namespace BSScript
extern bool BSScript_Struct_LoadStruct(BSScript::Struct *, const BSStorage &,
                          const BSScript::IVMSaveLoadInterface *,
                          BSScript::Internal::VirtualMachine *, bool &);
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  void restore() { etMemContextS_2 = previous; }
};
struct SpinGuard {
  BSSpinLock *lock;
  explicit SpinGuard(BSSpinLock &value) : lock(&value) { lock->Lock(); }
  ~SpinGuard() {
    if (lock)
      lock->Unlock();
  }
};

namespace BSScript {
namespace Internal {
// src: PC_PDB_2019 0x142748530
bool VirtualMachine::LoadStructs(const BSStorage &aStorage,
                                 unsigned auiStructCount, bool &arbDataValid) {
  MemoryContext context(20);
  bool success = true;
  ObjectHandle uistructHandle = 0;
  {
    SpinGuard guard(LoadTableLock);
    for (unsigned i = 0; i < auiStructCount && success; ++i) {
      ObjectHandle input;
      unsigned result = aStorage.Read(sizeof(input), &input);
      if (!result)
        uistructHandle = input;
      success = result == 0;
      if (success) {
        ScopedStruct owner;
        StructLoadTable.find(uistructHandle, owner);
        Struct *object = owner.ptr;
        bool bstructValid = true;
        success = BSScript_Struct_LoadStruct(object, aStorage, this ? &saver : 0, this,
                                bstructValid);
        if (object) {
          if (!success || !bstructValid) {
            HandleErrorCapture capture = {uistructHandle};
            reportHandle(BSScript_Internal_CachedErrorMessageImpl_lambda_9455d53f_vftable, capture);
            arbDataValid = false;
          }
          owner.release();
        } else {
          HandleErrorCapture capture = {uistructHandle};
          reportHandle(BSScript_Internal_CachedErrorMessageImpl_lambda_fb99de77_vftable, capture);
          arbDataValid = false;
        }
      } else {
        reportText("Unable to load struct handle from save game");
      }
    }
  }
  context.restore();
  return success;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadStructs

// @f4 0x142748970
namespace ns_BSScript_Internal_VirtualMachine_LoadArrays {
struct BSFixedString;
void BSFixedString_ctor_void(BSFixedString *);
void BSFixedString_dtor(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(this); }
  ~BSFixedString() { BSFixedString_dtor(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

namespace BSScript {
class ICachedErrorMessage {
public:
  ICachedErrorMessage();
  virtual ~ICachedErrorMessage();
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

namespace BSScript {
class IStore {
public:
  virtual ~IStore();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual unsigned Seek(size_t offset, unsigned origin) const = 0;
  virtual unsigned Read(size_t size, void *out) const = 0;
  virtual unsigned Write(size_t, const void *) = 0;
  virtual void StoreSlot6() = 0;
  virtual void StoreSlot7() = 0;
  virtual const BSFixedString &GetName() const = 0;
};
} // namespace BSScript
using BSScript::IStore;
typedef unsigned __int64 ArrayHandle;
struct ArrayData {
  long references;
};
struct ArrayView {
  struct Pointer {
    ArrayData *ptr;
    void BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine(const Pointer &);
  } object;
  unsigned type;
  ArrayView &operator=(const ArrayView &other) {
    object.BSTSmartPointer_operator_assign_BSScriptInternalVirtualMachine(other.object);
    type = other.type;
    return *this;
  }
};
void BSScript_Array_dtor(ArrayData *);
struct Heap;
extern Heap MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(Heap *, int *);
void MemoryManager_Deallocate(Heap *, ArrayData *, unsigned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned *, ArrayHandle, unsigned);
struct ArrayBucket {
  ArrayHandle handle;
  ArrayView array;
  ArrayBucket *next;
};
struct ArrayMap {
  unsigned flags, capacity, freeCount, lastFree;
  ArrayBucket *sentinel;
  void *allocator;
  ArrayBucket *buckets;
  bool find(ArrayHandle handle, ArrayView &value) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, handle, 0);
    ArrayBucket *found = 0;
    if (buckets) {
      ArrayBucket *entry = buckets + (size_t(capacity - 1) & hash);
      if (entry && entry->next) {
        while (entry && entry->handle != handle) {
          entry = entry->next;
          if (!entry)
            break;
          if (entry == sentinel)
            return false;
        }
        found = entry;
      }
    }
    if (found) {
      value = found->array;
      return true;
    }
    return false;
  }
};
struct VM;
struct SaveInterface {
  void *methods;
};
struct VMMethods {
  void *operations[61];
  void (*postError)(VM *, const BSScript::ICachedErrorMessage &, unsigned);
};
struct VM {
  VMMethods *methods;
  char bases[16];
  SaveInterface saver;
  char runtimeState[0xbec8 - 0x20];
  BSSpinLock arrayLock;
  char arrayState[0xbf68 - 0xbed0];
  ArrayMap arrays;
  template <class T> void report(T msg) {
    methods->postError(this, BSScript::Internal::CachedErrorMessageImpl<T>(msg),
                       2);
  }
};
bool BSScript_Array_LoadArray(ArrayData *, unsigned, IStore *, SaveInterface *, VM *,
                   bool *);
void BSsprintf_char_u_int64_char(char *, size_t, const char *, ...);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS_2) {
    etMemContextS_2 = value;
  }
  void restore() { etMemContextS_2 = previous; }
};
// Reads the saved array handles and loads each array, reporting arrays that are missing or fail to load.
bool BSScript_Internal_VirtualMachine_LoadArrays(VM *vm, IStore *store, unsigned count, bool *arraysValid) {
  MemoryContext context(20);
  bool success = true;
  ArrayHandle handle = 0;
  {
    BSAutoLock<BSSpinLock> guard(vm->arrayLock);
    unsigned i = 0;
    for (; i < count && success; ++i) {
      ArrayHandle input;
      int result = store->Read(sizeof(input), &input);
      if (result == 0)
        handle = input;
      success = result == 0;
      if (success) {
        ArrayView array;
        ArrayData *selected = 0;
        array.object.ptr = 0;
        unsigned arrayType = 0;
        array.type = 0;
        if (vm->arrays.find(handle, array)) {
          selected = array.object.ptr;
          arrayType = array.type;
        }
        bool valid = true;
        success = BSScript_Array_LoadArray(selected, arrayType, store, vm ? &vm->saver : 0,
                                vm, &valid);
        if (selected) {
          if (!success || !valid) {
            char message[1024];
            BSsprintf_char_u_int64_char(message, sizeof(message),
                          "Unable to load array 0x%016I64X from save game",
                          handle);
            vm->report(message);
            *arraysValid = false;
          }
          if (!(_InterlockedExchangeAdd(&selected->references, -1) - 1)) {
            ArrayData *data = array.object.ptr;
            BSScript_Array_dtor(data);
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, 0);
          }
        } else {
          char message[1024];
          BSsprintf_char_u_int64_char(message, sizeof(message),
                        "Array 0x%016I64X not found on load", handle);
          vm->report(message);
          *arraysValid = false;
        }
      } else {
        vm->report("Unable to load array handle from save game");
      }
    }
  }
  context.restore();
  return success;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadArrays

// @f4 0x142748d00
namespace ns_BSScript_Internal_VirtualMachine_SaveStacks {
// src: PC_PDB_2019 (BSFixedString: the pooled string entry; constructor 0x141b41ca0, destructor 0x141b41e60)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData;
};

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class BSStorage;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

namespace BSScript
{
class Stack;
class IObjectHandlePolicy;
class IStackCallbackSaveInterface;
class IVMSaveLoadInterface;

// src: PC_PDB_2019 (BSScript::ErrorLogger::Severity)
struct ErrorLogger
{
    enum Severity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

// src: PC_PDB_2019 (BSScript::ICachedErrorMessage: constructor 0x14270a120, destructor 0x14270a140)
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

// src: PC_PDB_2019 (BSScript::IVirtualMachine; only the logger slot is called here)
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void Slot1E0();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arError, ErrorLogger::Severity aeSeverity) const;   // 0x1e8

    unsigned int uiRefCount;   // 0x08
};

class IVMObjectBindInterface
{
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
};

namespace Internal
{
// src: PC_PDB_2019 (BSScript::Internal::CachedErrorMessageImpl<T>: the message, then a cached copy of it)
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    explicit CachedErrorMessageImpl(const T& aMessage) : kMessage(aMessage) {}

    T kMessage;               // 0x08
    BSFixedString kCached;    // 0x10
};

namespace
{
// src: PC_PDB_2019 (BSScript::Internal::`anonymous namespace'::WriteStacksFunctor; operator() is 0x14275f520)
struct WriteStacksFunctor
{
    // Q14: the save/load interface and the VM come in as pointers: the game converts this to the interface with a null test
    WriteStacksFunctor(BSStorage& arStorage, const IObjectHandlePolicy& arHandlePolicy, const IVMSaveLoadInterface* apSaveLoadInterface,
                       const IVirtualMachine* apVM, const IStackCallbackSaveInterface& arStackCallbackSaveInterface)
        : rkStorage(arStorage), rkHandlePolicy(arHandlePolicy), pSaveLoadInterface(apSaveLoadInterface), pVM(apVM),
          rkStackCallbackSaveInterface(arStackCallbackSaveInterface), bSuccess(true)
    {
    }

    BSContainer::ForEachResult BSScript_Internal_WriteStacksFunctor_operator_call(unsigned int auiStackID, const BSTSmartPointer<Stack>& arspStack);

    BSStorage& rkStorage;                                              // 0x00
    const IObjectHandlePolicy& rkHandlePolicy;                         // 0x08
    const IVMSaveLoadInterface* pSaveLoadInterface;                    // 0x10
    const IVirtualMachine* pVM;                                        // 0x18
    const IStackCallbackSaveInterface& rkStackCallbackSaveInterface;   // 0x20
    bool bSuccess;                                                     // 0x28
};
}

// src: PC_PDB_2019 (BSTHashMap<unsigned int, BSTSmartPointer<Stack>>: 8 bytes, then the scatter table)
class StackMap
{
public:
    struct Entry
    {
        unsigned int uiKey;                 // 0x00
        BSTSmartPointer<Stack> spValue;     // 0x08
        Entry* pNext;                       // 0x10
    };

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }

    struct iterator
    {
        iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pEntries)
        {
            pEntry = pEntries;
            pEnd = pEntries + uiCapacity;
            // Q14: the condition in an inline call keeps the game's top-tested loop
            while (IsUnoccupied(pEntry, pEnd))
                ++pEntry;
        }
        return iterator(pEntry, pEnd);
    }
    iterator end() const
    {
        Entry* pEnd = pEntries ? pEntries + uiCapacity : 0;
        return iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEach(F& arFunctor) const
    {
        // Q14: a while loop with the increment after the call; the for form lays the result test out differently
        iterator it = begin();
        const iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != itEnd && eResult == BSContainer::kContinue)
        {
            eResult = arFunctor.BSScript_Internal_WriteStacksFunctor_operator_call(it->uiKey, it->spValue);
            ++it;
        }
    }

    void* pPad00;               // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiCapacity;    // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiGood;        // 0x14
    Entry* pSentinel;           // 0x18
    void* pAllocatorPad;        // 0x20
    Entry* pEntries;            // 0x28
};

// src: PC_PDB_2019 (BSScript::Internal::VirtualMachine; only the members used here)
class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface
{
public:
    bool SaveStacks(BSStorage& akStorage) const;

    char cPad20[0x70];                                           // 0x20
    IObjectHandlePolicy& rkHandlePolicy;                         // 0x90
    char cPad98[0x10];                                           // 0x98
    IStackCallbackSaveInterface& rkStackCallbackSaveInterface;   // 0xa8
    char cPadB0[0xbd60 - 0xb0];                                  // 0xb0
    StackMap kAllRunningStacks;                                  // 0xbd60
};

// src: PC_PDB_2019 0x142748d00
bool VirtualMachine::SaveStacks(BSStorage& akStorage) const
{
    bool bSuccess = true;
    // Q14: the functor's scope ends before the error message, so both use the same stack slot as in the game
    {
        WriteStacksFunctor kwriteFunctor(akStorage, rkHandlePolicy, this, this, rkStackCallbackSaveInterface);
        kAllRunningStacks.ForEach(kwriteFunctor);
        bSuccess = kwriteFunctor.bSuccess;
    }
    if (!bSuccess)
    {
        CachedErrorMessageImpl<const char*> kError("Unable to write stacks to save game");
        PostCachedErrorToLogger(kError, ErrorLogger::kError);
    }
    return bSuccess;
}
}
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveStacks

// @f4 0x142749cb0
namespace ns_BSScript_Internal_VirtualMachine_LoadQueuedUnbindArray {
// The engine's main heap.
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

// Files the thread's allocations under one memory context for its lifetime.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t auiOffset, int aiOrigin) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, char* apBytes) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const {
        T value;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<char*>(&value));
        if (eResult == BSStorageDefs::kSuccess) {
            arValue = value;
        }
        return eResult;
    }
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

namespace BSScript {

class Object {
public:
    ~Object();

    void IncRef();
    uint32_t DecRef();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& arOther) : ptr(arOther.ptr) {
        if (ptr) {
            ptr->IncRef();
        }
    }
    ~BSTSmartPointer() {
        T* pObject = ptr;
        if (pObject && pObject->DecRef() == 0) {
            delete pObject;
        }
    }

    T* get() const { return ptr; }

    T* ptr;
};

namespace ErrorLogger {
enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3
};
}

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : errorMessage(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, ErrorLogger::Severity aeSeverity) const;

    uint32_t uiRefCount;
};

class IVMObjectBindInterface {
public:
    virtual void VirtualFunction000();
};

class IVMSaveLoadInterface {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual bool GetObjectBySaveHandle(uint64_t auiHandle, BSTSmartPointer<Object>& arObject) const;
};

namespace Internal {

// An object waiting to be unbound after the load.
struct QueuedUnbind {
    QueuedUnbind(const BSTSmartPointer<Object>& arObject, uint32_t auiData) : spObject(arObject), uiData(auiData) {}

    BSTSmartPointer<Object> spObject;
    uint32_t uiData;
};

// BSTArray<QueuedUnbind, BSTArrayHeapAllocator>.
class QueuedUnbindArray {
public:
    QueuedUnbind* Data() const { return static_cast<QueuedUnbind*>(allocator.data); }

    uint32_t Add(const QueuedUnbind& arItem) {
        HeapAllocatorFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t uiIndex = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(QueuedUnbind));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (&Data()[uiIndex]) QueuedUnbind(arItem);
        return uiIndex;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface {
private:
    bool LoadQueuedUnbindArray(const BSStorage& akStorage, bool& arbDataValid);

    char aUnknown0020[0xbf78];
    QueuedUnbindArray kQueuedUnbinds;
};

// Reads the objects queued for unbinding from a save game.
// src: PC_PDB_2019 0x142749cb0
bool VirtualMachine::LoadQueuedUnbindArray(const BSStorage& akStorage, bool& arbDataValid) {
    MemoryContextScope kContext(0x16);
    uint32_t uiCount = 0;
    bool bResult = akStorage.Read(uiCount) == BSStorageDefs::kSuccess;
    uint64_t uiHandle = 0;
    uint32_t uiData = 0;
    BSTSmartPointer<Object> pobj;
    for (uint32_t i = 0; i < uiCount && bResult; ++i) {
        bResult = akStorage.Read(uiHandle) == BSStorageDefs::kSuccess && akStorage.Read(uiData) == BSStorageDefs::kSuccess;
        arbDataValid = GetObjectBySaveHandle(uiHandle, pobj) && arbDataValid;
        if (bResult && pobj.get()) {
            kQueuedUnbinds.Add(QueuedUnbind(pobj, uiData));
        }
    }
    if (!bResult) {
        PostCachedErrorToLogger(CachedErrorMessageImpl<const char*>("Failed to read queued unbind array from save game"), ErrorLogger::kError);
    }
    return bResult;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadQueuedUnbindArray

// @f4 0x14274a340
namespace ns_BSScript_Internal_VirtualMachine_SaveEventRelays {
// src: PC_PDB_2019 0x14274a340

namespace BSStorageDefs {
enum ErrorCode {
    kError_OK = 0
};

struct StreamBuffer {
    char* m_begin;
    char* m_end;
    char* m_write;

    template <class T>
    void Write(T aValue) throw() {
        *(T*)m_write = aValue;
        m_write += sizeof(T);
    }
};
}

class BSIntrusiveRefCounted {
public:
    long m_refCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual BSStorageDefs::ErrorCode Write(size_t aSize, void const* apBuffer) throw();

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue) throw() {
        if (UseStreamBuffer && upStreamBuffer) {
            BSStorageDefs::ErrorCode err = PrepareStreamBuffer(sizeof(T));
            if (err == BSStorageDefs::kError_OK) {
                upStreamBuffer->Write(aValue);
            }
            return err;
        }
        return Write(sizeof(T), &aValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned long long aSize) throw();
};

class BSFixedString {
public:
    BSFixedString() throw();
    ~BSFixedString() throw();
    void* m_data;
};

namespace BSScript {

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
};

class IVirtualMachine {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual void vfn33();
    virtual void vfn34();
    virtual void vfn35();
    virtual void vfn36();
    virtual void vfn37();
    virtual void vfn38();
    virtual void vfn39();
    virtual void vfn40();
    virtual void vfn41();
    virtual void vfn42();
    virtual void vfn43();
    virtual void vfn44();
    virtual void vfn45();
    virtual void vfn46();
    virtual void vfn47();
    virtual void vfn48();
    virtual void vfn49();
    virtual void vfn50();
    virtual void vfn51();
    virtual void vfn52();
    virtual void vfn53();
    virtual void vfn54();
    virtual void vfn55();
    virtual void vfn56();
    virtual void vfn57();
    virtual void vfn58();
    virtual void vfn59();
    virtual void vfn60();
    void* m_ivmPad;
};

class IVMObjectBindInterface {
public:
    virtual void bind_vfn0();
};

class IVMSaveLoadInterface {
public:
    virtual void save_vfn0();
};

class IVMDebugInterface {
public:
    virtual void debug_vfn0();
};

class ErrorLogger {
public:
    enum Severity : unsigned int {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage() throw();
    virtual ~ICachedErrorMessage() throw();
    virtual void GetErrorMsg(BSFixedString& arMsg) const = 0;
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T const& aFunctor) throw() : m_functor(aFunctor), m_msg() {}
    virtual void GetErrorMsg(BSFixedString& arMsg) const {}

    T m_functor;
    BSFixedString m_msg;
};

namespace {
struct WriteEventRelayFunctor {
    BSStorage* pkStorage;
    IHandleReaderWriter const* pkHandleReaderWriter;
    IVMSaveLoadInterface const* pkSaveLoad;
    bool bSuccess;

    WriteEventRelayFunctor(
        BSStorage& arStorage,
        IHandleReaderWriter const& arHandleReaderWriter,
        IVMSaveLoadInterface const& arSaveLoad) throw()
        : pkStorage(&arStorage)
        , pkHandleReaderWriter(&arHandleReaderWriter)
        , pkSaveLoad(&arSaveLoad)
        , bSuccess(true)
    {}
};
}

struct EventRelayTable {
    unsigned int unk00;
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    char pad0C[0x24];

    unsigned int size() const { return uiCapacity - uiFreeCount; }
};

class VirtualMachine :
    public IVirtualMachine,
    public IVMObjectBindInterface,
    public IVMSaveLoadInterface,
    public IVMDebugInterface
{
public:
    char m_vmPad[0xbfc0 - 0x28];
    EventRelayTable kEventRelays;

private:
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const& aMsg, ErrorLogger::Severity aSeverity) const throw();
    bool SaveEventRelays(BSStorage& akStorage, BSScript::IHandleReaderWriter const& akHandleReaderWriter) const;
};

} // namespace Internal
} // namespace BSScript

extern "C" void BSTScatterTableBase_ForEachImpl_BSScript_Internal_WriteEventRelayFunctor(BSScript::Internal::EventRelayTable const* table, BSScript::Internal::WriteEventRelayFunctor* functor) throw();

// src: PC_PDB_2019 0x14274a340
bool BSScript::Internal::VirtualMachine::SaveEventRelays(
    BSStorage& akStorage,
    BSScript::IHandleReaderWriter const& akHandleReaderWriter) const
{
    akStorage.Write(kEventRelays.size());
    bool bSuccess;
    {
        WriteEventRelayFunctor kfunctor(akStorage, akHandleReaderWriter, *this);
        BSTScatterTableBase_ForEachImpl_BSScript_Internal_WriteEventRelayFunctor(&kEventRelays, &kfunctor);
        bSuccess = kfunctor.bSuccess;
    }
    if (!bSuccess) {
        CachedErrorMessageImpl<char const*> msg("Unable to write event relays to save game");
        PostCachedErrorToLogger(msg, ErrorLogger::kError);
    }
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_SaveEventRelays

// @f4 0x14274a470
namespace ns_BSScript_Internal_VirtualMachine_LoadEventRelays {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

namespace BSStorageDefs {
enum ErrorCode {
    kNoError = 0
};
class StreamBuffer;
}

class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t aOffset, int aMode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, void* apData) const = 0;

    template <class T>
    bool Read(T& arValue) const {
        __declspec(align(8)) T kTemp; // Q14: aligned stack temporary matches BSStorage::Read slot layout
        BSStorageDefs::ErrorCode eErr = Read(sizeof(T), &kTemp);
        if (eErr == BSStorageDefs::kNoError) {
            arValue = kTemp;
        }
        return eErr == BSStorageDefs::kNoError;
    }

    BSIntrusiveRefCounted kRefCount;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool bUseStreamBuffer;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiData, unsigned int auiInitialCRC);
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObj) {
        if (apObj) {
            _InterlockedIncrement(&apObj->uiRefCount);
        }
    }

    template <class T>
    static void Release(T* apObj) {
        if (apObj && _InterlockedDecrement(&apObj->uiRefCount) == 0) {
            delete apObj;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObj(0) {}
    ~BSTSmartPointer() {
        RefCountPolicy::Release(pObj);
    }

    operator bool() const { return pObj != 0; }

    T* pObj;
};

struct BSTScatterTableDefaultKVStorage {};

template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry {
    Key first;
    Value second;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(const Key& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* GetEntries() const { return pEntries; }

    void* pAllocatorState;
    Entry* pEntries;
};

template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, KVStorage> entry_type;
    typedef HashPolicy hash_policy;
    typedef Allocator allocator_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor {};

    static void NoOpFunctor(const key_type&, const mapped_type&);

    template <class PreviousValueFunctor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& arKey, const mapped_type& arValue, PreviousValueFunctor& arPrevFunctor);

    unsigned int uiTableFlags;
    unsigned int uiSize;
    unsigned int uiFreeCount;
    unsigned int uiLastChecked;
    entry_type* pSentinel;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::hash_policy hash_policy;

    ~BSTScatterTableBase() {
        KillTable(Kernel::NoOpFunctor, true);
    }

    bool SetAt(const key_type& arKey, const mapped_type& arValue) {
        unsigned int uiHash = hash_policy::Hash(arKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->GetEntries(), uiHash, arKey, arValue, kFunctor)) {
            Rehash();
        }
        return true;
    }

private:
    void Rehash();

    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

template <class Key, class Value>
struct BSTDefaultScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
};

template <class Key, class Value, template <class, class> class TableFactory>
class BSTHashMap {
public:
    ~BSTHashMap() {}

    bool SetAt(const Key& arKey, const Value& arValue) {
        return kTable.SetAt(arKey, arValue);
    }

    uint64_t uiTableHeader;
    TableFactory<Key, Value> kTable;
};

namespace BSScript {

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void SaveHandle(void) const = 0;
    virtual void LoadHandleNoRemap(void) const = 0;
    virtual bool ReadHandle(const BSStorage& akStorage, uint64_t& aruiHandle) const = 0;
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t auiTypeID, uint64_t auiHandle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t auiHandle) const = 0;
    virtual bool ShouldPersistHandle(uint64_t auiHandle) const = 0;
    virtual void PersistHandle(uint64_t auiHandle) = 0;
    virtual void UnpersistHandle(uint64_t auiHandle) = 0;
    virtual uint64_t EmptyHandle() const = 0;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const = 0;

    uint64_t uiRefCount;
};

class IVMObjectBindInterface {
public:
    virtual ~IVMObjectBindInterface();
};

class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
};

class IVMDebugInterface {
public:
    virtual ~IVMDebugInterface();
};

class ErrorLogger;
class IMemoryPagePolicy;
class ObjectBindPolicy;
class IClientVM;
class IStackCallbackSaveInterface;
class IProfilePolicy;
class ISavePatcherInterface;

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aData) : kData(aData), kCachedMsg() {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const {}

    T kData;
    BSFixedString kCachedMsg;
};

class EventRelay {
public:
    class TargetList;

    static void operator delete(void* apMem) {
        MemoryManager::Instance().Deallocate(apMem, false);
    }

    static bool Load(const BSStorage& akStorage, const IVMSaveLoadInterface& akSaveLoad, IVirtualMachine& akVM, bool& arbValid, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>& arRelay);

    volatile long uiRefCount;
    uint32_t uiFlags;
    BSTHashMap<BSFixedString, BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kTargets;
};

class VirtualMachine : public IVirtualMachine, public IVMObjectBindInterface, public IVMSaveLoadInterface, public IVMDebugInterface {
public:
    uint64_t kStatsEventSource[11];
    ErrorLogger* pkErrorLogger;
    IMemoryPagePolicy* pkMemoryPagePolicy;
    IObjectHandlePolicy& rkHandlePolicy;
    ObjectBindPolicy* pkObjectBindPolicy;
    IClientVM* pkClientVM;
    IStackCallbackSaveInterface* pkStackCallbackSaveInterface;
    IProfilePolicy* pProfilePolicy;
    ISavePatcherInterface* pkSavePatcherInterface;
    BSSpinLock kTypeInfoLock;
    uint64_t kVMStateBlocks[6109];
    BSSpinLock kEventRelayLock;
    BSTHashMap<unsigned __int64, BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> kEventRelays;

private:
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& akMessage, ErrorLogger::Severity aeSeverity) const {}
    bool LoadEventRelays(BSStorage const& akStorage, BSScript::IHandleReaderWriter const& akHandleReaderWriter, bool& arbDataValid);
};

} // namespace Internal
} // namespace BSScript

// src: PC_PDB_2019 0x14274a470
bool BSScript::Internal::VirtualMachine::LoadEventRelays(BSStorage const& akStorage, BSScript::IHandleReaderWriter const& akHandleReaderWriter, bool& arbDataValid) {
    uint64_t hcobj = rkHandlePolicy.EmptyHandle();
    uint32_t uiNumRelays = 0;
    bool bSuccess = akStorage.Read(uiNumRelays);
    for (uint32_t i = 0; i < uiNumRelays && bSuccess; ++i) {
        bool brelayValid = true;
        BSTSmartPointer<EventRelay, BSTSmartPointerIntrusiveRefCount> prelay;
        if (akHandleReaderWriter.ReadHandle(akStorage, hcobj) && EventRelay::Load(akStorage, *this, *this, brelayValid, prelay)) {
            bSuccess = true;
            if (prelay) {
                kEventRelays.SetAt(hcobj, prelay);
            }
        } else {
            bSuccess = false;
            CachedErrorMessageImpl<const char*> kErrorMsg("Failed to read event registration relay from save game");
            PostCachedErrorToLogger(kErrorMsg, ErrorLogger::kError);
        }
        arbDataValid = arbDataValid && brelayValid;
    }
    return bSuccess;
}
}   // namespace ns_BSScript_Internal_VirtualMachine_LoadEventRelays

// @f4 0x14274b470
namespace ns_BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk {
class BSFixedString;
void BSFixedString_ctor_void(BSFixedString *);
void BSFixedString_ctor_char(BSFixedString *, const char *);
void BSFixedString_dtor(BSFixedString *);
extern BSFixedString &BSFixedString_operator_assign_BSFixedString(BSFixedString *, const BSFixedString &);
extern const char *BSFixedString_QString(const BSFixedString *);

class BSFixedString {
public:
  const char *entry;
  BSFixedString() { BSFixedString_ctor_void(this); }
  explicit BSFixedString(const char *text) { BSFixedString_ctor_char(this, text); }
  ~BSFixedString() { BSFixedString_dtor(this); }
  BSFixedString &operator=(const BSFixedString &rhs) {
    return BSFixedString_operator_assign_BSFixedString(this, rhs);
  }
  const char *QString() const { return BSFixedString_QString(this); }
};

namespace BSScript {
class ICachedErrorMessage;
}
void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

struct BSStorage {
  virtual ~BSStorage();
  virtual size_t getSize() const = 0;
  virtual size_t getPosition() const = 0;
  virtual int seek(size_t, int) const = 0;
  virtual int read(size_t, unsigned char *) const = 0;
  virtual int write(size_t, const unsigned char *) = 0;
  struct Buffer {
    size_t size;
    char *start;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;
  int PrepareStreamBuffer(size_t);
  template <class T> int writeValue(T value) {
    if (!buffered || !buffer)
      return write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    int result = PrepareStreamBuffer(sizeof(T));
    if (result)
      return result;
    Buffer &active = *buffer;
    *reinterpret_cast<T *>(active.cursor) = value;
    active.cursor += sizeof(T);
    return 0;
  }
};
extern int BSStorage_Write_unsigned_int64(BSStorage *, unsigned __int64);
extern int FormatTextBuffer(char *, size_t, const char *, ...);
extern const char string_3249[];
extern __declspec(thread) unsigned etMemContextS_2;

struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x12; }
  ~ScopedMemoryContext() { etMemContextS_2 = previous; }
};

namespace BSScript {
class ObjectTypeInfo;
class Object;
struct IVMSaveLoadInterface {
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, const void *, bool) = 0;
  virtual bool LoadGame(const BSStorage &, const void *, bool &, bool &) = 0;
  virtual void MarkSaveInvalid(BSStorage &) = 0;
  virtual unsigned short GetSaveGameVersion() const = 0;
  virtual void CleanupSave() = 0;
  virtual void CleanupLoad() = 0;
  virtual void DropAllRunningData() = 0;
  virtual unsigned __int64 GetSaveHandleForObject(const Object *) const = 0;
};
class ObjectTypeInfo {
public:
  virtual ~ObjectTypeInfo();
  long refCount;
  BSFixedString sName;
};
template <class T> class SmartPtr {
public:
  T *ptr;
  SmartPtr() : ptr(0) {}
  SmartPtr &operator=(const SmartPtr &other) {
    T *old = ptr;
    ptr = other.ptr;
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
    return *this;
  }
  ~SmartPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
  T *operator->() const { return ptr; }
  operator bool() const { return ptr != 0; }
};
class Object {
public:
  unsigned flags;
  SmartPtr<ObjectTypeInfo> pType;
  BSFixedString sCurrentState;
  bool SaveObject(BSStorage &, const IVMSaveLoadInterface &,
                  const void *) const;
  static bool SaveEmptyObject(BSStorage &, const IVMSaveLoadInterface &);
};
extern bool BSScript_Object_SaveObject(const Object *, BSStorage &,
                          const IVMSaveLoadInterface &, const void *);
extern bool BSScript_Object_SaveEmptyObject(BSStorage &, const IVMSaveLoadInterface &);
struct IObjectHandlePolicy {
  struct Methods {
    void *preceding[15];
    void (*ConvertHandleToString)(IObjectHandlePolicy *, unsigned __int64,
                                  BSFixedString &);
  } *methods;
};
struct VirtualMachine {
  struct Methods {
    void *preceding[61];
    void (*PostError)(const VirtualMachine *, const ICachedErrorMessage &,
                      unsigned);
  } *methods;
};
namespace Internal {
// src: PC_PDB_2019 0x14274b470
struct WriteSingleObjectFunctor {
  BSStorage &arkStorage;
  IObjectHandlePolicy &rkHandlePolicy;
  const IVMSaveLoadInterface &rkSaveLoadInterface;
  const VirtualMachine &rkVM;
  unsigned __int64 handle;
  bool bSuccess;
  void WriteObjectToDisk(const Object *apObj);
};
void WriteSingleObjectFunctor::WriteObjectToDisk(const Object *apObj) {
  if (apObj) {
    unsigned __int64 objectHandle =
        rkSaveLoadInterface.GetSaveHandleForObject(apObj);
    bSuccess = bSuccess && BSStorage_Write_unsigned_int64(&arkStorage, objectHandle) == 0;
    bSuccess = bSuccess &&
               BSScript_Object_SaveObject(apObj, arkStorage, rkSaveLoadInterface, &rkVM);
    if (!bSuccess) {
      ScopedMemoryContext context;
      char serrorText[1024];
      BSFixedString sobjTypeName("<unknown>");
      SmartPtr<ObjectTypeInfo> spType;
      if (apObj->pType) {
        spType = apObj->pType;
        sobjTypeName = spType->sName;
      }
      BSFixedString sobjectAttachedTo;
      rkHandlePolicy.methods->ConvertHandleToString(&rkHandlePolicy, handle,
                                                    sobjectAttachedTo);
      FormatTextBuffer(serrorText, sizeof(serrorText), string_3249,
                       sobjTypeName.QString(), sobjectAttachedTo.QString());
      const VirtualMachine &vm = rkVM;
      CachedErrorMessageImpl<char *> msg(serrorText);
      vm.methods->PostError(&vm, msg, 2);
    }
  } else {
    bSuccess = bSuccess && arkStorage.writeValue(0u) == 0;
    bSuccess = bSuccess && BSScript_Object_SaveEmptyObject(arkStorage, rkSaveLoadInterface);
    if (!bSuccess) {
      const VirtualMachine &vm = rkVM;
      CachedErrorMessageImpl<const char *> msg(
          "Failed to write Null object to save game");
      vm.methods->PostError(&vm, msg, 2);
    } else {
      const VirtualMachine &vm = rkVM;
      CachedErrorMessageImpl<const char *> msg(
          "Null object written to save game");
      vm.methods->PostError(&vm, msg, 1);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_WriteSingleObjectFunctor_WriteObjectToDisk

// @f4 0x14274c600
namespace ns_lambda_82258dc9_operator_call {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* crcOut, uint32_t value, uint32_t seed);        // BSCRC32::GenerateCRC  src: PDB 1.10.155
void BSScript_Stack_dtor(void* stack);                                            // BSScript::Stack::~Stack  src: PDB 1.10.155
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* stack, const char* message, int severity, char* buffer, uint32_t bufferSize);  // BSScript::FormatError  src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* heap, void* initState);                            // MemoryManager init  src: PDB 1.10.155

extern char MemoryManager_Instance_cbuffer;      // the MemoryManager singleton
extern int MemoryManager_Instance_uiinitFence;       // its init state (2 = ready)

// Reference counted script string handle.  src: PDB 1.10.155
class BSFixedString
{
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    void* data;
};

void BSFixedString_ctor_void(BSFixedString* string);              // BSFixedString::BSFixedString()  src: PDB 1.10.155
const char* BSFixedString_QString(BSFixedString* string);       // BSFixedString::QString  src: PDB 1.10.155

// src: PDB 1.10.155 (BSScript::ICachedErrorMessage)
class ICachedErrorMessage
{
public:
    virtual void Unk_00();
    virtual void GetErrorMsg(BSFixedString& message) const;  // 01
};

// src: PDB 1.10.155 (BSScript::Stack : BSIntrusiveRefCounted)
struct ScriptStack
{
    volatile long refCount;      // +0x00
};

// src: PDB 1.10.155 (tHashSet<StackTableItem, UInt32>::_Entry)
struct StackTableEntry
{
    uint32_t stackId;            // +0x00
    uint32_t reserved;           // +0x04
    ScriptStack* stack;          // +0x08
    StackTableEntry* next;       // +0x10
};

// Hash set of running stacks, keyed by stack id.  src: PDB 1.10.155
struct StackTable
{
    void* unk00;                 // +0x00
    uint32_t unk08;              // +0x08
    uint32_t size;               // +0x0C
    uint32_t freeCount;          // +0x10
    uint32_t freeIndex;          // +0x14
    StackTableEntry* endPtr;     // +0x18
    uint64_t unk20;              // +0x20
    StackTableEntry* entries;    // +0x28

    StackTableEntry* Find(uint32_t key, uint32_t hash)
    {
        if (!entries)
            return 0;
        StackTableEntry* entry = &entries[hash & (size - 1)];
        if (!entry || !entry->next)
            return 0;
        StackTableEntry* found = 0;
        do
        {
            if (entry->stackId == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != endPtr);
        return found;
    }
};

// src: PDB 1.10.155 (BSScript::Internal::VirtualMachine)
struct VirtualMachine
{
    unsigned char pad00[0xbd58];
    BSSpinLock stackLock;        // +0xbd58
    StackTable allStacks;        // +0xbd60
};

// src: PDB 1.10.155 (VirtualMachine::PostCachedErrorToLogger lambda captures)
struct PostCachedErrorLambda
{
    VirtualMachine* vm;                         // +0x00
    const uint32_t* stackId;                    // +0x08
    const ICachedErrorMessage* errorMessage;    // +0x10
    const int* severity;                        // +0x18
};

// src: PDB 1.10.155 (BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount>)
class StackPtr
{
public:
    StackPtr() : pObject(0) {}
    ~StackPtr()
    {
        ScriptStack* p = pObject;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            BSScript_Stack_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
        }
    }
    ScriptStack* pObject;
};

// Scoped lock over a BSSpinLock pointer.  src: PDB 1.10.155 (BSAutoLock)
struct BSAutoLock_14274c600
{
    BSSpinLock* lock;
    explicit BSAutoLock_14274c600(BSSpinLock* target) : lock(target) { lock->Lock(); }
    ~BSAutoLock_14274c600()
    {
        if (lock)
            lock->Unlock();
    }
};

// Formats the cached script error with its stack trace into out.  src: PDB 1.10.155 (PostCachedErrorToLogger lambda)
void lambda_82258dc9_operator_call(PostCachedErrorLambda* self, BSFixedString* out)
{
    StackPtr stack;
    {
        BSAutoLock_14274c600 guard(&self->vm->stackLock);
        const uint32_t* stackId = self->stackId;
        VirtualMachine* vm = self->vm;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *stackId, 0);
        StackTableEntry* found = vm->allStacks.Find(*stackId, hash);
        if (found && found->stack)
        {
            stack.pObject = found->stack;
            _InterlockedIncrement(&stack.pObject->refCount);
        }
    }
    BSFixedString originalError;
    BSFixedString_ctor_void(&originalError);
    self->errorMessage->GetErrorMsg(originalError);
    char errorText[1024];
    const char* message = BSFixedString_QString(&originalError);
    BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(stack.pObject, message, *self->severity, errorText, 0x400);
    *out = errorText;
}
}   // namespace ns_lambda_82258dc9_operator_call

// @f4 0x14274d110
namespace ns_lambda_930cba5d_operator_call {
namespace BSScript {
class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();
    long refCount;
    BSFixedString sName;
    ObjectTypeInfo *pParentTypeInfo;
    char typeData[0x20];
    unsigned eLinkedValid : 2;
    unsigned bConst : 1;
    void release() {
        if (!_InterlockedDecrement(&refCount)) delete this;
    }
};

}
using namespace BSScript;
struct TypePtr {
    ObjectTypeInfo *ptr;
    TypePtr(ObjectTypeInfo *p) : ptr(0) {
        if (p) { ptr = p; _InterlockedIncrement(&p->refCount); }
    }
    TypePtr(const TypePtr &other) : ptr(other.ptr) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~TypePtr() { if (ptr) ptr->release(); }
    void assign(ObjectTypeInfo *next) {
        if (next != ptr) {
            ObjectTypeInfo *old = ptr;
            ptr = next;
            if (next) _InterlockedIncrement(&next->refCount);
            if (old) old->release();
        }
    }
    TypePtr &operator=(const TypePtr &other) {
        ObjectTypeInfo *next = other.ptr;
        if (next != ptr) {
            ObjectTypeInfo *old = ptr;
            if (next) _InterlockedIncrement(&next->refCount);
            ptr = next;
            if (old) old->release();
        }
        return *this;
    }
};
namespace BSScript {
class Object {
public:
    unsigned state;
    TypePtr pType;
    void IncRef();
    unsigned DecRef();
    ~Object();
    static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
}
struct ObjectPtr {
    Object *ptr;
    void assign(Object *next) {
        if (next != ptr) {
            Object *old = ptr;
            if (next) next->IncRef();
            ptr = next;
            if (old && !old->DecRef()) delete old;
        }
    }
};
extern ObjectPtr &BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(ObjectPtr *self, const ObjectPtr &rhs);
struct AttachedScript {
    uintptr_t bits;
    Object *get() const { return reinterpret_cast<Object *>(bits & ~uintptr_t(1)); }
};
struct lambda_930cba5d84e5ab0d55e2fed36d85771f {
    ObjectPtr &arAttachedObj;
    const BSFixedString &stypeName;
    const bool &abMatchExactType;
    ObjectPtr &pconstObj;
    TypePtr &pconstObjType;
    unsigned operator()(const AttachedScript &aObjToCheck) const;
};
// src: PC_PDB_2019 0x14274d110
unsigned lambda_930cba5d84e5ab0d55e2fed36d85771f::operator()(const AttachedScript &aObjToCheck) const {
    Object *object = aObjToCheck.get();
    TypePtr type(object->pType.ptr);
    bool isConst = type.ptr ? type.ptr->bConst : false;
    while (!arAttachedObj.ptr && type.ptr) {
        if (type.ptr->sName.pData == stypeName.pData)
            arAttachedObj.assign(object);
        else
            type.assign(type.ptr->pParentTypeInfo);
        if (abMatchExactType && type.ptr)
            type.assign(0);
    }
    if (arAttachedObj.ptr && isConst && !abMatchExactType) {
        BSTSmartPointer_operator_assign_BGSGameScriptAnimCallbackMgr_4(&pconstObj, arAttachedObj);
        pconstObjType = pconstObj.ptr->pType;
        arAttachedObj.assign(0);
    }
    return arAttachedObj.ptr == 0;
}
}   // namespace ns_lambda_930cba5d_operator_call

// @f4 0x14274d910
namespace ns_lambda_7f79f4e6_operator_call {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);
    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 aSize, const unsigned char* apData) = 0;
    struct Buffer {
        char* start;
        char* end;
        char* cursor;
    };
    unsigned references;
    unsigned char streamFlags[4];
    Buffer* buffer;
    bool buffered;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aValue) {
        if (buffered && buffer) {
            BSStorageDefs::ErrorCode eerror = PrepareStreamBuffer(sizeof(T));
            if (eerror)
                return eerror;
            Buffer* pactive = buffer;
            *reinterpret_cast<T*>(pactive->cursor) = aValue;
            pactive->cursor += sizeof(T);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
    }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned auiContext) : previous(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_vftable;

namespace BSScript {

class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class StructTypeInfo {
public:
    virtual ~StructTypeInfo();
    volatile long refCount;
    BSFixedString name;
};

class StructTypeInfoPointer {
public:
    StructTypeInfo* ptr;
    // copy as BSTSmartPointer does it: start null, then reset
    __forceinline StructTypeInfoPointer(const StructTypeInfoPointer& arRhs) : ptr(0) { Reset(arRhs.ptr); }
    ~StructTypeInfoPointer() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
    }
    __forceinline void Reset(StructTypeInfo* apNew) {
        if (apNew)
            _InterlockedIncrement(&apNew->refCount);
        StructTypeInfo* pold = ptr;
        ptr = apNew;
        if (pold && _InterlockedDecrement(&pold->refCount) == 0)
            delete pold;
    }
};

class Struct {
public:
    char referenceAndLock[0x10];
    StructTypeInfoPointer type;
};

struct StructPointer {
    Struct* ptr;
};

namespace Internal {

class WritableStringTable {
public:
    bool WriteString(BSStorage& arOutput, const BSFixedString& aString) const;
};

// lambda vtable stand-in: the real vtable is named by a hashed lambda type
class __declspec(novtable) LambdaVtable : public ICachedErrorMessage {
public:
    __forceinline LambdaVtable() { *reinterpret_cast<const void**>(this) = &BSScript_Internal_CachedErrorMessageImpl_lambda_d269bb3c_vftable; }
};

template <class T> class __declspec(novtable) CachedErrorMessageImpl : public LambdaVtable {
public:
    const T& fn;
    BSFixedString cache;
    explicit CachedErrorMessageImpl(const T& arFunctor) : fn(arFunctor) {}
};

class IVirtualMachine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, int aeSeverity);
    unsigned refCount;
};

class IStackCallbackSaveInterface {
public:
    virtual void v00();
};

class IVMSaveLoadInterface {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11();
    virtual unsigned __int64 GetStructHandle(const Struct* apStruct);
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16(); virtual void s17();
    virtual void s18();
    virtual WritableStringTable& GetWritableStringTable();
};

class VirtualMachine : public IVirtualMachine, public IStackCallbackSaveInterface, public IVMSaveLoadInterface {
public:
    template <class T> __forceinline void ReportError(const T& arFunctor) {
        CachedErrorMessageImpl<T> error(arFunctor);
        PostCachedErrorToLogger(error, 2);
    }
};

}  // namespace Internal
}  // namespace BSScript

// the error message lambda's captures
struct SaveStructErrorLambda {
    const unsigned __int64& uiscriptHandle;
};

// the lambda's captures, in order
struct SaveStructLambda {
    BSScript::Internal::VirtualMachine* pthis;
    bool& bsuccess;
    BSStorage& arStorage;
};

// src: PC_PDB_2019 0x14274d910
BSContainer::ForEachResult lambda_7f79f4e6_operator_call(SaveStructLambda* self, const BSScript::StructPointer& apStruct) {
    BSFixedString sstructTypeName;
    unsigned __int64 uiscriptHandle = 0;
    if (apStruct.ptr) {
        uiscriptHandle = self->pthis->GetStructHandle(apStruct.ptr);
        BSScript::StructTypeInfoPointer sptype(apStruct.ptr->type);
        if (sptype.ptr)
            sstructTypeName = sptype.ptr->name;
    }
    self->bsuccess = self->bsuccess && self->arStorage.WriteData(uiscriptHandle) == BSStorageDefs::kNone;
    self->bsuccess = self->bsuccess &&
                     self->pthis->GetWritableStringTable().WriteString(self->arStorage, sstructTypeName);
    if (!self->bsuccess) {
        MemoryContext context(18);
        SaveStructErrorLambda describe = {uiscriptHandle};
        self->pthis->ReportError(describe);
    }
    return self->bsuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_7f79f4e6_operator_call

// @f4 0x14274dd00
namespace ns_lambda_2b59ae28_operator_call {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* pData;
};

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const = 0;
    virtual unsigned __int64 GetPosition() const = 0;
    virtual int Seek(unsigned __int64, int) const = 0;
    virtual int Read(unsigned __int64, unsigned char*) const = 0;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 aSize, const unsigned char* apData) = 0;
    struct Buffer {
        char* start;
        char* end;
        char* cursor;
    };
    unsigned references;
    unsigned char streamFlags[4];
    Buffer* buffer;
    bool buffered;

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
    template <class T> BSStorageDefs::ErrorCode Write(T aValue);
    template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aValue) {
        if (buffered && buffer) {
            BSStorageDefs::ErrorCode eerror = PrepareStreamBuffer(sizeof(T));
            if (eerror)
                return eerror;
            Buffer* pactive = buffer;
            *reinterpret_cast<T*>(pactive->cursor) = aValue;
            pactive->cursor += sizeof(T);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
    }
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned auiContext) : previous(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_vftable;

namespace BSScript {

class __declspec(novtable) ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class IVirtualMachine;
class IVMSaveLoadInterface;

class Struct {
public:
    bool SaveStruct(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface, const IVirtualMachine& aVM) const;
    static bool SaveEmptyStruct(BSStorage& arStorage, const IVMSaveLoadInterface& aSaveLoadInterface);
};

struct StructPointer {
    Struct* ptr;
};

class IVirtualMachine {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& arMessage, int aeSeverity);
    unsigned refCount;
};

class IStackCallbackSaveInterface {
public:
    virtual void v00();
};

class IVMSaveLoadInterface {
public:
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11();
    virtual unsigned __int64 GetStructHandle(const Struct* apStruct);
};

namespace Internal {

// lambda vtable stand-in (Q14): the real vtable is named by a hashed lambda type
class __declspec(novtable) LambdaVtable : public ICachedErrorMessage {
public:
    __forceinline LambdaVtable() { *reinterpret_cast<const void**>(this) = &BSScript_Internal_CachedErrorMessageImpl_lambda_ece9c0d9_vftable; }
};

template <class T> class __declspec(novtable) CachedErrorMessageImpl : public LambdaVtable {
public:
    const T& fn;
    BSFixedString cache;
    explicit CachedErrorMessageImpl(const T& arFunctor) : fn(arFunctor) {}
};

template <> class CachedErrorMessageImpl<const char*> : public ICachedErrorMessage {
public:
    const char* message;
    BSFixedString cache;
    explicit CachedErrorMessageImpl(const char* apMessage) : message(apMessage) {}
};

class VirtualMachine : public IVirtualMachine, public IStackCallbackSaveInterface, public IVMSaveLoadInterface {
public:
    template <class T> __forceinline void ReportError(const T& arFunctor) {
        CachedErrorMessageImpl<T> error(arFunctor);
        PostCachedErrorToLogger(error, 2);
    }
    __forceinline void ReportMessage(const char* apMessage, int aeSeverity) {
        CachedErrorMessageImpl<const char*> error(apMessage);
        PostCachedErrorToLogger(error, aeSeverity);
    }
};

}  // namespace Internal
}  // namespace BSScript

template <> BSStorageDefs::ErrorCode BSStorage::Write<unsigned __int64>(unsigned __int64 aValue);

// the error message lambda's captures
struct SaveStructErrorLambda {
    const unsigned __int64& uiscriptHandle;
};

// the lambda's captures, in order
struct SaveStructLambda {
    BSScript::Internal::VirtualMachine* pthis;
    bool& bsuccess;
    BSStorage& arStorage;
};

// src: PC_PDB_2019 0x14274dd00
BSContainer::ForEachResult lambda_2b59ae28_operator_call(SaveStructLambda* self, const BSScript::StructPointer& apStruct) {
    if (apStruct.ptr) {
        unsigned __int64 uiscriptHandle = self->pthis->GetStructHandle(apStruct.ptr);
        self->bsuccess = self->bsuccess && self->arStorage.Write(uiscriptHandle) == BSStorageDefs::kNone;
        self->bsuccess = self->bsuccess &&
                         apStruct.ptr->SaveStruct(self->arStorage, *self->pthis, *self->pthis);
        if (!self->bsuccess) {
            MemoryContext context(18);
            SaveStructErrorLambda describe = {uiscriptHandle};
            self->pthis->ReportError(describe);
        }
    } else {
        self->bsuccess = self->bsuccess && self->arStorage.WriteData(0u) == BSStorageDefs::kNone;
        self->bsuccess = self->bsuccess &&
                         BSScript::Struct::SaveEmptyStruct(self->arStorage, *self->pthis);
        if (!self->bsuccess)
            self->pthis->ReportMessage("Failed to write Null struct to save game", 2);
        else
            self->pthis->ReportMessage("Null struct written to save game", 1);
    }
    return self->bsuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_2b59ae28_operator_call

// @f4 0x14274e3d0
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor_BSTArray_BSScript_Variable_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase and BSTArrayBase::InitialReserve
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

namespace BSScript {

// The type of a script value.  src: PC_PDB_2019 BSScript::TypeInfo
class TypeInfo {
public:
    enum RawType {
        kNone,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool,
        kVar,
        kStruct
    };

    TypeInfo(RawType aType)
    {
        uData.uiRawType = 0;
        uData.eRawType = aType;
    }

    union Data {
        RawType eRawType;
        uint64_t uiRawType;
    } uData;
};

// A script value.  src: PC_PDB_2019 0x14274e3d0 (callee BSScript::Variable::Assign)
class Variable {
public:
    Variable(const Variable& aOther) : VarType(TypeInfo::kNone), uiValue(0) { Assign(aOther); }

private:
    void Assign(const Variable& aOther);

public:
    TypeInfo VarType;
    uint64_t uiValue;
};

}  // namespace BSScript

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A position in an array of script values.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const BSScript::Variable* item) : item(item) {}
    const BSScript::Variable& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const BSScript::Variable* item;
};

// A BSScrapArray<BSScript::Variable>.  src: PC_PDB_2019 0x14274e3d0 (parameter type)
class Unknown_ScrapArray {
public:
    Unknown_Iterator begin() const
    {
        const BSScript::Variable* first = nullptr;
        if (base.size) {
            first = static_cast<const BSScript::Variable*>(allocator.pBuffer);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const BSScript::Variable* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const BSScript::Variable*>(allocator.pBuffer) + base.size;
        }
        return Unknown_Iterator(last);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A BSTArray<BSScript::Variable, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x14274e3d0
class Unknown_Array {
public:
    void InitialReserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        BSTArrayBase_InitialReserve(&base, functor, count, sizeof(BSScript::Variable));
    }

    void Add(const BSScript::Variable& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BSScript::Variable));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSScript::Variable*>(allocator.data) + index) BSScript::Variable(item);
        }
    }

    // Builds the array from a copy of a scrap array.
    Unknown_Array* BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(const Unknown_ScrapArray& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown_Array* Unknown_Array::BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor(const Unknown_ScrapArray& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    InitialReserve(aCopy.base.size);
    for (auto& item : aCopy) {
        Add(item);
    }
    return this;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_ctor_BSTArray_BSScript_Variable_BSScrapArrayAllocator

// @f4 0x14274e830
namespace ns_BSTFreeList_Allocate_BSScriptInternalVirtualMachine {
// src: PC_PDB_2019 0x14274e830

struct BSIntrusiveRefCounted
{
    volatile long uiRefCount;
};

namespace BSScript
{
    class Stack : public BSIntrusiveRefCounted
    {
    };

    namespace Internal
    {
        class IFuncCallQuery
        {
        public:
            virtual ~IFuncCallQuery();
            volatile long uiRefCount;
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer()
    {
    }

    T* pPtr;
};

namespace BSScript
{
    namespace Internal
    {
        struct MessageType
        {
            unsigned int value;

            MessageType& operator=(const MessageType& arOther)
            {
                value = arOther.value;
                return *this;
            }
        };

        struct FunctionMessage
        {
            enum Type
            {
                kCall
            };

            FunctionMessage()
            {
            }

            MessageType eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;

            ~FunctionMessage();
        };
    }
}

template <class T>
struct BSTFreeListElem
{
    unsigned char RawElem[sizeof(T)];
    BSTFreeListElem* pNext;
};

template <class T>
class BSTFreeList
{
public:
    virtual ~BSTFreeList();

    template <class P0>
    bool Allocate(BSTFreeListElem<T>*& apResult, P0 aP0);

    void Lock()
    {
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0)
        {
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedCompareExchange(&uiLock, 0, 1);
    }

    volatile long uiLock;
    BSTFreeListElem<T>* pFree;
};

template <>
template <>
bool BSTFreeList<BSScript::Internal::FunctionMessage>::Allocate<BSScript::Internal::FunctionMessage>(
    BSTFreeListElem<BSScript::Internal::FunctionMessage>*& apResult, BSScript::Internal::FunctionMessage aP0)
{
    Lock();
    bool bResult;
    if (pFree)
    {
        apResult = pFree;
        pFree = apResult->pNext;
        apResult->pNext = nullptr;
        bResult = true;
    }
    else
    {
        bResult = false;
        apResult = nullptr;
    }
    Unlock();

    if (bResult)
    {
        BSScript::Internal::FunctionMessage kElement;
        BSScript::Stack* pStack = aP0.pStack.pPtr;
        kElement.eType = aP0.eType;
        kElement.pStack.pPtr = pStack;
        if (pStack)
        {
            _InterlockedIncrement(&pStack->uiRefCount);
            pStack = kElement.pStack.pPtr;
        }
        BSScript::Internal::IFuncCallQuery* pFuncQuery = aP0.pFuncQuery.pPtr;
        kElement.pFuncQuery.pPtr = pFuncQuery;
        if (pFuncQuery)
        {
            _InterlockedIncrement(&pFuncQuery->uiRefCount);
            pFuncQuery = kElement.pFuncQuery.pPtr;
            pStack = kElement.pStack.pPtr;
        }
        BSScript::Internal::FunctionMessage* pDest =
            reinterpret_cast<BSScript::Internal::FunctionMessage*>(apResult);
        if (pDest)
        {
            pDest->eType = kElement.eType;
            pDest->pStack.pPtr = pStack;
            if (pStack)
            {
                _InterlockedIncrement(&pStack->uiRefCount);
                pFuncQuery = kElement.pFuncQuery.pPtr;
            }
            pDest->pFuncQuery.pPtr = pFuncQuery;
            if (pFuncQuery)
                _InterlockedIncrement(&pFuncQuery->uiRefCount);
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTFreeList_Allocate_BSScriptInternalVirtualMachine

// @f4 0x142751900
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c6b68e8a {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRHS);
    const char* pString;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pObject(0)
    {
        if (arRHS.pObject)
        {
            pObject = arRHS.pObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
        }
    }

    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)))
            delete pObject;
    }

    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class TypeOwner
    {
    public:
        virtual ~TypeOwner();
        unsigned int uiRefCount;
        const void* pKey;
    };

    class StructTypeInfo
    {
    public:
        BSTSmartPointer<TypeOwner> GetContainingObjType() const { return spOwner; }

        void* pUnk00;
        void* pUnk08;
        void* pUnk10;
        BSTSmartPointer<TypeOwner> spOwner;
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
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

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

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
        entry_type* operator->() const { return pEntry; }

        entry_type* pEntry;
        entry_type* pEnd;
    };

    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    void PushBack(const T& arValue)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arValue);
    }

private:
    void* Reserve();
};

struct CollectStructsFunctor
{
    BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSTSmartPointer<BSScript::StructTypeInfo>& arspType) const
    {
        if (arspType.pObject)
        {
            BSTSmartPointer<BSScript::TypeOwner> spOwner(arspType->GetContainingObjType());
            if (spOwner->pKey == rpKey)
                rNames.PushBack(arName);
        }
        return BSContainer::kContinue;
    }

    const void* const& rpKey;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& rNames;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo>, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// src: PC_PDB_2019 0x142751900
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        eResult = aFunctor(it->kKey, it->kValue);
}

template void TargetTable::ForEachImpl<CollectStructsFunctor>(const CollectStructsFunctor& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_c6b68e8a

// @f4 0x142752990
namespace ns_BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine {
namespace BSScript {
class Object {
  public:
    void IncRef();
    unsigned DecRef();
    ~Object();
    static void operator delete(void *object) { MemoryManager::Instance().Deallocate(object, false); }
};
} // namespace BSScript
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
  public:
    T *ptr;
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer &rhs) : ptr(rhs.ptr) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        T *object = ptr;
        if (object && !object->DecRef())
            delete object;
    }
    const BSTSmartPointer &operator=(const BSTSmartPointer &);
};
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
    struct Entry {
        Key key;
        Entry() {}
        Entry(const Entry &other) : key(other.key) {}
    };
};
template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<ObjectPtr, ObjectPtr, BSTScrapSet<ObjectPtr>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    ObjectScrapTree;

template <>
class BSTBTreePolicy<ObjectPtr, ObjectPtr, BSTScrapSet<ObjectPtr>::Entry, BSTObjectArenaScrapAlloc, 128, false> {
    typedef ObjectPtr Key;
    typedef BSTScrapSet<Key>::Entry Entry;
    enum { Half = 3, Capacity = 2 * Half };
    struct Node {
        Entry keys[Capacity];
        Node *children[Capacity + 1];
        unsigned size;
    };
    static void ShiftRight(Node *, unsigned, unsigned);
    static void MoveToNode(Node *, unsigned, Node *, unsigned, unsigned);
    struct EntryAccum {
        Entry entry;
        Node *right;
        void AdoptNodeEntry(Node *, unsigned);
    };
    struct NoOpFunctor {};
    template <class Functor> struct PreviousValueInvokedDetect {
        Functor *visitor;
        unsigned countAdded;
    };
    Node *NewNode();
    template <class Visitor>
    bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &, Visitor &, bool);
};

// src: PC_PDB_2019 0x142752990
template <>
bool ObjectScrapTree::InsertEntry(Node *apNode, unsigned &aruiHeightModified, EntryAccum &arAccum,
                                  const Key &arKey, const Key &arValue,
                                  PreviousValueInvokedDetect<NoOpFunctor> &arPreviousValue,
                                  bool abRequireUnique) {
    bool success;
    const unsigned size = apNode->size;
    unsigned lo = 0, hi = size;
    if (size) {
        BSScript::Object *needle = arKey.ptr;
        do {
            const unsigned mid = (lo + hi) >> 1;
            if (needle <= apNode->keys[mid].key.ptr)
                hi = mid;
            else
                lo = mid + 1;
        } while (lo < hi);
    }
    if (hi < size && apNode->keys[hi].key.ptr == arKey.ptr) {
        success = false;
        arPreviousValue.countAdded = 0;
        if (!abRequireUnique)
            success = true;
    } else {
        Node *child = apNode->children[hi];
        EntryAccum accum;
        accum.right = 0;
        if (child) {
            success =
                InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
        } else {
            accum.entry.key = arKey;
            aruiHeightModified = 1;
        }
        if (aruiHeightModified) {
            if (size < Capacity) {
                ShiftRight(apNode, hi, size);
                new (apNode->keys + hi) Entry(accum.entry);
                apNode->children[hi + 1] = accum.right;
                apNode->size = size + 1;
                aruiHeightModified = 0;
            } else {
                Node *right = NewNode();
                if (hi < Half) {
                    arAccum.AdoptNodeEntry(apNode, Half - 1);
                    const unsigned moveCount = Half - 1 - hi;
                    if (moveCount) {
                        size_t bytes = moveCount * sizeof(Entry);
                        memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
                        bytes = moveCount * sizeof(Node *);
                        memmove_s(apNode->children + 2 + hi, bytes, apNode->children + 1 + hi, bytes);
                    }
                    new (apNode->keys + hi) Entry(accum.entry);
                    apNode->children[hi + 1] = accum.right;
                    memcpy_s(right->keys, Half * sizeof(Entry), apNode->keys + Half, Half * sizeof(Entry));
                    memcpy_s(right->children + 1, Half * sizeof(Node *), apNode->children + Half + 1,
                             Half * sizeof(Node *));
                } else {
                    unsigned dest = 0;
                    const unsigned shift = hi - Half;
                    if (shift) {
                        arAccum.AdoptNodeEntry(apNode, Half);
                        const unsigned prefix = shift - 1;
                        MoveToNode(right, 0, apNode, Half + 1, prefix);
                        new (right->keys + prefix) Entry(accum.entry);
                        right->children[prefix + 1] = accum.right;
                        dest = shift;
                    } else {
                        arAccum.entry.key = accum.entry.key;
                        arAccum.right = accum.right;
                    }
                    if (dest < Half)
                        MoveToNode(right, dest, apNode, Half + dest, Half - dest);
                }
                apNode->size = Half;
                right->size = Half;
                right->children[0] = arAccum.right;
                arAccum.right = right;
            }
            success = true;
        }
    }
    return success;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine

// @f4 0x142752d10
namespace ns_BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine_2 {
extern char MemoryManager_Instance_cbuffer;   // the global MemoryManager
extern int MemoryManager_Instance_uiinitFence;    // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

// A reference-counted object (count at +0x28).
struct Shared
{
    char pad00[0x28];
    volatile long refCount;      // 0x28
};

void BSScript_Object_IncRef(Shared* object);           // IncRef
int BSScript_Object_DecRef(Shared* object);            // DecRef, returns the new count
void BSScript_Object_dtor(Shared* object);           // destructor

// A strong pointer plus one extra word, filled in by the lookup.
struct Handle
{
    Shared* object;    // 0x00
    void* extra;                 // 0x08

    Handle() : object(0), extra(0) {}
    ~Handle()
    {
        Shared* p = object;
        if (p && BSScript_Object_DecRef(p) == 0)
        {
            BSScript_Object_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(p, false);
        }
    }
};

struct Request
{
    void* value;                 // 0x00
    int count;                   // 0x08
};

struct Node
{
    Shared* object;    // 0x00
    char pad08[0x28];
    void* key;                   // 0x30: also the free-list link
    void* extra;                 // 0x38
    char pad40[0x28];
    int state;                   // 0x68
    char pad6c[0x14];
};

struct Table;
bool BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine(Table* table, void* key, int* created, Handle* handle, void* arg3, void* arg4, Request* request, bool flag);
void* BSTObjectArenaScrapAlloc_Allocate(Table* table, uint32_t size);

struct Table
{
    void* pool;                  // 0x00
    int total;                   // 0x08
    int allocated;               // 0x0c
    char pad10[8];
    Node* freeList;    // 0x18

    bool BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine_2(Node** inOut, void* arg3, void* arg4, void* value, bool flag);
};

// Looks the key in *inOut up; when the lookup creates an entry, a node is taken from the free list (or allocated),
// filled in and returned through inOut.
bool Table::BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine_2(Node** inOut, void* arg3, void* arg4, void* value, bool flag)
{
    void* key = *inOut;
    Handle handle;
    int created = 0;
    Request request;
    request.value = value;
    request.count = 1;
    bool result = BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine(this, key, &created, &handle, arg3, arg4, &request, flag);
    if (created)
    {
        Node* node = freeList;
        if (node)
            freeList = (Node*)node->key;
        else
        {
            node = (Node*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Node));
            allocated += 6;
        }
        node->state = 1;
        node->key = key;
        node->object = handle.object;
        if (handle.object)
            BSScript_Object_IncRef(handle.object);
        node->extra = handle.extra;
        *inOut = node;
    }
    total += request.count;
    return result;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSScriptInternalVirtualMachine_2

// @f4 0x14275a510
namespace ns_BSScript_ObjectTypeInfo_ctor {
class BSFixedString {
public:
    const char* pData;
    BSFixedString(const char*);
    BSFixedString(const BSFixedString&);
};
extern BSFixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
inline const BSFixedString& EmptyString() {
    if(!(BSFixedString_QEmptyString_local_static_guard&1)) {
        BSFixedString_QEmptyString_local_static_guard|=1;
        new(&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}
class ArrayAllocatorConstructor : public BSTArrayHeapAllocator {
public:ArrayAllocatorConstructor() { BSTArrayHeapAllocator_ctor(this); }
};
class ArrayBaseConstructor : public BSTArrayBase {
public:ArrayBaseConstructor() { BSTArrayBase_ctor(this); }
};
template<class T> class BSTArray : public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class BSIntrusiveRefCounted {
public:unsigned int uiRefCount;
    BSIntrusiveRefCounted():uiRefCount(0){}
};
namespace BSScript {
class IComplexType : public BSIntrusiveRefCounted {
public:virtual ~IComplexType();
};
class PropertyGroupInfo;
class ObjectTypeInfo : public IComplexType {
    BSFixedString sName;
    ObjectTypeInfo* pParentTypeInfo;
    BSFixedString sDocString;
    BSTArray<PropertyGroupInfo*> kPropertyGroups;
    unsigned int eLinkedValid:2;
    unsigned int bConst:1;
    unsigned int uiUserFlagCount:5;
    unsigned int uiVariableCount:10;
    unsigned int uiVariableUserFlagCount:6;
    unsigned int uiInitialValueCount:10;
    unsigned int uiPropertyCount:10;
    unsigned int uiStaticFunctionCount:9;
    unsigned int uiEmptyStateMemberFunctionCount:11;
    unsigned int uiNamedStateCount:7;
    unsigned int uiInitialState:7;
    void* pData;
    ObjectTypeInfo(const BSFixedString& asName);
public:
    virtual ~ObjectTypeInfo();
};

// src: PC_PDB_2019 0x14275a510
ObjectTypeInfo::ObjectTypeInfo(const BSFixedString& asName)
    :sName(asName),pParentTypeInfo(0),sDocString(EmptyString()) {
    eLinkedValid=0;bConst=0;uiUserFlagCount=0;uiVariableCount=0;uiVariableUserFlagCount=0;
    uiInitialValueCount=0;uiPropertyCount=0;uiStaticFunctionCount=0;
    uiEmptyStateMemberFunctionCount=0;uiNamedStateCount=0;uiInitialState=0;
    pData=0;
}
}

}   // namespace ns_BSScript_ObjectTypeInfo_ctor

// @f4 0x14275aef0
namespace ns_BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_dtor {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* memory, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
    // src: PC_PDB_2019 (class name; intrusive count at +0x00, heap from the memory manager)
    class Stack {
    public:
        ~Stack();
        static void operator delete(void* memory) { MemoryManager::GetSingleton().Deallocate(memory, false); }

        long uiRefCount;
    };

    namespace Internal {
        // src: PC_PDB_2019 (class name; intrusive count at +0x08)
        class IFuncCallQuery {
        public:
            virtual ~IFuncCallQuery();

            long uiRefCount;
        };
    }
}

// Intrusive smart pointer.  src: PC_PDB_2019
template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0) {
            delete object;
        }
    }

    T* pPtr;
};

namespace BSScript {
    namespace Internal {
        // src: PC_PDB_2019
        struct FunctionMessage {
            FunctionMessage() : eType(0) {}

            unsigned int eType;
            BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
            BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
        };
    }
}

typedef BSScript::Internal::FunctionMessage FunctionMessage;

template <class T>
struct BSTFreeListElem;
template <class T>
class BSTFreeList;

// src: PC_PDB_2019 (class name)
template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue() {}
    virtual bool Push(const T& aMessage) = 0;
    virtual bool TryPush(const T& aMessage) = 0;
    virtual bool Pop(T& aMessage) = 0;
    virtual bool TryPop(T& aMessage) = 0;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    virtual bool TryPop(T& aMessage)
    {
        bool popped = false;
        const bool locked = _InterlockedCompareExchange(&lock, 1, 0) == 0;
        if (locked) {
            _mm_mfence();
            popped = DoTryPop(aMessage);
            _mm_mfence();
            _InterlockedCompareExchange(&lock, 0, 1);
        } else {
            return false;
        }
        return popped;
    }

    bool TryLock() { return _InterlockedCompareExchange(&lock, 1, 0) == 0; }
    bool TryLock2()
    {
        if (_InterlockedCompareExchange(&lock, 1, 0) == 0) {
            return true;
        }
        return false;
    }

protected:
    virtual bool DoTryPush(const T& aMessage) = 0;
    virtual bool DoTryPop(T& aMessage) = 0;

    long lock;
};

// src: PC_PDB_2019
template <class T>
class BSTCommonLLMessageQueue : public BSTCommonMessageQueue<T> {
public:
    virtual ~BSTCommonLLMessageQueue();

    BSTFreeList<T>* pFreeList;
    BSTFreeListElem<T>* pHead;
    BSTFreeListElem<T>** ppTail;
};

// src: PC_PDB_2019 0x14275aef0
template <>
BSTCommonLLMessageQueue<FunctionMessage>::~BSTCommonLLMessageQueue()
{
    // Drain what is left, releasing each message's references.
    FunctionMessage message;
    while (TryPop(message)) {
    }
}
}   // namespace ns_BSTCommonLLMessageQueue_BSScript_Internal_FunctionMessage_dtor

// @f4 0x14275c900
namespace ns_BSScript_LinkerProcessor_dtor {
// BSTArrayBase::~BSTArrayBase (not declared in BSTArray.h yet; called by placeholder).
void BSTArrayBase_dtor(BSTArrayBase* array);

class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// A BSTArray that allocates from the thread's scrap heap.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray() {
        if (data) {
            T* items = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace BSScript {

class IVirtualMachine;
class ErrorLogger;
class ILoader;
class ITypeLinkedCallback;

class IObjectProcessor {
public:
    virtual ~IObjectProcessor() {}
};

// Its destructor is the compiler-generated one: it destroys the three scrap arrays and resets the base vtable, without
// storing the class's own vtable first.
// src: PC_PDB_2019 0x14275c900
class LinkerProcessor : public IObjectProcessor {
public:
    IVirtualMachine* pVM;
    ErrorLogger* rErrorHandler;
    ILoader* pLoader;
    ITypeLinkedCallback* pTypeLinkedCallback;
    bool bForceReload;
    BSScrapArray<BSFixedString> LoadedParentsA;
    BSScrapArray<BSFixedString> ObjectsToTypecheckA;
    BSScrapArray<BSFixedString> ProcessQueueA;
    void* rClassMap;
    void* rStructMap;
};

// The virtual machine owns one linker; destroying its owner is what emits the linker's destructor in this unit.
template <class T>
struct LinkerOwner {
    ~LinkerOwner() {}
    T linker;
};
template struct LinkerOwner<LinkerProcessor>;

}  // namespace BSScript
}   // namespace ns_BSScript_LinkerProcessor_dtor

// @f4 0x14275cef0
namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign {
// MemoryManager::UpdateInitState (protected static).
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

namespace BSScript {

class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }
};

}

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* object) : pObject(object)
    {
        if (pObject) {
            pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && object->DecRef() == 0) {
            delete object;
        }
    }

    const BSTSmartPointer& operator=(T* object);

    T* pObject;
};

namespace BSScript {
namespace Internal {

// A script attached to an object: the object pointer with a flag in bit 0.
class AttachedScript : public BSTSmartPointer<Object> {
public:
    AttachedScript(const AttachedScript& other) : BSTSmartPointer<Object>(other.GetScript())
    {
        pObject = other.pObject;
    }

    AttachedScript& operator=(const AttachedScript& other)
    {
        Object* value = other.pObject;
        pObject = GetScript();
        BSTSmartPointer<Object>::operator=(StripFlag(value));
        pObject = value;
        return *this;
    }

    ~AttachedScript()
    {
        pObject = GetScript();
    }

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

    Object* GetScript() const { return StripFlag(pObject); }

    static Object* StripFlag(Object* value)
    {
        return reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(value) & ~static_cast<uintptr_t>(1));
    }
};

}
}

template <class T>
class BSTSmallSharedArray {
public:
    BSTSmallSharedArray& operator=(const BSTSmallSharedArray& arOther);

    T* GetLocal() { return reinterpret_cast<T*>(InternalStorage); }
    const T* GetLocal() const { return reinterpret_cast<const T*>(InternalStorage); }

    unsigned int uiSize;  // 00
    union {
        T* pExternalStorage;
        unsigned char InternalStorage[sizeof(T)];
    };                    // 08
};

// src: PC_PDB_2019 0x14275cef0
template <>
BSTSmallSharedArray<BSScript::Internal::AttachedScript>& BSTSmallSharedArray<BSScript::Internal::AttachedScript>::operator=(const BSTSmallSharedArray<BSScript::Internal::AttachedScript>& arOther)
{
    if (arOther.uiSize == 1) {
        if (uiSize == 1) {
            *GetLocal() = *arOther.GetLocal();
        } else {
            ::new (InternalStorage) BSScript::Internal::AttachedScript(*arOther.GetLocal());
        }
    } else {
        if (uiSize == 1) {
            GetLocal()->~AttachedScript();
        }
        pExternalStorage = arOther.pExternalStorage;
    }
    uiSize = arOther.uiSize;
    return *this;
}
}   // namespace ns_BSTSmallSharedArray_BSScript_Internal_AttachedScript_operator_assign

// @f4 0x14275e6b0
namespace ns_BSScript_Internal_WriteArrayTableFunctor_operator_call {
// src: PC_PDB_2019 (string constructor, assignment and destructor)
class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);

private:
    const char* entry;
};

BSFixedString* BSFixedString_ctor_void(BSFixedString* string);
void BSFixedString_dtor(BSFixedString* string);

// src: reasoned from the buffered and unbuffered storage write paths
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const = 0;
    virtual uint64_t GetPosition() const = 0;
    virtual BSStorageDefs::ErrorCode Seek(int64_t offset, int mode) const = 0;
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* data) const = 0;
    virtual BSStorageDefs::ErrorCode Write(uint64_t size, const unsigned char* data) = 0;

    template <class T>
    BSStorageDefs::ErrorCode Write(T value)
    {
        if (streaming && streamBuffer) {
            const BSStorageDefs::ErrorCode error = PrepareStreamBuffer(sizeof(T));
            if (error != BSStorageDefs::kSuccess)
                return error;
            StreamBuffer* buffer = streamBuffer;
            *reinterpret_cast<T*>(buffer->position) = value;
            buffer->position += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const unsigned char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

private:
    struct StreamBuffer {
        unsigned char* begin;
        unsigned char* end;
        unsigned char* position;
    };

    uint64_t streamPosition;
    StreamBuffer* streamBuffer;
    bool streaming;
};

// src: PC_PDB_2019 (smart pointer layout)
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };  // src: reasoned from the return value
}

// src: reasoned as the thread-local heap to use when formatting save errors
extern __declspec(thread) int etMemContextS_2;
enum { kScriptHeap = 18 };

class ScopedScriptHeap {
public:
    ScopedScriptHeap() : previousHeap(etMemContextS_2)
    {
        etMemContextS_2 = kScriptHeap;
    }

    ~ScopedScriptHeap()
    {
        etMemContextS_2 = previousHeap;
    }

private:
    int previousHeap;
};

namespace BSScript {

class ObjectTypeInfo;
class StructTypeInfo;
class Variable;

// src: PC_PDB_2019 (type names and accessors)
class TypeInfo {
public:
    enum RawType { kNone = 0, kObject = 1, kStruct = 7 };

    RawType GetRawType() const;
    ObjectTypeInfo* GetObjectTypeInfo() const;
    StructTypeInfo* GetStructTypeInfo() const;

private:
    uintptr_t type;
};

// src: reasoned from the shared name offset of object and struct types
struct NamedTypeInfo {
    uint32_t refCount;
    BSFixedString name;
};

class ObjectTypeInfo : public NamedTypeInfo {
public:
    virtual ~ObjectTypeInfo();
};

class StructTypeInfo : public NamedTypeInfo {
public:
    virtual ~StructTypeInfo();
};

// src: reasoned from the element type and size reads
struct ArrayStorage : BSTArrayHeapAllocator, BSTArrayBase {};

class Array {
public:
    uint32_t refCount;
    TypeInfo elementType;
    BSSpinLock lock;
    ArrayStorage elements;
};

// src: PC_PDB_2019 (cached error interface and severity type)
struct CachedErrorMessageVtable;

class ICachedErrorMessage {
public:
    const CachedErrorMessageVtable* vtable;
};

ICachedErrorMessage* BSScript_ICachedErrorMessage_ctor(ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ICachedErrorMessage* message);

class ErrorLogger {
public:
    enum Severity { kError = 2 };
};

// src: RTTI (virtual machine interface)
class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void ReservedVmSlot01() = 0;
    virtual void ReservedVmSlot02() = 0;
    virtual void ReservedVmSlot03() = 0;
    virtual void ReservedVmSlot04() = 0;
    virtual void ReservedVmSlot05() = 0;
    virtual void ReservedVmSlot06() = 0;
    virtual void ReservedVmSlot07() = 0;
    virtual void ReservedVmSlot08() = 0;
    virtual void ReservedVmSlot09() = 0;
    virtual void ReservedVmSlot10() = 0;
    virtual void ReservedVmSlot11() = 0;
    virtual void ReservedVmSlot12() = 0;
    virtual void ReservedVmSlot13() = 0;
    virtual void ReservedVmSlot14() = 0;
    virtual void ReservedVmSlot15() = 0;
    virtual void ReservedVmSlot16() = 0;
    virtual void ReservedVmSlot17() = 0;
    virtual void ReservedVmSlot18() = 0;
    virtual void ReservedVmSlot19() = 0;
    virtual void ReservedVmSlot20() = 0;
    virtual void ReservedVmSlot21() = 0;
    virtual void ReservedVmSlot22() = 0;
    virtual void ReservedVmSlot23() = 0;
    virtual void ReservedVmSlot24() = 0;
    virtual void ReservedVmSlot25() = 0;
    virtual void ReservedVmSlot26() = 0;
    virtual void ReservedVmSlot27() = 0;
    virtual void ReservedVmSlot28() = 0;
    virtual void ReservedVmSlot29() = 0;
    virtual void ReservedVmSlot30() = 0;
    virtual void ReservedVmSlot31() = 0;
    virtual void ReservedVmSlot32() = 0;
    virtual void ReservedVmSlot33() = 0;
    virtual void ReservedVmSlot34() = 0;
    virtual void ReservedVmSlot35() = 0;
    virtual void ReservedVmSlot36() = 0;
    virtual void ReservedVmSlot37() = 0;
    virtual void ReservedVmSlot38() = 0;
    virtual void ReservedVmSlot39() = 0;
    virtual void ReservedVmSlot40() = 0;
    virtual void ReservedVmSlot41() = 0;
    virtual void ReservedVmSlot42() = 0;
    virtual void ReservedVmSlot43() = 0;
    virtual void ReservedVmSlot44() = 0;
    virtual void ReservedVmSlot45() = 0;
    virtual void ReservedVmSlot46() = 0;
    virtual void ReservedVmSlot47() = 0;
    virtual void ReservedVmSlot48() = 0;
    virtual void ReservedVmSlot49() = 0;
    virtual void ReservedVmSlot50() = 0;
    virtual void ReservedVmSlot51() = 0;
    virtual void ReservedVmSlot52() = 0;
    virtual void ReservedVmSlot53() = 0;
    virtual void ReservedVmSlot54() = 0;
    virtual void ReservedVmSlot55() = 0;
    virtual void ReservedVmSlot56() = 0;
    virtual void ReservedVmSlot57() = 0;
    virtual void ReservedVmSlot58() = 0;
    virtual void ReservedVmSlot59() = 0;
    virtual void ReservedVmSlot60() = 0;
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message,
                                         ErrorLogger::Severity severity) const = 0;
};

namespace Internal {

// src: PC_PDB_2019 (string table writer)
class WritableStringTable {
public:
    bool WriteString(BSStorage& storage, const BSFixedString& text) const;
};

// src: reasoned from save handle lookup and string table access
class IVMSaveLoadInterface {
public:
    virtual ~IVMSaveLoadInterface();
    virtual void ReservedSaveSlot01() = 0;
    virtual void ReservedSaveSlot02() = 0;
    virtual void ReservedSaveSlot03() = 0;
    virtual void ReservedSaveSlot04() = 0;
    virtual void ReservedSaveSlot05() = 0;
    virtual void ReservedSaveSlot06() = 0;
    virtual void ReservedSaveSlot07() = 0;
    virtual void ReservedSaveSlot08() = 0;
    virtual void ReservedSaveSlot09() = 0;
    virtual void ReservedSaveSlot10() = 0;
    virtual void ReservedSaveSlot11() = 0;
    virtual void ReservedSaveSlot12() = 0;
    virtual void ReservedSaveSlot13() = 0;
    virtual void ReservedSaveSlot14() = 0;
    virtual uint64_t GetArrayHandle(const Array* array) const = 0;
    virtual void ReservedSaveSlot16() = 0;
    virtual void ReservedSaveSlot17() = 0;
    virtual void ReservedSaveSlot18() = 0;
    virtual const WritableStringTable& GetWritableStringTable() const = 0;
};

// src: reasoned from the cached message's script handle capture
struct ArrayWriteErrorFormatter {
    const uint64_t& handle;
};

// src: RTTI (cached error specialization)
extern const CachedErrorMessageVtable BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_vftable;
struct CachedArrayWriteError : ICachedErrorMessage {
    void Initialize(const ArrayWriteErrorFormatter& errorFormatter)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_94a0b9b0_vftable;
        formatter = &errorFormatter;
        BSFixedString_ctor_void(&text);
    }

    void Release()
    {
        BSFixedString_dtor(&text);
        BSScript_ICachedErrorMessage_dtor(this);
    }

    const ArrayWriteErrorFormatter* formatter;
    BSFixedString text;
};

// src: PC_PDB_2019 0x14275e6b0
class WriteArrayTableFunctor {
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<Array>& apArray);

private:
    BSStorage* storage;
    const IVMSaveLoadInterface* saveLoad;
    const IVirtualMachine* vm;
    bool success;
};

// src: PC_PDB_2019 0x14275e6b0
BSContainer::ForEachResult WriteArrayTableFunctor::operator()(const BSTSmartPointer<Array>& apArray)
{
    TypeInfo::RawType elementType = TypeInfo::kNone;
    BSFixedString selementArrayTypeName;
    BSFixedString_ctor_void(&selementArrayTypeName);
    uint64_t uiscriptHandle = 0;
    uint32_t size = 0;

    if (apArray.get()) {
        uiscriptHandle = saveLoad->GetArrayHandle(apArray.get());
        const TypeInfo& type = apArray->elementType;
        elementType = type.GetRawType();
        if (elementType == TypeInfo::kObject) {
            const ObjectTypeInfo* objectType = type.GetObjectTypeInfo();
            if (objectType)
                selementArrayTypeName = objectType->name;
        } else if (elementType == TypeInfo::kStruct) {
            const StructTypeInfo* structType = type.GetStructTypeInfo();
            if (structType)
                selementArrayTypeName = structType->name;
        }

        size = apArray->elements.size;
    }

    success = success && storage->Write(uiscriptHandle) == BSStorageDefs::kSuccess;
    success = success && storage->Write(static_cast<uint8_t>(elementType)) == BSStorageDefs::kSuccess;
    if (elementType == TypeInfo::kObject || elementType == TypeInfo::kStruct)
        success = success && saveLoad->GetWritableStringTable().WriteString(*storage, selementArrayTypeName);

    success = success && storage->Write(size) == BSStorageDefs::kSuccess;
    if (!success) {
        const ScopedScriptHeap heapScope;
        const ArrayWriteErrorFormatter formatter = { uiscriptHandle };
        {
            const IVirtualMachine& errorVm = *vm;
            CachedArrayWriteError message;
            message.Initialize(formatter);
            errorVm.PostCachedErrorToLogger(message, ErrorLogger::kError);
            message.Release();
        }
    }
    const BSContainer::ForEachResult result = success ? BSContainer::kContinue : BSContainer::kStop;
    BSFixedString_dtor(&selementArrayTypeName);
    return result;
}

}  // namespace Internal
}  // namespace BSScript
}   // namespace ns_BSScript_Internal_WriteArrayTableFunctor_operator_call

// @f4 0x14275e940
namespace ns_BSScript_Internal_WriteArraysFunctor_operator_call {
// The thread's current memory context.
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for the lifetime of the object.
struct MemoryContextScope {
    MemoryContextScope(uint32_t context) : previousContext(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previousContext; }

    uint32_t previousContext;
};

int FormatTextBuffer(char* buffer, uint64_t bufferSize, const char* format, ...);

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

namespace BSStorageDefs {
enum ErrorCode {
    kSuccess = 0
};
}

class BSStorage {
public:
    struct StreamBuffer {
        char* buffer;
        uint64_t size;
        char* current;
    };

    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t offset, int origin) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t numBytes, char* bytes) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t numBytes, const char* bytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T value) {
        if (useStreamBuffer && streamBuffer) {
            BSStorageDefs::ErrorCode result = PrepareStreamBuffer(sizeof(T));
            if (result != BSStorageDefs::kSuccess) {
                return result;
            }
            StreamBuffer* buffer = streamBuffer;
            *reinterpret_cast<T*>(buffer->current) = value;
            buffer->current += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), reinterpret_cast<const char*>(&value));
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t size);

    uint64_t unknown08;
    StreamBuffer* streamBuffer;
    bool useStreamBuffer;
};

template <>
BSStorageDefs::ErrorCode BSStorage::Write<uint64_t>(uint64_t value);

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }

    T* ptr;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript {

namespace ErrorLogger {
enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3
};
}

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& message) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T message) : errorMessage(message) {}
    virtual void GetErrorMsg(BSFixedString& message) const;

private:
    T errorMessage;
    BSFixedString cachedMessage;
};
}

class Array;
class IVirtualMachine;

class IVMSaveLoadInterface {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual uint64_t GetSaveHandle(const Array* array) const;
};

class IVirtualMachine {
public:
    virtual void VirtualFunction000();
    virtual void VirtualFunction001();
    virtual void VirtualFunction002();
    virtual void VirtualFunction003();
    virtual void VirtualFunction004();
    virtual void VirtualFunction005();
    virtual void VirtualFunction006();
    virtual void VirtualFunction007();
    virtual void VirtualFunction008();
    virtual void VirtualFunction009();
    virtual void VirtualFunction010();
    virtual void VirtualFunction011();
    virtual void VirtualFunction012();
    virtual void VirtualFunction013();
    virtual void VirtualFunction014();
    virtual void VirtualFunction015();
    virtual void VirtualFunction016();
    virtual void VirtualFunction017();
    virtual void VirtualFunction018();
    virtual void VirtualFunction019();
    virtual void VirtualFunction020();
    virtual void VirtualFunction021();
    virtual void VirtualFunction022();
    virtual void VirtualFunction023();
    virtual void VirtualFunction024();
    virtual void VirtualFunction025();
    virtual void VirtualFunction026();
    virtual void VirtualFunction027();
    virtual void VirtualFunction028();
    virtual void VirtualFunction029();
    virtual void VirtualFunction030();
    virtual void VirtualFunction031();
    virtual void VirtualFunction032();
    virtual void VirtualFunction033();
    virtual void VirtualFunction034();
    virtual void VirtualFunction035();
    virtual void VirtualFunction036();
    virtual void VirtualFunction037();
    virtual void VirtualFunction038();
    virtual void VirtualFunction039();
    virtual void VirtualFunction040();
    virtual void VirtualFunction041();
    virtual void VirtualFunction042();
    virtual void VirtualFunction043();
    virtual void VirtualFunction044();
    virtual void VirtualFunction045();
    virtual void VirtualFunction046();
    virtual void VirtualFunction047();
    virtual void VirtualFunction048();
    virtual void VirtualFunction049();
    virtual void VirtualFunction050();
    virtual void VirtualFunction051();
    virtual void VirtualFunction052();
    virtual void VirtualFunction053();
    virtual void VirtualFunction054();
    virtual void VirtualFunction055();
    virtual void VirtualFunction056();
    virtual void VirtualFunction057();
    virtual void VirtualFunction058();
    virtual void VirtualFunction059();
    virtual void VirtualFunction060();
    virtual void PostCachedErrorToLogger(const ICachedErrorMessage& message, ErrorLogger::Severity severity) const;
};

class Array {
public:
    bool SaveArray(BSStorage& storage, const IVMSaveLoadInterface& saveLoad, const IVirtualMachine& vm) const;
    static bool SaveEmptyArray(BSStorage& storage, const IVMSaveLoadInterface& saveLoad);
};

}  // namespace BSScript

// Writes each array of the virtual machine to the save game.
struct ArraySaveFunctor {
    BSContainer::ForEachResult BSScript_Internal_WriteArraysFunctor_operator_call(const BSTSmartPointer<BSScript::Array>& array);

    BSStorage* storage;
    const BSScript::IVMSaveLoadInterface* saveLoad;
    BSScript::IVirtualMachine* vm;
    bool success;
};

BSContainer::ForEachResult ArraySaveFunctor::BSScript_Internal_WriteArraysFunctor_operator_call(const BSTSmartPointer<BSScript::Array>& array)
{
    if (array.get()) {
        uint64_t handle = saveLoad->GetSaveHandle(array.get());
        success = success && storage->Write(handle) == BSStorageDefs::kSuccess;
        success = success && array->SaveArray(*storage, *saveLoad, *vm);
        if (!success) {
            MemoryContextScope context(0x12);
            char message[1024];
            FormatTextBuffer(message, sizeof(message), "Failed to write array 0x%016I64X to save game", handle);
            BSScript::IVirtualMachine* virtualMachine = vm;
            virtualMachine->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<char*>(message), BSScript::ErrorLogger::kError);
        }
    } else {
        success = success && storage->Write(0u) == BSStorageDefs::kSuccess;
        success = success && BSScript::Array::SaveEmptyArray(*storage, *saveLoad);
        if (!success) {
            BSScript::IVirtualMachine* virtualMachine = vm;
            virtualMachine->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Failed to write Null array to save game"), BSScript::ErrorLogger::kError);
        } else {
            BSScript::IVirtualMachine* virtualMachine = vm;
            virtualMachine->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Null array written to save game"), BSScript::ErrorLogger::kWarning);
        }
    }
    return success ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BSScript_Internal_WriteArraysFunctor_operator_call

// @f4 0x14275ee90
namespace ns_BSScript_Internal_WriteObjectTableEntryFunctor_operator_call {
// src: PC_PDB_2019 0x14275ee90
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);
    const char* QString() const;
    const char* text;
};
namespace BSScript {
class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};
namespace Internal {
template<class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T text;
    BSFixedString cache;
    CachedErrorMessageImpl(T text) : text(text) {}
};
}}
struct ObjectType {
    virtual ~ObjectType();
    volatile long references;
    BSFixedString name;
};
struct ScriptObject { unsigned flags; ObjectType* type; };
struct AttachedScript {
    uintptr_t tagged;
    ScriptObject* Object() const { return reinterpret_cast<ScriptObject*>(tagged & ~uintptr_t(1)); }
};
struct Storage;
struct StorageOps { void* operations[5]; int (*Write)(Storage*,size_t,const void*); };
struct StreamBuffer { void* start; void* end; char* cursor; };
int BSStorage_PrepareStreamBuffer(Storage*,size_t);
struct Storage {
    StorageOps* ops;
    uintptr_t streamState;
    StreamBuffer* buffer;
    bool buffered;
    template<class T> int Write(T value) {
        if (buffered && buffer) {
            int error = BSStorage_PrepareStreamBuffer(this,sizeof(T)); if (error) return error;
            StreamBuffer* output = buffer;
            memcpy(output->cursor,&value,sizeof(T));
            output->cursor += sizeof(T);
            return 0;
        }
        return ops->Write(this,sizeof(T),&value);
    }
};
struct Writer; struct WriterOps { void* operations[2]; bool (*WriteHandle)(Writer*,Storage*,uint64_t); };
struct Writer {WriterOps* ops;};
struct Policy; struct PolicyOps {void* operations[15]; void (*GetName)(Policy*,uint64_t,BSFixedString*);};
struct Policy {PolicyOps* ops;};
struct SaveContext;
struct ContextOps {void* methods[8]; uint64_t (*GetID)(SaveContext*,ScriptObject*); void* storageMethods[10]; void* (*GetStringTable)(SaveContext*);};
struct SaveContext {ContextOps* ops;};
struct Logger; struct LoggerOps {void* methods[61]; void (*Report)(Logger*,BSScript::ICachedErrorMessage*,unsigned);};
struct Logger {LoggerOps* ops;};
bool BSScript_Internal_WritableStringTable_WriteString(void*,Storage&,const BSFixedString&);
int FormatTextBuffer(char*,size_t,const char*,...);
extern __declspec(thread) int etMemContextS_2;
struct AllocationContextScope {
    int previous;
    void Enter(int context) { previous = etMemContextS_2; etMemContextS_2 = context; }
    void Leave() { etMemContextS_2 = previous; }
};
struct WriteObjectTableEntryFunctor {
    Storage* stream;
    Writer* writer;
    Policy* policy;
    SaveContext* context;
    Logger* logger;
    uint64_t handle;
    bool success;
    int BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(const AttachedScript& attached);
};
int WriteObjectTableEntryFunctor::BSScript_Internal_WriteObjectTableEntryFunctor_operator_call(const AttachedScript& attached) {
    BSFixedString typeName;
    bool flagged = false;
    uint64_t id = 0;
    if (attached.Object()) {
        id = context->ops->GetID(context, attached.Object());
        flagged = (attached.tagged & 1) != 0;
        ObjectType* type = attached.Object()->type;
        if (type) {
            _InterlockedIncrement(&type->references);
            typeName = type->name;
            if (!_InterlockedDecrement(&type->references)) delete type;
        }
    }
    success = success && !stream->Write(id);
    success = success && BSScript_Internal_WritableStringTable_WriteString(context->ops->GetStringTable(context),*stream,typeName);
    success = success && writer->ops->WriteHandle(writer,stream,handle);
    success = success && !stream->Write(flagged);
    if (!success) {
        AllocationContextScope scope;
        scope.Enter(18);
        {
            BSFixedString objectName;
            policy->ops->GetName(policy,handle,&objectName);
            char text[1024];
            FormatTextBuffer(text,sizeof(text),"Failed to write object table entry for script %s attached to %s to save game",typeName.QString(),objectName.QString());
            Logger* log = logger;
            BSScript::Internal::CachedErrorMessageImpl<char*> message(text);
            log->ops->Report(log,&message,2);
        }
        scope.Leave();
    }
    return success ? 1 : 0;
}
}   // namespace ns_BSScript_Internal_WriteObjectTableEntryFunctor_operator_call

// @f4 0x14275f340
namespace ns_BSScript_Internal_WriteStackTableFunctor_operator_call {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
    class StreamBuffer {
    public:
        // Names inferred from stream preparation and writes.
        uint64_t uiCapacity;
        uint8_t* pBegin;
        uint8_t* pCurrent;
    };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    template<class T> BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(buffer->pCurrent) = value;
                buffer->pCurrent += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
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
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

int BSsprintf(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace BSScript {
class Stack;

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(const T& aMessage) : message(aMessage) {}
    virtual void GetErrorMessage(BSFixedString&) const;

private:
    T message;
    mutable BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(T aMessage, ErrorLogger::Severity aeSeverity) const
    {
        Internal::CachedErrorMessageImpl<T> message(aMessage);
        PostCachedErrorToLogger(message, aeSeverity);
    }

    // Placeholder slots: only their count matters here.
    virtual ~IVirtualMachine() = 0;
    virtual void UnknownVirtual8() = 0;  virtual void UnknownVirtual10() = 0;  virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0;  virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0;  virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0;  virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0;  virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0;  virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0;  virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0;  virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0; virtual void UnknownVirtualD0() = 0;  virtual void UnknownVirtualD8() = 0;
    virtual void UnknownVirtualE0() = 0; virtual void UnknownVirtualE8() = 0;  virtual void UnknownVirtualF0() = 0;
    virtual void UnknownVirtualF8() = 0; virtual void UnknownVirtual100() = 0; virtual void UnknownVirtual108() = 0;
    virtual void UnknownVirtual110() = 0; virtual void UnknownVirtual118() = 0; virtual void UnknownVirtual120() = 0;
    virtual void UnknownVirtual128() = 0; virtual void UnknownVirtual130() = 0; virtual void UnknownVirtual138() = 0;
    virtual void UnknownVirtual140() = 0; virtual void UnknownVirtual148() = 0; virtual void UnknownVirtual150() = 0;
    virtual void UnknownVirtual158() = 0; virtual void UnknownVirtual160() = 0; virtual void UnknownVirtual168() = 0;
    virtual void UnknownVirtual170() = 0; virtual void UnknownVirtual178() = 0;
    // Looks the stack ID up in a VM table and returns whether it is there; real name unknown.
    virtual bool UnknownVirtual180(unsigned int auiStackID) = 0;
    virtual void UnknownVirtual188() = 0; virtual void UnknownVirtual190() = 0; virtual void UnknownVirtual198() = 0;
    virtual void UnknownVirtual1A0() = 0; virtual void UnknownVirtual1A8() = 0; virtual void UnknownVirtual1B0() = 0;
    virtual void UnknownVirtual1B8() = 0; virtual void UnknownVirtual1C0() = 0; virtual void UnknownVirtual1C8() = 0;
    virtual void UnknownVirtual1D0() = 0; virtual void UnknownVirtual1D8() = 0;

private:
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, ErrorLogger::Severity) const = 0;
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer;

namespace BSScript {
namespace Internal {
namespace {
struct WriteStackTableFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const&);

    // Field names are guesses from their use.
    BSStorage* pStorage;
    IVirtualMachine* pVM;
    bool bSuccess;
};

// src: PC_PDB_2019 0x14275f340
BSContainer::ForEachResult WriteStackTableFunctor::operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const&)
{
    bSuccess = bSuccess && pStorage->Write(auiStackID) == BSStorageDefs::kSuccess;
    bSuccess = bSuccess && pStorage->Write(pVM->UnknownVirtual180(auiStackID) != false) == BSStorageDefs::kSuccess;
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (!bSuccess) {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
        char serrorText[1024];  // real fixed-size text buffer (0x400 passed to BSsprintf)
        BSsprintf(serrorText, sizeof(serrorText), "Failed to write stack table entry for stack %u to save game", auiStackID);
        pVM->PostErrorToLogger(serrorText, ErrorLogger::kError);
        eResult = BSContainer::Stop;
    }
    return eResult;
}
}
}
}
}   // namespace ns_BSScript_Internal_WriteStackTableFunctor_operator_call

// @f4 0x14275f520
namespace ns_BSScript_Internal_WriteStacksFunctor_operator_call {
namespace BSStringPool { class Entry; }

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* pData;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
    class StreamBuffer {
    public:
        // Names inferred from stream preparation and writes.
        uint64_t uiCapacity;
        uint8_t* pBegin;
        uint8_t* pCurrent;
    };
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    template<class T> BSStorageDefs::ErrorCode Write(T value)
    {
        BSStorageDefs::ErrorCode result = BSStorageDefs::kSuccess;
        if (UseStreamBuffer && upStreamBuffer) {
            result = PrepareStreamBuffer(sizeof(T));
            if (result == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* buffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(buffer->pCurrent) = value;
                buffer->pCurrent += sizeof(T);
            }
        } else {
            result = Write(sizeof(T), reinterpret_cast<const uint8_t*>(&value));
        }
        return result;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t);
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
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
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS_2))
    {
        etMemContextS_2 = eContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

int BSsprintf(char* apBuffer, size_t aSize, const char* apFormat, ...);

namespace BSScript {
class Stack;

class ErrorLogger {
public:
    enum Severity { kInfo, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString&) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    explicit CachedErrorMessageImpl(const T& aMessage) : message(aMessage) {}
    virtual void GetErrorMessage(BSFixedString&) const;

private:
    T message;
    mutable BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    template <class T>
    void PostErrorToLogger(T aMessage, ErrorLogger::Severity aeSeverity) const
    {
        Internal::CachedErrorMessageImpl<T> message(aMessage);
        PostCachedErrorToLogger(message, aeSeverity);
    }

    // Placeholder slots: only their count matters here.
    virtual ~IVirtualMachine() = 0;
    virtual void UnknownVirtual8() = 0;  virtual void UnknownVirtual10() = 0;  virtual void UnknownVirtual18() = 0;
    virtual void UnknownVirtual20() = 0; virtual void UnknownVirtual28() = 0;  virtual void UnknownVirtual30() = 0;
    virtual void UnknownVirtual38() = 0; virtual void UnknownVirtual40() = 0;  virtual void UnknownVirtual48() = 0;
    virtual void UnknownVirtual50() = 0; virtual void UnknownVirtual58() = 0;  virtual void UnknownVirtual60() = 0;
    virtual void UnknownVirtual68() = 0; virtual void UnknownVirtual70() = 0;  virtual void UnknownVirtual78() = 0;
    virtual void UnknownVirtual80() = 0; virtual void UnknownVirtual88() = 0;  virtual void UnknownVirtual90() = 0;
    virtual void UnknownVirtual98() = 0; virtual void UnknownVirtualA0() = 0;  virtual void UnknownVirtualA8() = 0;
    virtual void UnknownVirtualB0() = 0; virtual void UnknownVirtualB8() = 0;  virtual void UnknownVirtualC0() = 0;
    virtual void UnknownVirtualC8() = 0; virtual void UnknownVirtualD0() = 0;  virtual void UnknownVirtualD8() = 0;
    virtual void UnknownVirtualE0() = 0; virtual void UnknownVirtualE8() = 0;  virtual void UnknownVirtualF0() = 0;
    virtual void UnknownVirtualF8() = 0; virtual void UnknownVirtual100() = 0; virtual void UnknownVirtual108() = 0;
    virtual void UnknownVirtual110() = 0; virtual void UnknownVirtual118() = 0; virtual void UnknownVirtual120() = 0;
    virtual void UnknownVirtual128() = 0; virtual void UnknownVirtual130() = 0; virtual void UnknownVirtual138() = 0;
    virtual void UnknownVirtual140() = 0; virtual void UnknownVirtual148() = 0; virtual void UnknownVirtual150() = 0;
    virtual void UnknownVirtual158() = 0; virtual void UnknownVirtual160() = 0; virtual void UnknownVirtual168() = 0;
    virtual void UnknownVirtual170() = 0; virtual void UnknownVirtual178() = 0;
    // Looks the stack ID up in a VM table and returns whether it is there; real name unknown.
    virtual bool UnknownVirtual180(unsigned int auiStackID) = 0;
    virtual void UnknownVirtual188() = 0; virtual void UnknownVirtual190() = 0; virtual void UnknownVirtual198() = 0;
    virtual void UnknownVirtual1A0() = 0; virtual void UnknownVirtual1A8() = 0; virtual void UnknownVirtual1B0() = 0;
    virtual void UnknownVirtual1B8() = 0; virtual void UnknownVirtual1C0() = 0; virtual void UnknownVirtual1C8() = 0;
    virtual void UnknownVirtual1D0() = 0; virtual void UnknownVirtual1D8() = 0;

private:
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, ErrorLogger::Severity) const = 0;
    virtual void PostCachedErrorToLogger(ICachedErrorMessage const&, unsigned int, ErrorLogger::Severity) const = 0;
};

class IVMSaveLoadInterface;
class IStackCallbackSaveInterface;

class Stack {
public:
    bool SaveStack(BSStorage& arStorage, const IVMSaveLoadInterface& arSaveLoad, const IVirtualMachine& arVM,
                   const IStackCallbackSaveInterface& arCallback) const;
    static bool SaveEmptyStack(BSStorage& arStorage, const IVMSaveLoadInterface& arSaveLoad,
                               const IStackCallbackSaveInterface& arCallback);

    // Field names are guesses from their use.
    char pad00[0x80];
    unsigned int uiStackID;  // 0x80
};
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

namespace BSScript {
namespace Internal {
namespace {
struct WriteStacksFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const& akStack);

    // Field names are guesses from their use.
    BSStorage* pStorage;
    const void* pUnknown08;
    const IVMSaveLoadInterface* pSaveLoad;
    IVirtualMachine* pVM;
    const IStackCallbackSaveInterface* pCallback;
    bool bSuccess;
};

// src: PC_PDB_2019 0x14275f520
BSContainer::ForEachResult WriteStacksFunctor::operator()(unsigned int auiStackID, BSTSmartPointer<BSScript::Stack, BSTSmartPointerIntrusiveRefCount> const& akStack)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    if (akStack.pPtr) {
        bSuccess = bSuccess && pStorage->Write(akStack.pPtr->uiStackID) == BSStorageDefs::kSuccess;
        bSuccess = bSuccess && akStack.pPtr->SaveStack(*pStorage, *pSaveLoad, *pVM, *pCallback);
        if (!bSuccess) {
            AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(18), false, 0, 0);
            char serrorText[1024];
            BSsprintf(serrorText, sizeof(serrorText), "Failed to write stack %u to save game", auiStackID);
            pVM->PostErrorToLogger(serrorText, ErrorLogger::kError);
            eResult = BSContainer::Stop;
        }
    } else {
        bSuccess = bSuccess && pStorage->Write(0u) == BSStorageDefs::kSuccess;
        bSuccess = bSuccess && Stack::SaveEmptyStack(*pStorage, *pSaveLoad, *pCallback);
        if (!bSuccess) {
            pVM->PostErrorToLogger("Failed to write Null stack to save game", ErrorLogger::kError);
            eResult = BSContainer::Stop;
        } else {
            pVM->PostErrorToLogger("Null stack written to save game", ErrorLogger::kWarning);
        }
    }
    return eResult;
}
}
}
}
}   // namespace ns_BSScript_Internal_WriteStacksFunctor_operator_call

// @f4 0x142762ab0
namespace ns_BSScript_Internal_BuildReloadListFunctor_BuildChildReferenceMap {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static __forceinline unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];

public:
    struct NoOpPreviousValueFunctor {};

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key,
               const Value& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    Entry* entries;

    void Rehash();

public:
    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    iterator end() const {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

    __forceinline void Insert(Key key, const Value& value) {
        const unsigned int hash = Traits::hash_type::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (this->SetAt(entries, hash, key, value, previousValue))
            return;
        do {
            Rehash();
        } while (!this->SetAt(entries, hash, key, value, previousValue));
    }
};


namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

class Key_142762ab0;
class Value_142762ab0;

typedef BSTScatterTableEntry<Key_142762ab0*, Value_142762ab0*, BSTScatterTableDefaultKVStorage> ChildEntry;
typedef BSTScatterTableTraits<Key_142762ab0*, Value_142762ab0*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<Key_142762ab0*>,
                              BSTScatterTableHeapAllocator<ChildEntry>, 8> ChildTraits;
typedef BSTScatterTableBase<ChildTraits> ChildTable;

struct Owner
{
    unsigned char cData00[0xc0];
    BSSpinLock kLock;
    unsigned char cData0c8[0x170 - 0xc8];
    ChildTable kTable;
};

struct ChildMap;

struct lambda
{
    ChildMap* pMap;

    BSContainer::ForEachResult BSScript_Internal_BuildChildReferenceFunctor_operator_call(Key_142762ab0* const& arKey, Value_142762ab0* const& arValue) const;
};

struct BuildReloadListFunctor
{
    Owner* pOwner;
    unsigned char cData08[0x30];
    ChildMap* pChildMapStorage;

    void BSScript_Internal_BuildReloadListFunctor_BuildChildReferenceMap();
};

// src: PC_PDB_2019 0x142762ab0
void BuildReloadListFunctor::BSScript_Internal_BuildReloadListFunctor_BuildChildReferenceMap()
{
    Owner* pObject = pOwner;
    lambda kFunctor = { reinterpret_cast<ChildMap*>(&pChildMapStorage) };
    BSAutoLock<BSSpinLock> kLocker(pObject->kLock);
    ChildTable::iterator it = pObject->kTable.begin();
    const ChildTable::iterator itEnd = pObject->kTable.end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        eResult = kFunctor.BSScript_Internal_BuildChildReferenceFunctor_operator_call((*it).key, (*it).value);
}
}   // namespace ns_BSScript_Internal_BuildReloadListFunctor_BuildChildReferenceMap

// @f4 0x142763ea0
namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*) throw();
extern void MemoryManager_Deallocate(MemoryManager*, void*, bool) throw();

namespace BSScript { class Stack; }
extern void BSScript_Stack_dtor(BSScript::Stack*) throw();

namespace BSScript {
class Stack {
    long refCount;
public:
    long DecRef() {
        return _InterlockedDecrement(&refCount);
    }
    ~Stack() { BSScript_Stack_dtor(this); }
    static void operator delete(void* object) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
};

}

class BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* ptr;
public:
    ~BSTSmartPointer() {
        T* old = ptr;
        if (old && old->DecRef() == 0)
            delete old;
    }
};

namespace BSScript {
namespace Internal {
class IFuncCallQuery {
public:
    virtual ~IFuncCallQuery();
    long refCount;
    long DecRef() { return _InterlockedDecrement(&refCount); }
};

struct FunctionMessage {
    enum Type : int;
    Type eType;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> pStack;
    BSTSmartPointer<IFuncCallQuery, BSTSmartPointerIntrusiveRefCount> pFuncQuery;
};
}
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x142763ea0
void BSTArray<BSScript::Internal::FunctionMessage, BSTArrayHeapAllocator>::DestructItems(
    unsigned aiStartIndex, unsigned aiCount)
{
    using BSScript::Internal::FunctionMessage;
    FunctionMessage* item = static_cast<FunctionMessage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        item[i].~FunctionMessage();
}
}   // namespace ns_BSTArray_DestructItems_BSScriptInternalVirtualMachine

// @f4 0x142768060
namespace ns_BSScript_Internal_VirtualMachine_PushTask {
struct Item {
    explicit Item(void* a_value) : value(a_value) {}
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    void* value;
};

struct ItemArray {
    void Push(void* a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        const uint32_t index = count.AddUninitialized(functor, allocator.capacity, 8);
        if (index != 0xffffffff) {
            new (static_cast<Item*>(allocator.data) + index) Item(a_item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

namespace BSScript { namespace Internal {
class CodeTasklet;

class VirtualMachine {
public:
    void PushTask(CodeTasklet* apTask);

    uint8_t unk0000[0x240];
    BSSpinLock lock;                  // +0x240
    uint8_t unk0248[0x82a0 - 0x248];
    ItemArray tasks;        // +0x82a0
};
} }

// src: PC_PDB_2019 0x142768060
// Appends the tasklet to the task array under the lock.
void BSScript::Internal::VirtualMachine::PushTask(CodeTasklet* apTask)
{
    BSAutoLock<BSSpinLock> guard(lock);
    tasks.Push(apTask);
}
}   // namespace ns_BSScript_Internal_VirtualMachine_PushTask
