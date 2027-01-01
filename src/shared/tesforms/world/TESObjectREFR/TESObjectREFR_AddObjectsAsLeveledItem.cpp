// Adds the result of a leveled-list calculation to a reference's inventory. For an outfit, each calculated object is
// added once, unless a stack of it marked with that outfit is already in the inventory (or the base container); it then
// gets a fresh extra-data list with the outfit marker, the object's container-item extras and its override name. Without
// an outfit every object is added with its count and a leveled-item marker naming the source list. A reference in a
// running game that is not being loaded (or is being saved) is flagged as changed afterwards.
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include <intrin.h>
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BaseExtraList.h"
#include "types/ExtraOutfitItem.h"
#include "types/INSTANCE_FILTER.h"
#include "types/LOADED_REF_DATA.h"

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

class TESBoundObject : public TESForm
{
};

BaseFormComponent* TESForm_GetFormComponent_2(const TESForm* apForm, uint32_t auiType);   // TESForm::GetFormComponent
void NotifyRegisteredManager(void* apForm, uint32_t auiChangeFlags);   // TESForm::ForceChange


typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;



class BGSOutfit;

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraDataList();
    ~ExtraDataList();

    static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    static void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }

    bool HasType(unsigned char aeType) const
    {
        BSAutoReadLock lock(ExtraRWLock);
        return ExtraData.HasExtra(aeType);
    }

    ExtraOutfitItem* GetOutfitItem() const;
    void SetOutfitItemExtra(BGSOutfit* apOutfit);
    void SetOverrideName(const char* apName);
    void SetLeveledItem(unsigned int aiLevItemFormID);

    BaseExtraList ExtraData;               // 08
    mutable BSReadWriteLock ExtraRWLock;   // 20
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
    }

    template <class T>
    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apPtr->uiRefCount)) == 0)
            delete apPtr;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefCountPolicy::Acquire(pPtr);
    }

    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* apPtr)
    {
        if (apPtr != pPtr)
        {
            T* pOld = pPtr;
            if (apPtr)
                RefCountPolicy::Acquire(apPtr);
            pPtr = apPtr;
            if (pOld)
                RefCountPolicy::Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return pPtr; }
    T* get() const { return pPtr; }

    T* pPtr;
};

// Q14: the array iterator (the game's inline form; walking with it rather than a raw pointer seats the walk's registers)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : pCurrent(aIt.pCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// Q14: the engine's array template over an allocator (element access, iteration and ForEach as inline members)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: the const element read through the allocator's inline buffer accessor (puts the element offset first)
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(const_cast<BSTArray*>(this)->QBuffer())[auiIndex]; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> pIter = begin(), pEnd = end(); pIter != pEnd; ++pIter)
        {
            eResult = arFunctor(*pIter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*> OutfitItemA;   // 20
};

class BGSInventoryItem
{
public:
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        BSTSmartPointer<Stack> spNextStack;     // 10
        BSTSmartPointer<ExtraDataList> spExtra;   // 18
        unsigned int uiCount;                     // 20
        unsigned short usFlags;                   // 24
    };

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;             // 00
    BSTSmartPointer<Stack> spStackData;  // 08
};

class BGSInventoryList
{
public:
    // Q14: the inventory walk under the list's read lock
    template <class F>
    void ForEach(F& arFunctor)
    {
        BSAutoReadLock lock(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint64_t mLock, pSinksA_pBuffer, unk10, unk18, pPendingRegistersA_pBuffer, unk28, unk30, pPendingUnregistersA_pBuffer, unk40, unk48, unk50;
    BSTArray<BGSInventoryItem> DataA;   // 58
    uint64_t unk70;
    BSReadWriteLock RWLock;             // 78
};

class TESContainer : public BaseFormComponent
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunctor);
};

// Finds a stack of an object (any object when none is given) that carries the outfit's marker.
class FindOutfitFunctor
{
public:
    FindOutfitFunctor(BGSOutfit* apOutfit, TESBoundObject* apTargetObj) : rOutfit(apOutfit), pTargetObj(apTargetObj), bFound(false) {}

    // Q14: the marker test as a helper taking the outfit's form ID (read before the call)
    static bool IsOutfitItem(const ExtraDataList* apList, unsigned int auiOutfitID)
    {
        return apList->GetOutfitItem()->iID == auiOutfitID;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        if (!pTargetObj || pTargetObj == arItem.pObject)
        {
            BGSInventoryItem::Stack* pStack = arItem.spStackData.get();
            do
            {
                if (!pStack)
                    break;
                ExtraDataList* pList = pStack->spExtra.get();
                bFound = pList->HasType(0x8e) && IsOutfitItem(pList, rOutfit->GetFormID());
                pStack = pStack->spNextStack.get();
            } while (!bFound);
        }
        return bFound ? BSContainer::Stop : BSContainer::Continue;
    }

    BGSOutfit* rOutfit;           // 00
    TESBoundObject* pTargetObj;   // 08
    bool bFound;                  // 10
};

// The container walk's closure: the scratch item and the functor it passes each container object to.
struct lambda_78193e8b5be37364e6f477ea2835835e
{
    BGSInventoryItem* ritem;
    FindOutfitFunctor* arFunctor;
};

class ContainerItemExtra
{
public:
    bool IsDefault() const;
    void AddToExtraDataList(BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtraList, TESBoundObject* apObject) const;

    TESForm* pOwnerForm;   // 00
    void* pUnion;          // 08
    float fHealthMult;     // 10
};


struct CALCED_OBJECT
{
    TESBoundObject* pObject;          // 00
    const char* pOverrideName;        // 08
    int iCount;                       // 10
    ContainerItemExtra ItemExtra;     // 18
    INSTANCE_FILTER InstanceFilter;   // 30
};

class Main
{
public:
    uint64_t unk00, sortedVisibleHighActorsA_pBuffer, unk10, unk18, unk20;
    bool bOnIdle;   // 28
};

class BGSSaveLoadGame
{
public:
    // Q14: the global flag tests as inline bit readers
    bool IsLoading() const { return ((iGlobalFlags >> 1) & 1) != 0; }
    bool IsSaving() const { return ((iGlobalFlags >> 5) & 1) != 0; }

    uint64_t SavedFiles_FileA_pBuffer, unk008, unk010, SavedFiles_SmallFileA_pBuffer, unk020, unk028, unk030, unk038, unk040, WorldspaceFormIDMap_FormIDToIndexMap_pTerminator, unk050, WorldspaceFormIDMap_FormIDToIndexMap_pTable;
    uint64_t unk060, unk068, unk070, WorldspaceFormIDMap_IndexToFormIDMap_pTerminator, unk080, WorldspaceFormIDMap_IndexToFormIDMap_pTable, unk090, unk098, unk0a0, unk0a8, QueuedInitPackageLocationsActorMap_pTerminator, unk0b8;
    uint64_t QueuedInitPackageLocationsActorMap_pTable, QueuedMoveToEditorLocationArray_pBuffer, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, ReferencesMap_MovedReferencesMap_pTerminator, unk100, ReferencesMap_MovedReferencesMap_pTable, unk110, unk118;
    uint64_t unk120, ReferencesMap_InteriorReferencesMap_pTerminator, unk130, ReferencesMap_InteriorReferencesMap_pTable, unk140, unk148, unk150, ReferencesMap_WorldspaceReferencesMap_pTerminator, unk160, ReferencesMap_WorldspaceReferencesMap_pTable, ReferencesMap_Lock, unk178;
    uint64_t unk180, unk188, ChangedFormIDMap_pTerminator, unk198, ChangedFormIDMap_pTable, unk1a8, unk1b0, unk1b8, ReconstructForms_pTerminator, unk1c8, ReconstructForms_pTable, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, FormIDMap_FormIDToIndexMap_pTerminator, unk2d8, FormIDMap_FormIDToIndexMap_pTable, unk2e8, unk2f0, unk2f8;
    uint64_t FormIDMap_IndexToFormIDMap_pTerminator, unk308, FormIDMap_IndexToFormIDMap_pTable, unk318, History_Notes_pBuffer, unk328, unk330, FormDataArray_pBuffer, unk340, unk348, pChangesMap, pOldChangesMap;
    unsigned int iGlobalFlags;   // 360
};

extern Main* appMain;              // the game's main object
extern BGSSaveLoadGame* pSaveLoadGame;   // the save/load manager

class TESObjectREFR : public TESForm
{
public:
    void AddInventoryItem(TESBoundObject* apObject, BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> aspExtra, unsigned int auiCount, TESObjectREFR* apOldContainer, const INSTANCE_FILTER* apFilter, const TESObjectREFR* apContainer);

    // Q14: the inventory walk: the live list under its lock, else the base object's container
    template <class F>
    void ForEachInventoryItem(F& arFunctor)
    {
        if (pInventoryList)
        {
            pInventoryList->ForEach(arFunctor);
        }
        else if (data.pObjectReference)
        {
            TESContainer* pContainer = static_cast<TESContainer*>(TESForm_GetFormComponent_2(data.pObjectReference, 'TNCC'));
            if (pContainer)
            {
                BGSInventoryItem& rScratch = BGSInventoryItem::GetScratchItem();
                lambda_78193e8b5be37364e6f477ea2835835e functor;
                functor.ritem = &rScratch;
                functor.arFunctor = &arFunctor;
                pContainer->ForEachContainerObject(functor);
            }
        }
    }

    void AddObjectsAsLeveledItem(const BSScrapArray<CALCED_OBJECT>& arObjects, int aiLevItemFormID, BGSOutfit* apOutfit);

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, mLock, pSinksA_pBuffer, unk070, unk078;
    uint64_t pPendingRegistersA_pBuffer, unk088, unk090, pPendingUnregistersA_pBuffer, unk0a0, unk0a8, unk0b0;
    class TESObjectCELL* pParentCell;   // b8
    OBJ_REFR data;                      // c0
    LOADED_REF_DATA* pLoadedData;                  // f0
    BGSInventoryList* pInventoryList;   // f8
};

// src: PC_PDB_2019 0x1403fcc20
void TESObjectREFR::AddObjectsAsLeveledItem(const BSScrapArray<CALCED_OBJECT>& arObjects, int aiLevItemFormID, BGSOutfit* apOutfit)
{
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spnewExtra;

    for (uint32_t i = 0; i < arObjects.size; ++i)
    {
        if (apOutfit)
        {
            FindOutfitFunctor findOutfit(apOutfit, arObjects[i].pObject);
            ForEachInventoryItem(findOutfit);
            if (!findOutfit.bFound)
            {
                spnewExtra = new ExtraDataList();
                spnewExtra->SetOutfitItemExtra(apOutfit);
                if (!arObjects[i].ItemExtra.IsDefault())
                    arObjects[i].ItemExtra.AddToExtraDataList(spnewExtra, arObjects[i].pObject);
                if (arObjects[i].pOverrideName)
                    spnewExtra->SetOverrideName(arObjects[i].pOverrideName);
                AddInventoryItem(arObjects[i].pObject, spnewExtra, 1, 0, &arObjects[i].InstanceFilter, 0);
            }
        }
        else
        {
            spnewExtra = new ExtraDataList();
            spnewExtra->SetLeveledItem(aiLevItemFormID);
            if (!arObjects[i].ItemExtra.IsDefault())
                arObjects[i].ItemExtra.AddToExtraDataList(spnewExtra, arObjects[i].pObject);
            if (arObjects[i].pOverrideName)
                spnewExtra->SetOverrideName(arObjects[i].pOverrideName);
            AddInventoryItem(arObjects[i].pObject, spnewExtra, arObjects[i].iCount, 0, &arObjects[i].InstanceFilter, 0);
        }
    }

    if (appMain->bOnIdle && (!pSaveLoadGame->IsLoading() || pSaveLoadGame->IsSaving()))
        NotifyRegisteredManager(this, 0x8000000);
}
