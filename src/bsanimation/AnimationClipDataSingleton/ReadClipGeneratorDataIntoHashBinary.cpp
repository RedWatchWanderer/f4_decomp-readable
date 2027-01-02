#include "f4_common.h"
#include "MemoryManager.h"
#include <cstdlib>
#include <cstring>
#include <new>
#include "shared/BSIntToType.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/ScrapHeap.h"

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PC_PDB_2019 0x141610df0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method and layout of the stand-in types; untouched ranges are gaps
// named by their offset)

namespace BSStringPool
{
    class Entry;
}

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PC_PDB_2019 0x141b41ca0, 0x141b41d40, 0x141b41d70, 0x141b41e60; src: PDB 1.10.155 (its member). The kit's
// BSFixedString.h is flag-only and declares no destructor, so this private stand-in carries the PDB's members.
class BSFixedString
{
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedString& aRhs);
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& aRhs);   // 0x141b41ed0

    // Our own comparison, written from the game's copies (the PDB lists no such member): the pooled entries are compared.
    bool operator==(const BSFixedString& aOther) const { return pData == aOther.pData; }

    BSStringPool::Entry* pData;    // 00
};


namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int auiCRC;
        GenerateCRC(auiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), auiInitialValue);
        return auiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int auiInitialValue)
    {
        return CRC(aData, auiInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey, QValue and SetValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TLookupKey& aKey, const TMappedValue& aValue) : Key(aKey), Value(aValue) {}

    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }
    void SetValue(const TMappedValue& aValue) { Value = aValue; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the protected key-value storage base, the constructor,
// QKey, QValue, SetValue and pNext)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    BSTScatterTableEntry(const TLookup& aKey, const TStored& aValue, BSTScatterTableEntry* apNext)
        : TStorage<TLookup, TStored>(aKey, aValue), pNext(apNext)
    {
    }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }
    void SetValue(const TStored& aValue) { TStorage<TLookup, TStored>::SetValue(aValue); }

    BSTScatterTableEntry* pNext;
};


// src: PDB 1.10.155 (class template BSTScatterTableScrapAllocator: pThreadScrapHeap)
extern void* BSTScatterTableBase_Rehash_ClipGeneratorData_heap(unsigned __int64);
extern void BSTScatterTableBase_Rehash_ClipGeneratorData_heapfree(void*);

template <class TEntry>
class BSTScatterTableScrapAllocator
{
public:
    TEntry* AllocEntries(unsigned int count) { return static_cast<TEntry*>(pThreadScrapHeap->Allocate(count * sizeof(TEntry), 0x10)); }
    void FreeEntries(TEntry* p) { pThreadScrapHeap->Deallocate(p); }
    ScrapHeap* pThreadScrapHeap;    // 00
};


// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the nested functor, HashToIndex, HashToEntry,
// GetAt, ConstructEntry, GetNewEntry and SetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const ValueType&) const {}
    };

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue)
    {
        return &apTable[HashToIndex(auiHashValue)];
    }

    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, auiHashValue);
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
        return pFound;
    }

    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue)
    {
        if (apEntry)
            new (apEntry) EntryType(aKey, aValue, apNext);
    }

    EntryType* GetNewEntry(EntryType* apTable)
    {
        EntryType* pFree = 0;
        if (uiFree > 0)
        {
            do
            {
                uiLastFree = HashToIndex(uiLastFree - 1);
                EntryType* pCandidate = &apTable[uiLastFree];
                if (!pCandidate->pNext)
                    pFree = pCandidate;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    template <class TPrevFunc>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue,
        TPrevFunc& arPreviousValueHandler);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

class ClipGeneratorData;

// The heap table's SetAt instance (src: PDB 1.10.155): the game's copy is inlined at its use and has no out-of-line
// copy, so this one instance carries the primary's body as an explicit specialization.
template <>
template <>
inline bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage> >, 8> >::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,
    const ClipGeneratorData*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage> >, 8> >::NoOpPreviousValueFunctor>(
    BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
            BSTScatterTableDefaultKVStorage> >, 8> >::EntryType* apTable,
    unsigned int auiHashValue, const BSFixedString& aKey, const ClipGeneratorData* const& aValue,
    BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
            BSTScatterTableDefaultKVStorage> >, 8> >::NoOpPreviousValueFunctor& arPreviousValueHandler)
{
    typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, const ClipGeneratorData*,
        BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, const ClipGeneratorData*,
            BSTScatterTableDefaultKVStorage> >, 8> > KernelType;
    typedef KernelType::EntryType EntryType;

    if (apTable)
    {
        EntryType* pEntry = HashToEntry(apTable, auiHashValue);
        if (!pEntry->pNext)
        {
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
            --uiFree;
            return true;
        }

        EntryType* pIter = pEntry;
        do
        {
            if (pIter->QKey() == aKey)
            {
                arPreviousValueHandler(pIter->QValue());
                pIter->SetValue(aValue);
                return true;
            }
            pIter = pIter->pNext;
        } while (pIter != pTerminator);

        EntryType* pFree = GetNewEntry(apTable);
        if (!pFree)
            return false;

        EntryType* pHome = HashToEntry(apTable, this->Hash(pEntry->QKey()));
        if (pEntry == pHome)
        {
            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
            pEntry->pNext = pFree;
        }
        else
        {
            EntryType* pPrev = pHome;
            while (pPrev->pNext != pEntry)
                pPrev = pPrev->pNext;
            memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
            pPrev->pNext = pFree;
            ConstructEntry(pEntry, pTerminator, aKey, aValue);
        }
        return true;
    }
    return false;
}

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the protected constructor and destructor,
// GetAtImpl, QContainsKeyImpl, SetAtImpl and the table; Rehash is declared only, where the game's copy is)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    // Walks the used entries of the table.
    class const_iterator
    {
    public:
        const_iterator(const EntryType* apEntry, const EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        const EntryType* operator->() const { return pEntry; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

    private:
        const EntryType* pEntry;
        const EntryType* pEnd;
    };

    unsigned int QSize() const { return this->uiSize - this->uiFree; }
    const_iterator begin() const
    {
        const EntryType* pFirst = pTable;
        const EntryType* pLast = pTable ? pTable + this->uiSize : 0;
        while (pFirst < pLast && !pFirst->pNext)
            ++pFirst;
        return const_iterator(pFirst, pLast);
    }
    const_iterator end() const
    {
        const EntryType* pLast = pTable ? pTable + this->uiSize : 0;
        return const_iterator(pLast, pLast);
    }

protected:
    BSTScatterTableBase(unsigned int aSize);
    ~BSTScatterTableBase();

    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const EntryType* pEntry = this->GetAt(pTable, this->Hash(aKey), aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
    }

    bool QContainsKeyImpl(const KeyType& aKey) const
    {
        return this->GetAt(pTable, this->Hash(aKey), aKey) != 0;
    }

    __forceinline bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        unsigned int auiHashValue = this->Hash(aKey);
        typename BSTScatterTableKernel<TTraits>::NoOpPreviousValueFunctor aPreviousValueHandler;
        while (!this->SetAt(pTable, auiHashValue, aKey, aValue, aPreviousValueHandler))
            Rehash();
        return true;
    }

    EntryType* pTable;

private:
    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable: base and the forwarding constructor)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
    unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy,
                                         TAllocator, CHUNK> >
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy, TAllocator, CHUNK> >
        BaseType;

    BSTScatterTable(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (class template BSTDefaultScrapScatterTable: base and the forwarding constructor)
template <class TLookup, class TStored>
class BSTDefaultScrapScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
                                 BSTScatterTableDefaultHashPolicy<TLookup>,
                                 BSTScatterTableScrapAllocator<BSTScatterTableEntry<TLookup, TStored,
                                     BSTScatterTableDefaultKVStorage> >, 8>
{
public:
    typedef BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TLookup>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<TLookup, TStored, BSTScatterTableDefaultKVStorage> >, 8>
        BaseType;

    BSTDefaultScrapScatterTable(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base and the forwarding constructor)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage,
                            BSTScatterTableDefaultHashPolicy<TLookup>,
                            BSTScatterTableHeapAllocator<BSTScatterTableEntry<TLookup, TStored,
                                BSTScatterTableDefaultKVStorage> >, 8>
{
    typedef BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<TLookup>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<TLookup, TStored, BSTScatterTableDefaultKVStorage> >, 8>
        BaseType;

    BSTDefaultScatterTable(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases, the forwarding constructor, GetAt, QContainsKey and SetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    typedef typename TTraits::TableType TableType;

    BSTHashMapBase(unsigned int aSize) : TableType(aSize) {}

    using TableType::QSize;
    using TableType::begin;
    using TableType::end;
    typedef typename TableType::const_iterator const_iterator;

    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const
    {
        return this->GetAtImpl(aKey, aValue);
    }

    bool QContainsKey(const typename TTraits::KeyType& aKey) const
    {
        return this->QContainsKeyImpl(aKey);
    }

    bool SetAt(const typename TTraits::KeyType& aKey, const typename TTraits::ValueType& aValue)
    {
        return this->SetAtImpl(aKey, aValue);
    }
};

// src: PDB 1.10.155 (struct template BSTTuple: the members and the constructors)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& aFirst, const TSecond& aSecond) : First(aFirst), Second(aSecond) {}

    TFirst First;    // 00
    TSecond Second;  // 04
};

// src: PDB 1.10.155 (class template BSTScrapHashMap: base and the forwarding constructor)
template <class TLookup, class TStored>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > >
{
public:
    typedef BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, BSTDefaultScrapScatterTable<TLookup, TStored> > > BaseType;

    BSTScrapHashMap(unsigned int aSize) : BaseType(aSize) {}
};

// src: PDB 1.10.155 (class template BSTHashMap: base and the forwarding constructor)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
public:
    typedef BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > > BaseType;

    BSTHashMap(unsigned int aSize) : BaseType(aSize) {}
};

// src: PC_PDB_2019 0x1416101f0 (Create and its parameters); src: PDB 1.10.155 (class: the members; the size, 0x18)
struct ClipEvent
{
    ClipEvent(const BSFixedString& arName, const BSTTuple<float, bool>& arInfo) : Name(arName), Time(arInfo.First), Flag(arInfo.Second) {}

    BSFixedString Name;    // 00
    float Time;            // 08
    bool Flag;             // 0c
};

// The events follow the object in the same block of memory.
class ClipGeneratorData
{
public:
    static ClipGeneratorData* Create(const BSFixedString& arBoundAnimationName,
        const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEvents, float aSpeed, float aCropStart,
        bool aMirrored, bool aDynamic);

    BSFixedString BoundAnimationName;    // 00
    float Speed;                         // 08
    float CropStartTime;                 // 0c
    unsigned char EventCount;            // 10
    bool Mirrored;                       // 11
    bool Dynamic;                        // 12
};


// The empty function that the destructor below calls for every used entry.  src: PC_PDB_2019 0x141619650
void BSTScatterTableKernel_NoOpFunctor_BSTTuple_float(const BSFixedString& arKey, const BSTTuple<float, bool>& arValue);
extern char DAT_sentinel[24];
template <>
BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::BSTScatterTableBase(unsigned int aSize)
{
    // a power of two that holds the wanted number of entries
    unsigned int uiCapacity = 0;
    if (aSize)
    {
        uiCapacity = 1;
        for (unsigned int uiBits = 31; uiCapacity < aSize && uiBits; --uiBits)
            uiCapacity += uiCapacity;
    }
    uiSize = uiCapacity;
    uiFree = uiCapacity;
    uiLastFree = uiCapacity;
    pTerminator = reinterpret_cast<EntryType*>(DAT_sentinel);
    pThreadScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pTable = aSize ? AllocEntries(uiSize) : 0;
    if (aSize && pTable)
    {
        for (unsigned int i = 0; i < uiSize; ++i)
            pTable[i].pNext = 0;
    }
}

template <>
BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::~BSTScatterTableBase()
{
    EntryType* pEntry = pTable;
    if (pEntry)
    {
        for (unsigned int uiRemaining = uiSize; uiRemaining-- != 0;)
        {
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BSTTuple_float(pEntry->QKey(), pEntry->QValue());
                pEntry->pNext = 0;
                pEntry->~EntryType();
            }
            ++pEntry;
        }
        FreeEntries(pTable);
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
    }
    uiLastFree = 0;
}

template <>
template <>
bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::NoOpPreviousValueFunctor>(
    EntryType* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const BSTTuple<float, bool>& aValue,
    NoOpPreviousValueFunctor& arPreviousValueHandler)
{
    if (!apTable || !uiSize)
        return false;
    EntryType* pEntry = HashToEntry(apTable, auiHashValue);
    if (!pEntry->pNext)
    {
        ConstructEntry(pEntry, pTerminator, aKey, aValue);
        --uiFree;
        return true;
    }
    EntryType* pIter = pEntry;
    do
    {
        if (pIter->QKey() == aKey)
        {
            arPreviousValueHandler(pIter->QValue());
            pIter->SetValue(aValue);
            return true;
        }
        pIter = pIter->pNext;
    } while (pIter && pIter != pTerminator);

    EntryType* pFree = GetNewEntry(apTable);
    if (!pFree)
        return false;

    EntryType* pHome = HashToEntry(apTable, Hash(pEntry->QKey()));
    if (pEntry == pHome)
    {
        ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
        pEntry->pNext = pFree;
    }
    else
    {
        EntryType* pPrev = pHome;
        while (pPrev && pPrev->pNext != pEntry)
            pPrev = pPrev->pNext;
        if (!pPrev)
            return false;
        memcpy_s(pFree, sizeof(EntryType), pEntry, sizeof(EntryType));
        pPrev->pNext = pFree;
        ConstructEntry(pEntry, pTerminator, aKey, aValue);
    }
    return true;
}

template <>
void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSTTuple<float, bool>, BSTScatterTableDefaultKVStorage> >, 8>>::Rehash()
{
    const unsigned int uiOldSize = uiSize;
    EntryType* pOldTable = pTable;
    const unsigned int uiNewSize = uiOldSize ? uiOldSize * 2 : 8;
    EntryType* pNewTable = AllocEntries(uiNewSize);
    uiSize = uiNewSize;
    uiFree = uiNewSize;
    pTable = pNewTable;
    uiLastFree = uiNewSize;
    if (pNewTable)
    {
        for (unsigned int i = 0; i < uiNewSize; ++i)
            pNewTable[i].pNext = 0;
    }
    if (pOldTable)
    {
        NoOpPreviousValueFunctor aPreviousValueHandler;
        EntryType* pEntry = pOldTable;
        for (unsigned int i = uiOldSize; i; --i, ++pEntry)
        {
            if (pEntry->pNext)
            {
                SetAt(pTable, Hash(pEntry->QKey()), pEntry->QKey(), pEntry->QValue(), aPreviousValueHandler);
                pEntry->~EntryType();
            }
        }
        FreeEntries(pOldTable);
    }
}

// @f4-second-body 0x1416101f0
ClipGeneratorData* ClipGeneratorData::Create(const BSFixedString& arBoundAnimationName,
    const BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> >& arEvents, float aSpeed, float aCropStart,
    bool aMirrored, bool aDynamic)
{
    const unsigned int uiEventCount = arEvents.QSize();
    void* pMemory = MemoryManager::Instance().Allocate(sizeof(ClipGeneratorData) + uiEventCount * sizeof(ClipEvent), 0, false);
    ClipGeneratorData* pResult = 0;
    if (pMemory)
    {
        ClipGeneratorData* pData = static_cast<ClipGeneratorData*>(pMemory);
        new (&pData->BoundAnimationName) BSFixedString();
        pData->Speed = aSpeed;
        pData->CropStartTime = aCropStart;
        pData->BoundAnimationName = arBoundAnimationName;
        pData->EventCount = static_cast<unsigned char>(uiEventCount);
        pData->Mirrored = aMirrored;
        pData->Dynamic = aDynamic;
        ClipEvent* pEvent = reinterpret_cast<ClipEvent*>(pData + 1);
        BSFixedString eventName;
        BSTTuple<float, bool> eventInfo(3.402823466e+38f, false);
        typedef BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > EventMap;
        for (EventMap::const_iterator it = arEvents.begin(), last = arEvents.end(); it != last; ++it, ++pEvent)
        {
            eventName = it->QKey();
            eventInfo = it->QValue();
            new (pEvent) ClipEvent(eventName, eventInfo);
        }
        pResult = pData;
    }
    return pResult;
}

// src: PDB 1.10.155 (class NiBinaryStream: the bases, the members, the virtual functions in slot order and Read)
class NiBinaryStream
{
public:
    struct BufferInfo
    {
        void* pvBuffer;                      // 00
        unsigned __int64 uiTotalSize;        // 08
        unsigned __int64 uiBufferAllocSize;  // 10
        unsigned __int64 uiBufferReadSize;   // 18
        unsigned __int64 uiBufferPos;        // 20
        unsigned __int64 uiStreamPos;        // 28
    };

    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 aPosition);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arBufferInfo);
    virtual unsigned __int64 DoRead(void* apData, unsigned __int64 auiSize);
    virtual unsigned __int64 DoWrite(const void* apData, unsigned __int64 auiSize);

    template <class T> void Read(T& arData) { m_uiAbsoluteCurrentPos += DoRead(&arData, sizeof(T)); }

    unsigned __int64 m_uiAbsoluteCurrentPos;    // 08
};

template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace BSResource
{
    class Stream;

    // src: PDB 1.10.155 (enumeration ErrorCode: the enumerators)
    enum ErrorCode
    {
        EC_NONE = 0,
        EC_NOT_EXIST = 1,
        EC_INVALID_PATH = 2,
        EC_FILE_ERROR = 3,
        EC_INVALID_TYPE = 4,
        EC_MEMORY_ERROR = 5,
        EC_BUSY = 6,
        EC_INVALID_PARAM = 7,
        EC_UNSUPPORTED = 8
    };
}

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: PDB 1.10.155 (class BSResourceNiBinaryStream: the base, the members, the virtual functions in slot order and
// GetLine; the size, 0x30)
class BSResourceNiBinaryStream : public NiBinaryStream
{
public:
    class BufferType;

    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(__int64 aPosition);
    virtual unsigned __int64 GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& arBufferInfo);
    virtual unsigned __int64 DoRead(void* apData, unsigned __int64 auiSize);
    virtual unsigned __int64 DoWrite(const void* apData, unsigned __int64 auiSize);

    unsigned int GetLine(char* apDest, unsigned int auiBufferSize, int aiDelim);

    BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> spStream;    // 10
    BufferType* pBuffer;                                                               // 18
    unsigned __int64 uiStreamPos;                                                      // 20
    BSResource::ErrorCode eLastError;                                                  // 28
};

// src: PC_PDB_2019 0x141b13c20
namespace BSStringUtilities
{
    char* Rstrip(char* apString);
}

// SaveLoadBinaryHelpers::LoadFixedString (src: PDB 1.10.155): the shared map has no name at this address.
void SaveLoadBinaryHelpers_LoadFixedString(NiBinaryStream& arStream, BSFixedString& arFixedString);

namespace
{

    // src: PC_PDB_2019 0x141610df0
    void ReadClipGeneratorDataIntoHashBinary(const unsigned int aVersion,
        BSResourceNiBinaryStream& arGeneratorDataFile,
        BSTHashMap<BSFixedString, const ClipGeneratorData*, BSTDefaultScatterTable>& arClipGeneratorData)
    {
        unsigned int uinumGeneratorData = 0;
        arGeneratorDataFile.Read(uinumGeneratorData);

        for (unsigned int uiGeneratorIndex = 0; uiGeneratorIndex < uinumGeneratorData; ++uiGeneratorIndex)
        {
            BSFixedString generatorName;
            SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, generatorName);
            BSFixedString boundAnimName;
            SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, boundAnimName);

            float speedMult = 1.0f;
            arGeneratorDataFile.Read(speedMult);
            float startCropTime = 0;
            arGeneratorDataFile.Read(startCropTime);
            float endCropTime = 0;
            arGeneratorDataFile.Read(endCropTime);

            bool mirrored = false;
            arGeneratorDataFile.Read(mirrored);
            bool dynamic = false;
            arGeneratorDataFile.Read(dynamic);

            unsigned int uinumEvents = 0;
            arGeneratorDataFile.Read(uinumEvents);
            BSTScrapHashMap<BSFixedString, BSTTuple<float, bool> > eventsMap(uinumEvents);

            for (unsigned int uiEventIndex = 0; uiEventIndex < uinumEvents; ++uiEventIndex)
            {
                BSFixedString fixedEventString;
                SaveLoadBinaryHelpers_LoadFixedString(arGeneratorDataFile, fixedEventString);
                float eventTime = 0;
                arGeneratorDataFile.Read(eventTime);
                bool brelativeToEnd = false;
                if (aVersion >= 4)
                    arGeneratorDataFile.Read(brelativeToEnd);

                if (!eventsMap.QContainsKey(fixedEventString))
                    eventsMap.SetAt(fixedEventString, BSTTuple<float, bool>(eventTime, brelativeToEnd));
            }

            // Kept across the calls below.
            const ClipGeneratorData* pcCreatedData = ClipGeneratorData::Create(boundAnimName, eventsMap, speedMult,
                startCropTime, mirrored, dynamic);
            const ClipGeneratorData* pcOldData = 0;
            if (arClipGeneratorData.GetAt(generatorName, pcOldData) && pcOldData)
                delete pcOldData;
            arClipGeneratorData.SetAt(generatorName, pcCreatedData);
        }
    }
}
