// Functions of game/interface/menus/PipboyQuestMenu in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x140b9aaf0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_lambda_5156f750_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b9aaf0 (function name and parameter)
// src: PDB 1.10.155 (class, struct, enum, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (BSFixedString equality comparison; the PDB does not list this operator)
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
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

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* const& apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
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

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, table, GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const typename TTraits::EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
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

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArray over kit base and allocator)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class PipboyValue: layout and virtual destructor; size 0x18)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, Value; size 0x20)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    operator T() const { return Value; }

    T Value;
};

// src: PC_PDB_2019 0x140c04260 (GetSize); src: PDB 1.10.155 (base, Elements; size 0x80)
class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;  // 18
};

// src: PC_PDB_2019 0x140b8acf0, 0x140b99210; src: PDB 1.10.155 (base, MemberMap, GetPrimitiveMember, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    template <class T>
    T* GetMember(const BSFixedString& arName);

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
};

// Static keys in PipboyQuestData with no shared-map names (src: PDB 1.10.155)
extern BSFixedString PipboyQuestData_FormIDKeySC;  // PipboyQuestData::FormIDKeySC
extern BSFixedString PipboyQuestData_InstanceKeySC;  // PipboyQuestData::InstanceKeySC
extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;  // PipboyQuestData::ObjectiveArrayKeySC

// The inner lambda of PipboyQuestMenu::PopulateObjectivesData, written out as its closure because the checker binds only placeholders.
// src: PDB 1.10.155 (<lambda_bc6a57aae46b84ddc292930f65cd7e3e>::operator())
struct PopulateObjectivesVisit
{
    BSContainer::ForEachResult lambda_bc6a57aa_operator_call(PipboyObject& arObjective) const;
};

// The lambda of PipboyQuestData::ForEachObjective, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// src: PDB 1.10.155 (captures of <lambda_5156f7501fa7306a7ebfc1f26e59d5f3>)
struct ForEachObjectiveVisit
{
    unsigned int& auiQuestId;
    unsigned int& auiInstanceId;
    const PopulateObjectivesVisit& arFunc;

    // src: PC_PDB_2019 0x140b9aaf0 (<lambda_5156f7501fa7306a7ebfc1f26e59d5f3>::operator())
    BSContainer::ForEachResult lambda_5156f750_operator_call(PipboyObject& arQuest) const;
};

BSContainer::ForEachResult ForEachObjectiveVisit::lambda_5156f750_operator_call(PipboyObject& arQuest) const
{
    if (auiQuestId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_FormIDKeySC) &&
        auiInstanceId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_InstanceKeySC))
    {
        PipboyArray* pObjectives = arQuest.GetMember<PipboyArray>(PipboyQuestData_ObjectiveArrayKeySC);
        for (int i = static_cast<int>(pObjectives->GetSize()) - 1; i >= 0; --i)
        {
            arFunc.lambda_bc6a57aa_operator_call(*static_cast<PipboyObject*>(pObjectives->Elements[i]));
        }
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_lambda_5156f750_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x140b9acc0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PipboyQuestData_ForEachQuest_lambda_5156f750 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (operator== over two BSFixedString, the free function), with the body of the game's own copy; the parameter names are ours
inline bool operator==(const BSFixedString& arLHS, const BSFixedString& arRHS)
{
    return arLHS.pData == arRHS.pData;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: members, QKey, QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: base, pNext, QKey, QValue)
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

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (function templates CRC)
    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&aData), aInitialValue);
        return uiCRC;
    }

    template <class T>
    unsigned int CRC(const T& aData, unsigned int aInitialValue)
    {
        return CRC(aData, aInitialValue, BSIntToType<sizeof(T)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TLookup& aKey) const { return BSCRC32::CRC(aKey, 0); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, GetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::EntryType EntryType;

    unsigned int HashToIndex(unsigned int aHash) const { return aHash & (uiSize - 1); }

    const EntryType* HashToEntry(const EntryType* apTable, unsigned int aHash) const { return &apTable[HashToIndex(aHash)]; }

    const EntryType* GetAt(const EntryType* apTable, unsigned int aHashValue, const KeyType& aKey) const
    {
        const EntryType* pFound = 0;
        if (apTable)
        {
            const EntryType* pEntry = HashToEntry(apTable, aHashValue);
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

protected:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, table, GetAtImpl)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;

protected:
    bool GetAtImpl(const KeyType& aKey, ValueType& aValue) const
    {
        const unsigned int uiHash = this->Hash(aKey);
        const typename TTraits::EntryType* pEntry = this->GetAt(pTable, uiHash, aKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->QValue();
        return bFound;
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

// src: PDB 1.10.155 (struct template BSTHashMapTraits; typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup KeyType;
    typedef TStored ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: bases, GetAt)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool GetAt(const typename TTraits::KeyType& aKey, typename TTraits::ValueType& aValue) const { return this->GetAtImpl(aKey, aValue); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// src: PDB 1.10.155 (class template BSTArray over kit base and allocator)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class PipboyValue: layout and virtual destructor; size 0x18)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (class template PipboyPrimitiveValue: base, Value; size 0x20)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    operator T() const { return Value; }

    T Value;
};

// src: PC_PDB_2019 0x140c04260 (GetSize); src: PDB 1.10.155 (base, Elements; size 0x80)
class PipboyArray : public PipboyValue
{
public:
    unsigned int GetSize() const;

    BSTArray<PipboyValue*, BSTArrayHeapAllocator> Elements;  // 18
};

// src: PDB 1.10.155 (base, MemberMap, GetPrimitiveMember, GetMember; size 0x98)
class PipboyObject : public PipboyValue
{
public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<PipboyPrimitiveValue<T>*>(pValue);
    }

    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetAt(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;  // 18
};

// Static keys in PipboyQuestData with no shared-map names, const as the PDB declares them (src: PDB 1.10.155)
extern const BSFixedString PipboyQuestData_FormIDKeySC;  // PipboyQuestData::FormIDKeySC
extern const BSFixedString PipboyQuestData_InstanceKeySC;  // PipboyQuestData::InstanceKeySC
extern const BSFixedString PipboyQuestData_ObjectiveArrayKeySC;  // PipboyQuestData::ObjectiveArrayKeySC

// The inner lambda of PipboyQuestMenu::PopulateObjectivesData, written out as its closure because the checker binds only placeholders.
// src: PDB 1.10.155 (<lambda_bc6a57aae46b84ddc292930f65cd7e3e>::operator())
struct PopulateObjectivesVisit
{
    BSContainer::ForEachResult lambda_bc6a57aa_operator_call(PipboyObject& arObjective) const;
};

// The lambda of PipboyQuestData::ForEachObjective, written out as the closure the compiler generates (its captures and its call operator).
// src: PDB 1.10.155 (captures and call operator of <lambda_5156f7501fa7306a7ebfc1f26e59d5f3>)
struct ForEachObjectiveVisit
{
    unsigned int& auiQuestId;
    unsigned int& auiInstanceId;
    const PopulateObjectivesVisit& arFunc;

    BSContainer::ForEachResult operator()(PipboyObject& arQuest) const
    {
        if (auiQuestId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_FormIDKeySC) &&
            auiInstanceId == *arQuest.GetPrimitiveMember<unsigned int>(PipboyQuestData_InstanceKeySC))
        {
            PipboyArray* pObjectives = arQuest.GetMember<PipboyArray>(PipboyQuestData_ObjectiveArrayKeySC);
            for (int i = static_cast<int>(pObjectives->GetSize()) - 1; i >= 0; --i)
            {
                arFunc.lambda_bc6a57aa_operator_call(*static_cast<PipboyObject*>(pObjectives->Elements[i]));
            }
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (class PipboyQuestData: rQuestArray, ForEachQuest)
class PipboyQuestData
{
public:
    // src: PDB 1.10.155 (PipboyQuestData::ForEachQuest<<lambda_5156f7501fa7306a7ebfc1f26e59d5f3> >)
    void ForEachQuest(const ForEachObjectiveVisit& arFunc) const;

private:
    unsigned char gap0000[0xb0];
    PipboyArray& rQuestArray;
};

void PipboyQuestData::ForEachQuest(const ForEachObjectiveVisit& arFunc) const
{
    for (unsigned int i = 0; i < rQuestArray.GetSize(); ++i)
    {
        arFunc(*static_cast<PipboyObject*>(rQuestArray.Elements[i]));
    }
}
}   // namespace ns_PipboyQuestData_ForEachQuest_lambda_5156f750
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
