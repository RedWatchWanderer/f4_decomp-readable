// BSTScatterTable.h: the engine's hash table (in the original: bscore/BSTScatterTable.h), one definition for all its
// element types. It is a chained scatter table: the chains run through the free slots of one block whose size is a power
// of two. A slot is free when its pNext is null; the last slot of a chain points at the terminator.
//
// The layers, as in the original type records (1.10.155):
//   BSTScatterTableKernel<Traits>   the counters, and the operations on a block of entries that is passed to them
//   BSTScatterTableBase<Traits>     adds the allocator and the block itself
//   BSTScatterTable<K, V, ...>      spells out the traits
//   BSTDefaultScatterTable<K, V>    the table of BSTHashMap (BSTHashMap.h); BSTSet (BSTSet.h) uses another storage policy
//
// A member function of the game is one line, for example
//   template void BSTDefaultScatterTable<unsigned int, BGSKeyword*>::TableBase::Rehash();
// Names and parameters are those of the records. TableBase, TableKernel and TableEntry of a table are this
// project's short names for the layers below with their full argument lists.
#pragma once
#include <new>
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSCRC32.h"
#include "enums/BSContainer.h"

// The storage policy of a map: the key and the value, one after the other.
template<class K, class V> struct BSTScatterTableDefaultKVStorage
{
    typedef const K& KeyResult;     // what QKey returns (this project's name)

    BSTScatterTableDefaultKVStorage(const BSTScatterTableDefaultKVStorage& arCopy) : Key(arCopy.Key), Value(arCopy.Value) {}
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue) : Key(aKey), Value(aValue) {}
    const K& QKey() const { return Key; }
    const V& QValue() const { return Value; }
    void SetValue(const V& aValue) { Value = aValue; }
    void Set(const BSTScatterTableDefaultKVStorage& aSource) { Set(aSource.Key, aSource.Value); }
    void Set(const K& aKey, const V& aValue) { Key = aKey; Value = aValue; }

    K Key;
    V Value;
};

// An object handle as the key is stored by value and returned by value.
template<class T, class Untyped> class BSPointerHandle;
namespace HandleDetail
{
    template<class K, class V> struct AsKeyStorage
    {
        typedef K KeyResult;

        AsKeyStorage(const AsKeyStorage& arCopy) : Key(arCopy.Key), Value(arCopy.Value) {}
        AsKeyStorage(K aKey, const V& aValue) : Key(aKey), Value(aValue) {}
        ~AsKeyStorage() {}
        K QKey() const { return Key; }
        const V& QValue() const { return Value; }
        void SetValue(const V& aValue) { Value = aValue; }
        void Set(const AsKeyStorage& aSource) { Set(aSource.Key, aSource.Value); }
        void Set(K aKey, const V& aValue) { Key = aKey; Value = aValue; }

        K Key;
        V Value;
    };
}
template<class T, class Untyped, class V> struct BSTScatterTableDefaultKVStorage<BSPointerHandle<T, Untyped>, V> : HandleDetail::AsKeyStorage<BSPointerHandle<T, Untyped>, V>
{
    BSTScatterTableDefaultKVStorage(const BSTScatterTableDefaultKVStorage& arCopy) : HandleDetail::AsKeyStorage<BSPointerHandle<T, Untyped>, V>(arCopy) {}
    BSTScatterTableDefaultKVStorage(BSPointerHandle<T, Untyped> aKey, const V& aValue) : HandleDetail::AsKeyStorage<BSPointerHandle<T, Untyped>, V>(aKey, aValue) {}
    ~BSTScatterTableDefaultKVStorage() {}
};

template<class K> struct BSTScatterTableDefaultHashPolicy
{
    BSTScatterTableDefaultHashPolicy() {}
    ~BSTScatterTableDefaultHashPolicy() {}
    unsigned int Hash(const K& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// Three kinds of form pointers as keys have a hash of their own.
class BGSRefAlias;
class TESQuest;
class TESTopic;
template<> struct BSTScatterTableDefaultHashPolicy<const BGSRefAlias*>
{
    unsigned int Hash(const BGSRefAlias* apKey) const { return static_cast<unsigned int>(reinterpret_cast<size_t>(apKey) >> 3); }
};
template<> struct BSTScatterTableDefaultHashPolicy<const TESQuest*>
{
    unsigned int Hash(const TESQuest* apKey) const { return static_cast<unsigned int>(reinterpret_cast<size_t>(apKey) >> 3); }
};
template<> struct BSTScatterTableDefaultHashPolicy<const TESTopic*>
{
    unsigned int Hash(const TESTopic* apKey) const { return static_cast<unsigned int>(reinterpret_cast<size_t>(apKey) >> 3); }
};

// One slot of the block.
template<class K, class V, template<class, class> class Storage> struct BSTScatterTableEntry : protected Storage<K, V>
{
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue) : Storage<K, V>(aKey, aValue), pNext(apNext) {}
    BSTScatterTableEntry(const BSTScatterTableEntry& arCopy) : Storage<K, V>(arCopy), pNext(arCopy.pNext) {}
    ~BSTScatterTableEntry() { pNext = 0; }
    const BSTScatterTableEntry& operator=(const BSTScatterTableEntry& arCopy) { Storage<K, V>::Set(arCopy); pNext = arCopy.pNext; return *this; }
    typename Storage<K, V>::KeyResult QKey() const { return Storage<K, V>::QKey(); }
    const V& QValue() const { return Storage<K, V>::QValue(); }
    void SetValue(const V& aValue) { Storage<K, V>::SetValue(aValue); }
    void Set(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext) { Storage<K, V>::Set(aKey, aValue); pNext = apNext; }

    BSTScatterTableEntry* pNext;
};

// The block comes from the game heap.
template<class Entry> struct BSTScatterTableHeapAllocator
{
    BSTScatterTableHeapAllocator() {}
    ~BSTScatterTableHeapAllocator() {}
    Entry* Allocate(unsigned int auiCount) const
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry) * auiCount, 0, false));
    }
    void Deallocate(Entry* apTable) const { MemoryManager::Instance().Deallocate(apTable, false); }
};

template<class K, class V, template<class, class> class Storage, class HashPolicy, class Allocator, int iMinimumSize> struct BSTScatterTableTraits
{
    typedef K KeyType;
    typedef V ValueType;
    typedef BSTScatterTableEntry<K, V, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = iMinimumSize };    // slots of the first block
};

template<class Traits> class BSTScatterTableKernel : public Traits, public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    // Functors of the members below; "previous value" is the one that SetAt replaces.
    struct NoOpPreviousValueFunctor
    {
        void operator=(const ValueType&) {}
    };
    struct AlwaysMatchFunctor
    {
        bool operator()(const KeyType&, const ValueType&) const { return true; }
    };
    struct AlwaysMatchExtractValueFunctor
    {
        AlwaysMatchExtractValueFunctor(ValueType* apValueStore) : pValueStore(apValueStore) {}
        bool operator()(const KeyType&, const ValueType& aValue) const { *pValueStore = aValue; return true; }

        ValueType* pValueStore;
    };

    BSTScatterTableKernel() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(QTerminatorAddr()) {}
    BSTScatterTableKernel(unsigned int auiSize);

    static void NoOpFunctor(const KeyType&, const ValueType&) {}
    static unsigned int RoundUp(unsigned int auiSize);
    static EntryType* QTerminatorAddr();
    static bool IsFreeSlot(const EntryType* apEntry, const EntryType* apEnd) { return apEntry < apEnd && !apEntry->pNext; }    // a helper of this file
    static EntryType* GetOccupied(EntryType* apStart, const EntryType* apEnd);
    static void ConstructEntry(EntryType* apEntry, EntryType* apNext, const KeyType& aKey, const ValueType& aValue) { new (apEntry) EntryType(apNext, aKey, aValue); }
    static void DestructEntry(EntryType* apEntry) { apEntry->~EntryType(); }

    unsigned int HashToIndex(unsigned int auiHashValue) const { return auiHashValue & (uiSize - 1); }
    EntryType* HashToEntry(EntryType* apTable, unsigned int auiHashValue) { return apTable + HashToIndex(auiHashValue); }
    const EntryType* HashToEntry(const EntryType* apTable, unsigned int auiHashValue) const { return apTable + HashToIndex(auiHashValue); }
    void SetTableCounters(unsigned int auiSize) { uiSize = auiSize; uiFree = auiSize; uiLastFree = auiSize; }
    EntryType* GetNewEntry(EntryType* apTable);
    const EntryType* GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const;
    template<class Value> bool GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, Value& aValue) const;
    bool QContainsKey(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const;
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, EntryType* apEntry);
    template<class PreviousValue> bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue);
    template<class PreviousValue> int SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue);
    template<class Functor> bool ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, Functor& arFunctor);
    bool RemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, ValueType& aValue);
    bool Remove(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey);
    void InitializeTable(EntryType* apTable);
    void Swap(BSTScatterTableKernel& arOther);

protected:
    ~BSTScatterTableKernel() {}

public:
    unsigned int uiSize;        // slots of the block
    unsigned int uiFree;        // free slots
    unsigned int uiLastFree;    // where the search for a free slot stopped last
    EntryType* pTerminator;     // ends every chain; not a real entry
};

template<class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableBase<Traits> TableBase;
    typedef BSTScatterTableKernel<Traits> TableKernel;
    typedef typename Traits::EntryType TableEntry;
    typedef Traits TableTraits;
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Traits::AllocatorType Allocator;
    typedef typename Traits::KeyType KeyType;
    typedef typename Traits::ValueType ValueType;
    typedef typename Traits::EntryType EntryType;

    struct ConstIterator
    {
        friend class BSTScatterTableBase;

    protected:
        ConstIterator(EntryType* apCurr, const EntryType* apEnd) : pCurr(apCurr), pEnd(apEnd) {}

    public:
        ConstIterator(const ConstIterator& arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd) {}
        ~ConstIterator() {}
        bool operator==(const ConstIterator& arOther) const { return pCurr == arOther.pCurr; }
        bool operator!=(const ConstIterator& arOther) const { return pCurr != arOther.pCurr; }
        const ConstIterator& operator++();

        EntryType* pCurr;
        const EntryType* pEnd;
    };
    struct Iterator : ConstIterator
    {
        friend class BSTScatterTableBase;

    protected:
        Iterator(EntryType* apCurr, const EntryType* apEnd) : ConstIterator(apCurr, apEnd) {}

    public:
        ~Iterator() {}
    };

private:
    void Rehash();
    template<class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);

protected:
    BSTScatterTableBase() : pTable(0) {}
    BSTScatterTableBase(unsigned int auiSize);
    ~BSTScatterTableBase();

    void ReserveImpl(unsigned int auiSize);
    template<class PreviousValue> bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue);
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue);
    template<class PreviousValue> bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue);
    bool SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue);
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const;
    void GetAtImpl(const ConstIterator& aWhere, KeyType& aKey, ValueType& aValue) const;
    bool QContainsKeyImpl(const KeyType& aKey) const;
    bool RemoveAtImpl(const KeyType& aKey, ValueType& aValue);
    Iterator RemoveAtImpl(const Iterator& aWhere);
    bool RemoveImpl(const KeyType& aKey);
    template<class Functor> bool ConditionalRemoveAtImpl(const KeyType& aKey, Functor& arFunctor);
    void ClearImpl(bool abFreeMemory);
    template<class Functor> void ClearEachImpl(Functor& aFunctor, bool abFreeMemory);
    unsigned int QSizeImpl() const { return this->uiSize - this->uiFree; }
    Iterator BeginImpl();
    ConstIterator BeginImpl() const;
    Iterator EndImpl();
    ConstIterator EndImpl() const;
    void GetValueImpl(const ConstIterator& aWhere, ValueType& aValue) const;
    template<class Functor> void ForEachImpl(Functor& aFunctor) const;
    template<class Functor> void ForEachImpl(const Functor& aFunctor) const;

public:
    EntryType* pTable;
};

template<class K, class V, template<class, class> class Storage, template<class> class HashPolicy, template<class> class Allocator, int iMinimumSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<K, V, Storage, HashPolicy<K>, Allocator<BSTScatterTableEntry<K, V, Storage> >, iMinimumSize> >
{
protected:
    BSTScatterTable() {}
    BSTScatterTable(unsigned int auiSize) : BSTScatterTable::TableBase(auiSize) {}
};

// The table of a BSTHashMap.
template<class K, class V> struct BSTDefaultScatterTable
    : BSTScatterTable<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
    BSTDefaultScatterTable() {}
    BSTDefaultScatterTable(unsigned int auiSize) : BSTDefaultScatterTable::BSTScatterTable(auiSize) {}
};

// ---- BSTScatterTableKernel ----

template<class Traits> BSTScatterTableKernel<Traits>::BSTScatterTableKernel(unsigned int auiSize) : uiSize(auiSize ? RoundUp(auiSize) : 0), uiFree(uiSize), uiLastFree(uiSize), pTerminator(QTerminatorAddr())
{
}

// The next power of two.
template<class Traits> unsigned int BSTScatterTableKernel<Traits>::RoundUp(unsigned int auiSize)
{
    unsigned int uiresult = 1;
    unsigned int uicnt = 31;
    while (uiresult < auiSize && uicnt--)
        uiresult *= 2;
    return uiresult;
}

template<class Traits> typename BSTScatterTableKernel<Traits>::EntryType* BSTScatterTableKernel<Traits>::QTerminatorAddr()
{
    static unsigned char deadbeef[] = { 0xde, 0xad, 0xbe, 0xef };
    return reinterpret_cast<EntryType*>(deadbeef);
}

// The first used slot from apStart on, or apEnd.
template<class Traits> typename BSTScatterTableKernel<Traits>::EntryType* BSTScatterTableKernel<Traits>::GetOccupied(EntryType* apStart, const EntryType* apEnd)
{
    EntryType* pcurr = apStart;
    while (IsFreeSlot(pcurr, apEnd))
        ++pcurr;
    return pcurr;
}

// Takes a free slot for a chain, searching downwards from the last one; null when the block is full.
template<class Traits> typename BSTScatterTableKernel<Traits>::EntryType* BSTScatterTableKernel<Traits>::GetNewEntry(EntryType* apTable)
{
    EntryType* presult = 0;
    if (uiFree)
    {
        unsigned int uimask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & uimask;
            EntryType* pentry = apTable + uiLastFree;
            if (!pentry->pNext)
                presult = pentry;
        } while (!presult);
        --uiFree;
    }
    return presult;
}

template<class Traits> const typename BSTScatterTableKernel<Traits>::EntryType* BSTScatterTableKernel<Traits>::GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
{
    const EntryType* presult = 0;
    if (apTable)
    {
        const EntryType* pentry = HashToEntry(apTable, auiHashValue);
        if (pentry && pentry->pNext)
        {
            do
            {
                if (pentry->QKey() == aKey)
                    presult = pentry;
                else
                    pentry = pentry->pNext;
            } while (!presult && pentry && pentry != pTerminator);
        }
    }
    return presult;
}

template<class Traits> template<class Value> bool BSTScatterTableKernel<Traits>::GetAt(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, Value& aValue) const
{
    const EntryType* pentry = GetAt(apTable, auiHashValue, aKey);
    const bool result = pentry != 0;
    if (result)
        aValue = pentry->QValue();
    return result;
}

template<class Traits> bool BSTScatterTableKernel<Traits>::QContainsKey(const EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey) const
{
    NoOpPreviousValueFunctor functor;
    return GetAt(apTable, auiHashValue, aKey, functor);
}

// Moves an entry of the old block into this one while rehashing; its key is known to be new and a free slot to exist.
template<class Traits> bool BSTScatterTableKernel<Traits>::SetAt(EntryType* apTable, unsigned int auiHashValue, EntryType* apEntry)
{
    bool bresult = false;
    if (apTable)
    {
        EntryType* phead = HashToEntry(apTable, auiHashValue);
        if (!phead->pNext)
        {
            memcpy_s(phead, sizeof(EntryType), apEntry, sizeof(EntryType));
            phead->pNext = pTerminator;
            --uiFree;
            bresult = true;
        }
        else
        {
            EntryType* pentry = GetNewEntry(apTable);
            EntryType* pcoll = HashToEntry(apTable, this->Hash(phead->QKey()));
            if (phead == pcoll)
            {
                // the slot holds the head of this key's own chain: the new entry becomes its second
                memcpy_s(pentry, sizeof(EntryType), apEntry, sizeof(EntryType));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            }
            else
            {
                // the slot holds an entry of another chain: that one moves to the free slot
                while (pcoll->pNext != phead)
                    pcoll = pcoll->pNext;
                memcpy_s(pentry, sizeof(EntryType), phead, sizeof(EntryType));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(EntryType), apEntry, sizeof(EntryType));
                phead->pNext = pTerminator;
            }
            bresult = true;
        }
    }
    return bresult;
}

// Stores a value, in place when the key is there already. False when the block is full.
template<class Traits> template<class PreviousValue> bool BSTScatterTableKernel<Traits>::SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue)
{
    bool bresult = false;
    if (apTable)
    {
        EntryType* phead = HashToEntry(apTable, auiHashValue);
        if (!phead->pNext)
        {
            ConstructEntry(phead, pTerminator, aKey, aValue);
            --uiFree;
            bresult = true;
        }
        else
        {
            EntryType* pentry = phead;
            do
            {
                if (pentry->QKey() == aKey)
                {
                    arPreviousValue = pentry->QValue();
                    pentry->SetValue(aValue);
                    bresult = true;
                }
                else
                {
                    pentry = pentry->pNext;
                }
            } while (!bresult && pentry != pTerminator);
            if (!bresult)
            {
                pentry = GetNewEntry(apTable);
                if (pentry)
                {
                    EntryType* pcoll = HashToEntry(apTable, this->Hash(phead->QKey()));
                    if (phead == pcoll)
                    {
                        // the slot holds the head of this key's own chain: the new entry becomes its second
                        ConstructEntry(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    }
                    else
                    {
                        // the slot holds an entry of another chain: that one moves to the free slot
                        while (pcoll->pNext != phead)
                            pcoll = pcoll->pNext;
                        memcpy_s(pentry, sizeof(EntryType), phead, sizeof(EntryType));
                        pcoll->pNext = pentry;
                        ConstructEntry(phead, pTerminator, aKey, aValue);
                    }
                    bresult = true;
                }
            }
        }
    }
    return bresult;
}

// As SetAt, but a key that is there already keeps its value: 1 stored, -1 the key was there, 0 the block is full.
template<class Traits> template<class PreviousValue> int BSTScatterTableKernel<Traits>::SetAtIfNotPresent(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue)
{
    int iresult = 0;
    if (apTable)
    {
        EntryType* phead = HashToEntry(apTable, auiHashValue);
        if (!phead->pNext)
        {
            ConstructEntry(phead, pTerminator, aKey, aValue);
            --uiFree;
            iresult = 1;
        }
        else
        {
            EntryType* pentry = phead;
            do
            {
                if (pentry->QKey() == aKey)
                {
                    arPreviousValue = pentry->QValue();
                    iresult = -1;
                }
                else
                {
                    pentry = pentry->pNext;
                }
            } while (!iresult && pentry != pTerminator);
            if (!iresult)
            {
                pentry = GetNewEntry(apTable);
                if (pentry)
                {
                    EntryType* pcoll = HashToEntry(apTable, this->Hash(phead->QKey()));
                    if (phead == pcoll)
                    {
                        // the slot holds the head of this key's own chain: the new entry becomes its second
                        ConstructEntry(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    }
                    else
                    {
                        // the slot holds an entry of another chain: that one moves to the free slot
                        while (pcoll->pNext != phead)
                            pcoll = pcoll->pNext;
                        memcpy_s(pentry, sizeof(EntryType), phead, sizeof(EntryType));
                        pcoll->pNext = pentry;
                        ConstructEntry(phead, pTerminator, aKey, aValue);
                    }
                    iresult = 1;
                }
            }
        }
    }
    return iresult;
}

// Removes the key's entry when the functor agrees. The second entry of a chain moves into the slot of a removed head.
template<class Traits> template<class Functor> bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, Functor& arFunctor)
{
    bool bresult = false;
    if (apTable)
    {
        EntryType* pentry = HashToEntry(apTable, auiHashValue);
        if (pentry->pNext)
        {
            EntryType* pprev = 0;
            do
            {
                if (pentry->QKey() == arKey)
                {
                    bresult = arFunctor(pentry->QKey(), pentry->QValue());
                    if (!bresult)
                        break;
                    EntryType* pfree = pentry->pNext;
                    if (pfree == pTerminator)
                    {
                        if (pprev)
                            pprev->pNext = pTerminator;
                        DestructEntry(pentry);
                    }
                    else
                    {
                        DestructEntry(pentry);
                        memcpy_s(pentry, sizeof(EntryType), pfree, sizeof(EntryType));
                        pfree->pNext = 0;
                    }
                    ++uiFree;
                }
                else
                {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!bresult && pentry != pTerminator);
        }
    }
    return bresult;
}

template<class Traits> bool BSTScatterTableKernel<Traits>::RemoveAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey, ValueType& aValue)
{
    AlwaysMatchExtractValueFunctor functor(&aValue);
    return ConditionalRemoveAt(apTable, auiHashValue, aKey, functor);
}

template<class Traits> bool BSTScatterTableKernel<Traits>::Remove(EntryType* apTable, unsigned int auiHashValue, const KeyType& aKey)
{
    AlwaysMatchFunctor functor;
    return ConditionalRemoveAt(apTable, auiHashValue, aKey, functor);
}

// Marks every slot of a new block as free.
template<class Traits> void BSTScatterTableKernel<Traits>::InitializeTable(EntryType* apTable)
{
    EntryType* pentry = apTable;
    if (pentry)
    {
        unsigned int uisize = uiSize;
        while (uisize--)
        {
            pentry->pNext = 0;
            ++pentry;
        }
    }
}

// ---- BSTScatterTableBase ----

template<class Traits> const typename BSTScatterTableBase<Traits>::ConstIterator& BSTScatterTableBase<Traits>::ConstIterator::operator++()
{
    do
    {
        ++pCurr;
    } while (pCurr < pEnd && !pCurr->pNext);
    return *this;
}

// Moves everything to a block of twice the size.
template<class Traits> void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int uioldsize = this->uiSize;
    EntryType* poldTable = pTable;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : Traits::MinimumSize;
    EntryType* pnewTable = this->Allocate(uinewsize);
    pTable = pnewTable;
    this->SetTableCounters(uinewsize);
    this->InitializeTable(pTable);
    if (poldTable)
    {
        EntryType* pentry = poldTable;
        while (uioldsize--)
        {
            if (pentry->pNext)
                this->SetAt(pTable, this->Hash(pentry->QKey()), pentry);
            ++pentry;
        }
        this->Deallocate(poldTable);
    }
}

// Passes every key and value to the functor and destroys the entries.
template<class Traits> template<class Functor> void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        EntryType* pentry = pTable;
        for (unsigned int uisize = this->uiSize; uisize--; ++pentry)
        {
            if (pentry->pNext)
            {
                aFunctor(pentry->QKey(), pentry->QValue());
                this->DestructEntry(pentry);
            }
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        this->uiSize = 0;
    }
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

template<class Traits> BSTScatterTableBase<Traits>::BSTScatterTableBase(unsigned int auiSize) : Kernel(auiSize)
{
    pTable = auiSize ? this->Allocate(this->uiSize) : 0;
    if (auiSize)
        this->InitializeTable(pTable);
}

template<class Traits> BSTScatterTableBase<Traits>::~BSTScatterTableBase()
{
    KillTable(Kernel::NoOpFunctor, true);
}

// Gives an empty table its first block.
template<class Traits> void BSTScatterTableBase<Traits>::ReserveImpl(unsigned int auiSize)
{
    if (auiSize && !pTable && !this->uiSize)
    {
        unsigned int uinewsize = Kernel::RoundUp(auiSize);
        pTable = this->Allocate(uinewsize);
        if (pTable)
        {
            this->SetTableCounters(uinewsize);
            this->InitializeTable(pTable);
        }
    }
}

template<class Traits> template<class PreviousValue> bool BSTScatterTableBase<Traits>::SetAtImpl(const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue)
{
    unsigned int uihash = this->Hash(aKey);
    bool bresult = this->SetAt(pTable, uihash, aKey, aValue, arPreviousValue);
    while (!bresult)
    {
        Rehash();
        bresult = this->SetAt(pTable, uihash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}

template<class Traits> bool BSTScatterTableBase<Traits>::SetAtImpl(const KeyType& aKey, const ValueType& aValue)
{
    typename Kernel::NoOpPreviousValueFunctor functor;
    return SetAtImpl(aKey, aValue, functor);
}

template<class Traits> template<class PreviousValue> bool BSTScatterTableBase<Traits>::SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue, PreviousValue& arPreviousValue)
{
    unsigned int uihash = this->Hash(aKey);
    int iresult;
    while ((iresult = this->SetAtIfNotPresent(pTable, uihash, aKey, aValue, arPreviousValue)) == 0)
        Rehash();
    return iresult == 1;
}

template<class Traits> bool BSTScatterTableBase<Traits>::SetAtIfNotPresentImpl(const KeyType& aKey, const ValueType& aValue)
{
    typename Kernel::NoOpPreviousValueFunctor functor;
    return SetAtIfNotPresentImpl(aKey, aValue, functor);
}

template<class Traits> bool BSTScatterTableBase<Traits>::GetAtImpl(const KeyType& aKey, ValueType& aValue) const
{
    return this->GetAt(pTable, this->Hash(aKey), aKey, aValue);
}

template<class Traits> void BSTScatterTableBase<Traits>::GetAtImpl(const ConstIterator& aWhere, KeyType& aKey, ValueType& aValue) const
{
    aKey = aWhere.pCurr->QKey();
    aValue = aWhere.pCurr->QValue();
}

template<class Traits> bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const KeyType& aKey) const
{
    return this->QContainsKey(pTable, this->Hash(aKey), aKey);
}

template<class Traits> bool BSTScatterTableBase<Traits>::RemoveAtImpl(const KeyType& aKey, ValueType& aValue)
{
    return this->RemoveAt(pTable, this->Hash(aKey), aKey, aValue);
}

// Removes the entry at an iterator; the result points at the next one.
template<class Traits> typename BSTScatterTableBase<Traits>::Iterator BSTScatterTableBase<Traits>::RemoveAtImpl(const Iterator& aWhere)
{
    EntryType* pcurr = aWhere.pCurr;
    if (pcurr)
    {
        EntryType* pfree = pcurr->pNext;
        if (pfree)
        {
            if (pfree == this->pTerminator)
            {
                // the last of its chain: the entry before it becomes the last
                EntryType* pprev = this->HashToEntry(pTable, this->Hash(pcurr->QKey()));
                if (pprev != pcurr)
                {
                    while (pprev->pNext != pcurr)
                        pprev = pprev->pNext;
                    pprev->pNext = this->pTerminator;
                }
                pfree = pcurr;
                ++pcurr;
            }
            else
            {
                // the next of the chain moves into this slot; the iteration saw it already when it lies in front
                *pcurr = *pfree;
                if (pfree < pcurr)
                    ++pcurr;
            }
            this->DestructEntry(pfree);
            ++this->uiFree;
        }
        pcurr = Kernel::GetOccupied(pcurr, aWhere.pEnd);
    }
    return Iterator(pcurr, aWhere.pEnd);
}

template<class Traits> bool BSTScatterTableBase<Traits>::RemoveImpl(const KeyType& aKey)
{
    return this->Remove(pTable, this->Hash(aKey), aKey);
}

template<class Traits> template<class Functor> bool BSTScatterTableBase<Traits>::ConditionalRemoveAtImpl(const KeyType& aKey, Functor& arFunctor)
{
    return this->ConditionalRemoveAt(pTable, this->Hash(aKey), aKey, arFunctor);
}

template<class Traits> void BSTScatterTableBase<Traits>::ClearImpl(bool abFreeMemory)
{
    KillTable(Kernel::NoOpFunctor, abFreeMemory);
}

template<class Traits> template<class Functor> void BSTScatterTableBase<Traits>::ClearEachImpl(Functor& aFunctor, bool abFreeMemory)
{
    KillTable(aFunctor, abFreeMemory);
}

template<class Traits> typename BSTScatterTableBase<Traits>::Iterator BSTScatterTableBase<Traits>::BeginImpl()
{
    EntryType* pcurr = 0;
    const EntryType* pend = 0;
    if (pTable)
    {
        pend = pTable + this->uiSize;
        pcurr = Kernel::GetOccupied(pTable, pend);
    }
    return Iterator(pcurr, pend);
}

template<class Traits> typename BSTScatterTableBase<Traits>::ConstIterator BSTScatterTableBase<Traits>::BeginImpl() const
{
    EntryType* pcurr = 0;
    const EntryType* pend = 0;
    if (pTable)
    {
        pend = pTable + this->uiSize;
        pcurr = Kernel::GetOccupied(pTable, pend);
    }
    return ConstIterator(pcurr, pend);
}

template<class Traits> typename BSTScatterTableBase<Traits>::Iterator BSTScatterTableBase<Traits>::EndImpl()
{
    EntryType* pend = pTable ? pTable + this->uiSize : 0;
    return Iterator(pend, pend);
}

template<class Traits> typename BSTScatterTableBase<Traits>::ConstIterator BSTScatterTableBase<Traits>::EndImpl() const
{
    EntryType* pend = pTable ? pTable + this->uiSize : 0;
    return ConstIterator(pend, pend);
}

template<class Traits> void BSTScatterTableBase<Traits>::GetValueImpl(const ConstIterator& aWhere, ValueType& aValue) const
{
    if (aWhere.pCurr)
        aValue = aWhere.pCurr->QValue();
}

// Calls the functor for every entry until it answers something else than Continue.
template<class Traits> template<class Functor> void BSTScatterTableBase<Traits>::ForEachImpl(Functor& aFunctor) const
{
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (ConstIterator curr = BeginImpl(), end = EndImpl(); curr != end && eresult == BSContainer::Continue; ++curr)
        eresult = aFunctor(curr.pCurr->QKey(), curr.pCurr->QValue());
}

template<class Traits> template<class Functor> void BSTScatterTableBase<Traits>::ForEachImpl(const Functor& aFunctor) const
{
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (ConstIterator curr = BeginImpl(), end = EndImpl(); curr != end && eresult == BSContainer::Continue; ++curr)
        eresult = aFunctor(curr.pCurr->QKey(), curr.pCurr->QValue());
}
