// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSPointerHandle.h"

// @f4 0x1409cf3f0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_PowerArmor_QueueFurnitureVisualsSync {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1409cf3f0 (the function and the parameters)
// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method, template and parameter names, the captured
// variables' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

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

// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x140014400
inline unsigned int BSMAX(unsigned int iA, unsigned int iB)
{
    return iA > iB ? iA : iB;
}

// src: PDB 1.10.155 (the reference-counted base: its member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PC_PDB_2019 0x141b10930, 0x141b10bf0 (the two members); src: PDB 1.10.155 (its members): a private stand-in
// because the shared header declares the fields only
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (the read-lock policy: its two static members)
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, the constructor the array uses, the destructor,
// the comparison, the dereference and the increment)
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

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the const begin and end, the member
// template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (class template BSTSmartPointer: the member, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class TESObjectREFR;
class ExtraDataList;
struct QueueData;

// src: PDB 1.10.155 (class, the virtual slots and the members; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData&) const;
    virtual bool CompareForUI(const BSExtraData*) const;

    BSExtraData* pNext;        // 8
    unsigned short usFlags;    // 10
    unsigned char cEtype;      // 12
};

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (members, GetScratchItem and SetBaseObject; the nested class Stack: its virtual slot, the base, the
// members and SetCount; the sizes, 0x10 and 0x28); the bodies of SetBaseObject and SetCount as the game's own copies
// 0x14012cb70 and 0x14012cbb0 have them
class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        void SetCount(unsigned int auiCount) { uiCount = auiCount; }

        BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;  // 10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;                // 18
        unsigned int uiCount;                                                                    // 20
        unsigned short usFlags;                                                                  // 24
    };

    // src: PC_PDB_2019 0x1401a5f80
    static BGSInventoryItem& GetScratchItem();

    void SetBaseObject(TESBoundObject* apObject, unsigned int auiCount)
    {
        pObject = apObject;
        if (spStackData.GetPtr())
            spStackData->SetCount(auiCount);
    }

    TESBoundObject* pObject;                                                                 // 0
    BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> spStackData;  // 8
};

// src: PDB 1.10.155 (class, the members, QEmpty and the member template ForEach; the base at 0x00 is a gap); the body of
// QEmpty as the game's own copy 0x14042d060 has it
class BGSInventoryList
{
public:
    bool QEmpty() const { return DataA.size == 0; }

    template <class TFunctor>
    void ForEach(const TFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;                // 58
    float fCachedWeight;                                                    // 70
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;  // 74
    mutable BSReadWriteLock RWLock;                                         // 78
};

class ContainerItemExtra;

// src: PDB 1.10.155 (class ContainerObject: the members)
class ContainerObject
{
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// src: PDB 1.10.155 (class TESContainer: the member template ForEachContainerObject)
class TESContainer
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);
};

// src: PDB 1.10.155 (member, HasContainer and the member template ForEachInventoryItem; the size, 0x110)
class TESObjectREFR
{
public:
    // TESObjectREFR::HasContainer (src: PDB 1.10.155): the shared map has no name at this address.
    TESContainer* TESObjectREFR_HasContainer() const;

    template <class TFunctor>
    void ForEachInventoryItem(const TFunctor& arFunctor, bool abSkipIfOriginalContainer) const
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (!abSkipIfOriginalContainer)
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer();
            if (pContainer)
            {
                BGSInventoryItem& ritem = BGSInventoryItem::GetScratchItem();
                pContainer->ForEachContainerObject(
                    [&ritem, &arFunctor](ContainerObject* apContObj) -> BSContainer::ForEachResult
                    {
                        // Q14: the lambda's answer, kept for the bytes (the PDB lists no such local)
                        BSContainer::ForEachResult eResult = BSContainer::Continue;
                        if (apContObj)
                        {
                            ritem.SetBaseObject(apContObj->pObj, BSMAX(1u, static_cast<unsigned int>(apContObj->i_count)));
                            eResult = arFunctor(ritem);
                        }
                        return eResult;
                    });
            }
        }
    }

    uint8_t unknown000[0xf8];
    BGSInventoryList* pInventoryList;  // f8
    uint8_t unknown100[0x10];
};

// src: PDB 1.10.155 (class, the members; the size, 0x18)
class BaseExtraList
{
public:
    // src: PC_PDB_2019 0x140080680
    BSExtraData* GetExtraData(unsigned char acType) const;

    BSExtraData* pHead;      // 0
    BSExtraData** ppTail;    // 8
    unsigned char* pFlags;   // 10
};

// src: PDB 1.10.155 (class, the base, the members and the method; the size, 0x28); the body of the method as the game's
// own copy 0x1400436a0 has it
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(ExtraRWLock);
        return ExtraData.GetExtraData(acType);
    }

    BaseExtraList ExtraData;              // 8
    mutable BSReadWriteLock ExtraRWLock;  // 20
};

// src: PDB 1.10.155 (class, the base and the method; the shared map carries two names at the Queue address and the
// PDB's name is this one; the size, 0x28)
class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int Queue(const QueueData& arData) const;

    uint8_t unknown018[0x10];
};

namespace TESModelDB
{
    // src: PDB 1.10.155 (class; the size, 0xd0)
    class TESQueuedHandles
    {
    public:
        uint8_t unknown000[0xd0];
    };
}

namespace BSModelDB
{
    // src: PDB 1.10.155 (struct DBTraits and its nested struct ArgsType)
    struct DBTraits
    {
        struct ArgsType;
    };
}

// src: PDB 1.10.155 (class, the base; the size, 0xd8)
class QueuedModel : public TESModelDB::TESQueuedHandles
{
public:
    unsigned int uiBaseModelIndex;  // d0
};

// src: PDB 1.10.155 (class, the base; the size, 0x328)
class QueuedReference : public QueuedModel
{
public:
    uint8_t unknown0d8[0x250];
};

namespace BGSMod
{
    namespace Attachment
    {
        // src: PDB 1.10.155 (class, the method)
        class Mod
        {
        public:
            // src: PC_PDB_2019 0x1402f2cd0
            unsigned int Queue(TESModelDB::TESQueuedHandles& arQueue, BSModelDB::DBTraits::ArgsType& arArgs,
                               bool aForPlayer) const;
        };
    }
}

// src: PDB 1.10.155 (struct, the members; the size, 0x20)
struct QueueData
{
    TESObjectREFR* pRef;                   // 0
    QueuedReference* pQueue;               // 8
    BSModelDB::DBTraits::ArgsType* pArgs;  // 10
    unsigned int uiIndex;                  // 18
};

namespace
{
    // The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
    // because the checker binds only placeholders.
    // (The lambda is GetModConstructedByObject's, defined below; the game inlines that function here.)
    // src: PDB 1.10.155 (the lambda of `anonymous namespace'::GetModConstructedByObject: its constructor, its captures in
    // their order and its call operator)
    class lambda_0676c622f58f1ca55dadecf387547c7f
    {
    public:
        lambda_0676c622f58f1ca55dadecf387547c7f(TESBoundObject& _ArObject, BGSMod::Attachment::Mod*& _PreturnMod)
            : arObject(_ArObject), preturnMod(_PreturnMod)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apForm) const;

        TESBoundObject& arObject;
        BGSMod::Attachment::Mod*& preturnMod;
    };
}

// src: PDB 1.10.155 (class, the member template ForEachFormOfType)
class TESDataHandler
{
public:
    // The member template, declared only (its one instance here is called under its placeholder below).
    template <class TFunctor>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const TFunctor& arFunc);

    // TESDataHandler::ForEachFormOfType for the lambda of GetModConstructedByObject (src: PDB 1.10.155): the shared map
    // has no name at this address.
    void ForEachFormOfType(ENUM_FORM_ID aeType, const lambda_0676c622f58f1ca55dadecf387547c7f& arFunc);
};

// The singleton's instance pointer, read at its use through its placeholder because the checker binds only
// placeholders: the zero-initialised function-local static pinstanceS of the singleton base (src: PDB 1.10.155).
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

namespace
{
    // src: PDB 1.10.155 (the function of this unit's anonymous namespace, its parameter and its local); defined here as
    // the original unit defines it, beside this function, and the compiler inlines it here, as in the game
    BGSMod::Attachment::Mod* GetModConstructedByObject(TESBoundObject& arObject)
    {
        BGSMod::Attachment::Mod* preturnMod = 0;
        BSTSingletonSDMBase_pinstanceS_17->ForEachFormOfType(static_cast<ENUM_FORM_ID>(0x8f),   // COBJ_ID
                                     lambda_0676c622f58f1ca55dadecf387547c7f(arObject, preturnMod));
        return preturnMod;
    }
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cb2f0
    bool IsPowerArmorBattery(const TESBoundObject* apItemData);

    // src: PC_PDB_2019 0x1409cf3f0
    void QueueFurnitureVisualsSync(TESObjectREFR& arFurniture, QueueData& arQueueData)
    {
        if (arFurniture.pInventoryList && !arFurniture.pInventoryList->QEmpty())
        {
            arFurniture.ForEachInventoryItem(
                [&arQueueData](const BGSInventoryItem& arItem) -> BSContainer::ForEachResult
                {
                    // Q14: the item's object, read once, kept for the bytes (the PDB lists no such local)
                    TESBoundObject* pObject = arItem.pObject;
                    if (pObject)
                    {
                        if (pObject->cFormType == 0x1d)   // ARMO_ID
                        {
                            BSExtraData* pExtraData = arItem.spStackData->spExtra->GetExtraData(0x35);   // EXTRA_OBJECTINSTANCE
                            if (pExtraData)
                                static_cast<BGSObjectInstanceExtra*>(pExtraData)->Queue(arQueueData);
                        }
                        else if (IsPowerArmorBattery(pObject))
                        {
                            BGSMod::Attachment::Mod* pMod = GetModConstructedByObject(*pObject);
                            if (pMod)
                                pMod->Queue(*arQueueData.pQueue, *arQueueData.pArgs, false);
                        }
                    }
                    return BSContainer::Continue;
                },
                true);
        }
    }
}
}   // namespace ns_PowerArmor_QueueFurnitureVisualsSync
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1409d05d0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_lambda_df568f18_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1409d05d0 (the target)
// src: PDB 1.10.155 (namespace, class, struct, union, enumeration, member, method and parameter names, the captured
// locals' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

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

class EnchantmentItem;
class BGSMaterialSwap;
class BGSKeywordForm;
class BGSBlockBashData;
class TESForm;

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, the constructor the array uses, the destructor,
// the comparison, the dereference and the increment)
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

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the const begin and end)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (struct template BSTTuple: the pair's two members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union SharedVal: the value as an integer or a float)
    union SharedVal
    {
        unsigned int i;
        float f;
    };

    // src: PDB 1.10.155 (the free function template)
    template <class TFunctor>
    void ForEachPair(const TFunctor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
}

// src: PDB 1.10.155 (class TBO_InstanceData: the virtual destructor; its base BSIntrusiveRefCounted at 0x08 is a gap)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class TESObjectARMO, the class of its nested struct; struct TESObjectARMO::InstanceData: the base,
// the members up to the damage types and the member template ForEachDamageType; the size, 0x58)
class TESObjectARMO
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        template <class TFunctor>
        void ForEachDamageType(const TFunctor& arFunc) const;

        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;   // 10
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;  // 18
        BGSBlockBashData* pBlockBashData;                                   // 20
        BGSKeywordForm* pKeywords;                                          // 28
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;  // 30
        uint8_t unknown038[0x20];
    };
};

namespace
{
    // The lambda of this function, written out as the closure the compiler generates (its constructor, its captures and
    // its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda inside the call operator of GetArmorDamageResistance's lambda: its constructor, its
    // captures in their order, its call operator and their parameters)
    class lambda_f1e13723063e08eff8ec9aa4633260da
    {
    public:
        lambda_f1e13723063e08eff8ec9aa4633260da(TESForm*& _ApwResistedTypeForm, float& _FtotalDamageResistance,
                                                bool& _BfoundMatchingResistance)
            : apwResistedTypeForm(_ApwResistedTypeForm),
              ftotalDamageResistance(_FtotalDamageResistance),
              bfoundMatchingResistance(_BfoundMatchingResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwArmorResistTypeForm, unsigned int auiArmorResistValue) const
        {
            if (apwResistedTypeForm == apwArmorResistTypeForm)
            {
                ftotalDamageResistance += static_cast<float>(auiArmorResistValue);
                bfoundMatchingResistance = true;
            }
            return bfoundMatchingResistance ? BSContainer::Stop : BSContainer::Continue;
        }

        TESForm*& apwResistedTypeForm;
        float& ftotalDamageResistance;
        bool& bfoundMatchingResistance;
    };

    // The lambda of GetArmorDamageResistance, written out as the closure the compiler generates (its constructor, its
    // captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda of `anonymous namespace'::GetArmorDamageResistance: its constructor, its captures in
    // their order and its call operator)
    class lambda_df568f18541b45a21491b5a12813e931
    {
    public:
        lambda_df568f18541b45a21491b5a12813e931(const TESObjectARMO::InstanceData& _ArArmorInstance,
                                                float& _FtotalDamageResistance)
            : arArmorInstance(_ArArmorInstance), ftotalDamageResistance(_FtotalDamageResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwResistedTypeForm, float) const;

        const TESObjectARMO::InstanceData& arArmorInstance;
        float& ftotalDamageResistance;
    };
}

// src: PDB 1.10.155 (BGSTypedFormValuePair::ForEachPair, the instance for the inner lambda; the game inlines it here)
template <>
inline void BGSTypedFormValuePair::ForEachPair<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc,
    const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (const BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.i) == BSContainer::Stop)
                break;
        }
    }
}

// src: PDB 1.10.155 (TESObjectARMO::InstanceData::ForEachDamageType, the instance for the inner lambda; the game inlines
// it here)
template <>
inline void TESObjectARMO::InstanceData::ForEachDamageType<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc) const
{
    BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA);
}

// src: PDB 1.10.155 0x1409d05d0 (the lambda's call operator)
BSContainer::ForEachResult lambda_df568f18541b45a21491b5a12813e931::operator()(TESForm* apwResistedTypeForm, float) const
{
    bool bfoundMatchingResistance = false;
    arArmorInstance.ForEachDamageType(
        lambda_f1e13723063e08eff8ec9aa4633260da(apwResistedTypeForm, ftotalDamageResistance, bfoundMatchingResistance));
    return BSContainer::Continue;
}
}   // namespace ns_lambda_df568f18_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1409db4a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_df568f18 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x1409db4a0 (the target)
// src: PDB 1.10.155 (namespace, class, struct, union, enumeration, member, method and parameter names, the captured
// locals' names, the layouts of the stand-in types; untouched ranges are gaps named by their offset)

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

class EnchantmentItem;
class BGSMaterialSwap;
class BGSKeywordForm;
class BGSBlockBashData;
class TESForm;

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, the constructor the array uses, the destructor,
// the comparison, the dereference and the increment)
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

// src: PDB 1.10.155 (class template BSTArrayIterator: the base, the constructor the array uses, the destructor, the
// dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin and end, const and not)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (struct template BSTTuple: the pair's two members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union SharedVal: the value as an integer or a float)
    union SharedVal
    {
        unsigned int i;
        float f;
    };

    // src: PDB 1.10.155 (the free function templates)
    template <class TFunctor>
    void ForEachPair(const TFunctor& arFunc, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);

    template <class TFunctor>
    void ForEachPairFloat(const TFunctor& arFunc, BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs);
}

// src: PDB 1.10.155 (class TBO_InstanceData: the virtual destructor; its base BSIntrusiveRefCounted at 0x08 is a gap)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (class TESObjectARMO, the class of its nested struct; struct TESObjectARMO::InstanceData: the base,
// the members up to the damage types and the member template ForEachDamageType; the size, 0x58)
class TESObjectARMO
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        template <class TFunctor>
        void ForEachDamageType(const TFunctor& arFunc) const;

        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* pEnchantments;   // 10
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* pMaterialSwapA;  // 18
        BGSBlockBashData* pBlockBashData;                                   // 20
        BGSKeywordForm* pKeywords;                                          // 28
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;  // 30
        uint8_t unknown038[0x20];
    };
};

namespace
{
    // The lambda inside this function's functor, written out as the closure the compiler generates (its constructor, its
    // captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda inside the call operator of GetArmorDamageResistance's lambda: its constructor, its
    // captures in their order, its call operator and their parameters)
    class lambda_f1e13723063e08eff8ec9aa4633260da
    {
    public:
        lambda_f1e13723063e08eff8ec9aa4633260da(TESForm*& _ApwResistedTypeForm, float& _FtotalDamageResistance,
                                                bool& _BfoundMatchingResistance)
            : apwResistedTypeForm(_ApwResistedTypeForm),
              ftotalDamageResistance(_FtotalDamageResistance),
              bfoundMatchingResistance(_BfoundMatchingResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwArmorResistTypeForm, unsigned int auiArmorResistValue) const
        {
            if (apwResistedTypeForm == apwArmorResistTypeForm)
            {
                ftotalDamageResistance += static_cast<float>(auiArmorResistValue);
                bfoundMatchingResistance = true;
            }
            return bfoundMatchingResistance ? BSContainer::Stop : BSContainer::Continue;
        }

        TESForm*& apwResistedTypeForm;
        float& ftotalDamageResistance;
        bool& bfoundMatchingResistance;
    };

    // The lambda of GetArmorDamageResistance (this function's functor), written out as the closure the compiler
    // generates (its constructor, its captures and its call operator), because the checker binds only placeholders.
    // src: PDB 1.10.155 (the lambda of `anonymous namespace'::GetArmorDamageResistance: its constructor, its captures in
    // their order and its call operator)
    class lambda_df568f18541b45a21491b5a12813e931
    {
    public:
        lambda_df568f18541b45a21491b5a12813e931(const TESObjectARMO::InstanceData& _ArArmorInstance,
                                                float& _FtotalDamageResistance)
            : arArmorInstance(_ArArmorInstance), ftotalDamageResistance(_FtotalDamageResistance)
        {
        }

        BSContainer::ForEachResult operator()(TESForm* apwResistedTypeForm, float) const;

        const TESObjectARMO::InstanceData& arArmorInstance;
        float& ftotalDamageResistance;
    };
}

// src: PDB 1.10.155 (BGSTypedFormValuePair::ForEachPair, the instance for the inner lambda; the game inlines it here)
template <>
inline void BGSTypedFormValuePair::ForEachPair<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc,
    const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (const BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.i) == BSContainer::Stop)
                break;
        }
    }
}

// src: PDB 1.10.155 (TESObjectARMO::InstanceData::ForEachDamageType, the instance for the inner lambda; the game inlines
// it here)
template <>
inline void TESObjectARMO::InstanceData::ForEachDamageType<lambda_f1e13723063e08eff8ec9aa4633260da>(
    const lambda_f1e13723063e08eff8ec9aa4633260da& arFunc) const
{
    BGSTypedFormValuePair::ForEachPair(arFunc, pDamageTypesA);
}

// src: PDB 1.10.155 0x1409d05d0 (the lambda's call operator; the game inlines it here)
inline BSContainer::ForEachResult lambda_df568f18541b45a21491b5a12813e931::operator()(TESForm* apwResistedTypeForm,
                                                                                      float) const
{
    bool bfoundMatchingResistance = false;
    arArmorInstance.ForEachDamageType(
        lambda_f1e13723063e08eff8ec9aa4633260da(apwResistedTypeForm, ftotalDamageResistance, bfoundMatchingResistance));
    return BSContainer::Continue;
}

// The instance of the namespace's free function template for GetArmorDamageResistance's lambda, written as its explicit
// specialization (the primary template is declared only; an explicit instantiation does not bind).
// src: PDB 1.10.155 0x1409db4a0 (BGSTypedFormValuePair::ForEachPairFloat, the instance for that lambda)
template <>
void BGSTypedFormValuePair::ForEachPairFloat<lambda_df568f18541b45a21491b5a12813e931>(
    const lambda_df568f18541b45a21491b5a12813e931& arFunc,
    BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs)
{
    if (apPairs)
    {
        for (BSTTuple<TESForm*, SharedVal>& pair : *apPairs)
        {
            if (arFunc(pair.First, pair.Second.f) == BSContainer::Stop)
                break;
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPairFloat_lambda_df568f18
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
