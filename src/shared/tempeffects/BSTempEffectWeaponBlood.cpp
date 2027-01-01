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
#include "shared/HashMap.h"
#include "shared/OwnedRef.h"
#include "shared/ScatterEntry.h"
#include "NiAVObject.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/NiRefObj.h"
#include "types/BSTempEffect.h"
#include "shared/ProcessLists.h"
#include "enums/BSContainer.h"
#include "enums/TEMP_EFFECT_TYPE.h"
#include "types/BSTempEffectWeaponBlood.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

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
struct BSTScatterTableDefaultKVStorage {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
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
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*, unsigned int, NiAVObject* const&, BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::AlwaysMatchFunctor&);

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
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::GetAt(const BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*, unsigned int, NiAVObject* const&, NiPointer<BSTempEffectWeaponBlood>&) const;

// @f4 0x1407397f0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableBase::KillTable(void (&)(NiAVObject* const&, const NiPointer<BSTempEffectWeaponBlood>&), bool);

// @f4 0x1407398c0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::SetAt(BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*, unsigned int, NiAVObject* const&, const NiPointer<BSTempEffectWeaponBlood>&, BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140739a90  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableBase::SetAtImpl(NiAVObject* const&, const NiPointer<BSTempEffectWeaponBlood>&, BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140739d00  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableBase::~BSTScatterTableBase();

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
struct BSTempEffectWeaponBlood {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    BSTempEffectWeaponBlood* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSTempEffectWeaponBlood_operator_assign_2(RefCell42a* self, BSTempEffectWeaponBlood* apObject)
{
    BSTempEffectWeaponBlood* ptmp = self->m_pObject;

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
class BSTempEffectWeaponBlood;
template BSTScatterTableEntry<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14073a120  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14073a1b0  bscore/bsthashmap.h:211
template bool BSTHashMap<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::MapBase::GetAt(NiAVObject* const&, NiPointer<BSTempEffectWeaponBlood>&) const;

// @f4 0x14073a210  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry* BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::GetAt(const BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*, unsigned int, NiAVObject* const&) const;

// @f4 0x14073a270  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableBase::GetAtImpl(NiAVObject* const&, NiPointer<BSTempEffectWeaponBlood>&) const;

// @f4 0x14073a2d0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry* BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::GetNewEntry(BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*);

// @f4 0x14073a350  bscore/BSTScatterTable.h:1634
template unsigned int BSTScatterTableDefaultHashPolicy<NiAVObject*>::Hash(NiAVObject* const&) const;

// @f4 0x14073a3e0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::NoOpFunctor(NiAVObject* const&, const NiPointer<BSTempEffectWeaponBlood>&);

// @f4 0x14073a3f0  bscore/BSTScatterTable.h:1615
template NiAVObject* const& BSTScatterTableDefaultKVStorage<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::QKey() const;

// @f4 0x14073a400  bscore/BSTScatterTable.h:77
template NiAVObject* const& BSTScatterTableEntry<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14073a410  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry* BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::QTerminatorAddr();

// @f4 0x14073a420  bscore/BSTScatterTable.h:1616
template const NiPointer<BSTempEffectWeaponBlood>& BSTScatterTableDefaultKVStorage<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::QValue() const;

// @f4 0x14073a430  bscore/BSTScatterTable.h:78
template const NiPointer<BSTempEffectWeaponBlood>& BSTScatterTableEntry<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14073a440  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableBase::Rehash();

// @f4 0x14073a570  bscore/bsthashmap.h:238
template bool BSTHashMap<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::MapBase::Remove(NiAVObject* const&);

// @f4 0x14073a5c0  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::Remove(BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*, unsigned int, NiAVObject* const&);

// @f4 0x14073a5e0  bscore/BSTScatterTable.h:1159
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTempEffectWeaponBlood(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableBase::RemoveImpl(NiAVObject* const&);

// @f4 0x14073a640  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableKernel::SetAt(BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*, unsigned int, BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableEntry*);

// @f4 0x14073a790  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<NiAVObject*, NiPointer<BSTempEffectWeaponBlood>>::TableBase::SetAtImpl(NiAVObject* const&, const NiPointer<BSTempEffectWeaponBlood>&);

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
