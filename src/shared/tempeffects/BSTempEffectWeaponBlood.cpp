// Functions of shared/tempeffects/BSTempEffectWeaponBlood in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "NiRefObject.h"
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "shared/AlwaysMatch.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/HashMap.h"
#include "shared/OwnedRef.h"
#include "shared/ScatterEntry.h"
#include "NiAVObject.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/NiRefObj.h"
#include "types/BSTempEffect.h"
#include "shared/ProcessLists.h"
#include "enums/BSContainer.h"
#include "enums/TEMP_EFFECT_TYPE.h"

// @f4 0x140738da0  bsmain/Setting.h:704
namespace ns_BSTempEffectWeaponBlood_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int BSTempEffectWeaponBlood_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* apSetting)
{
    if (apSetting != NULL) {
        void* a = apSetting;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_BSTempEffectWeaponBlood_lambda_b4f61d57_operator_call

// @f4 0x140738e00  bsmain/Setting.h:728
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* bres;
    Checker* __this;
};

// Folds the checker's answer for the item into the result; always continues.
int BSTempEffectWeaponBlood_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->bres &= state->__this->Check(item);
    return 1;
}

// @f4 0x140738e40  shared/tempeffects/BSTempEffectWeaponBlood.cpp:108
namespace ns_BSTempEffectWeaponBlood_ctor {
struct BSTempEffectWeaponBlood;

struct BSTempEffectWeaponBlood
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    NiAVObject* spWeapon; // +0x30
    int fBloodAmount; // +0x38
};



extern unsigned char BSTempEffectWeaponBlood_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void BSTempEffect_ctor_TESObjectCELL(void*, int, float);
void ProcessLists_AddTempEffect(void*, void*);
void BSShaderUtil_EnableBloodDecalGeometry(void*, unsigned char);
void BSShaderUtil_SetWeaponBloodAmount(void*, float);

void* BSTempEffectWeaponBlood_ctor(BSTempEffectWeaponBlood* apArg1, float afLifetime, NiAVObject* apWeapon)
{
    BSTempEffect_ctor_TESObjectCELL(apArg1, 0, afLifetime);
    apArg1->m0 = BSTempEffectWeaponBlood_vftable;
    (&apArg1->spWeapon)[0] = apWeapon;
    if (apWeapon != 0)
    {
        _InterlockedIncrement((long*)&apWeapon->m_uiRefCount);
    }
    void* value = apArg1->spWeapon;
    apArg1->fBloodAmount = 0;
    BSShaderUtil_EnableBloodDecalGeometry(value, 1);
    BSShaderUtil_SetWeaponBloodAmount(apArg1->spWeapon, 0.0f);
    ProcessLists_AddTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, apArg1);
    return apArg1;
}
}   // namespace ns_BSTempEffectWeaponBlood_ctor

// @f4 0x1407390d0  shared/tempeffects/BSTempEffectWeaponBlood.cpp:63
namespace ns_BSTempEffectWeaponBlood_ClearEffectForWeapon {
// src: PC_PDB_2019, pointer hashing overload
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned __int64 data, unsigned int seed);
}



class BSTempEffectWeaponBlood : public BSTempEffect
{
public:
    static void ClearEffectForWeapon(NiAVObject* apWeapon3D);
};

// src: reasoned names for the weapon blood table specialization
struct BSTScatterTableEntry
{
    NiAVObject* Key;
    BSTempEffectWeaponBlood* Value;
    BSTScatterTableEntry* pNext;
};

struct WeaponBloodTable
{
    unsigned int entryCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFreeIndex;
    BSTScatterTableEntry* endOfChain;
    void* allocator;
    BSTScatterTableEntry* entries;

    static unsigned int HashKey(NiAVObject* const& weapon)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(weapon), 0);
        return hash;
    }

    bool RemoveAt(NiAVObject* const& weapon, NiAVObject* hashKey);

    BSTScatterTableEntry* FindEntry(NiAVObject* weapon) const
    {
        const unsigned int hash = HashKey(weapon);
        BSTScatterTableEntry* found = nullptr;
        if (entries) {
            BSTScatterTableEntry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == weapon) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }

    bool GetAt(NiAVObject* const& weapon, BSTempEffectWeaponBlood*& effect,
        NiAVObject*& removalKey) const
    {
        BSTScatterTableEntry* entry = FindEntry(weapon);
        bool found = entry != nullptr;
        if (found) {
            if (entry->Value) {
                effect = entry->Value;
                entry->Value->IncRefCount();
                removalKey = weapon; // Q14: Keep the weapon lookup and removal keys in step after acquisition.
            }
        }
        return found;
    }
};

extern WeaponBloodTable BSTempEffectWeaponBlood_EffectMap_at_8;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(WeaponBloodTable* table, BSTScatterTableEntry* entries, unsigned int hash,
    NiAVObject* const& weapon, AlwaysMatchFunctor& match);
void ProcessLists_RemoveTempEffect(ProcessLists* lists, BSTempEffect* effect);

inline bool WeaponBloodTable::RemoveAt(NiAVObject* const& weapon, NiAVObject* hashKey)
{
    AlwaysMatchFunctor match;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(this, entries, HashKey(hashKey), weapon, match);
}

// src: PC_PDB_2019 0x1407390d0
void BSTempEffectWeaponBlood::ClearEffectForWeapon(NiAVObject* apWeapon3D)
{
    BSTempEffectWeaponBlood* effect = nullptr;
    NiAVObject* removalKey = apWeapon3D;
    if (BSTempEffectWeaponBlood_EffectMap_at_8.GetAt(apWeapon3D, effect, removalKey)) {
        BSTempEffectWeaponBlood_EffectMap_at_8.RemoveAt(apWeapon3D, removalKey);
        ProcessLists_RemoveTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists, effect);
        if (effect)
            effect->DecRefCount();
    }
}
}   // namespace ns_BSTempEffectWeaponBlood_ClearEffectForWeapon

// @f4 0x1407391d0  shared/tempeffects/BSTempEffectWeaponBlood.cpp:95
namespace ns_BSTempEffectWeaponBlood_ClearAllEffects {
namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}



// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    typedef T element_type;
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};


// src: PC_PDB_2019 (BSTempEffectWeaponBlood, reduced)
class BSTempEffectWeaponBlood : public BSTempEffect
{
public:
    static void ClearAllEffects();
};


// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Storage>, key/value form)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>, reduced)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::entry_type entry_type;

    template <class Functor>
    void ForEach(Functor& aFunctor) const { ForEachImpl(aFunctor); }

protected:
    template <class Functor>
    void ForEachImpl(Functor& aFunctor) const;

public:
    char unk00[0x4];           // 00
    unsigned int uiSize;       // 04 capacity, a power of two
    unsigned int uiFree;       // 08
    unsigned int uiLastFree;   // 0c
    entry_type* pTerminator;   // 10
    char unk18[8];             // 18
    entry_type* pTable;        // 20
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const mapped_type& arValue);

    // Drops every entry; the table keeps its storage.
    __forceinline void Clear()
    {
        if (this->pTable)
        {
            entry_type* pEntry = this->pTable;
            unsigned int uiCount = this->uiSize;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    NoOpFunctor(pEntry->key, pEntry->value);
                    typename mapped_type::element_type* pValue = pEntry->value.m_pObject;
                    pEntry->pNext = 0;
                    if (pValue)
                        pValue->DecRefCount();
                }
                ++pEntry;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage,
                                                    BSTScatterTableDefaultHashPolicy<NiAVObject*>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject*,
                                                                                                     NiPointer<BSTempEffectWeaponBlood>,
                                                                                                     BSTScatterTableDefaultKVStorage> >,
                                                    8> >
    WeaponBloodMap;

// the weapon blood effects by weapon geometry
extern WeaponBloodMap BSTempEffectWeaponBlood_EffectMap_at_8;

// per-effect callback run on every entry before the map is emptied (unbound)
BSContainer::ForEachResult RemoveEffectAt(NiAVObject* apWeapon, BSTempEffectWeaponBlood* apEffect);

// src: PC_PDB_2019 0x1407391d0
void BSTempEffectWeaponBlood::ClearAllEffects()
{
    BSTempEffectWeaponBlood_EffectMap_at_8.ForEach(RemoveEffectAt);
    BSTempEffectWeaponBlood_EffectMap_at_8.Clear();
}
}   // namespace ns_BSTempEffectWeaponBlood_ClearAllEffects

// @f4 0x1407393a0  shared/tempeffects/BSTempEffectWeaponBlood.cpp:122
namespace ns_BSTempEffectWeaponBlood_dtor {
struct BSTempEffectWeaponBlood;
struct NiAVObject;

struct BSTempEffectWeaponBlood
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    NiAVObject* spWeapon; // +0x30
};

struct NiAVObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char BSTempEffectWeaponBlood_vftable[];
void BSTempEffect_dtor(void*);
void BSShaderUtil_EnableBloodDecalGeometry(void*, int);

void BSTempEffectWeaponBlood_dtor(BSTempEffectWeaponBlood* apArg1)
{
    apArg1->m0 = BSTempEffectWeaponBlood_vftable;
    BSShaderUtil_EnableBloodDecalGeometry(apArg1->spWeapon, 0);
    if (apArg1->spWeapon != 0)
    {
        NiAVObject* value2 = apArg1->spWeapon;
        apArg1->spWeapon = 0;
        if (_InterlockedDecrement((long*)&value2->m_uiRefCount) == 0)
        {
            value2->DeleteThis();
        }
    }
    if (apArg1->spWeapon != 0)
    {
        NiAVObject* value4 = apArg1->spWeapon;
        long count1 = _InterlockedDecrement((long*)&apArg1->spWeapon->m_uiRefCount);
        if (count1 == 0)
        {
            value4->DeleteThis();
        }
    }
    BSTempEffect_dtor(apArg1);
}
}   // namespace ns_BSTempEffectWeaponBlood_dtor

// @f4 0x140739510  shared/tempeffects/BSTempEffectWeaponBlood.cpp:193
namespace ns_BSTempEffectWeaponBlood_GetType {
// src: RTTI .?AVBSTempEffectWeaponBlood@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectWeaponBlood {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 1 for this class.
uint32_t BSTempEffectWeaponBlood::GetType()
{
    return TEMP_EFFECT_WEAPON_BLOOD;
}
}   // namespace ns_BSTempEffectWeaponBlood_GetType

// @f4 0x140739520  shared/tempeffects/BSTempEffectWeaponBlood.cpp:82
namespace ns_RemoveEffectAt {
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
void ProcessLists_RemoveTempEffect(void*);

int RemoveEffectAt()
{
    ProcessLists_RemoveTempEffect(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    return BSContainer::Continue;
}
}   // namespace ns_RemoveEffectAt

// @f4 0x140739540  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_NiAVObject_BSTempEffectWeaponBlood {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiAVObject_BSTempEffectWeaponBlood: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiAVObject_BSTempEffectWeaponBlood(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_NiAVObject_BSTempEffectWeaponBlood

// @f4 0x140739560  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_NiAVObject_BSIntToType_BSTempEffectWeaponBlood {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_NiAVObject_BSIntToType_BSTempEffectWeaponBlood(Key** aData, int aInitialValue, Context* context)
{
    Handle uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC.value;
}
}   // namespace ns_BSCRC32_CRC_NiAVObject_BSIntToType_BSTempEffectWeaponBlood

// @f4 0x140739580  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood {
struct BSTempEffectWeaponBlood {
    virtual ~BSTempEffectWeaponBlood();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr {
    BSTempEffectWeaponBlood* ptr;

    __forceinline ~NiPtr() {
        BSTempEffectWeaponBlood* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct BSTScatterTableEntry {
    uint64_t Key;
    NiPtr Value;
    BSTScatterTableEntry* pNext;

    __forceinline ~BSTScatterTableEntry() {
        pNext = 0;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool ConditionalRemoveAt(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key, AlwaysMatch* pred);
};

// src: PC_PDB_2019 0x140739580
bool ScatterTable::ConditionalRemoveAt(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, AlwaysMatch* arFunctor) {
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* prev = 0;
            do {
                if (pentry->Key == *arKey) {
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    removed = true;
                    if (pfree == sentinel) {
                        if (prev) {
                            prev->pNext = sentinel;
                        }
                        pentry->~BSTScatterTableEntry();
                    } else {
                        pentry->~BSTScatterTableEntry();
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry), pfree, sizeof(BSTScatterTableEntry));
                        pfree->pNext = 0;
                    }
                    ++freeCount;
                } else {
                    prev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood

// @f4 0x1407396b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSTempEffectWeaponBlood {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}



// An object in the scene graph.  src: RTTI

// A blood effect of a weapon.  src: RTTI
class BSTempEffectWeaponBlood;

// A hash table: objects to blood effects.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        NiAVObject* Key;
        NiPointer<BSTempEffectWeaponBlood> Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSContainer::ForEachResult_  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BSTempEffectWeaponBlood(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_BSTempEffectWeaponBlood<BSContainer::ForEachResult(NiAVObject*, BSTempEffectWeaponBlood*)>(BSContainer::ForEachResult (&functor)(NiAVObject*, BSTempEffectWeaponBlood*))
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSTempEffectWeaponBlood

// @f4 0x140739750  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct NiPointer_BSTempEffectWeaponBlood
{
    NiRefObject* m_pObject;

    NiPointer_BSTempEffectWeaponBlood& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = m_pObject;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->m_uiRefCount);
            m_pObject = rhs;
            if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct BSTScatterTableEntry
{
    unsigned __int64 Key;
    NiRefObject* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad0;
    unsigned int uiSize;
    unsigned __int64 free;
    BSTScatterTableEntry* pTerminator;

    bool Get(BSTScatterTableEntry* entries, unsigned int hash, const unsigned __int64* key, NiPointer_BSTempEffectWeaponBlood& out);
};

bool BSTScatterTableKernel::Get(BSTScatterTableEntry* apTable, unsigned int auiHashValue, const unsigned __int64* aKey, NiPointer_BSTempEffectWeaponBlood& aValue)
{
    BSTScatterTableEntry* found = 0;
    if (apTable)
    {
        BSTScatterTableEntry* entry = &apTable[auiHashValue & (uiSize - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != pTerminator);
        }
    }
    bool result = found != 0;
    if (result)
        aValue = found->Value;
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood

// @f4 0x1407397f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSTempEffectWeaponBlood {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class BSTempEffectWeaponBlood
{
public:
	virtual ~BSTempEffectWeaponBlood();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_uiRefCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_uiRefCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct NiPointer_BSTempEffectWeaponBlood
{
	BSTempEffectWeaponBlood* m_pObject;

	~NiPointer_BSTempEffectWeaponBlood()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct BSTScatterTableEntry
{
	void* Key;                        // 00
	NiPointer_BSTempEffectWeaponBlood Value;       // 08
	BSTScatterTableEntry* pNext;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	BSTScatterTableEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_BSTempEffectWeaponBlood(void (*a_visit)(BSTScatterTableEntry*, NiPointer_BSTempEffectWeaponBlood*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_BSTempEffectWeaponBlood(void (*aFunctor)(BSTScatterTableEntry*, NiPointer_BSTempEffectWeaponBlood*), bool abFreeMemory)
{
	if (m_entries)
	{
		BSTScatterTableEntry* pentry = m_entries;
		for (uint32_t uisize = m_capacity; uisize; ++pentry)
		{
			--uisize;
			if (pentry->pNext)
			{
				aFunctor(pentry, &pentry->Value);
				BSTempEffectWeaponBlood* object = pentry->Value.m_pObject;
				pentry->pNext = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			BSTScatterTableEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTempEffectWeaponBlood

// @f4 0x1407398c0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_NiPointer_BSTempEffectWeaponBlood_NoOpPreviousValueFunctor {

struct NiPointer_BSTempEffectWeaponBlood {
    NiRefObj* m_pObject;

    __forceinline NiPointer_BSTempEffectWeaponBlood& operator=(const NiPointer_BSTempEffectWeaponBlood& other) {
        NiRefObj* old = m_pObject;
        NiRefObj* p = other.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPointer_BSTempEffectWeaponBlood(const NiPointer_BSTempEffectWeaponBlood& other) : m_pObject(other.m_pObject) {
        NiRefObj* p = other.m_pObject;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        m_pObject = p;
    }
};

struct BSTScatterTableEntry {
    uint64_t Key;
    NiPointer_BSTempEffectWeaponBlood Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint64_t& newKey, const NiPointer_BSTempEffectWeaponBlood& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTempEffectWeaponBlood(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint64_t* key, const NiPointer_BSTempEffectWeaponBlood* value);
};

// src: PC_PDB_2019 0x1407398c0
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const NiPointer_BSTempEffectWeaponBlood* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTempEffectWeaponBlood(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_NiPointer_BSTempEffectWeaponBlood_NoOpPreviousValueFunctor

// @f4 0x140739a90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_NiPointer_BSTempEffectWeaponBlood_BSTScatterTableKernel {
// Header of a scatter (open hash) table: only the slot array pointer is used here.
struct BSTScatterTableBase {
    uint8_t pad00[0x20];  // 00
    void* pTable;      // 20  slot array
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);  // hashes a 64-bit key
bool BSTScatterTableKernel_SetAt_NiAVObject_NiPointer_BSTempEffectWeaponBlood_NoOpPreviousValueFunctor(BSTScatterTableBase* table, void* entries, uint32_t hash, const uint64_t* key, void* arg1, void* arg2);  // tries to insert
void BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood(BSTScatterTableBase* table);  // grows the table

// The table's hash of a key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t result;
    BSCRC32_GenerateCRC_uint64(&result, key, 0);
    return result;
}

// src: reasoned name (real name unknown). Hashes the key, then inserts it, growing the table until the insert finds room.
void BSTScatterTableBase_SetAtImpl_NiAVObject_NiPointer_BSTempEffectWeaponBlood_BSTScatterTableKernel(BSTScatterTableBase* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    const uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_NiAVObject_NiPointer_BSTempEffectWeaponBlood_NoOpPreviousValueFunctor(table, table->pTable, hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_NiPointer_BSTempEffectWeaponBlood_BSTScatterTableKernel

// @f4 0x140739d00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTempEffectWeaponBlood {
// addr: 0x140364e60
// src: reasoned from PC_PDB_2019 0x140364e60 (BSTScatterTableBase destructor, BSGeometry to NiPointer of BSFadeNode)

// src: reasoned from PC_PDB_2019 0x140364e60
class BSTempEffectWeaponBlood
{
public:
    virtual ~BSTempEffectWeaponBlood();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct Entry
{
    void* key;
    BSTempEffectWeaponBlood* value;
    Entry* pNext;
};

// src: reasoned from PC_PDB_2019 0x140364e60
struct BSTScatterTableBase
{
    unsigned int m_unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    unsigned long long pTerminator;
    unsigned long long m_unk18;
    Entry* pTable;
};

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSTempEffectWeaponBlood(Entry* apEntry, BSTempEffectWeaponBlood** apValue);
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
void MemoryManager_Deallocate(char* apMgr, void* apMemory, bool abAligned);

// src: reasoned from PC_PDB_2019 0x140364e60
void BSTScatterTableBase_dtor_BSTempEffectWeaponBlood(BSTScatterTableBase* apThis)
{
    if (apThis->pTable)
    {
        Entry* pEntry = apThis->pTable;
        for (unsigned int i = apThis->uiSize; i; )
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BSTempEffectWeaponBlood(pEntry, &pEntry->value);
                BSTempEffectWeaponBlood* pObj = pEntry->value;
                pEntry->pNext = 0;
                if (pObj)
                {
                    long count = _InterlockedDecrement(&pObj->m_uiRefCount);
                    if (count == 0)
                        pObj->DeleteThis();
                }
            }
            ++pEntry;
        }
        pEntry = apThis->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pEntry, false);
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->pTable = 0;
        apThis->uiLastFree = 0;
    }
    else
    {
        apThis->uiSize = 0;
        apThis->uiFree = 0;
        apThis->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTempEffectWeaponBlood

// @f4 0x140739e70  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSTempEffectWeaponBlood_operator_assign(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->DeleteThis();
        }
    }
    return destination;
}

// @f4 0x140739eb0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTempEffectWeaponBlood_operator_assign_2(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x140739f50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTempEffectWeaponBlood {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BSTempEffectWeaponBlood(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTempEffectWeaponBlood

// @f4 0x140739fc0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTempEffectWeaponBlood_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectWeaponBlood_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTempEffectWeaponBlood_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x14073a030  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTempEffectWeaponBlood {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSTempEffectWeaponBlood(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTempEffectWeaponBlood

// @f4 0x14073a120  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTempEffectWeaponBlood {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTempEffectWeaponBlood(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTempEffectWeaponBlood

// @f4 0x14073a1b0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSTempEffectWeaponBlood {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSTempEffectWeaponBlood(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSTempEffectWeaponBlood

// @f4 0x14073a210  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood_2 {
struct BSTScatterTableEntry
{
    const void* Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    BSTScatterTableEntry* entries;
    BSTScatterTableEntry* chainEnd;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood_2(BSTScatterTableEntry* buckets, uint32_t hash, const void* const& key);
};

BSTScatterTableEntry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood_2(BSTScatterTableEntry* apTable, uint32_t aHashValue, const void* const& aKey)
{
    BSTScatterTableEntry* presult = 0;
    if (apTable)
    {
        const size_t index = static_cast<size_t>(capacity - 1) & aHashValue;
        BSTScatterTableEntry* pentry = apTable + index;
        if (pentry && pentry->pNext)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != chainEnd);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood_2

// @f4 0x14073a270  bscore/BSTScatterTable.h:1133
struct S {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    uint64_t pTable;
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(int* out, uint64_t a2, int a3);
void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood(S* a1, uint64_t a2, int a3, uint64_t* a4, uint64_t a5);
}

void BSTScatterTableBase_GetAtImpl_BSTempEffectWeaponBlood(S* self, uint64_t* aKey, uint64_t aValue)
{
    int local;
    BSCRC32_GenerateCRC_uint64(&local, *aKey, 0);
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_NiPointer_BSTempEffectWeaponBlood(self, self->pTable, local, aKey, aValue);
}

// @f4 0x14073a2d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTempEffectWeaponBlood {
// A slot in the probe array: the key marks the slot as occupied.
// src: reasoned name (hash-table probe array)
struct BSTScatterTableEntry {
    void* Key;
    void* Value;
    void* pNext;
};

// State kept next to the probe array: table length, how many free slots are
// left, and the index where the next probe starts.
// src: reasoned name (hash-table cursor)
struct BSTScatterTableKernel {
    uint32_t reserved;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
};

// Walks the probe array backwards until it finds a vacant slot, then returns
// that slot and consumes one from the remaining-free count.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTempEffectWeaponBlood(BSTScatterTableKernel* cursor, BSTScatterTableEntry* apTable) {
    BSTScatterTableEntry* found = nullptr;
    if (cursor->uiFree != 0) {
        uint32_t mask = cursor->uiSize - 1;
        while (found == nullptr) {
            cursor->uiLastFree = (cursor->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[cursor->uiLastFree];
            if (pentry->pNext == nullptr)
                found = pentry;
        }
        --cursor->uiFree;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTempEffectWeaponBlood

// @f4 0x14073a350  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiAVObject_Hash_BSTempEffectWeaponBlood {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_NiAVObject_Hash_BSTempEffectWeaponBlood(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiAVObject_Hash_BSTempEffectWeaponBlood

// @f4 0x14073a3e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTempEffectWeaponBlood {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTempEffectWeaponBlood()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTempEffectWeaponBlood

// @f4 0x14073a3f0  bscore/BSTScatterTable.h:1615
// Returns the object pointer it is given.
void* BSTScatterTableDefaultKVStorage_QKey_NiAVObject(void* object) {
    return object;
}

// @f4 0x14073a400  bscore/BSTScatterTable.h:77
// Returns its argument unchanged.
void* BSTScatterTableEntry_QKey_BSTempEffectWeaponBlood(void* object)
{
    return object;
}

// @f4 0x14073a410  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTempEffectWeaponBlood {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSTempEffectWeaponBlood[];

void* BSTScatterTableKernel_QTerminatorAddr_BSTempEffectWeaponBlood()
{
    return BSTScatterTableKernel_deadbeef_BSTempEffectWeaponBlood;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSTempEffectWeaponBlood

// @f4 0x14073a420  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiAVObject {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_NiAVObject(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_NiAVObject

// @f4 0x14073a430  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSTempEffectWeaponBlood {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BSTempEffectWeaponBlood(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSTempEffectWeaponBlood

// @f4 0x14073a440  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiAVObject(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiAVObject(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood

// @f4 0x14073a570  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSTempEffectWeaponBlood {
struct Entry;
struct Table
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t scanHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};
struct Registry
{
    void* dispatch;
    Table table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(Table* table, Entry* entries, uint32_t hash, const uint64_t* key, bool* removedValue);

bool BSTHashMapBase_Remove_BSTempEffectWeaponBlood(Registry* registry, const uint64_t* aKey)
{
    uint32_t hash;
    Table* table = &registry->table;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool removedValue;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(table, table->entries, hash, aKey, &removedValue);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTempEffectWeaponBlood

// @f4 0x14073a5c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTempEffectWeaponBlood {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTempEffectWeaponBlood(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTempEffectWeaponBlood

// @f4 0x14073a5e0  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSTempEffectWeaponBlood(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(a_map, a_map->entries, hash, a_key, &result);
}

// @f4 0x14073a640  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiAVObject {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t Value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiAVObject(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BSTempEffectWeaponBlood(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiAVObject(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BSTempEffectWeaponBlood(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key, 0);
            Entry* pcoll = &entries[existingHash & (capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(Entry), apEntry, sizeof(Entry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead) {
                    pcoll = pcoll->pNext;
                }
                memcpy_s(pentry, sizeof(Entry), phead, sizeof(Entry));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
                phead->pNext = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiAVObject

// @f4 0x14073a790  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiAVObject {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_NiPointer_BSTempEffectWeaponBlood_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiAVObject(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_NiPointer_BSTempEffectWeaponBlood_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSTempEffectWeaponBlood(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiAVObject

// @f4 0x142a642c0  shared/tempeffects/BSTempEffectWeaponBlood.cpp:30
namespace ns_init_BSTempEffectWeaponBlood_EffectMap {
void atexit_BSTempEffectWeaponBlood_EffectMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSTempEffectWeaponBlood_EffectMap()
{
    atexit_atonexit(atexit_BSTempEffectWeaponBlood_EffectMap);
}
}   // namespace ns_init_BSTempEffectWeaponBlood_EffectMap

// @f4 0x142bbd5e0
namespace ns_atexit_BSTempEffectWeaponBlood_EffectMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSTempEffectWeaponBlood::EffectMap'

extern char BSTempEffectWeaponBlood_EffectMap_at_8;
void BSTScatterTableBase_dtor_BSTempEffectWeaponBlood(void *object);

void atexit_BSTempEffectWeaponBlood_EffectMap() { BSTScatterTableBase_dtor_BSTempEffectWeaponBlood(&BSTempEffectWeaponBlood_EffectMap_at_8); }
}   // namespace ns_atexit_BSTempEffectWeaponBlood_EffectMap
