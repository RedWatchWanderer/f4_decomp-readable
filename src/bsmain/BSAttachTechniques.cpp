// Functions of bsmain/BSAttachTechniques in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_COMPARE_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <new>
#include "NiRefObject.h"
#include <atomic>
#include "BSTArray.h"
#include "Setting.h"
#include "shared/BucketNode.h"
#include "shared/ChainTarget.h"
#include "shared/HashMapCtl.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTScatterTable.h"

// @f4 0x141cc0a30  bsmain/BSAttachTechniques.cpp:27
namespace ns_BSAttachTechniques_AttachTechniqueInput_dtor {
namespace BSAttachTechniques
{
struct AttachTechniqueInput
{
    char pad0[0x8];
    uint64_t spRoot; // +0x8
    uint64_t spAttaching; // +0x10
};
}

struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BSAttachTechniques_AttachTechniqueInput_vftable[];

void BSAttachTechniques_AttachTechniqueInput_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSAttachTechniques_AttachTechniqueInput_vftable);
    const uint64_t value231 = reinterpret_cast<BSAttachTechniques::AttachTechniqueInput*>(self)->spAttaching;
    if (value231 != 0) {
        const uint32_t atomicValue321 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (atomicValue321 == 0) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<NiRefObject*>(value231)->DeleteThis();
        }
    }
    const uint64_t value441 = reinterpret_cast<BSAttachTechniques::AttachTechniqueInput*>(self)->spRoot;
    if (value441 != 0) {
        const uint32_t atomicValue531 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value441)->value));
        if (atomicValue531 == 0) {
            const uint64_t value591 = *reinterpret_cast<const uint64_t*>(value441);
            reinterpret_cast<DispatchInterface_3e*>(value441)->DeleteThis();
        }
    }
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_dtor

// @f4 0x141cc0a90  bsmain/BSAttachTechniques.cpp:30
namespace ns_BSAttachTechniques_AttachTechniqueInput_Clear {
namespace BSAttachTechniques
{
struct AttachTechniqueInput
{
    char pad0[0x8];
    uint64_t spRoot; // +0x8
    uint64_t spAttaching; // +0x10
    unsigned int uiAttachPoint; // +0x18
};
}

struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void BSAttachTechniques_AttachTechniqueInput_Clear(uint64_t self)
{
    BSAttachTechniques::AttachTechniqueInput* pThis = reinterpret_cast<BSAttachTechniques::AttachTechniqueInput*>(self);
    const uint64_t value181 = pThis->spRoot;
    if (value181 != 0) {
        pThis->spRoot = static_cast<uint64_t>(0);
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value181)->value));
        if (atomicValue331 == 0) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value181);
            reinterpret_cast<NiRefObject*>(value181)->DeleteThis();
        }
    }
    const uint64_t value451 = pThis->spAttaching;
    if (value451 != 0) {
        pThis->spAttaching = static_cast<uint64_t>(0);
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value451)->value));
        if (atomicValue581 == 0) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value451);
            reinterpret_cast<DispatchInterface_43*>(value451)->DeleteThis();
        }
    }
    pThis->uiAttachPoint = 0;
}
}   // namespace ns_BSAttachTechniques_AttachTechniqueInput_Clear

// @f4 0x141cc0af0  bsmain/BSAttachTechniques.cpp:34
namespace ns_BSAttachTechniques_BSAttachTechnique_dtor {
// The destructor of BSAttachTechniques::BSAttachTechnique: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSAttachTechniques {
// src: RTTI
class BSAttachTechnique {
public:
    virtual ~BSAttachTechnique();
};
}

BSAttachTechniques::BSAttachTechnique::~BSAttachTechnique()
{
}
}   // namespace ns_BSAttachTechniques_BSAttachTechnique_dtor

// @f4 0x141cc0b10  bsmain/BSAttachTechniques.cpp:36
// Always true (a trivial override).
bool BSAttachTechniques_BSAttachTechnique_Detach()
{
    return true;
}

// @f4 0x141cc0b20  bsmain/BSAttachTechniques.cpp:41
class BGSHavokGeometryAttach;

void BSAttachTechniques_BSAttachTechnique_Init(BGSHavokGeometryAttach*)
{
}

// @f4 0x141cc0b30  bsmain/BSAttachTechniques.cpp:49
namespace ns_BSAttachTechniques_Register {
namespace BSStringPool { struct Entry; }

namespace BSAttachTechniques
{
class AttachTechniqueInput;

class BSAttachTechnique
{
public:
    virtual ~BSAttachTechnique();
    virtual bool Attach(const AttachTechniqueInput* apInput);
    virtual bool Detach(const AttachTechniqueInput* apInput);
    virtual void Init();
};

BSAttachTechnique* GetTechnique(BSFixedString& arTag);
bool Register(BSFixedString& arTag, BSAttachTechnique* apTechnique);
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}


extern unsigned char AttachTechniqueM_at_8_BSAttachTechniques[];
extern unsigned __int64 AttachTechniqueM_pTable;

bool BSTScatterTableKernel_SetAt_BSAttachTechniques(unsigned char* apTable, void* apTableEntry, unsigned int aiCRC, BSFixedString* apKey,
                   BSAttachTechniques::BSAttachTechnique* const& arpValue,
                   NoOpPreviousValueFunctor* apPreviousHandler);
void BSTScatterTableBase_Rehash_BSAttachTechniques(unsigned char* apTable);

// src: PC_PDB_2019 0x141cc0b30
bool BSAttachTechniques::Register(BSFixedString& arTag, BSAttachTechnique* apTechnique)
{
    unsigned int aiCRC;
    NoOpPreviousValueFunctor previousValueHandler;
    BSAttachTechnique* apTarget = apTechnique;

    if (apTechnique == nullptr || GetTechnique(arTag) != nullptr)
        return false;

    apTarget->Init();

    BSCRC32::GenerateCRC(aiCRC, (unsigned __int64)arTag.pData, 0);
    unsigned int uiKey = aiCRC;

    while (!BSTScatterTableKernel_SetAt_BSAttachTechniques(AttachTechniqueM_at_8_BSAttachTechniques, (void*)AttachTechniqueM_pTable, uiKey, &arTag, apTechnique, &previousValueHandler))
        BSTScatterTableBase_Rehash_BSAttachTechniques(AttachTechniqueM_at_8_BSAttachTechniques);

    return true;
}
}   // namespace ns_BSAttachTechniques_Register

// @f4 0x141cc0c10  bsmain/BSAttachTechniques.cpp:65
namespace ns_BSAttachTechniques_KillAll {
struct BSTScatterTableDefaultKVStorage {};

namespace BSAttachTechniques {
    class BSAttachTechnique;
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

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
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
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true) { KillTable(BSTScatterTableKernel<Traits>::NoOpFunctor, abFreeMemory); }

private:
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        if (pTable) {
            unsigned int uiCount = this->uiSize;
            if (uiCount) {
                typename Traits::entry_type* pNext = pTable + 1;
                do {
                    --uiCount;
                    typename Traits::entry_type& rEntry = pNext[-1];
                    if (rEntry.pNext) {
                        aFunctor(rEntry.key, rEntry.value);
                        rEntry.pNext = 0;
                        rEntry.~entry_type();
                    }
                    ++pNext;
                } while (uiCount);
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

typedef BSTScatterTableTraits<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSFixedString>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage> >, 8>
    TechniqueTableTraits;

void BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques(const BSFixedString& arKey, BSAttachTechniques::BSAttachTechnique* const& arValue);

template <>
inline void BSTScatterTableBase<TechniqueTableTraits>::Clear(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_BSAttachTechniques, abFreeMemory);
}

extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*> AttachTechniqueM;

namespace BSAttachTechniques {
    void KillAll();
}

// src: PC_PDB_2019 0x141cc0c10
void BSAttachTechniques::KillAll()
{
    AttachTechniqueM.Clear(false);
}
}   // namespace ns_BSAttachTechniques_KillAll

// @f4 0x141cc0cd0  bsmain/BSAttachTechniques.cpp:73
namespace ns_BSAttachTechniques_GetTechnique {
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry> struct BSTScatterTableHeapAllocator {};
// src: PC_PDB_2019 0x141cc0cd0
// BSMain/BSAttachTechniques.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

// the hash is the CRC of the key's raw value (a pointer, an integer, or the pool entry of a fixed string)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64&)kKey, 0);
        return uiHash;
    }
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

    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }

protected:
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

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct BSTDefaultScatterTable;

// the scatter table sits at +8: the second empty base takes a byte, padded to the table's alignment
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

namespace BSAttachTechniques
{
    class BSAttachTechnique;

    BSAttachTechnique* GetTechnique(BSFixedString& arTag);
}

// the registered attach techniques, by tag
extern BSTHashMap<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTDefaultScatterTable> AttachTechniqueM;

BSAttachTechniques::BSAttachTechnique* BSAttachTechniques::GetTechnique(BSFixedString& arTag)
{
    BSAttachTechnique* pTechnique = 0;
    AttachTechniqueM.GetValue(arTag, pTechnique);
    return pTechnique;
}
}   // namespace ns_BSAttachTechniques_GetTechnique

// @f4 0x141cc0d50  bscore/BSTScatterTable.h:342
namespace BSAttachTechniques { class BSAttachTechnique; }
template bool BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*, unsigned int, const BSFixedString&, BSAttachTechniques::BSAttachTechnique*&) const;

// @f4 0x141cc0dc0  bscore/BSTScatterTable.h:438
namespace BSAttachTechniques { class BSAttachTechnique; }
template bool BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*, unsigned int, const BSFixedString&, BSAttachTechniques::BSAttachTechnique* const&, BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141cc0f30  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSAttachTechniques(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSAttachTechniques(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);
namespace BSAttachTechniques { class BSAttachTechnique; }
template bool BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableBase::SetAtImpl(const BSFixedString&, BSAttachTechniques::BSAttachTechnique* const&, BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141cc0fc0  bscore/BSTScatterTable.h:1611
namespace BSAttachTechniques { class BSAttachTechnique; }
template BSTScatterTableDefaultKVStorage<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::BSTScatterTableDefaultKVStorage(const BSFixedString&, BSAttachTechniques::BSAttachTechnique* const&);

// @f4 0x141cc0ff0  bscore/BSTScatterTable.h:70
namespace BSAttachTechniques { class BSAttachTechnique; }
template BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry*, const BSFixedString&, BSAttachTechniques::BSAttachTechnique* const&);

// @f4 0x141cc1040  bscore/BSTScatterTable.h:1665
namespace BSAttachTechniques { class BSAttachTechnique; }
template BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSAttachTechniques::BSAttachTechnique*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x141cc10c0  bscore/BSTScatterTable.h:209
void BSFixedString_ctor_2(ChainTarget* target, void* key);
void BSTScatterTableKernel_ConstructEntry_BSAttachTechniques(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_2(target, key);
    target->unk08 = *link;
    target->pNext = payload;
}
namespace BSAttachTechniques { class BSAttachTechnique; }
template void BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*, BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*, const BSFixedString&, BSAttachTechniques::BSAttachTechnique* const&);

// @f4 0x141cc1120  bscore/BSTScatterTable.h:301
namespace BSAttachTechniques { class BSAttachTechnique; }
template const BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::GetAt(const BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*, unsigned int, const BSFixedString&) const;

// @f4 0x141cc1180  bscore/BSTScatterTable.h:1133
namespace BSAttachTechniques { class BSAttachTechnique; }
template bool BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableBase::GetAtImpl(const BSFixedString&, BSAttachTechniques::BSAttachTechnique*&) const;

// @f4 0x141cc1220  bscore/BSTScatterTable.h:236
namespace BSAttachTechniques { class BSAttachTechnique; }
template BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry* BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*);

// @f4 0x141cc12f0  bscore/BSTScatterTable.h:916
namespace BSAttachTechniques { class BSAttachTechnique; }
template void BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableBase::Rehash();

// @f4 0x141cc1410  bscore/BSTScatterTable.h:370
namespace BSAttachTechniques { class BSAttachTechnique; }
template bool BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableKernel::SetAt(BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableEntry*);

// @f4 0x141cc1560  bscore/BSTScatterTable.h:1077
namespace BSAttachTechniques { class BSAttachTechnique; }
template bool BSTDefaultScatterTable<BSFixedString, BSAttachTechniques::BSAttachTechnique*>::TableBase::SetAtImpl(const BSFixedString&, BSAttachTechniques::BSAttachTechnique* const&);

// @f4 0x142af48e0  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM {
void atexit_BSAttachTechniques_AttachTechniqueM();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM

// @f4 0x142bfe520
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSAttachTechniques::AttachTechniqueM'

extern char AttachTechniqueM_at_8_BSAttachTechniques;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_BSAttachTechniques); }
