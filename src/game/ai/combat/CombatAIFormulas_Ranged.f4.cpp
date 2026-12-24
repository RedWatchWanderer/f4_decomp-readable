// Functions of game/ai/combat/CombatAIFormulas_Ranged in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"

// @f4 0x141240f90
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0ace15a6 {
class Actor;           // src: PDB 1.10.155
// src: PC_PDB_2019 (TESObjectWEAP : TESBoundObject : TESObject : TESForm; only the form type is read here)
class TESObject : public TESForm {};
class TESBoundObject : public TESObject {};
class TESObjectWEAP : public TESBoundObject {};

class BGSEquipIndex { // src: PDB 1.10.155
public:
    uint32_t index;
};

template <class T>
class BGSObjectInstanceT { // src: PDB 1.10.155
public:
    T* object;          // +0x00
    void* instanceData; // +0x08 BSTSmartPointer<TBO_InstanceData>, not used here
};

class EquippedItem { // src: PDB 1.10.155
public:
    BGSObjectInstanceT<TESObjectWEAP> item; // +0x00
    void* pEquipSlot;                       // +0x10
    BGSEquipIndex equipIndex;               // +0x18
    void* spData;                           // +0x20
};

namespace BSContainer { // src: PDB 1.10.155
    enum ForEachResult {
        kContinue = 1,
        kStop = 0
    };
}

class CombatAIFormulas { // src: PC_PDB_2019 (CalcTimeUntilReload is the map name of 0x1412406a0)
public:
    static float CalcTimeUntilReload(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex equipIndex);
};

struct ForEachEquippedWeaponLambda { // src: reasoned name (the weapon callback the filter forwards to)
    struct Inner { // src: reasoned name (the minimum reload time callback)
        Actor** apActor;  // +0x00
        float* minTime;   // +0x08

        BSContainer::ForEachResult operator()(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aIndex) const
        {
            float fTime = CombatAIFormulas::CalcTimeUntilReload(*apActor, arWeapon, aIndex);
            float fMin = *minTime;
            if (fMin >= fTime)
                fMin = fTime;
            *minTime = fMin;
            return BSContainer::kContinue;
        }
    };
    Inner* arFunctor; // +0x00

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        return (*arFunctor)(arItem.item, arItem.equipIndex);
    }
};

// src: PC_PDB_2019 (<lambda_0ace15a66bf5689397887321cb2b1a74>: the equipped-item filter by form type)
struct lambda_0ace15a66bf5689397887321cb2b1a74 {
    uint8_t* aeFormType;                          // +0x00
    const ForEachEquippedWeaponLambda* arFunctor; // +0x08

    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        if (arItem.item.object->cFormType == *aeFormType)
            return (*arFunctor)(arItem);
        return BSContainer::kContinue;
    }
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase { // src: PDB 1.10.155
public:
    typedef BSTArrayIterator<const T> const_iterator;
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 0x141240f90
template BSContainer::ForEachResult BSTArray<EquippedItem, BSTArrayHeapAllocator>::ForEach<lambda_0ace15a66bf5689397887321cb2b1a74>(
    const lambda_0ace15a66bf5689397887321cb2b1a74& functor) const;
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_0ace15a6

// @f4 0x141241030
namespace ns_AIProcess_ForEachEquippedItem_lambda_4a42bf54 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Actor;
class TESObjectWEAP;

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

class BGSObjectInstance {
public:
    TESForm* pObject;
    void* pInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

class CombatAIFormulas {
public:
    static float CalcTimeUntilReload(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

class EquippedItem {
public:
    BGSObjectInstance kItem;
    uint8_t auiData10[0x8];
    BGSEquipIndex kEquipIndex;  // +0x18
    void* pData;  // +0x20
};

struct Unknown_Outer {
    Actor** ppActor;
    float* pfMinTime;
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        const Unknown_Outer& rOuter = *pOuter;
        float fTime = CombatAIFormulas::CalcTimeUntilReload(*rOuter.ppActor, static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(arItem.kItem), arItem.kEquipIndex);
        float& rfMin = *rOuter.pfMinTime;
        rfMin = !(rfMin >= fTime) ? rfMin : fTime;
        return BSContainer::kContinue;
    }

    const Unknown_Outer* pOuter;
};

class AIProcess {
public:
    BSSpinLock* GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x141241030
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = GetEquippedItemArray();
    if (pArray) {
        for (EquippedItem& rItem : *pArray) {
            if (rItem.kItem.pObject->ucFormType == aeFormType) {
                if (arFunctor(rItem) != BSContainer::kContinue)
                    break;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_4a42bf54
