// Functions of game/ai/PowerArmor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiAVObject.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"

// @f4 0x1409cb1f0
namespace ns_PowerArmor_OccupiedFurnitureIsPowerArmor {
// src: PC_PDB_2019 0x1409cb1f0
extern unsigned BSUntypedPointerHandle_21_5_hNull;
struct Handle {
    unsigned id;
    Handle() : id(BSUntypedPointerHandle_21_5_hNull) {}
    Handle(const Handle& other) : id(other.id) {}
};
struct Process { Handle AIProcess_GetOccupiedFurniture(); };
class Actor { public: char actorState[0x300]; Process* process; };
struct Form { virtual ~Form(); char formState[24]; };
struct RefBase {
    virtual ~RefBase(); virtual void DeleteThis();
    volatile long count;
    void Release() { if ((_InterlockedDecrement(&count)&1023)==0) DeleteThis(); }
};
struct KeywordInterface { virtual ~KeywordInterface(); virtual bool HasKeyword(void*, unsigned); };
struct Furniture : Form, RefBase { char referenceState[32]; KeywordInterface keywords; };
struct FurniturePtr {
    Furniture* value;
    ~FurniturePtr() { if (value) value->Release(); }
};
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Handle*,Furniture**);
void* PowerArmor_GetFurnitureKeyword();
namespace PowerArmor {
bool OccupiedFurnitureIsPowerArmor(Actor& actor) {
    Handle current(actor.process ? Handle(actor.process->AIProcess_GetOccupiedFurniture()) : Handle());
    Furniture* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&current,&raw);
    FurniturePtr furniture = {raw};
    if (furniture.value) {
        void* keyword = PowerArmor_GetFurnitureKeyword();
        if (furniture.value->keywords.HasKeyword(keyword,0)) return true;
    }
    return false;
}
}
}   // namespace ns_PowerArmor_OccupiedFurnitureIsPowerArmor

// @f4 0x1409cbc40
namespace ns_PowerArmor_FireFusionCore {
class ActorValueInfo;
class AlchemyItem;
class BGSEquipSlot;
class TESAmmo;

class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() const { return _InterlockedDecrement(&lRefCount); }

    mutable volatile long lRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData = 0)
        : BGSObjectInstance(apObject, apInstanceData)
    {}
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

class ActorValueOwner
{
public:
    enum Modifier
    {
        kDamage = 2
    };

    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arValue) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arValue) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arValue) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arValue, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arValue, float afAmount);
    virtual void ModActorValue(Modifier aeModifier, const ActorValueInfo& arValue, float afAmount);
};

class TESObjectREFR : public TESForm
{
public:
    char pad020[0x58 - sizeof(TESForm)];
    ActorValueOwner ValueOwner;
};

class TESObjectWEAP : public TESForm
{
public:
    static void Fire(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, TESObjectREFR* apShooter,
                     BGSEquipIndex aEquipIndex, TESAmmo* apAmmo, AlchemyItem* apPoison);

    char pad020[0x200 - sizeof(TESForm)];
    TESAmmo* pAmmo;
};

class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
};

class ActorEquipManager
{
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiEquipIndex,
                     unsigned int auiCount, const BGSEquipSlot* apSlot, bool abQueue, bool abForce,
                     bool abPlaySounds, bool abApplyNow, bool abLocked);
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiCount,
                       const BGSEquipSlot* apSlot, unsigned int auiEquipIndex, bool abQueue, bool abForce,
                       bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apReplacementSlot);
};

class ActorValue
{
public:
    char pad000[0x190];
    ActorValueInfo* pPowerArmorBattery;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;

namespace FusionCoreEjected
{
    void NotifyOfFusionCoreEjected();
}

namespace PowerArmor
{
    TESObjectWEAP* GetFusionCoreLaunchWeapon();
}

// src: PC_PDB_2019 0x1409cbc40
namespace PowerArmor
{
    void FireFusionCore(Actor& arWearer)
    {
        TESObjectWEAP* pWeapon = GetFusionCoreLaunchWeapon();
        if (!pWeapon)
            return;

        TESAmmo* pAmmo = pWeapon->pAmmo;
        BSTSingletonSDMBase_pinstanceS_71->EquipObject(&arWearer, BGSObjectInstanceT<TESObjectWEAP>(pWeapon),
                                  0, 1, 0, false, false, false, false, false);
        TESObjectWEAP::Fire(BGSObjectInstanceT<TESObjectWEAP>(pWeapon), &arWearer,
                            arWearer.GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(pWeapon)),
                            pAmmo, 0);

        const ActorValueInfo& rBattery = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerArmorBattery;
        const ActorValueInfo& rDamageValue = *BSTSingletonImplicit<ActorValue>::QInstance().pPowerArmorBattery;
        arWearer.ValueOwner.ModActorValue(ActorValueOwner::kDamage, rDamageValue,
                                         -arWearer.ValueOwner.GetActorValue(rBattery));

        BSTSingletonSDMBase_pinstanceS_71->UnequipObject(&arWearer, BGSObjectInstanceT<TESObjectWEAP>(pWeapon),
                                    1, 0, static_cast<unsigned int>(-1), false, false, false, false, 0);
        FusionCoreEjected::NotifyOfFusionCoreEjected();
    }
}
}   // namespace ns_PowerArmor_FireFusionCore

// @f4 0x1409cc290
namespace ns_PowerArmor_HandleItemTransfer {
class BGSBipedObjectForm;
class BGSKeyword;
struct BSExtraData;
class TBO_InstanceData;
class TESContainer;
class TESObjectREFR;
class NiNode;

extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory context

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;   // 0x0
    volatile unsigned int uiLock;  // 0x4
};

// Holds a lock for reading for its scope.
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

class ExtraDataList
{
public:
    ~ExtraDataList();
    bool IsBroken() const;
    BSExtraData* GetByType(unsigned char aucType);
    BSExtraData* AddExtra(BSExtraData* apExtra);

    void IncRef() const { _InterlockedIncrement(&uiRefCount); }
    long DecRef() const { return _InterlockedDecrement(&uiRefCount); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    mutable volatile long uiRefCount;   // 0x00
};

// src: reasoned names (form type values)
enum
{
    ARMO_ID = 0x1d
};

// Slot 1 is the keyword test.  src: PC_PDB_2019 (class name), reasoned member name
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// Only the members this function reads are placed.
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char unk008[0xc];
    unsigned int iFormID;        // 0x14
    unsigned short usFlags;      // 0x18
    unsigned char cFormType;     // 0x1a
};

class TESBoundObject : public TESForm
{
};

class TESObjectARMO : public TESBoundObject
{
public:
    unsigned char unk020[0x1f0];
    IKeywordFormBase Keywords;   // 0x210
};

class BGSBipedObjectForm
{
public:
    bool FillsMatchingBipedSlots(BGSBipedObjectForm* apOther);
};

BGSBipedObjectForm* BGSBipedObjectForm_GetFormAsBipedObject_BGSBipedObjectForm(TESForm* apForm);   // BGSBipedObjectForm::GetFormAsBipedObject
BGSKeyword* PowerArmor_GetArmorKeyword();                           // PowerArmor::GetFrameKeyword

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

// Only the layout and the walk ends of the engine's array.
template <class T>
class BSTArray
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(uiSize == 0 ? 0 : pData); }
    iterator end() { return iterator(uiSize == 0 ? 0 : pData + uiSize); }

    T* pData;                  // 0x00
    unsigned int uiCapacity;   // 0x08
    unsigned int uiPad0c;
    unsigned int uiSize;       // 0x10
    unsigned int uiPad14;
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;   // 0x00
    void* spStackData;         // 0x08
};

// A plain forward iterator over the inventory list's items.
class BGSInventoryItemIterator
{
public:
    explicit BGSInventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    BGSInventoryItem& operator*() const { return *pItem; }
    BGSInventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const BGSInventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    BGSInventoryItem* pItem;
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItem* pData;     // 0x58, the item array's buffer
    unsigned int uiCapacity;     // 0x60
    unsigned int uiPad64;        // 0x64
    unsigned int uiSize;         // 0x68
    unsigned int uiPad6c;        // 0x6c
    float fCachedWeight;         // 0x70
    unsigned int hOwner;         // 0x74
    BSReadWriteLock RWLock;      // 0x78
};

class TESObjectREFR
{
public:
    // The list walk's adapter for a plain container: the scratch item and the caller's functor.
    template <class F>
    struct ContainerItemFunctor
    {
        ContainerItemFunctor(BGSInventoryItem& aItem, F& aFunctor) : arItem(aItem), arFunctor(aFunctor) {}

        BGSInventoryItem& arItem;
        F& arFunctor;
    };

    TESContainer* HasContainer();   // TESObjectREFR::HasContainer

    // Calls the functor on each inventory item: the list under its read lock, or else the base container's objects.
    template <class F>
    __forceinline void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock lock(&pList->RWLock);
            BGSInventoryItemIterator it(pList->uiSize == 0 ? 0 : pList->pData);
            BGSInventoryItemIterator itEnd(pList->uiSize == 0 ? 0 : pList->pData + pList->uiSize);
            for (; it != itEnd; ++it)
            {
                if (arFunctor(*it) != BSContainer::CONTINUE)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = HasContainer();
            if (pContainer)
            {
                TESContainer_ForEachContainerObject_lambda_99958991(pContainer, ContainerItemFunctor<F>(BGSInventoryItem::GetScratchItem(), arFunctor));
            }
        }
    }

    bool IsFurniture() const;
    NiNode* Get3D() const;   // a virtual in the game (slot 140)

    unsigned char unk000[0xe0];
    void* pLoadedData;                  // 0xe0
    unsigned char unk0e8[0x10];
    BGSInventoryList* pInventoryList;   // 0xf8
    ExtraDataList* pExtraList;          // 0x100
};

// The data handler's list of the forms of one type.
class TESDataHandler
{
public:
    unsigned char unk000[0xdd0];
    BSTArray<TESForm*> Forms;    // 0xdd0, the forms of the type this function walks
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // the data handler singleton

class TaskQueueInterface
{
public:
    void QueueSyncPowerArmorFurnitureVisuals(TESObjectREFR* apFurniture, bool abFlag, BGSInventoryItem* apItem, bool abAddedFusionCore,
                                             bool abFlag2);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue singleton

namespace
{
void MoveItemToPlayerInventory(TESObjectREFR& arFurniture, TESBoundObject& arObject, unsigned int auiStackID);
}

// The form walk's closure (the original is a lambda; its body is at 0x1409d3700).
struct AttachItemFunctor
{
    AttachItemFunctor(TESBoundObject& aItem, TESObjectREFR& aFurniture, bool& aFound, bool& aFromContainer, bool& aAttaches,
                      bool& aAddedFusionCore) :
        arItem(aItem), arArmorFurniture(aFurniture), bfound(aFound), abFromContainer(aFromContainer),
        battachesToArmor(aAttaches), baddedFusionCore(aAddedFusionCore)
    {
    }
    BSContainer::ForEachResult lambda_14c69e20_operator_call(TESForm* apForm) const;

    TESBoundObject& arItem;
    TESObjectREFR& arArmorFurniture;
    bool& bfound;
    bool& abFromContainer;
    bool& battachesToArmor;
    bool& baddedFusionCore;
};

// What the form walk's closure works with; only what its body reads.
class BGSObjectInstanceExtra;

namespace BGSMod
{
namespace Attachment
{
class Mod
{
public:
    bool TryAttach3DRecurse(NiNode* apRoot, const char* apName, const TBO_InstanceData* apData) const;

    unsigned char unk000[0xc2];
    unsigned char cTargetFormType;   // 0xc2
};
}
}

class BGSObjectInstanceExtra
{
public:
    BGSObjectInstanceExtra();
    static void* operator new(size_t auiSize);
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucIndex);
    void AddMod(const BGSMod::Attachment::Mod& arMod, unsigned char aucIndex, unsigned char aucRank, bool abFlag);
};

// A recipe: the items it needs and the form it makes.
class BGSConstructibleObject : public TESForm
{
public:
    struct Component
    {
        TESForm* pForm;         // 0x00
        unsigned int uiCount;   // 0x08
    };

    unsigned char unk020[0x30];
    BSTArray<Component>* pRequiredItems;   // 0x50
    void* unk058;
    TESForm* pCreatedItem;                 // 0x60
};

// The mods one walk collects.
struct CollectedMods
{
    CollectedMods() : uiCount(0) {}

    BGSMod::Attachment::Mod* apMods[8];
    unsigned int uiCount;
};

// src: reasoned names (the extra data type of BGSObjectInstanceExtra; the form types of a recipe and of an object mod)
enum
{
    EXTRA_OBJECT_INSTANCE = 0x35,
    COBJ_ID = 0x8f,
    OMOD_ID = 0x90
};

// src: reasoned name (the scene graph update the body ends with)
void UpdateNode(NiNode* apNode);

// The inner walks the closure's body runs: other functions of the game's file, declared here by what they are given
// rather than with the closures the game passes them.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(BGSObjectInstanceExtra* apExtra, BGSConstructibleObject*& arpRecipe, CollectedMods& arMods);
void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(TESObjectREFR& arRef, BGSMod::Attachment::Mod*& arpMod, bool& arbAttaches);
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(BGSObjectInstanceExtra* apExtra, BGSMod::Attachment::Mod*& arpMod, TESBoundObject& arItem, bool& arbAddedFusionCore,
                   TESObjectREFR& arRef, bool& arbAdd, CollectedMods& arMods);
BSContainer::ForEachResult lambda_c8558838_operator_call(NiNode*& arpRoot, BGSMod::Attachment::Mod* apMod);

namespace PowerArmor
{
bool IsPowerArmorBattery(const TESBoundObject* apObject);
}

// The closure's body: when the form is the recipe that turns the item into an object mod, takes that mod off the
// furniture's armor (the item is leaving) or puts it on (the item is arriving). The game compiles it in the same file
// as its caller, and the caller depends on the body being visible. It follows the game's function but is not checked
// byte for byte here.
BSContainer::ForEachResult AttachItemFunctor::lambda_14c69e20_operator_call(TESForm* apForm) const
{
    if (apForm && apForm->cFormType == COBJ_ID)
    {
        BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
        if (pRecipe->pRequiredItems)
        {
            BSTArray<BGSConstructibleObject::Component>::iterator it = pRecipe->pRequiredItems->begin();
            if (it != pRecipe->pRequiredItems->end() && (*it).pForm && (*it).pForm->iFormID == arItem.iFormID && pRecipe->pCreatedItem &&
                pRecipe->pCreatedItem->cFormType == OMOD_ID)
            {
                BGSObjectInstanceExtra* pInstanceExtra =
                    reinterpret_cast<BGSObjectInstanceExtra*>(arArmorFurniture.pExtraList->GetByType(EXTRA_OBJECT_INSTANCE));
                bfound = true;
                if (abFromContainer)
                {
                    if (pInstanceExtra)
                    {
                        CollectedMods mods;
                        BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(pInstanceExtra, pRecipe, mods);
                        if (mods.uiCount)
                        {
                            pInstanceExtra->RemoveMod(mods.apMods[0], 0xff);
                            NiNode* pRoot = arArmorFurniture.Get3D();
                            if (pRoot)
                            {
                                for (unsigned int i = 0; i < mods.uiCount; ++i)
                                {
                                    if (lambda_c8558838_operator_call(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                        break;
                                }
                                UpdateNode(pRoot);
                            }
                        }
                    }
                }
                else
                {
                    BGSMod::Attachment::Mod* pMod = reinterpret_cast<BGSMod::Attachment::Mod*>(pRecipe->pCreatedItem);
                    if (pMod->cTargetFormType == ARMO_ID)
                    {
                        if (arArmorFurniture.pLoadedData && arArmorFurniture.IsFurniture())
                            BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(arArmorFurniture, pMod, battachesToArmor);
                        if (battachesToArmor)
                        {
                            bool bAdd = true;
                            if (pInstanceExtra)
                            {
                                CollectedMods mods;
                                BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(pInstanceExtra, pMod, arItem, baddedFusionCore, arArmorFurniture, bAdd, mods);
                                if (mods.uiCount)
                                {
                                    NiNode* pRoot = arArmorFurniture.Get3D();
                                    if (pRoot)
                                    {
                                        for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        {
                                            if (lambda_c8558838_operator_call(pRoot, mods.apMods[i]) != BSContainer::CONTINUE)
                                                break;
                                        }
                                    }
                                    for (unsigned int i = 0; i < mods.uiCount; ++i)
                                        pInstanceExtra->RemoveMod(mods.apMods[i], 0xff);
                                }
                            }
                            else
                            {
                                pInstanceExtra = new BGSObjectInstanceExtra();
                                arArmorFurniture.pExtraList->AddExtra(reinterpret_cast<BSExtraData*>(pInstanceExtra));
                            }
                            if (bAdd)
                            {
                                pInstanceExtra->AddMod(*pMod, 0, 1, true);
                                NiNode* pRoot = arArmorFurniture.Get3D();
                                if (pRoot)
                                {
                                    pMod->TryAttach3DRecurse(pRoot, 0, 0);
                                    if (PowerArmor::IsPowerArmorBattery(&arItem))
                                        baddedFusionCore = true;
                                    UpdateNode(pRoot);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bfound ? BSContainer::STOP : BSContainer::CONTINUE;
}

struct FindArmorStackFunctor;

// The stack walk's closure (the original is a lambda inside the item walk's lambda).
struct MatchStackFunctor
{
    MatchStackFunctor(BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult, BGSInventoryItem& aItem,
                      unsigned int& aStackID) :
        aspItemExtra(aExtra), containerResult(aResult), arInvItem(aItem), uiarmorStackID(aStackID)
    {
    }

    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
    BGSInventoryItem& arInvItem;
    unsigned int& uiarmorStackID;
};

void BGSInventoryItem_ForEachStack_lambda_5cdb3bfc(BGSInventoryItem* apItem, const MatchStackFunctor& arFunctor);   // BGSInventoryItem::ForEachStack

// The item walk's closure (the original is a lambda): finds the furniture's armor piece that fills the item's slots.
struct FindArmorStackFunctor
{
    FindArmorStackFunctor(TESBoundObject*& aObj, BGSBipedObjectForm*& aBipObj, TESBoundObject& aItem, unsigned int& aStackID,
                          BSTSmartPointer<const ExtraDataList>& aExtra, BSContainer::ForEachResult& aResult) :
        pobj(aObj), pbipObj(aBipObj), arItem(aItem), uiarmorStackID(aStackID), aspItemExtra(aExtra), containerResult(aResult)
    {
    }

    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem& arInvItem) const
    {
        pobj = arInvItem.pObject;
        if (pobj && pobj->cFormType == ARMO_ID)
        {
            BGSBipedObjectForm* pInvBipObj = BGSBipedObjectForm_GetFormAsBipedObject_BGSBipedObjectForm(pobj);
            if (pInvBipObj && pInvBipObj->FillsMatchingBipedSlots(pbipObj))
            {
                if (pobj->iFormID == arItem.iFormID)
                {
                    uiarmorStackID = 0;
                    BGSInventoryItem_ForEachStack_lambda_5cdb3bfc(&arInvItem, MatchStackFunctor(aspItemExtra, containerResult, arInvItem, uiarmorStackID));
                }
                else
                {
                    uiarmorStackID = 0;
                    containerResult = BSContainer::STOP;
                }
            }
        }
        return containerResult;
    }

    TESBoundObject*& pobj;
    BGSBipedObjectForm*& pbipObj;
    TESBoundObject& arItem;
    unsigned int& uiarmorStackID;
    BSTSmartPointer<const ExtraDataList>& aspItemExtra;
    BSContainer::ForEachResult& containerResult;
};

void TESContainer_ForEachContainerObject_lambda_99958991(TESContainer* apContainer, const TESObjectREFR::ContainerItemFunctor<FindArmorStackFunctor>& arFunctor);

namespace PowerArmor
{
void HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                        BSTSmartPointer<const ExtraDataList> aspItemExtra);
}

// src: PC_PDB_2019 0x1409cc290
void PowerArmor::HandleItemTransfer(TESObjectREFR& arArmorFurniture, TESBoundObject& arItem, bool abFromContainer,
                                    BSTSmartPointer<const ExtraDataList> aspItemExtra)
{
    MemoryContextScope memoryContext(0x65);
    bool bfound = false;
    bool battachesToArmor = false;
    bool baddedFusionCore = false;
    AttachItemFunctor attachItem(arItem, arArmorFurniture, bfound, abFromContainer, battachesToArmor, baddedFusionCore);
    BSTArray<TESForm*>& rForms = BSTSingletonSDMBase_pinstanceS_17->Forms;
    for (BSTArray<TESForm*>::iterator it = rForms.begin(), itEnd = rForms.end(); it != itEnd; ++it)
    {
        TESForm* pForm = *it;
        if (pForm && attachItem.lambda_14c69e20_operator_call(pForm) == BSContainer::STOP)
            break;
    }
    if (!battachesToArmor && !abFromContainer)
    {
        if (arItem.cFormType == ARMO_ID && static_cast<TESObjectARMO&>(arItem).Keywords.HasKeyword(PowerArmor_GetArmorKeyword(), 0) &&
            !(aspItemExtra && aspItemExtra->IsBroken()))
        {
            BGSBipedObjectForm* pbipObj = BGSBipedObjectForm_GetFormAsBipedObject_BGSBipedObjectForm(&arItem);
            if (pbipObj)
            {
                unsigned int uiarmorStackID = 0;
                TESBoundObject* pobj = 0;
                BSContainer::ForEachResult containerResult = BSContainer::CONTINUE;
                FindArmorStackFunctor findArmorStack(pobj, pbipObj, arItem, uiarmorStackID, aspItemExtra, containerResult);
                arArmorFurniture.ForEachInventoryItem(findArmorStack);
                if (containerResult == BSContainer::STOP)
                {
                    MoveItemToPlayerInventory(arArmorFurniture, *pobj, uiarmorStackID);
                }
            }
        }
        else
        {
            MoveItemToPlayerInventory(arArmorFurniture, arItem, 0);
        }
    }
    TaskQueueInterface_pInstance->QueueSyncPowerArmorFurnitureVisuals(&arArmorFurniture, true, 0, baddedFusionCore, false);
}
}   // namespace ns_PowerArmor_HandleItemTransfer

// @f4 0x1409cc6a0
namespace ns_PowerArmor_HandleKill {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    bool operator!=(const BSUntypedPointerHandle& arHandle) const { return m_uiHandle != arHandle.m_uiHandle; }

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the smart pointer
    // stays in a register across later calls instead of being re-read from the stack); noalias makes callers here
    // assume the same.
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

enum ENUM_FORM_ID {
    FORM_TYPE_ACHR = 0x41
};

class TESForm {
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

    void* pUnknown08;
    uint32_t iFormFlags;                  // +0x10
    uint32_t iFormID;                     // +0x14
    uint16_t sInGameFormFlags;            // +0x18
    uint8_t cFormType;                    // +0x1a
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (pLock) {
            pLock->UnlockWrite();
        }
    }

    BSReadWriteLock* pLock;
};

// Extra data type ids, passed as a byte.
const unsigned char EXTRA_DATA_CD = 0xCD;
const unsigned char EXTRA_DATA_CE = 0xCE;

class BaseExtraList {
public:
    bool RemoveExtra(unsigned char aeType);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
};

class ExtraDataList {
public:
    char GetPowerArmorState() const;
    bool GetPowerArmorHandle(ObjectRefHandle& arHandle) const;

    void RemoveByType(unsigned char aeType) {
        BSAutoWriteLock kLock(&ExtraRWLock);
        BaseExtraList_.RemoveExtra(aeType);
    }

    void* pUnknown00;
    BaseExtraList BaseExtraList_;     // +0x08
    BSReadWriteLock ExtraRWLock;      // +0x20
};

class TESRace;

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136(void* apUnknown, bool abUnknown);
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual void VirtualSlot140();
    virtual void VirtualSlot141();
    virtual void VirtualSlot142();
    virtual void VirtualSlot143();
    virtual void VirtualSlot144();
    virtual void VirtualSlot145();
    virtual void VirtualSlot146();
    virtual void VirtualSlot147();
    virtual void VirtualSlot148();
    virtual void VirtualSlot149();
    virtual void VirtualSlot150();
    virtual void VirtualSlot151();
    virtual void VirtualSlot152();
    virtual void VirtualSlot153();
    virtual void VirtualSlot154();
    virtual void VirtualSlot155();
    virtual void VirtualSlot156();
    virtual void VirtualSlot157();
    virtual void VirtualSlot158();
    virtual void VirtualSlot159();
    virtual void VirtualSlot160();
    virtual void VirtualSlot161();
    virtual void VirtualSlot162();
    virtual void VirtualSlot163();
    virtual void VirtualSlot164();
    virtual void VirtualSlot165();
    virtual void VirtualSlot166();
    virtual void VirtualSlot167();
    virtual void VirtualSlot168();
    virtual void VirtualSlot169();
    virtual void VirtualSlot170();
    virtual void VirtualSlot171();
    virtual void VirtualSlot172();
    virtual void VirtualSlot173();
    virtual void VirtualSlot174();
    virtual void VirtualSlot175();
    virtual void VirtualSlot176();

    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    ExtraDataList* pExtraList;        // +0x100
};

class Actor : public TESObjectREFR {
};

class BGSDynamicPersistenceManager {
public:
    bool DemoteReference(TESObjectREFR* apRef, TESForm* apForm, bool abUnknown);
};

// BGSDynamicPersistenceManager::pInstanceS (set at run time).
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS;

namespace PowerArmor {
    TESRace* GetPowerArmorRace();
    void HandleKill(Actor& arWearer);
}

class TESRace : public TESForm {
};

// src: PC_PDB_2019 0x1409cc6a0
void PowerArmor::HandleKill(Actor& arWearer)
{
    const char cState = arWearer.pExtraList->GetPowerArmorState();
    if (static_cast<unsigned char>(cState - 3) <= 1) {
        arWearer.pExtraList->RemoveByType(EXTRA_DATA_CD);
        arWearer.pExtraList->RemoveByType(EXTRA_DATA_CE);
        ObjectRefHandle harmorFurniture;
        arWearer.pExtraList->GetPowerArmorHandle(harmorFurniture);
        NiPointer<TESObjectREFR> sparmorFurniture;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurniture, sparmorFurniture);
        if (sparmorFurniture) {
            sparmorFurniture->VirtualSlot136(nullptr, true);
            sparmorFurniture->VirtualSlot176();
            if (cState == 3) {
                BGSDynamicPersistenceManager* pManager = BSTSingletonExplicit_pInstanceS;
                pManager->DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
            }
        }
    }
}
}   // namespace ns_PowerArmor_HandleKill

// @f4 0x1409cc980
namespace ns_PowerArmor_QActorInPowerArmor {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class TESRace;

namespace PowerArmor
{
    TESRace* GetPowerArmorRace();
}

struct KeywordData
{
    uint8_t pad[8];
    uint8_t list[0x18];
    BSReadWriteLock lock;     // 0x20
};

bool BaseExtraList_HasExtra(void* list, uint8_t keyword);

struct Actor
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual TESRace* GetRace();
    uint8_t pad[0x100 - 8];
    KeywordData* data;        // 0x100

    bool PowerArmor_QActorInPowerArmor();
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock* lock;
};

bool Actor::PowerArmor_QActorInPowerArmor()
{
    bool has;
    {
        KeywordData* d = data;
        BSAutoWriteLock guard(&d->lock);
        has = BaseExtraList_HasExtra(d->list, 0xbb);
    }
    if (has && GetRace() == PowerArmor::GetPowerArmorRace())
        return true;
    return false;
}
}   // namespace ns_PowerArmor_QActorInPowerArmor

// @f4 0x1409cca10
namespace ns_PowerArmor_GetExitLocation {
class HandleManager;

// src: PC_PDB_2019 (NiRefObject: the virtual functions and the reference count)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();   // src: modding-community layout (virtual slot 1)
    long uiRefCount;
};

// src: RTTI (BSHandleRefObject; the low 10 bits of the count hold the references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
};

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;  // the value of an empty handle

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t uiHandle;   // src: reasoned name
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESBoundObject;
class TESObjectREFR;

class ExtraDataList
{
public:
    // src: PC_PDB_2019 0x140099b90
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& ahPowerArmor) const;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};


// src: reasoned name (looks a reference up by its handle)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class CastPowerItem;
class TESRace;
class TESFurniture;
class TESNPC;
class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESObjectARMO;

enum SEX
{
    SEX_MALE,     // guess
    SEX_FEMALE    // guess
};

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    // src: PC_PDB_2019 0x140d74610
    SEX GetSex() const;
    // src: PC_PDB_2019 0x140da4320
    TESNPC* GetNPC() const;
    // src: reasoned name (the race member)
    TESRace* GetRace() const { return pRace; }
    // src: reasoned name (whether this actor is the player character)
    bool IsPlayerRef() const;

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
    ActorMover* pActorMover;                 // +308
    BGSKeyword* pSpeakingAnimArchType;       // +310
    BSTSmartPointer<MovementControllerNPC> spMovementController;  // +318
    TESPackage* pInitialPackage;             // +320
    CombatController* pCombatController;     // +328
    TESFaction* pVendorFaction;              // +330
    // +338 AVStorage (56 bytes, ActorValueStorage)
    uint64_t uiUnknown338;  // meaning unknown
    uint64_t uiUnknown340;  // meaning unknown
    uint64_t uiUnknown348;  // meaning unknown
    uint64_t uiUnknown350;  // meaning unknown
    uint64_t uiUnknown358;  // meaning unknown
    uint64_t uiUnknown360;  // meaning unknown
    uint64_t uiUnknown368;  // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;     // +370
    uint32_t eCriticalStage;                 // +378 ACTOR_CRITICAL_STAGE, simplified to its 4 bytes
    uint32_t hDialogueItemTarget;            // +37C BSPointerHandle, simplified to its 4 bytes
    uint32_t hCurrentCombatTarget;           // +380 BSPointerHandle, simplified to its 4 bytes
    uint32_t hMyKiller;                      // +384 BSPointerHandle, simplified to its 4 bytes
    float fCheckMyDeadBodyTimer;             // +388
    float fVoiceTimer;                       // +38C
    float fVoiceLengthTotal;                 // +390
    float fUnderWaterTimer;                  // +394
    int iThiefCrimeStamp;                    // +398
    int iActionValue;                        // +39C
    float fTimeronAction;                    // +3A0
    uint32_t fCalculateVendorFactionTimer;   // +3A4 AITimeStamp, simplified to its 4 bytes
    unsigned int iIntimidateBribeDayStamp;   // +3A8
    float fEquippedWeight;                   // +3AC
    // +3B0 AddedSpellsA (24 bytes, BSTSmallArray)
    uint64_t uiUnknown3B0;  // meaning unknown
    uint64_t uiUnknown3B8;  // meaning unknown
    uint64_t uiUnknown3C0;  // meaning unknown
    // +3C8 pMagicCastersA (32 bytes, ActorMagicCaster*[32B])
    uint64_t uiUnknown3C8;  // meaning unknown
    uint64_t uiUnknown3D0;  // meaning unknown
    uint64_t uiUnknown3D8;  // meaning unknown
    uint64_t uiUnknown3E0;  // meaning unknown
    // +3E8 pSelectedSpell (32 bytes, MagicItem*[32B])
    uint64_t uiUnknown3E8;  // meaning unknown
    uint64_t uiUnknown3F0;  // meaning unknown
    uint64_t uiUnknown3F8;  // meaning unknown
    uint64_t uiUnknown400;  // meaning unknown
    CastPowerItem* pCastPowerItems;          // +408
    TESForm* pSelectedPower;                 // +410
    TESRace* pRace;                          // +418
};

// Only the fields this function reaches; the base classes (TESActorBase and others) are collapsed.
class TESNPC
{
public:
    uint64_t uiUnknown000;   // meaning unknown (base classes)
    uint64_t uiUnknown008;   // meaning unknown (base classes)
    uint64_t uiUnknown010;   // meaning unknown (base classes)
    uint64_t uiUnknown018;   // meaning unknown (base classes)
    uint64_t uiUnknown020;   // meaning unknown (base classes)
    uint64_t uiUnknown028;   // meaning unknown (base classes)
    uint64_t uiUnknown030;   // meaning unknown (base classes)
    uint64_t uiUnknown038;   // meaning unknown (base classes)
    uint64_t uiUnknown040;   // meaning unknown (base classes)
    uint64_t uiUnknown048;   // meaning unknown (base classes)
    uint64_t uiUnknown050;   // meaning unknown (base classes)
    uint64_t uiUnknown058;   // meaning unknown (base classes)
    uint64_t uiUnknown060;   // meaning unknown (base classes)
    uint64_t uiUnknown068;   // meaning unknown (base classes)
    uint64_t uiUnknown070;   // meaning unknown (base classes)
    uint64_t uiUnknown078;   // meaning unknown (base classes)
    uint64_t uiUnknown080;   // meaning unknown (base classes)
    uint64_t uiUnknown088;   // meaning unknown (base classes)
    uint64_t uiUnknown090;   // meaning unknown (base classes)
    uint64_t uiUnknown098;   // meaning unknown (base classes)
    uint64_t uiUnknown0A0;   // meaning unknown (base classes)
    uint64_t uiUnknown0A8;   // meaning unknown (base classes)
    uint64_t uiUnknown0B0;   // meaning unknown (base classes)
    uint64_t uiUnknown0B8;   // meaning unknown (base classes)
    uint64_t uiUnknown0C0;   // meaning unknown (base classes)
    uint64_t uiUnknown0C8;   // meaning unknown (base classes)
    uint64_t uiUnknown0D0;   // meaning unknown (base classes)
    uint64_t uiUnknown0D8;   // meaning unknown (base classes)
    uint64_t uiUnknown0E0;   // meaning unknown (base classes)
    uint64_t uiUnknown0E8;   // meaning unknown (base classes)
    uint64_t uiUnknown0F0;   // meaning unknown (base classes)
    uint64_t uiUnknown0F8;   // meaning unknown (base classes)
    uint64_t uiUnknown100;   // meaning unknown (base classes)
    uint64_t uiUnknown108;   // meaning unknown (base classes)
    uint64_t uiUnknown110;   // meaning unknown (base classes)
    uint64_t uiUnknown118;   // meaning unknown (base classes)
    uint64_t uiUnknown120;   // meaning unknown (base classes)
    uint64_t uiUnknown128;   // meaning unknown (base classes)
    uint64_t uiUnknown130;   // meaning unknown (base classes)
    uint64_t uiUnknown138;   // meaning unknown (base classes)
    uint64_t uiUnknown140;   // meaning unknown (base classes)
    uint64_t uiUnknown148;   // meaning unknown (base classes)
    uint64_t uiUnknown150;   // meaning unknown (base classes)
    uint64_t uiUnknown158;   // meaning unknown (base classes)
    uint64_t uiUnknown160;   // meaning unknown (base classes)
    uint64_t uiUnknown168;   // meaning unknown (base classes)
    uint64_t uiUnknown170;   // meaning unknown (base classes)
    uint64_t uiUnknown178;   // meaning unknown (base classes)
    uint64_t uiUnknown180;   // meaning unknown (base classes)
    uint64_t uiUnknown188;   // meaning unknown (base classes)
    uint64_t uiUnknown190;   // meaning unknown (base classes)
    uint64_t uiUnknown198;   // meaning unknown (base classes)
    uint64_t uiUnknown1A0;   // meaning unknown (base classes)
    uint64_t uiUnknown1A8;   // meaning unknown (base classes)
    uint64_t uiUnknown1B0;   // meaning unknown (base classes)
    uint64_t uiUnknown1B8;   // meaning unknown (base classes)
    uint64_t uiUnknown1C0;   // meaning unknown (base classes)
    uint64_t uiUnknown1C8;   // meaning unknown (base classes)
    uint64_t uiUnknown1D0;   // meaning unknown (base classes)
    uint64_t uiUnknown1D8;   // meaning unknown (base classes)
    uint64_t uiUnknown1E0;   // meaning unknown (base classes)
    uint64_t uiUnknown1E8;   // meaning unknown (base classes)
    uint64_t uiUnknown1F0;   // meaning unknown (base classes)
    uint64_t uiUnknown1F8;   // meaning unknown (base classes)
    uint64_t uiUnknown200;   // meaning unknown (base classes)
    uint64_t uiUnknown208;   // meaning unknown (base classes)
    uint64_t uiUnknown210;   // meaning unknown (base classes)
    uint64_t uiUnknown218;   // meaning unknown (base classes)
    // +220 AttachParents (BGSAttachParentArray, 24 bytes)
    uint64_t uiUnknown220;   // meaning unknown
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // data (NPC_DATA), meaning unknown here
    TESClass* pCl;                       // +240
    void* pHeadRelatedData;              // +248 TESNPC::HeadRelatedData*, simplified
    BGSListForm* pGiftFilter;            // +250
    TESCombatStyle* pCombatStyle;        // +258
    unsigned int iFileOffset;            // +260
    TESRace* pOriginalRace;              // +268
    TESNPC* pFaceNPC;                    // +270
    NiPoint3 MorphWeight;                // +278
    float fHeight;                       // +284
    float fHeightMax;                    // +288
    TESNPC* pSoundCreature;              // +290
    uint64_t uiUnknown298;   // ShortName (BGSLocalizedString), meaning unknown here
    TESObjectARMO* pFarSkin;             // +2A0
    TESFurniture* pPowerArmorFurn;       // +2A8

    // src: reasoned name (the power armor furniture member)
    TESFurniture* GetPowerArmorFurniture() const { return pPowerArmorFurn; }
};


extern Actor* TESObjectREFR_pPlayerRefr;  // the player character

inline bool Actor::IsPlayerRef() const { return this == TESObjectREFR_pPlayerRefr; }

namespace InteractionUtils
{
    // src: PC_PDB_2019 0x14019b650
    bool GetFurnitureExitPosition(const TESObjectREFR& arActor, const TESRace& arRace, SEX eSex, bool bIsPlayer,
                                  TESObjectREFR& arFurniture, NiPoint3& arPosition);
    // src: PC_PDB_2019 0x14019bd80
    bool GetFurnitureExitPosition(const TESObjectREFR& arActor, const TESRace& arRace, SEX eSex, bool bIsPlayer,
                                  TESFurniture& arFurniture, NiPoint3& arPosition);
}

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1401e2c70
    TESFurniture* GetDefaultFrameFurniture();
    NiPoint3A GetExitLocation(const Actor& arActor);
}

// src: PC_PDB_2019 0x1409cca10
NiPoint3A PowerArmor::GetExitLocation(const Actor& arActor)
{
    NiPoint3A ExitLocation;

    // Find the power armor frame the actor is linked to.
    BSPointerHandle<TESObjectREFR> hPowerArmor;
    arActor.spExtraList->GetPowerArmorHandle(hPowerArmor);
    // Q14: the lookup fills a plain pointer inside an inline helper and a second holder takes over the release.
    // With one holder that releases in its destructor handed straight to the lookup, the pointer is read back
    // from the stack after the calls and the function grows by 12 bytes.
    BSScopedHandleRef<TESObjectREFR> spfurniture(LookupRefByHandle(hPowerArmor));

    // Exit beside the frame itself, else beside the actor's own power armor furniture, else the default frame.
    if (arActor.GetRace())
    {
        if (spfurniture)
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(), *spfurniture, ExitLocation);
        }
        else if (arActor.GetNPC() && arActor.GetNPC()->GetPowerArmorFurniture())
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(),
                                                       *arActor.GetNPC()->GetPowerArmorFurniture(), ExitLocation);
        }
        else if (GetDefaultFrameFurniture())
        {
            InteractionUtils::GetFurnitureExitPosition(arActor, *arActor.GetRace(), arActor.GetSex(),
                                                       arActor.IsPlayerRef(), *GetDefaultFrameFurniture(),
                                                       ExitLocation);
        }
    }
    return ExitLocation;
}
}   // namespace ns_PowerArmor_GetExitLocation

// @f4 0x1409cdec0
namespace ns_PowerArmor_FinalizePowerArmorExit {
// Reference handles and smart pointers, with BSPointerHandleManagerInterface::GetSmartPointer's body visible as in the
// game's headers (its callers are compiled knowing it does not keep the pointer it fills).

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}

    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }

    bool operator==(const BSPointerHandle& ahHandle) const { return kHandle.uiHandle == ahHandle.kHandle.uiHandle; }

    Handle kHandle;
};

// NiRefObject's reference count with the handle index above its low ten bits: the object is deleted when they reach zero.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager
{
public:
    // One entry per handle index: the age (bits 21-25) and in-use flag (bit 26) of the handle using it, and the object.
    struct Entry
    {
        unsigned int uiBits;
        BSHandleRefObject* pObject;
    };
};

extern HandleManager::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[]; // the handle table

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
            arspPointer = 0;
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

// The same, and a handle that no longer names its object is cleared.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspPointer)
{
    unsigned int uiHandle = ahHandle.kHandle.uiHandle;
    if (uiHandle)
    {
        unsigned int uiIndex = uiHandle & 0x1FFFFF;
        unsigned int uiAge = uiHandle & 0x3E00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        arspPointer = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge ||
            (static_cast<unsigned int>(static_cast<BSHandleRefObject*>(arspPointer.get())->m_uiRefCount) >> 11) != uiIndex)
        {
            ahHandle.kHandle.uiHandle = 0;
            arspPointer = 0;
        }
    }
    else
    {
        arspPointer = 0;
    }
    return arspPointer.get() != 0;
}

class ExtraDataList;
class CombatController;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // spExtraList (offset 0x100) is not in the shared headers yet.
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
};

class Actor : public TESObjectREFR
{
public:
    // pCombatController (offset 0x328) is not in the shared headers yet.
    CombatController* QCombatController() const { return *reinterpret_cast<CombatController* const*>(reinterpret_cast<const char*>(this) + 0x328); }
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull; // the null reference handle

class ExtraDataList
{
public:
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& arhPowerArmor) const;
    bool GetPowerArmorCollisionGroup(unsigned int& aruiCollisionGroup) const;
    void DestroyPowerArmorExtraData();
};

class CombatController
{
public:
    void UpdateCurrentCombatStyle();
};

class PlayerCamera
{
public:
    static void RestoreReferenceCollisionGroup(TESObjectREFR& arRef, unsigned int auiCollisionGroup);
};

namespace PowerArmor
{
    void FinalizePowerArmorExit(Actor& arWearer);
}

// src: PC_PDB_2019 0x1409cdec0
void PowerArmor::FinalizePowerArmorExit(Actor& arWearer)
{
    BSPointerHandle<TESObjectREFR> hArmorFurniture = BSUntypedPointerHandle_21_5_hNull;
    if (arWearer.QExtraList()->GetPowerArmorHandle(hArmorFurniture))
    {
        unsigned int uiarmorCollisionGroup = 0xFFFFFFFF;
        if (arWearer.QExtraList()->GetPowerArmorCollisionGroup(uiarmorCollisionGroup) && uiarmorCollisionGroup != 0xFFFFFFFF)
        {
            NiPointer<TESObjectREFR> sparmorFurniture;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hArmorFurniture, sparmorFurniture);
            if (sparmorFurniture)
                PlayerCamera::RestoreReferenceCollisionGroup(*sparmorFurniture, uiarmorCollisionGroup);
        }
        if (arWearer.QCombatController())
            arWearer.QCombatController()->UpdateCurrentCombatStyle();
    }
    arWearer.QExtraList()->DestroyPowerArmorExtraData();
}
}   // namespace ns_PowerArmor_FinalizePowerArmorExit

// @f4 0x1409ce4e0
namespace ns_PowerArmor_AddRemoveBatteryMod {
class Actor;
class TESAmmo;
class TESForm;
class TESBoundObject;
class TESObjectARMO;
class TBO_InstanceData;
class BGSEquipSlot;
class ActorValueInfo;
namespace BGSMod { namespace Attachment { class Mod; } }

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class BipedAnim {
public:
    ~BipedAnim();
    void BipedAnim_RemovePart_BIPED_OBJECT_bool(int aiIndex, bool abQueue);
    __forceinline void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
    long iRefCount;
};

template <class T>
class BSTSmartPointer {
public:
    T* pObject;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long iRefCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            delete pData;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance((TESForm*)apObject, apInstanceData) {}
};

class BGSInventoryList {
public:
    static bool StandardObjectCompareCallbackFn(TESBoundObject* apLHS, TESBoundObject* apRHS);
};

class BGSInventoryItem {
public:
    class Stack;
    class StackDataCompareFunctor {
    public:
        virtual bool CompareData(const Stack& arStack) = 0;
    };
    class CheckStackIDFunctor : public StackDataCompareFunctor {
    public:
        CheckStackIDFunctor(unsigned int auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
        virtual bool CompareData(const Stack& arStack);
        unsigned int uiTargetIndex;
    };
    class StackDataWriteFunctor {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack) = 0;
        bool bShouldSplitStacks;
        bool bTransferEquippedToSplitStack;
    };
    class ModifyModDataFunctor : public StackDataWriteFunctor {
    public:
        ModifyModDataFunctor(BGSMod::Attachment::Mod* apMod, unsigned char aucSlotIndex, bool abAttach, bool* apSuccess, bool abEquipLocked)
            : pMod(apMod), pFoundObject(0), pSuccess(apSuccess), ucSlotIndex(aucSlotIndex), bAttach(abAttach), bEquipLocked(abEquipLocked) {}
        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObject;
        bool* pSuccess;
        unsigned char ucSlotIndex;
        bool bAttach;
        bool bEquipLocked;
    };
};

class BGSBipedObjectForm {
public:
    virtual void BipedSlot000();
    virtual void BipedSlot001();
    virtual void BipedSlot002();
    virtual void BipedSlot003();
    virtual void BipedSlot004();
    virtual void BipedSlot005();
    virtual void BipedSlot006();
    virtual bool FillsBipedSlot(unsigned int auiSlot) const;
};

class TESBoundObject {
public:
    virtual void BoundSlot000();
    char pad08[0x1d8];
};

class TESObjectARMO : public TESBoundObject, public BGSBipedObjectForm {
public:
};

class ActorValueOwner {
public:
    virtual void OwnerSlot000();
    virtual void OwnerSlot001();
    virtual void OwnerSlot002();
    virtual void OwnerSlot003();
    virtual void OwnerSlot004();
    virtual void OwnerSlot005();
    virtual void OwnerSlot006();
    virtual void OwnerSlot007();
    virtual void OwnerSlot008();
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
};

class TESObjectREFRBase {
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114(TESBoundObject* apObject, bool abValue);
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual bool Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual const BSTSmartPointer<BipedAnim>& GetBiped(bool abFirstPerson) const;
    virtual const BSTSmartPointer<BipedAnim>& GetCurrentBiped() const;
    char pad08[0x50];
};

class TESObjectREFR : public TESObjectREFRBase, public ActorValueOwner {
public:
    void FindAndWriteStackDataForInventoryItem(TESBoundObject* apObject, BGSInventoryItem::StackDataCompareFunctor& arCompareFunc,
        BGSInventoryItem::StackDataWriteFunctor& arWriteFunc, bool (*apCompare)(TESBoundObject*, TESBoundObject*), bool abArg);
};

class Actor : public TESObjectREFR {
public:
};

class ActorValue {
public:
    char pad00[0x190];
    ActorValueInfo* pPowerArmorBattery;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiStackID, unsigned int auiNumber,
        const BGSEquipSlot* apSlot, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow, bool abLocked);
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, unsigned int auiNumber, const BGSEquipSlot* apSlot,
        unsigned int auiStackID, bool abQueue, bool abForce, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

struct BatteryModFinder {
    TESAmmo** ppBatteryObj;
    BGSMod::Attachment::Mod** ppBatteryMod;
};

class TESDataHandler {
public:
    void TESDataHandler_ForEachFormOfType_lambda_9b9aee67(unsigned int aeType, BatteryModFinder& arFunctor);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TESObjectREFRBase* pPlayer_2;

namespace PowerArmor {
TESAmmo* GetDefaultBatteryObject();
TESObjectARMO* GetPowerArmorArmorObject(Actor& arWearer, bool abArg);
void AddRemoveBatteryMod(Actor& arWearer, bool abAdd);
}

// src: PC_PDB_2019 0x1409ce4e0
void PowerArmor::AddRemoveBatteryMod(Actor& arWearer, bool abAdd)
{
    TESAmmo* pbatteryObj = GetDefaultBatteryObject();
    BGSMod::Attachment::Mod* pbatteryMod = 0;
    BatteryModFinder finder;
    finder.ppBatteryObj = &pbatteryObj;
    finder.ppBatteryMod = &pbatteryMod;
    BSTSingletonSDMBase_pinstanceS_17->TESDataHandler_ForEachFormOfType_lambda_9b9aee67(0x8f, finder);
    if (pbatteryMod) {
        TESObjectARMO* parmor = GetPowerArmorArmorObject(arWearer, false);
        if (!abAdd) {
            ActorValue& rvalues = BSTSingletonImplicit<ActorValue>::QInstance();
            arWearer.SetActorValue(*rvalues.pPowerArmorBattery, -1.0f);
        }
        if (parmor) {
            BGSInventoryItem::CheckStackIDFunctor compareFunc(0);
            BGSInventoryItem::ModifyModDataFunctor recreateFunc(pbatteryMod, 0xff, abAdd, 0, false);
            arWearer.FindAndWriteStackDataForInventoryItem(parmor, compareFunc, recreateFunc, &BGSInventoryList::StandardObjectCompareCallbackFn, false);
            arWearer.Slot114(parmor, false);
            BSTSingletonSDMBase_pinstanceS_71->UnequipObject(&arWearer, BGSObjectInstanceT<TESObjectARMO>(parmor, 0), 1, 0, 0xffffffff, false, false, false, false, 0);
            BSTSingletonSDMBase_pinstanceS_71->EquipObject(&arWearer, BGSObjectInstanceT<TESObjectARMO>(parmor, 0), 0, 1, 0, false, false, false, false, false);
            arWearer.Slot114(parmor, true);
            const BSTSmartPointer<BipedAnim>* pref = &arWearer.GetCurrentBiped();
            BipedAnim* pbiped = pref->pObject;
            if (pref->pObject)
                _InterlockedIncrement(&pref->pObject->iRefCount);
            if (pbiped) {
                for (unsigned int i = 0; i < 0x2c; i++) {
                    if (parmor->FillsBipedSlot(i))
                        pbiped->BipedAnim_RemovePart_BIPED_OBJECT_bool(i, true);
                }
            }
            if (&arWearer == TESObjectREFR_pPlayerRefr) {
                pref = &arWearer.GetBiped(pPlayer_2->Slot142());
                if (pref->pObject != pbiped) {
                    BipedAnim* pold = pbiped;
                    pbiped = pref->pObject;
                    if (pbiped)
                        _InterlockedIncrement(&pbiped->iRefCount);
                    if (pold && _InterlockedDecrement(&pold->iRefCount) == 0)
                        delete pold;
                }
                if (pbiped) {
                    for (unsigned int j = 0; j < 0x2c; j++) {
                        if (parmor->FillsBipedSlot(j))
                            pbiped->BipedAnim_RemovePart_BIPED_OBJECT_bool(j, true);
                    }
                }
            }
            if (pbiped && _InterlockedDecrement(&pbiped->iRefCount) == 0)
                delete pbiped;
        }
    }
}
}   // namespace ns_PowerArmor_AddRemoveBatteryMod

// @f4 0x1409cf570
namespace ns_PowerArmor_SyncFurnitureVisualsToInventory {
class BGSInventoryItem;
class BSExtraData;
class BSReadWriteLock;
class BSScrapArrayAllocator;
class BaseExtraList;
class MemoryManager;
class NiAVObject;
class NiUpdateData;
class TESContainer;
class TESObjectREFR;
extern void TESObjectREFR_AddTemporaryInventoryItem(TESObjectREFR *self, class BGSInventoryItem & arItem);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern class BSExtraData * BaseExtraList_GetExtraData(BaseExtraList const *self, unsigned char acType);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *self, void * arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *self);
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern bool BaseExtraList_RemoveExtra_u_char(BaseExtraList *self, unsigned char acType);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern class BSExtraData * BaseExtraList_AddExtra(BaseExtraList *self, class BSExtraData * apExtra);
extern class TESContainer * TESObjectREFR_HasContainer(TESObjectREFR const *self);
extern class BGSInventoryItem & BGSInventoryItem_GetScratchItem();
extern void NiAVObject_Update(NiAVObject *self, class NiUpdateData & arData);
class BSReadWriteLock { public: unsigned state[2]; };
struct ReadGuard {
    BSReadWriteLock* lock;
    explicit ReadGuard(BSReadWriteLock& r) : lock(&r) { BSReadWriteLock_LockForRead(lock); }
    ~ReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
};
struct WriteGuard {
    BSReadWriteLock* lock;
    explicit WriteGuard(BSReadWriteLock& r) : lock(&r) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteGuard() { if (lock) BSReadWriteLock_UnlockWrite(lock); }
};
class BaseExtraList { public: void* entries[3]; };
struct ExtraDataList {
    void* references;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
    BSExtraData* Get(unsigned char type) {
        ReadGuard read(ExtraRWLock);
        return BaseExtraList_GetExtraData(&ExtraData, type);
    }
    void Remove(unsigned char type) {
        WriteGuard write(ExtraRWLock);
        BaseExtraList_RemoveExtra_u_char(&ExtraData, type);
    }
    void Add(BSExtraData* extra) {
        WriteGuard write(ExtraRWLock);
        BaseExtraList_AddExtra(&ExtraData, extra);
    }
};
class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    BSExtraData(unsigned char type) : pNext(0), usFlags(0), cEtype(type) {}
};
class BGSObjectInstanceExtra : public BSExtraData {
public:
    void* pValues;
    unsigned short usItemIndex;
    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
};
class NiNode;
class NiAVObject {
public:
    struct Methods { void* base[4]; NiNode* (*IsNode)(NiAVObject*); } *methods;
    NiNode* IsNode() { return methods->IsNode(this); }
};
class NiNode : public NiAVObject {};
class NiUpdateData {
public:
    float time;
    void *parent, *camera;
    unsigned flags;
    NiUpdateData() : time(0), parent(0), camera(0), flags(0) {}
};
struct TESBoundObject {
    char formInfo[0x1a];
    unsigned char formType;
};
class BGSInventoryItem {
public:
    struct Stack {
        char references[0x10];
        Stack* spNextStack;
        ExtraDataList* spExtra;
        unsigned uiCount;
        unsigned short usFlags;
        bool TestFlag(unsigned bit) const { return ((usFlags >> bit) & 1) != 0; }
    };
    template<class F> void ForEachStack(const F& visit) {
        bool keepGoing = true;
        for (Stack* s = spStackData; keepGoing && s; s = s->spNextStack)
            keepGoing = visit(*s);
    }
    TESBoundObject* pObject;
    Stack* spStackData;
};
struct BGSInventoryList {
    char events[0x58];
    struct Items : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BGSInventoryItem* begin() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data); }
        BGSInventoryItem* end() const { return empty() ? 0 : static_cast<BGSInventoryItem*>(data) + size; }
        struct Iterator {
            BGSInventoryItem* ptr;
            explicit Iterator(BGSInventoryItem* p) : ptr(p) {}
            BGSInventoryItem& operator*() const { return *ptr; }
            void operator++() { ++ptr; }
            bool operator!=(const Iterator& other) const { return ptr != other.ptr; }
        };
    } DataA;
    float fCachedWeight;
    unsigned hOwner;
    BSReadWriteLock RWLock;
};
class TESObjectREFR {
public:
    struct Methods { void* base[0x8c]; NiAVObject* (*Get3D)(TESObjectREFR*); } *methods;
    char referenceState[0xf0];
    BGSInventoryList* inventoryList;
    ExtraDataList* spExtraList;
    NiAVObject* Get3D() { return methods->Get3D(this); }
};
namespace BGSMod { namespace Attachment { class Mod; } }
typedef BGSMod::Attachment::Mod Mod;
class BSScrapArrayAllocator {
public:
    void* pScrapHeap;
    Mod** pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(0), pBuffer(0), uiAllocSize(0) {}
};
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
struct ScrapMods : BSScrapArrayAllocator, BSTArrayBase {
    ScrapMods() {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, &functor, 6, sizeof(Mod*));
    }
    ~ScrapMods() {
        if (pBuffer) {
            BSScrapArrayAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};
struct CollectMods { ScrapMods& mods; explicit CollectMods(ScrapMods& m) : mods(m) {} };
struct VisitMod { bool& stop; const CollectMods& collect; VisitMod(bool& b, const CollectMods& c) : stop(b), collect(c) {} };
struct VisitMods { const VisitMod& visit; explicit VisitMods(const VisitMod& m) : visit(m) {} };
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(BGSObjectInstanceExtra*, const VisitMods&);
struct ModIterator {
    BGSMod::Attachment::Mod** ptr;
    explicit ModIterator(BGSMod::Attachment::Mod** p) : ptr(p) {}
    BGSMod::Attachment::Mod* operator*() const { return *ptr; }
    ModIterator& operator++() { ++ptr; return *this; }
    bool operator!=(BGSMod::Attachment::Mod** end) const { return ptr != end; }
};

struct RemoveVisual { NiNode*& root; };
extern int lambda_c8558838_operator_call(const RemoveVisual&, Mod*);
static __forceinline void RemoveVisuals(NiNode* root, ScrapMods& amodsToRemove) {
    if (root) {
        const RemoveVisual visit = {root};
        Mod** data = amodsToRemove.pBuffer;
        unsigned count = amodsToRemove.size;
        Mod** begin = count == 0 ? 0 : data;
        Mod** end = count == 0 ? 0 : data + count;
        for (ModIterator it(begin); it != end; ++it) {
            if (lambda_c8558838_operator_call(visit, *it) != 1) break;
        }
    }
}
struct Preview {
    BGSInventoryItem*& item;
    BGSInventoryItem::Stack*& stack;
    int operator()(BGSInventoryItem& entry) const {
        if (entry.pObject && entry.pObject->formType == 0x1d) {
            BGSInventoryItem*& found = item;
            BGSInventoryItem::Stack*& selected = stack;
            const auto checkStack = [&](BGSInventoryItem::Stack& s) -> bool {
                if (s.TestFlag(5)) {
                    found = &entry;
                    selected = &s;
                }
                return !found;
            };
            entry.ForEachStack(checkStack);
        }
        return 1;
    }
};
struct ApplyVisuals {
    NiNode*& root;
    BGSInventoryItem*& preview;
    BGSInventoryItem::Stack*& stack;
    BGSObjectInstanceExtra*& extra;
    bool& hideCore;
    int operator()(BGSInventoryItem& item) const;
};
extern int lambda_fde4714d_operator_call(const ApplyVisuals*, BGSInventoryItem&);
inline int ApplyVisuals::operator()(BGSInventoryItem& item) const { return lambda_fde4714d_operator_call(this, item); }
template<class F> struct ContainerVisitor { BGSInventoryItem& scratch; const F& visit; };
extern void TESContainer_ForEachContainerObject_lambda_c8ab5a56(TESContainer*, const ContainerVisitor<Preview>&);
extern void TESContainer_ForEachContainerObject_lambda_79eb443c(TESContainer*, const ContainerVisitor<ApplyVisuals>&);
inline void VisitContainer(TESContainer* container, const ContainerVisitor<Preview>& v) { TESContainer_ForEachContainerObject_lambda_c8ab5a56(container, v); }
inline void VisitContainer(TESContainer* container, const ContainerVisitor<ApplyVisuals>& v) { TESContainer_ForEachContainerObject_lambda_79eb443c(container, v); }
template<class F>
__forceinline void ForEachItem(TESObjectREFR& ref, const F& visit) {
    if (BGSInventoryList* list = ref.inventoryList) {
        ReadGuard read(list->RWLock);
        for (BGSInventoryList::Items::Iterator it(list->DataA.begin()), end(list->DataA.end()); it != end; ++it) {
            if (visit(*it) != 1) break;
        }
    } else if (TESContainer* container = TESObjectREFR_HasContainer(&ref)) {
        ContainerVisitor<F> v = {BGSInventoryItem_GetScratchItem(), visit};
        VisitContainer(container, v);
    }
}
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cf570
void SyncFurnitureVisualsToInventory(TESObjectREFR& arFurniture, bool abForce3dUpdate, BGSInventoryItem* apTempItemToAdd, bool abHideCore) {
    bool preview = apTempItemToAdd != 0;
    if (apTempItemToAdd) TESObjectREFR_AddTemporaryInventoryItem(&arFurniture, *apTempItemToAdd);
    NiNode* pfurn3d = arFurniture.Get3D() ? arFurniture.Get3D()->IsNode() : 0;
    if (pfurn3d) {
        BGSObjectInstanceExtra* old = static_cast<BGSObjectInstanceExtra*>(arFurniture.spExtraList->Get(0x35));
        if (old) {
            ScrapMods amodsToRemove;
            {
                bool stop = false;
                BGSObjectInstanceExtra_ForEachModIndexData_lambda_ae2713e4(old, VisitMods(VisitMod(stop, CollectMods(amodsToRemove))));
            }
            RemoveVisuals(pfurn3d, amodsToRemove);
        }
    }
    arFurniture.spExtraList->Remove(0x35);
    if (arFurniture.inventoryList && arFurniture.inventoryList->DataA.size) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), sizeof(BGSObjectInstanceExtra), 0, false);
        BGSObjectInstanceExtra* pfurnitureInstanceExtra = mem ? new(mem) BGSObjectInstanceExtra : 0;
        arFurniture.spExtraList->Add(pfurnitureInstanceExtra);
        BGSInventoryItem* ppreviewItem = 0;
        BGSInventoryItem::Stack* ppreviewStack = 0;
        if (preview) {
            Preview find = {ppreviewItem, ppreviewStack};
            ForEachItem(arFurniture, find);
        }
        ApplyVisuals apply = {pfurn3d, ppreviewItem, ppreviewStack, pfurnitureInstanceExtra, abHideCore};
        ForEachItem(arFurniture, apply);
    }
    if (pfurn3d && abForce3dUpdate) {
        NiUpdateData updateData;
        NiAVObject_Update(pfurn3d, updateData);
    }
}
}
}   // namespace ns_PowerArmor_SyncFurnitureVisualsToInventory

// @f4 0x1409cfe60
namespace ns_PowerArmor_LoadGame {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x50 - 0x30];
  IKeywordFormBase keywordBase; // 0x50
  char pad58[0x100 - 0x58];
  ExtraDataList *spExtraList; // 0x100
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char pad108[0x300 - 0x108];
  AIProcess *currentProcess; // 0x300
};
class TESFurniture {
public:
  char pad[0xd8];
  IKeywordFormBase keywordBase; // 0xd8
};
class TESRace;

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const RefHandle BSUntypedPointerHandle_21_5_hNull;

class BSReadWriteLock {
public:
  unsigned state[2];
};
class BaseExtraList {
public:
  void *entries[3];
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self) throw();
extern bool BaseExtraList_RemoveExtra_u_char(BaseExtraList *self, unsigned char acType) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  explicit WriteGuard(BSReadWriteLock &r) throw() : lock(&r) { BSReadWriteLock_LockForWrite(lock); }
  ~WriteGuard() throw() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) throw() {
    WriteGuard write(ExtraRWLock);
    BaseExtraList_RemoveExtra_u_char(&ExtraData, type);
  }
};

extern TESRace *PowerArmor_GetPowerArmorRace() throw();
extern void ExtraDataList_SetPowerArmorRace(ExtraDataList *self, TESRace *pRace) throw();
extern int Actor_GetProcessLevel(const Actor *self) throw();
extern bool AIProcess_Get3DUpdateFlag(const AIProcess *self, int aeFlag) throw();
extern void AIProcess_ClearAll3DUpdateFlags(AIProcess *self) throw();
extern void AIProcess_Set3DUpdateFlag(AIProcess *self, int aeFlag) throw();
extern void TESObjectREFR_Events_RegisterForHit(void *apSink) throw();
extern void TESObjectREFR_Events_RegisterForTriggerEnter(void *apSink) throw();
extern void TESObjectREFR_Events_RegisterForTriggerLeave(void *apSink) throw();
extern bool ExtraDataList_GetPowerArmorHandle(const ExtraDataList *self, RefHandle &arPowerArmorFurnitureHandle) throw();
extern TESFurniture *PowerArmor_GetDefaultFrameFurniture() throw();
extern void ExtraDataList_CreateFurnitureEntryData_IKeywordFormBase_IO_TASK_PRIORITY(ExtraDataList *self, const IKeywordFormBase &arRefrC, int aePriority) throw();

extern BSSpinLock PowerArmor_EventHandlerInstance_SpinLock_OwningThread;
extern unsigned PowerArmor_EventHandlerInstance_uiUseCount;
extern char PowerArmor_EventHandlerInstance[];
extern char PowerArmor_EventHandlerInstance_at_8[];
extern char PowerArmor_EventHandlerInstance_at_10[];
extern Actor *TESObjectREFR_pPlayerRefr;
extern bool ImageSpaceEffectModMenu_UsePowerArmorColor;

static __forceinline NiPointer<TESObjectREFR> GetFurniture(Actor &arWearer) {
  RefHandle hfurniture(BSUntypedPointerHandle_21_5_hNull);
  ExtraDataList_GetPowerArmorHandle(arWearer.spExtraList, hfurniture);
  NiPointer<TESObjectREFR> sp;
  RefManager::GetSmartPointer(hfurniture, sp);
  return sp;
}
namespace PowerArmor {
// src: PC_PDB_2019 0x1409cfe60
void LoadGame(Actor &arWearer) {
  ExtraDataList_SetPowerArmorRace(arWearer.spExtraList, PowerArmor_GetPowerArmorRace());
  if (arWearer.currentProcess) {
    int flags = 0x500;
    if (Actor_GetProcessLevel(&arWearer) <= 1 && !AIProcess_Get3DUpdateFlag(arWearer.currentProcess, 0x400))
      flags = 0x520;
    AIProcess_ClearAll3DUpdateFlags(arWearer.currentProcess);
    AIProcess_Set3DUpdateFlag(arWearer.currentProcess, flags);
  }
  {
    BSAutoLock<BSSpinLock> lock(PowerArmor_EventHandlerInstance_SpinLock_OwningThread);
    if (!PowerArmor_EventHandlerInstance_uiUseCount) {
      TESObjectREFR_Events_RegisterForHit(PowerArmor_EventHandlerInstance);
      TESObjectREFR_Events_RegisterForTriggerEnter(PowerArmor_EventHandlerInstance_at_8);
      TESObjectREFR_Events_RegisterForTriggerLeave(PowerArmor_EventHandlerInstance_at_10);
    }
    ++PowerArmor_EventHandlerInstance_uiUseCount;
  }
  NiPointer<TESObjectREFR> spfurnitureRef = GetFurniture(arWearer);
  if (spfurnitureRef.ptr) {
    spfurnitureRef.ptr->spExtraList->Remove(0x35);
    ExtraDataList_CreateFurnitureEntryData_IKeywordFormBase_IO_TASK_PRIORITY(arWearer.spExtraList, spfurnitureRef.ptr->keywordBase, 0);
  } else if (PowerArmor_GetDefaultFrameFurniture()) {
    TESFurniture *pfurniture = PowerArmor_GetDefaultFrameFurniture();
    ExtraDataList_CreateFurnitureEntryData_IKeywordFormBase_IO_TASK_PRIORITY(arWearer.spExtraList, *(pfurniture ? &pfurniture->keywordBase : 0), 0);
  }
  if (&arWearer == TESObjectREFR_pPlayerRefr)
    ImageSpaceEffectModMenu_UsePowerArmorColor = true;
}
} // namespace PowerArmor
}   // namespace ns_PowerArmor_LoadGame

// @f4 0x1409d0050
namespace ns_PowerArmor_Update {
class HandleManager;
class NiAVObject;
class TESObjectREFR;

enum SEX
{
    kMale = 0,    // names guessed
    kFemale = 1
};

// Only the values this function uses; names guessed.
enum PROCESS_TYPE
{
    kProcessMiddleHigh = 1,  // the process levels below the highest start here
    kProcessValue4 = 4       // meaning unknown
};

enum IO_TASK_PRIORITY
{
    kIOPriority7 = 7  // meaning unknown
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess (slot 1, called when the count reaches zero)

    long uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

extern const unsigned int BSUntypedPointerHandle_21_5_hNull;  // the value of an empty handle

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(BSUntypedPointerHandle_21_5_hNull) {}

    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 here).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)arspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;  // +00 guess
    unsigned int uiLockCount;     // +04 guess
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;  // guess
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;      // +08
    unsigned short usFlags;  // +10
    unsigned char cEtype;    // +12
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;      // +00 guess
    uint64_t uiUnknown08;    // meaning unknown
    uint64_t uiUnknown10;    // meaning unknown
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;  // +00
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool HasExtra(unsigned char aucType) const;
    BSExtraData* GetExtraData(unsigned char aucType) const;
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& arhHandle) const;
    char GetPowerArmorState() const;

    BaseExtraList ExtraData;      // +08
    BSReadWriteLock ExtraRWLock;  // +20
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool HasAnimationGraphManager() const;
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint64_t uiUnknown08;  // meaning unknown (the constructor clears it)
    uint64_t uiUnknown10;  // meaning unknown (the constructor clears it)
};

// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// 8 bytes: a small array of two of them has a 16-byte local buffer.
struct SubgraphHandle
{
    uint64_t uiValue;  // meaning unknown
};

// Destroyed by DestroyPagedQueue; the constructor points +08 at +00.
struct PagedQueue
{
    void* pHead;           // +00 guess
    void* pTailLink;       // +08 guess: the address of the last link, pHead while empty
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint32_t uiUnknown30;  // meaning unknown
};

// Extra data type 0xCE. Layout from its constructor and destructor.
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    bool IsFinishedLoading();

    BSTArray<BSTSmallArray<SubgraphHandle, 2> > SubgraphsA;  // +30 guess: name
    PagedQueue QueueA;                              // +48 guess: name
    PagedQueue QueueB;                              // +80 guess: name
    PagedQueue QueueC;                              // +B8 guess: name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayA;             // +F0 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayB;             // +110 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayC;             // +130 guess: element type and name
    unsigned int uiUnknown150;                                // meaning unknown
    bool bUnknown154;                                         // meaning unknown (the destructor tests it)
    bool bUnknown155;                                         // meaning unknown (the destructor tests it)
    bool bUnknown156;                                         // set once the preload has finished; meaning guessed
};

class QueuedFile
{
public:
    bool GetAllChildrenFinished() const;
};

// Extra data type 0xCD; class name guessed (its vtable sits next to ExtraAnimGraphPreload's).
class ExtraPowerArmorPreload : public BSExtraData
{
public:
    QueuedFile* pQueuedFile;  // +18 guess
    bool bQueuedAddons;       // +20 guess: set once the armor addons were queued
};

class TESPackage
{
public:
    bool IsInterruptPackage();
};

class ActorPackageData;

class ActorPackage
{
public:
    BSSpinLock PackageLock;                         // +00
    TESPackage* pPackage;                           // +08
    ActorPackageData* pData;                        // +10
    BSPointerHandle<TESObjectREFR> hTarget;         // +18
    int iCurrentProcedureIndex;                     // +1C
    float fPackageStartTime;                        // +20
    unsigned int iModifiedPackageFlag;              // +24
    unsigned short iModifiedInterruptFlag;          // +28
    unsigned char ucActorPackageFlags;              // +2A
    unsigned char ucPreferredSpeed;                 // +2B
};

class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class Actor;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;

class AIProcess
{
public:
    bool AreInitialSubGraphsLoaded(const Actor& arActor, IO_TASK_PRIORITY aePriority) const;
    unsigned short GetAll3DUpdateFlags() const;

    MiddleLowProcessData* pMiddleLow;                       // +00
    MiddleHighProcessData* pMiddleHigh;                     // +08
    HighProcessData* pHigh;                                 // +10
    ActorPackage CurrentPackage;                            // +18
    float fHourLastProcessed;                               // +48
    float fTimeAdjustmentsMade;                             // +4C
    unsigned int iDateLastProcessed;                        // +50
    CachedValues* pCachedValues;                            // +58
    int iNumberItemsActivate;                               // +60
    BSSimpleList<ObjectstoAcquire*> ObjectList;             // +68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;      // +78
    ObjectstoAcquire* pAcquireObject;                       // +88
    ObjectstoAcquire* pSavedAcquireObject;                  // +90
    float fEssentialDownTimer;                              // +98
    float fDeathTime;                                       // +9C
    float fTrackedDamage;                                   // +A0
    TESBoundObject* pItemBeingUsed;                         // +A8
    AITimer fCombatDelayTimer;                              // +B0
    BSPointerHandle<TESObjectREFR> hFollowTarget;           // +B8
    BSPointerHandle<TESObjectREFR> hTarget;                 // +BC
    BSPointerHandle<TESObjectREFR> hGenericLocation;        // +C0
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;  // +C4
    BGSListForm* pTargetFormList;                           // +C8
    unsigned int CurrentSpeakingTopicID;                    // +D0
    BSPointerHandle<TESObjectREFR> hPatrolLocation;         // +D4
    BSPointerHandle<TESObjectREFR> hIdleTarget;             // +D8
    short sFormListNumb;                                    // +DC
    unsigned char ucLowProcessFlags;                        // +DE
    unsigned char ucProcessLevel;                           // +DF
};

class TESForm
{
public:
    virtual ~TESForm();
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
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
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* SourceFiles;                // +08 (a TESFileContainer)
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual NiAVObject* Get3D() const;      // slot 0x460
    virtual NiAVObject* UnknownVirtual468();  // returns the loaded 3D, like Get3D
    virtual bool UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual float UnknownVirtual30();  // Actor reads it from its process

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // state bits; meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void DrawWeaponMagicHands(bool abDraw);  // slot 0x648

    bool IsRunning() const;
    SEX GetSex() const;
    void StopMoving(float afDelay);
    void InitiateClearPowerArmorExit();

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class PlayerCharacter : public Actor
{
};

extern Actor* TESObjectREFR_pPlayerRefr;            // the player (guess)
extern PlayerCharacter* pPlayer_2;  // the player character singleton

extern SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning;
extern SettingT<INISettingCollection> PowerArmor_bPreloadPAExit;  // the INI setting bPreloadPAExit:GamePlay

namespace
{
// Member names guessed: the sex picks the addon models; the flag stays set when every addon was queued.
class QueueAddonsFunctor
{
public:
    explicit QueueAddonsFunctor(SEX aeSex) : eSex(aeSex), bAllQueued(true) {}

    SEX eSex;
    bool bAllQueued;
};
}

// `anonymous namespace'::ForEachArmorAddonToBeReequipped<`anonymous namespace'::QueueAddonsFunctor>
void ForEachArmorAddonToBeReequipped_SetAddonTextureDegradeFunctor(Actor& arActor, QueueAddonsFunctor& arFunctor);

namespace PowerArmor
{
void DrainPlayerBattery(float afAmount);
bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appBlocker);
void PreloadSwitchFromPowerArmor(Actor& arWearer, TESObjectREFR& arFurniture);
void SwitchFromPowerArmorFurnitureLoaded(Actor& arWearer, PROCESS_TYPE aeProcess);
void SwitchFromPowerArmorActorLoaded(Actor& arWearer, PROCESS_TYPE aeProcess);
void DoActorToFurnitureSwap(Actor& arWearer, TESObjectREFR& arFurniture, PROCESS_TYPE aeProcess);
void Update(Actor& arWearer, float afDelta);
}

// src: PC_PDB_2019 0x1409d0050
void PowerArmor::Update(Actor& arWearer, float afDelta)
{
    if (&arWearer == TESObjectREFR_pPlayerRefr && arWearer.IsRunning())
        DrainPlayerBattery(fPowerArmorPowerDrainPerSecondRunning.uValue.f * afDelta);

    BSPointerHandle<TESObjectREFR> hArmorFurniture;
    if (!arWearer.spExtraList.pPtr->GetPowerArmorHandle(hArmorFurniture))
        return;

    NiPointer<TESObjectREFR> sparmorFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hArmorFurniture, sparmorFurniture);
    if (!sparmorFurniture)
        return;

    ExtraAnimGraphPreload* pPreload;
    {
        ExtraDataList* pExtraList = arWearer.spExtraList.pPtr;
        BSAutoReadLock lock(&pExtraList->ExtraRWLock);
        pPreload = static_cast<ExtraAnimGraphPreload*>(pExtraList->ExtraData.GetExtraData(0xCE));
    }

    char cState = arWearer.spExtraList.pPtr->GetPowerArmorState();
    if (cState >= 3 && (int)((arWearer.uiUnknown0C >> 1) & 7) >= 3)
    {
        arWearer.DrawWeaponMagicHands(false);
    }
    else if (cState >= 3 && static_cast<ActorState&>(arWearer).UnknownVirtual30() > 5.0f)
    {
        arWearer.StopMoving(1.0f);
    }
    else if (cState == 3)
    {
        if (sparmorFurniture->UnknownVirtual468())
            SwitchFromPowerArmorFurnitureLoaded(arWearer, kProcessValue4);
    }
    else if (cState == 5)
    {
        if (!pPreload && arWearer.UnknownVirtual468() && arWearer.HasAnimationGraphManager()
            && !(arWearer.uiUnknown0C & 0xC0000)
            && (&arWearer != TESObjectREFR_pPlayerRefr || pPlayer_2->UnknownVirtual470()))
        {
            AIProcess* pProcess = arWearer.pCurrentProcess;
            if (pProcess && pProcess->AreInitialSubGraphsLoaded(arWearer, kIOPriority7)
                && (pProcess->ucProcessLevel >= kProcessMiddleHigh || !pProcess->GetAll3DUpdateFlags()))
            {
                if (&arWearer == TESObjectREFR_pPlayerRefr || IsExitLocationClear(arWearer, 0))
                {
                    SwitchFromPowerArmorActorLoaded(arWearer, kProcessValue4);
                }
                else if (arWearer.pCurrentProcess)
                {
                    TESPackage* pPackage = arWearer.pCurrentProcess->CurrentPackage.pPackage;
                    if (!pPackage || !pPackage->IsInterruptPackage())
                        arWearer.InitiateClearPowerArmorExit();
                }
            }
        }
    }
    else if (cState == 4)
    {
        if (!pPreload || pPreload->IsFinishedLoading())
        {
            if (pPreload)
                pPreload->bUnknown156 = true;
            DoActorToFurnitureSwap(arWearer, *sparmorFurniture, kProcessValue4);
        }
    }

    if (PowerArmor_bPreloadPAExit.uValue.b && &arWearer == TESObjectREFR_pPlayerRefr && arWearer.spExtraList.pPtr->GetPowerArmorState() == 2)
    {
        if (arWearer.spExtraList.pPtr->HasExtra(0xCE))
        {
            ExtraPowerArmorPreload* pArmorPreload =
                static_cast<ExtraPowerArmorPreload*>(arWearer.spExtraList.pPtr->GetExtraData(0xCD));
            if (pArmorPreload && pArmorPreload->pQueuedFile && !pArmorPreload->bQueuedAddons
                && pArmorPreload->pQueuedFile->GetAllChildrenFinished())
            {
                QueueAddonsFunctor degradeFunctor(arWearer.GetSex());
                ForEachArmorAddonToBeReequipped_SetAddonTextureDegradeFunctor(arWearer, degradeFunctor);
                if (degradeFunctor.bAllQueued)
                    pArmorPreload->bQueuedAddons = true;
            }
        }
        else
        {
            PreloadSwitchFromPowerArmor(arWearer, *sparmorFurniture);
        }
    }
}
}   // namespace ns_PowerArmor_Update

// @f4 0x1409d21b0
namespace ns_PowerArmor_EventHandler_ProcessEvent_TESHitEvent_BSTEventSource_TESHitEvent {
enum BSEventNotifyControl
{
    BSEventNotifyControl_Continue = 0
};

class BGSBodyPartData;

// src: PC_PDB_2019 (ActorValueInfo)
class ActorValueInfo
{
public:
    char pad_0000[0x170];
    int eAVType;   // 0x170
};

// The actor value singleton; only the health entry is read here.  src: PC_PDB_2019 (ActorValue)
class ActorValue
{
public:
    char pad_0000[0xd8];
    ActorValueInfo* pHealth;   // 0xd8
};

// src: PC_PDB_2019 (BGSBodyPart)
class BGSBodyPart
{
public:
    struct PART_DATA
    {
        ActorValueInfo* pActorValue;   // 0x100
        char pad_0008[0xe];
        unsigned char cHealthPercent;  // 0x116
    };

    char pad_0000[0x100];
    PART_DATA Data;   // 0x100
};

// src: PC_PDB_2019 (TBO_InstanceData)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    volatile long uiRefCount;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstance)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
            delete pData;
    }

    TESForm* pObject;                   // 0x00
    TBO_InstanceData* spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
template <class T> class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

class TESObjectWEAP : public TESForm
{
};

// src: PC_PDB_2019 (HitData)
class HitData
{
public:
    char pad_0000[0x40];
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;          // 0x40
    unsigned int uiPad44;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;  // 0x48
    unsigned int uiPad4C;
    void* pUnk50;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                                     // 0x58
    char pad_0068[0x28];
    float fHealthDamage;                                                          // 0x90
    float fUnk94;
    float fUnk98;
    float fLimbDamage;                                                            // 0x9c
    char pad_00a0[0x30];
    int eDamageLimb;                                                              // 0xd0
    char pad_00d4[0xc];
};

// src: PC_PDB_2019 (TESHitEvent)
class TESHitEvent
{
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;

    HitData kHitData;           // 0x00
    char pad_00e0[0x20];
    bool bUsesHitData;          // 0x100
};

// src: PC_PDB_2019 (Explosion)
class Explosion
{
public:
    struct ExplodedLimb
    {
        int eLimb;          // 0x00
        char pad_0004[0x14];
    };

    const BSTArray<ExplodedLimb, BSTArrayHeapAllocator>* GetAffectedLimbArray(TESObjectREFR* apRef);
};

// Walks the limbs an explosion hit.  src: PC_PDB_2019 (BSTArray iterator)
struct ExplodedLimbIterator
{
    ExplodedLimbIterator(const Explosion::ExplodedLimb* apLimb) : pLimb(apLimb) {}
    ExplodedLimbIterator(const ExplodedLimbIterator& arOther) : pLimb(arOther.pLimb) {}
    const Explosion::ExplodedLimb& operator*() const { return *pLimb; }
    ExplodedLimbIterator& operator++()
    {
        ++pLimb;
        return *this;
    }
    bool operator!=(const ExplodedLimbIterator& arOther) const { return pLimb != arOther.pLimb; }

    const Explosion::ExplodedLimb* pLimb;
};

// src: PC_PDB_2019 (BGSBodyPartData)
class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(int aeLimb) const;   // GetBodyPart
};

// The actor calls of this handler.  src: PC_PDB_2019 (Actor)
class PowerArmorActor : public Actor
{
public:
    BGSBodyPartData* Actor_GetBodyPartData() const;                                                          // GetBodyPartData
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;                                         // GetUnarmedWeapon
    void Actor_ModActorValue_ACTOR_VALUE_MODIFIER_ActorValueInfo_float_Actor(int aeModifier, const ActorValueInfo& arInfo, float afDelta, Actor* apCause);   // ModActorValue
};

// src: PC_PDB_2019 (ActorValueOwner, slots 0-3)
class ActorValueReader
{
public:
    virtual ~ActorValueReader();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (IKeywordFormBase, slot 1)
class KeywordFormReader
{
public:
    virtual ~KeywordFormReader();
    virtual bool HasKeyword(const void* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (NiPointer)
template <class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESObjectREFR, slot 180)
class ExplosionCastable
{
public:
    virtual void unresolved_vfunc_0();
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
    virtual void unresolved_vfunc_12();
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
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual void unresolved_vfunc_140();
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual Explosion* AsExplosion();
};


class HandleManager;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the pointer when the handle is stale. The game compiles this template member out of
    // line in every file that uses it, and this handler depends on its body being visible: the compiler can then see
    // what the call does with arSmartPointer, and that decides which registers hold the two references below and
    // where they are read again. The body follows the game's function but is not checked byte for byte here.
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
                arSmartPointer = 0;
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};
// src: PC_PDB_2019 (BSTSingletonImplicit)
template <class T> class BSTSingletonImplicit
{
public:
    static T& QInstance();
};
const void* PowerArmor_GetPreventArmorDamageKeyword();                // the keyword that keeps power armor from taking damage
void* ExtraDataList_GetPowerArmorRace(const void* apExtra);   // ExtraDataList::GetPowerArmorRace
// src: PC_PDB_2019 (BGSEntryPoint); the two entry points this handler runs keep their numbers as names
class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        ENTRY_POINT_4 = 4,
        ENTRY_POINT_115 = 0x73
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};
namespace PowerArmor
{
BGSBodyPart* GetInternalBodyPartForDamage(Actor* apActor, BGSBodyPart* apBodyPart);
}
namespace
{
void DamageExternalLimb(Actor& arActor, const HitData& arHitData, BGSBodyPart& arPart);
}

extern TESObjectWEAP* pDefaultUnarmedWeapon_2;   // the default unarmed weapon

namespace PowerArmor
{
class EventHandler
{
public:
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*);
};
}

// src: PC_PDB_2019 0x1409d21b0
BSEventNotifyControl PowerArmor::EventHandler::ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*)
{
    bool bPreventsDamage = false;
    TESObjectREFR* pTarget = arEvent.GetTarget();
    if (!pTarget || !ExtraDataList_GetPowerArmorRace(pTarget->spExtraList.pPtr) || !arEvent.bUsesHitData)
        return BSEventNotifyControl_Continue;

    PowerArmorActor* pActor = pTarget->cFormType == 0x41 ? static_cast<PowerArmorActor*>(pTarget) : nullptr;
    if (pActor)
    {
        NiPointer<TESObjectREFR> spsourceRef;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSource = arEvent.kHitData.hSourceRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hSource, spsourceRef);
        Explosion* pExplosion = spsourceRef.m_pObject ? reinterpret_cast<ExplosionCastable*>(spsourceRef.m_pObject)->AsExplosion() : nullptr;

        bPreventsDamage = reinterpret_cast<KeywordFormReader*>(static_cast<IKeywordFormBase*>(pTarget))->HasKeyword(PowerArmor_GetPreventArmorDamageKeyword(), nullptr);

        if (pExplosion)
        {
            BGSBodyPartData* pBodyPartData = pActor->Actor_GetBodyPartData();
            const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>* pLimbs = pExplosion->GetAffectedLimbArray(pActor);
            if (pBodyPartData && pLimbs)
            {
                ExplodedLimbIterator kIter(pLimbs->size == 0 ? 0 : static_cast<const Explosion::ExplodedLimb*>(pLimbs->data));
                ExplodedLimbIterator kEnd(pLimbs->size == 0 ? 0 : static_cast<const Explosion::ExplodedLimb*>(pLimbs->data) + pLimbs->size);
                for (; kIter != kEnd; ++kIter)
                {
                    BGSBodyPart* pBodyPart = pBodyPartData->GetBodyPart((*kIter).eLimb);
                    BGSBodyPart* pInternalPart = PowerArmor::GetInternalBodyPartForDamage(pActor, pBodyPartData->GetBodyPart((*kIter).eLimb));
                    if (pInternalPart)
                    {
                        ActorValueInfo* pActorValue = pInternalPart->Data.pActorValue;
                        if (pActorValue && pActorValue->eAVType == 5)
                        {
                            float fDamage = arEvent.kHitData.fHealthDamage;
                            if (fDamage > 0.0f)
                            {
                                unsigned char cHealthPercent = pInternalPart->Data.cHealthPercent;
                                ActorValue& rActorValues = BSTSingletonImplicit<ActorValue>::QInstance();
                                float fBaseHealth = reinterpret_cast<ActorValueReader*>(static_cast<ActorValueOwner*>(pActor))->GetBaseActorValue(*rActorValues.pHealth);
                                float fconditionPercent = fDamage / (fBaseHealth * (cHealthPercent * 0.01f)) * 100.0f;

                                TESObjectREFR* pCause = arEvent.GetCause();
                                Actor* pSourceActor = nullptr;
                                if (pCause)
                                    pSourceActor = pCause->cFormType == 0x41 ? static_cast<Actor*>(pCause) : nullptr;
                                BGSObjectInstance causeInstance(pCause, nullptr);
                                BGSObjectInstance unarmedInstance(pSourceActor ? static_cast<PowerArmorActor*>(pSourceActor)->Actor_GetUnarmedWeapon() : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon_2, nullptr));
                                const BGSObjectInstance* pWeapon = arEvent.kHitData.Weapon.pObject ? &arEvent.kHitData.Weapon : &unarmedInstance;
                                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_4, pActor, &causeInstance, pWeapon, &fconditionPercent);
                                if (pSourceActor)
                                {
                                    BGSObjectInstance targetInstance(pActor, nullptr);
                                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_115, pSourceActor, &targetInstance, pWeapon, &fconditionPercent);
                                }
                                pActor->Actor_ModActorValue_ACTOR_VALUE_MODIFIER_ActorValueInfo_float_Actor(2, *pActorValue, -fconditionPercent, pSourceActor);
                            }
                        }
                    }
                    else if (!bPreventsDamage)
                    {
                        DamageExternalLimb(*pActor, arEvent.kHitData, *pBodyPart);
                    }
                }
            }
        }
        else
        {
            int eLimb = arEvent.kHitData.eDamageLimb;
            if (eLimb != 17 && eLimb != -1)
            {
                BGSBodyPartData* pBodyPartData = pActor->Actor_GetBodyPartData();
                BGSBodyPart* pBodyPart = pBodyPartData ? pBodyPartData->GetBodyPart(eLimb) : nullptr;
                BGSBodyPart* pInternalPart = PowerArmor::GetInternalBodyPartForDamage(pActor, pBodyPart);
                if (pInternalPart)
                {
                    ActorValueInfo* pActorValue = pInternalPart->Data.pActorValue;
                    if (pActorValue && pActorValue->eAVType == 5)
                    {
                        float flimbDamage = arEvent.kHitData.fLimbDamage;
                        const BGSObjectInstance& rHitWeapon = arEvent.kHitData.Weapon;
                        NiPointer<Actor> spaggressor;
                        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor = arEvent.kHitData.hAggressor;
                        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hAggressor, spaggressor);
                        Actor* pAggressor = spaggressor.m_pObject;
                        BGSObjectInstance aggressorInstance(pAggressor, nullptr);
                        BGSObjectInstance unarmedInstance(pAggressor ? static_cast<PowerArmorActor*>(pAggressor)->Actor_GetUnarmedWeapon() : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon_2, nullptr));
                        const BGSObjectInstance* pWeapon = rHitWeapon.pObject ? &rHitWeapon : &unarmedInstance;
                        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_4, pActor, &aggressorInstance, pWeapon, &flimbDamage);
                        if (Actor* pAggressorRef = spaggressor.m_pObject)
                        {
                            BGSObjectInstance targetInstance(pActor, nullptr);
                            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_115, pAggressorRef, &targetInstance, pWeapon, &flimbDamage);
                        }
                        pActor->Actor_ModActorValue_ACTOR_VALUE_MODIFIER_ActorValueInfo_float_Actor(2, *pActorValue, -flimbDamage, spaggressor.m_pObject);
                    }
                }
                else if (pBodyPart && !bPreventsDamage)
                {
                    DamageExternalLimb(*pActor, arEvent.kHitData, *pBodyPart);
                }
            }
        }
        return BSEventNotifyControl_Continue;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_PowerArmor_EventHandler_ProcessEvent_TESHitEvent_BSTEventSource_TESHitEvent

// @f4 0x1409d3700
namespace ns_lambda_14c69e20_operator_call {
struct NiNode : NiAVObject {};

struct NiUpdateData {
    float time;
    void* parent;
    void* camera;
    uint32_t flags;

    NiUpdateData() : time(0.0f), parent(0), camera(0), flags(0) {}
};

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
};

struct TESForm {
    const void* vfptr;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool TestFlag(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }
    bool IsDeleted() const { return TestFlag(5); }
};

struct TESBoundObject : TESForm {};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
    char pad[0xC2 - sizeof(TESForm)];
    uint8_t targetType;
};
}
}

struct ExtraDataList;
struct BSExtraData {
    BSExtraData(uint8_t extraType) : next(0), flags(0), type(extraType) {}
    virtual void Unk_00();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra() : BSExtraData(0x35), data(0) {}
    void* data;
    char pad[8];
};
struct TBO_InstanceData;

struct LoadedRefData {
    char pad[0x168];
    char furnitureData[8];
};

struct TESObjectREFR {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual NiNode* Get3D() const;
    char pad[0xE0 - 8];
    LoadedRefData* loadedData;
    char pad2[0x100 - 0xE8];
    ExtraDataList* extraList;
};

struct ItemEntry {
    TESForm* item;
    uint32_t count;
};

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    ItemEntry* begin() { return empty() ? 0 : static_cast<ItemEntry*>(allocator.data); }
    ItemEntry* end() { return empty() ? 0 : static_cast<ItemEntry*>(allocator.data) + base.size; }
};

struct BGSConstructibleObject : TESForm {
    char pad[0x50 - sizeof(TESForm)];
    ItemArray* requiredItems;
    char pad2[8];
    TESForm* createdItem;
};

extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList* self, unsigned char acType);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern unsigned int BGSObjectInstanceExtra_RemoveMod(BGSObjectInstanceExtra* self, BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);
extern void NiAVObject_Update(NiAVObject* self, NiUpdateData& arData);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);
extern bool TESObjectREFR_IsFurniture(TESObjectREFR* self);
extern void* operator_new(unsigned __int64 aSize);
extern BSExtraData* ExtraDataList_AddExtra(ExtraDataList* self, BSExtraData* apExtra);
extern void BGSObjectInstanceExtra_AddMod(BGSObjectInstanceExtra* self, BGSMod::Attachment::Mod* arNewMod, unsigned char ucAttachIndex, unsigned char aucRank, bool abRemoveInvalidMods);
extern bool BGSMod_Attachment_Mod_TryAttach3DRecurse(BGSMod::Attachment::Mod* self, NiNode* apRoot, const char* apSuffix, const TBO_InstanceData* apBaseInstanceData);
extern bool PowerArmor_IsPowerArmorBattery(const TESBoundObject* apItemData);

struct FurnitureClosure {
    BGSMod::Attachment::Mod** mod;
    bool* bFlag;
};
struct RootClosure {
    NiNode** root;
};
struct ScrapMods;
struct ModsClosure {
    BGSConstructibleObject** form;
    ScrapMods* mods;
    ModsClosure(BGSConstructibleObject** f, ScrapMods* m) : form(f), mods(m) {}
};
struct FlagClosure {
    bool* found;
    const ModsClosure* inner;
    FlagClosure(bool* f, const ModsClosure& i) : found(f), inner(&i) {}
};
struct OuterClosure {
    const FlagClosure* inner;
    explicit OuterClosure(const FlagClosure& i) : inner(&i) {}
};
struct AddClosure {
    BGSMod::Attachment::Mod** mod;
    bool* bfound;
    TESBoundObject* pconstructObject;
    bool* bBattery;
    TESObjectREFR* ref;
    bool* bneedToAddMod;
    ScrapMods* mods;
    AddClosure(BGSMod::Attachment::Mod** m, bool* f, TESBoundObject* o, bool* b, TESObjectREFR* r, bool* n, ScrapMods* s)
        : mod(m), bfound(f), pconstructObject(o), bBattery(b), ref(r), bneedToAddMod(n), mods(s) {}
};
struct AddFlagClosure {
    bool* bStop;
    const AddClosure* inner;
    AddFlagClosure(bool* s, const AddClosure& i) : bStop(s), inner(&i) {}
};
struct AddOuterClosure {
    const AddFlagClosure* inner;
    explicit AddOuterClosure(const AddFlagClosure& i) : inner(&i) {}
};
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(BGSObjectInstanceExtra* self, const OuterClosure& fn);
extern int lambda_c8558838_operator_call(RootClosure* self, BGSMod::Attachment::Mod* mod);
extern void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(char* self, FurnitureClosure* fn);
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(BGSObjectInstanceExtra* self, const AddOuterClosure& fn);

struct ScrapMods {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    ScrapMods() {
        allocator.allocator = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~ScrapMods() {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

struct ModIterator {
    BGSMod::Attachment::Mod** ptr;
    explicit ModIterator(BGSMod::Attachment::Mod** p) : ptr(p) {}
    BGSMod::Attachment::Mod* operator*() const { return *ptr; }
    ModIterator& operator++() { ++ptr; return *this; }
    bool operator!=(BGSMod::Attachment::Mod** end) const { return ptr != end; }
};

struct Closure {
    TESBoundObject* pconstructObject;
    TESObjectREFR* ref;
    bool* bFound;
    bool* bRemove;
    bool* bNeedCheck;
    bool* bBattery;
};

// src: PC_PDB_2019 0x1409d3700
int lambda_14c69e20_operator_call(Closure* self, TESForm* apForm)
{
    if (apForm && apForm->formType == 0x8F && !apForm->IsDeleted()) {
        BGSConstructibleObject* pconstructObject = static_cast<BGSConstructibleObject*>(apForm);
        ItemArray* items = pconstructObject->requiredItems;
        if (items) {
            ItemEntry* it = items->begin();
            if (it != items->end()) {
                TESForm* first = it->item;
                if (first && first->formID == self->pconstructObject->formID) {
                    if (pconstructObject->createdItem && pconstructObject->createdItem->formType == 0x90) {
                        ExtraDataList* extraList = self->ref->extraList;
                        BGSObjectInstanceExtra* extra = static_cast<BGSObjectInstanceExtra*>(ExtraDataList_GetExtraData(extraList, 0x35));
                        *self->bFound = true;
                        if (*self->bRemove) {
                            if (extra) {
                                ScrapMods modsToRemoveA;
                                {
                                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&modsToRemoveA.allocator);
                                    BSTArrayBase_InitialReserve(&modsToRemoveA.base, functor, 1, 8);
                                }
                                {
                                    bool bfoundAttachMatch = false;
                                    BGSObjectInstanceExtra_ForEachModIndexData_lambda_60a61ec4(extra, OuterClosure(FlagClosure(&bfoundAttachMatch, ModsClosure(&pconstructObject, &modsToRemoveA))));
                                }
                                if (modsToRemoveA.base.size > 0) {
                                    BGSMod::Attachment::Mod* modToRemoveA = *static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                    BGSObjectInstanceExtra_RemoveMod(extra, modToRemoveA, 0xFF);
                                    NiNode* p3D = self->ref->Get3D();
                                    if (p3D) {
                                        NiNode* root = p3D;
                                        RootClosure rc = { &root };
                                        BGSMod::Attachment::Mod** mData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                        uint32_t mCount = modsToRemoveA.base.size;
                                        BGSMod::Attachment::Mod** mBegin = mCount == 0 ? 0 : mData;
                                        BGSMod::Attachment::Mod** mEnd = mCount == 0 ? 0 : mData + mCount;
                                        for (ModIterator m(mBegin); m != mEnd; ++m) {
                                            if (lambda_c8558838_operator_call(&rc, *m) != 1)
                                                break;
                                        }
                                        NiUpdateData updateData;
                                        NiAVObject_Update(p3D, updateData);
                                    }
                                }
                            }
                        } else {
                            BGSMod::Attachment::Mod* pconstructedMod = static_cast<BGSMod::Attachment::Mod*>(pconstructObject->createdItem);
                            if (pconstructedMod->targetType == 0x1D) {
                                TESObjectREFR* ref = self->ref;
                                if (ref->loadedData && TESObjectREFR_IsFurniture(ref)) {
                                    FurnitureClosure fc = { &pconstructedMod, self->bNeedCheck };
                                    BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c7ee205f(self->ref->loadedData->furnitureData, &fc);
                                }
                                if (*self->bNeedCheck) {
                                    bool bneedToAddMod = true;
                                    if (extra) {
                                        bool bfoundAttachMatch = false;
                                        ScrapMods modsToRemoveA;
                                        {
                                            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&modsToRemoveA.allocator);
                                            BSTArrayBase_InitialReserve(&modsToRemoveA.base, functor, 1, 8);
                                        }
                                        {
                                            bool bStop = false;
                                            BGSObjectInstanceExtra_ForEachModIndexData_lambda_e8c66abf(extra, AddOuterClosure(AddFlagClosure(&bStop, AddClosure(&pconstructedMod, &bfoundAttachMatch, self->pconstructObject, self->bBattery, self->ref, &bneedToAddMod, &modsToRemoveA))));
                                        }
                                        if (modsToRemoveA.base.size) {
                                            NiNode* p3D = self->ref->Get3D();
                                            if (p3D) {
                                                RootClosure rc = { &p3D };
                                                BGSMod::Attachment::Mod** mData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                                uint32_t mCount = modsToRemoveA.base.size;
                                                BGSMod::Attachment::Mod** mBegin = mCount == 0 ? 0 : mData;
                                                BGSMod::Attachment::Mod** mEnd = mCount == 0 ? 0 : mData + mCount;
                                                for (ModIterator m(mBegin); m != mEnd; ++m) {
                                                    if (lambda_c8558838_operator_call(&rc, *m) != 1)
                                                        break;
                                                }
                                            }
                                            BGSMod::Attachment::Mod** rData = static_cast<BGSMod::Attachment::Mod**>(modsToRemoveA.allocator.data);
                                            uint32_t rCount = modsToRemoveA.base.size;
                                            BGSMod::Attachment::Mod** rBegin = rCount == 0 ? 0 : rData;
                                            BGSMod::Attachment::Mod** rEnd = rCount == 0 ? 0 : rData + rCount;
                                            for (ModIterator m(rBegin); m != rEnd; ++m)
                                                BGSObjectInstanceExtra_RemoveMod(extra, *m, 0xFF);
                                        }
                                    } else {
                                        void* mem = operator_new(0x28);
                                        extra = mem ? new (mem) BGSObjectInstanceExtra() : 0;
                                        ExtraDataList_AddExtra(self->ref->extraList, extra);
                                    }
                                    if (bneedToAddMod) {
                                        BGSObjectInstanceExtra_AddMod(extra, pconstructedMod, 0, 1, true);
                                        NiNode* p3D = self->ref->Get3D();
                                        if (p3D) {
                                            BGSMod_Attachment_Mod_TryAttach3DRecurse(pconstructedMod, p3D, 0, 0);
                                            if (PowerArmor_IsPowerArmorBattery(self->pconstructObject))
                                                *self->bBattery = true;
                                            NiUpdateData updateData;
                                            NiAVObject_Update(p3D, updateData);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return !*self->bFound;
}
}   // namespace ns_lambda_14c69e20_operator_call

// @f4 0x1409d5000
namespace ns_lambda_9e61a92d_operator_call {
class BSExtraData;
class TBO_InstanceData;
class BGSMod;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    void* pHead;
    void* pTail;
    void* pFlags;
};

enum { EXTRA_OBJECT_INSTANCE = 0x35 };

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraLock);
        return List.GetExtraData(aeType);
    }
    void* vtable;
    BaseExtraList List;
    BSReadWriteLock ExtraLock;
};

class BGSBipedObjectForm
{
public:
    bool FillsMatchingBipedSlots(BGSBipedObjectForm* apOther);
    void* vtable;
    uint32_t uiSlots;
};

class TESObjectARMOPad
{
public:
    virtual ~TESObjectARMOPad();
    char pad08[0x1E0 - 0x8];
};

class TESObjectARMO : public TESObjectARMOPad, public BGSBipedObjectForm
{
};

struct BGSObjectInstance {
    TESObjectARMO* pObject;
    TBO_InstanceData* pInstanceData;
};

struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    Stack* pNextStack;
    ExtraDataList* pExtra;
};

struct ModVisitInner {
    void*& rModList;
    TBO_InstanceData*& rpInstanceData;
    void*& rResult;
};

struct ModVisitOuter {
    bool& rbFound;
    ModVisitInner& rInner;
};

struct ModVisitor {
    ModVisitOuter& rOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda>
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(BSExtraData* apInstanceExtra, ModVisitor& arVisitor);

struct EquipStackVisitor {
    BGSObjectInstance*& rpInstance;
    BGSObjectInstance& rIgnoredInstance;
    Stack*& rpIgnoredStack;
    TESObjectARMO*& rpArmor;
    void*& rModList;
    void*& rResult;
};

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

BSContainer::ForEachResult lambda_9e61a92d_operator_call(EquipStackVisitor& arSelf, Stack& arStack)
{
    BGSObjectInstance* pInstance = arSelf.rpInstance;
    bool bVisit = true;
    if (pInstance && (pInstance != &arSelf.rIgnoredInstance || arSelf.rpIgnoredStack != &arStack)) {
        TESObjectARMO* pArmor = arSelf.rpArmor;
        bVisit = !pArmor->FillsMatchingBipedSlots(pInstance->pObject);
    }
    if (bVisit) {
        BSExtraData* pInstanceExtra = arStack.pExtra->GetByType(EXTRA_OBJECT_INSTANCE);
        if (pInstanceExtra) {
            TBO_InstanceData* pInstanceData = arStack.pExtra->GetInstanceData();
            bool bFound = false;
            ModVisitInner inner = { arSelf.rModList, pInstanceData, arSelf.rResult };
            ModVisitOuter outer = { bFound, inner };
            ModVisitor visitor = { outer };
            BGSObjectInstanceExtra_ForEachModIndexData_lambda_576f6a9b(pInstanceExtra, visitor);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace ns_lambda_9e61a92d_operator_call

// @f4 0x1409d5320
namespace ns_HandleBatteryAddedToEnteringActor {
class TESBoundObject;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLockState;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BSExtraData {
public:
    BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();

    void AddMod(const BGSMod::Attachment::Mod& arMod, uint8_t aucAttachIndex, uint8_t aucRank, bool abRemove);

    void* pValues;
    uint64_t unk20;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    void* pPresenceBitfield;
    uint64_t unk10;
};

class ExtraDataList {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    ExtraDataList();

    BSExtraData* GetExtraData(uint8_t aucType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(m_lock);
        return m_extraData.GetExtraData(aucType);
    }

    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(m_lock);
        return m_extraData.AddExtra(apExtra);
    }

    uint64_t refCount;
    BaseExtraList m_extraData;
    BSReadWriteLock m_lock;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

struct FindBatteryModFunctor {
    FindBatteryModFunctor(TESBoundObject& arBattery, BGSMod::Attachment::Mod*& arpMod)
        : pBattery(&arBattery), ppMod(&arpMod) {}

    TESBoundObject* pBattery;
    BGSMod::Attachment::Mod** ppMod;
};

class TESDataHandler {
public:
    void ForEachFormOfType(int aFormType, const FindBatteryModFunctor& aFunctor);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

static inline BGSMod::Attachment::Mod* FindBatteryMod(TESBoundObject& arBattery) {
    BGSMod::Attachment::Mod* pBatteryMod = 0;
    FindBatteryModFunctor functor(arBattery, pBatteryMod);
    BSTSingletonSDMBase_pinstanceS_17->ForEachFormOfType(0x8f, functor);
    return pBatteryMod;
}

namespace {

// src: PC_PDB_2019 0x1409d5320
void HandleBatteryAddedToEnteringActor(
    TESBoundObject& arBattery,
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>& arspNewArmorExtra)
{
    BGSMod::Attachment::Mod* pBatteryMod = FindBatteryMod(arBattery);

    if (pBatteryMod) {
        if (!arspNewArmorExtra.pPtr) {
            arspNewArmorExtra = new ExtraDataList();
        }

        ExtraDataList* pExtra = arspNewArmorExtra.pPtr;
        BGSObjectInstanceExtra* pObjInst =
            static_cast<BGSObjectInstanceExtra*>(pExtra->GetExtraData(0x35));
        if (!pObjInst) {
            pObjInst = new BGSObjectInstanceExtra();
            arspNewArmorExtra.pPtr->AddExtra(pObjInst);
        }

        pObjInst->AddMod(*pBatteryMod, 0, 1, true);
    }
}

} // namespace
}   // namespace ns_HandleBatteryAddedToEnteringActor

// @f4 0x1409d8120
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ForEach_lambda_e17eb040 {
namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};

	template <class Container, class Functor>
	ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
	{
		ForEachResult eResult = kContinue;
		for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it)
		{
			eResult = arFunctor(*it);
			if (eResult != kContinue)
				break;
		}
		return eResult;
	}
}

template <class T>
class BSTArrayIterator
{
public:
	BSTArrayIterator(T* apItem) : pItem(apItem) {}
	BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
	~BSTArrayIterator() {}
	bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
	T& operator*() const { return *pItem; }
	BSTArrayIterator& operator++() { ++pItem; return *this; }

	T* pItem;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	typedef BSTArrayIterator<T> iterator;
	iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
	iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	T* m_pObject;
};

class NiAVObject : public NiRefObject
{
public:
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0a();
	virtual void Unk0b();
	virtual void Unk0c();
	virtual void Unk0d();
	virtual void Unk0e();
	virtual void Unk0f();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void Unk19();
	virtual void Unk1a();
	virtual void Unk1b();
	virtual void Unk1c();
	virtual void Unk1d();
	virtual void Unk1e();
	virtual void Unk1f();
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
	virtual void Unk2a();
	virtual void Unk2b();
	virtual void Unk2c();
	virtual void Unk45(bool abValue);   // +0x168
};
class NiNode : public NiAVObject {};

namespace BGSMod { void DetachParentsAddedByNode(NiPointer<NiAVObject>& rspObject, NiNode& arNode); }
class TaskQueueInterface
{
public:
	void QueueNodeDetach(NiAVObject* __restrict apObject);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;

struct DetachFunctor
{
	NiNode*& rpNode;
	BSContainer::ForEachResult operator()(NiAVObject* apObject) const
	{
		apObject->Unk45(true);
		NiPointer<NiAVObject> spObject(apObject);
		BGSMod::DetachParentsAddedByNode(spObject, *rpNode);
		TaskQueueInterface_pInstance->QueueNodeDetach(apObject);
		return BSContainer::kContinue;
	}
};

BSContainer::ForEachResult BSTArray_NiAVObject_BSScrapArrayAllocator_ForEach_lambda_e17eb040(BSTArray<NiAVObject*, BSScrapArrayAllocator>& arArray, DetachFunctor& arFunctor)
{
	BSContainer::ForEachResult eResult = BSContainer::kContinue;
	BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator itBegin = arArray.begin();
	BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator& it = itBegin;
	for (BSTArray<NiAVObject*, BSScrapArrayAllocator>::iterator itEnd = arArray.end(); it != itEnd; ++it)
	{
		eResult = arFunctor(*it);
		if (eResult != BSContainer::kContinue)
			break;
	}
	return eResult;
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_ForEach_lambda_e17eb040

// @f4 0x1409d8a20
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    BGSInventoryItem(BGSInventoryItem& other);

    TESBoundObject* pObject;
    void* pStackData;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown_Items : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BGSInventoryItem& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BGSInventoryItem));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSInventoryItem*>(data) + index) BGSInventoryItem(item);
        }
    }
};

// Copies every item of form type 0x1d into another array.
struct Unknown_Lambda {
    Unknown_Result operator()(BGSInventoryItem& item) const
    {
        if (item.pObject->cFormType == 0x1d) {
            rItems.Add(item);
        }
        return kContinue;
    }

    Unknown_Items& rItems;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem*& Get() { return item; }
    BGSInventoryItem& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every item until the functor stops.  src: PC_PDB_2019 0x1409d8a20 (BSTArray::ForEach)
    Unknown_Result BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(Unknown_Lambda& functor);
};

Unknown_Result Unknown_Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(Unknown_Lambda& functor)
{
    Unknown_Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d

// @f4 0x1409da6b0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_037cda40 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_bbf2af62(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_037cda40(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_037cda40(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_bbf2af62(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_037cda40

// @f4 0x1409da740
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_053df561 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_4ddb5175(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_053df561(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_053df561(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_4ddb5175(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_053df561

// @f4 0x1409da7d0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d6afe4bd {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_35866f85(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_d6afe4bd(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_d6afe4bd(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_35866f85(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d6afe4bd

// @f4 0x1409da860
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6471e187 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_50683bdc(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_6471e187(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_6471e187(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_50683bdc(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6471e187

// @f4 0x1409da8f0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9b45627d {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_c3f739a5(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_9b45627d(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_9b45627d(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_c3f739a5(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_9b45627d

// @f4 0x1409daa10
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_58ed5df1 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_329ee52b(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_58ed5df1(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_58ed5df1(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_329ee52b(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_58ed5df1

// @f4 0x1409daaa0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0d312ab5 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_126c710e(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_0d312ab5(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_0d312ab5(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_126c710e(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_0d312ab5

// @f4 0x1409dab30
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_eaddc55d {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_4115239c(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_eaddc55d(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_eaddc55d(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_4115239c(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_eaddc55d

// @f4 0x1409dabc0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_f59a42b8 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_99958991(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_f59a42b8(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_f59a42b8(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_99958991(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_f59a42b8

// @f4 0x1409dac50
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_fde4714d {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_79eb443c(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_fde4714d(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_fde4714d(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_79eb443c(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_fde4714d
