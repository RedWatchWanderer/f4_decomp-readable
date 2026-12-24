// Functions of game/interface/menus/ExamineMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>
#include "BSSpinLock.h"
#include "TESForm.h"

// @f4 0x140b1e910
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ExamineMenu_TryCreate {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class TESForm;
class TESBoundObject;
class BGSInventoryList;

union BGSTypedFormValuePair {
    union SharedVal {
        uint32_t i;
        float f;
    };
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray;

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    __forceinline ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > RequirementArray;
typedef BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> > ConsumedItemArray;

namespace InterfaceStrings {
const BSFixedString& QSoundMenuCancel();
}

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

const char* BSFixedString_QString(const BSFixedString* apString);

class ExamineConfirmMenu {
public:
    struct InitData {
        char pad00[0x40];
    };
    struct InitDataBuild : InitData {
        InitDataBuild(const char* apQuestion, const char* apItemName, const RequirementArray& arRequirements, const ConsumedItemArray& arConsumedItems);
    };
    class ICallback {
    public:
        const void* const* pVTable;
    };
};

extern const void* const ModConfirmCallback_vftable[];
extern const char string_638[10];

class ExamineMenu;

class ModConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    ModConfirmCallback(ExamineMenu* apMenu)
    {
        pMenu = apMenu;
        pVTable = ModConfirmCallback_vftable;
    }

    ExamineMenu* pMenu;
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        char pad00[0x10];
        RequirementArray* pRequirements;
    };

    virtual void Unk00();
    virtual void Unk01();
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
    virtual const ModChoiceData* GetCurrentModChoiceData();
    virtual void OnTryCreateFailed();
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
    virtual void Unk2d();
    virtual void Unk2e();
    virtual void Unk2f();
    virtual const char* GetBuildItemName();
    virtual void GetBuildConfirmQuestion(char* apBuffer, uint32_t auiBufferSize);

    bool GenerateBestRecipe(RequirementArray* apRequirements, const BGSInventoryList& arInventory, ConsumedItemArray& arConsumedItems);

    char pad08[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad40[0x250 - 0x40];
    char InventoryList[8];
};

class ExamineMenu : public WorkbenchMenuBase {
protected:
    virtual bool TryCreate();

    bool CheckRequirements(const WorkbenchMenuBase::ModChoiceData& arData, bool abShowMessage);
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apInitData, ExamineConfirmMenu::ICallback* apCallback);
};

// src: PC_PDB_2019 0x140b1e910
bool ExamineMenu::TryCreate()
{
    bool bResult = false;
    if (GetCurrentModChoiceData())
    {
        Scaleform::GFx::Value autoBuild;
        MenuObj.GetMember(string_638, &autoBuild);
        bResult = CheckRequirements(*GetCurrentModChoiceData(), true);
        if (bResult)
        {
            ConsumedItemArray consumedItems;
            bResult = GenerateBestRecipe(GetCurrentModChoiceData()->pRequirements, *(const BGSInventoryList*)InventoryList, consumedItems);
            char buildQuestion[0x104];
            memset(buildQuestion, 0, sizeof(buildQuestion));
            GetBuildConfirmQuestion(buildQuestion, sizeof(buildQuestion));
            ModConfirmCallback* pCallback = new (MemoryManager::Instance().Allocate(sizeof(ModConfirmCallback), 0, false)) ModConfirmCallback(this);
            ExamineConfirmMenu::InitDataBuild* pInitData = new (MemoryManager::Instance().Allocate(sizeof(ExamineConfirmMenu::InitDataBuild), 0, false)) ExamineConfirmMenu::InitDataBuild(buildQuestion, GetBuildItemName(), *GetCurrentModChoiceData()->pRequirements, consumedItems);
            ShowConfirmMenu(pInitData, pCallback);
        }
        else
        {
            UIUtils::PlayMenuSound(BSFixedString_QString(&InterfaceStrings::QSoundMenuCancel()));
            OnTryCreateFailed();
        }
    }
    return bResult;
}
}   // namespace ns_ExamineMenu_TryCreate
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140b27840
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_ee5c3f3a_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class TESBoundObject : public TESForm {
};

struct TESFullName {
    static const char* GetFullName(const TESForm* apForm);
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

namespace BGSTypedFormValuePair {
    union SharedVal {
        uint32_t i;
        float f;
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* pCur;
        explicit iterator(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        iterator& operator++() { ++pCur; return *this; }
        bool operator!=(const iterator& arOther) const { return pCur != arOther.pCur; }
    };

    iterator begin() {
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data));
    }

    iterator end() {
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunc) {
        for (T& rItem : *this) {
            if (arFunc(rItem) != BSContainer::kContinue)
                return BSContainer::kAbort;
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray() {
        if (BSScrapArrayAllocator::data) {
            BSScrapArrayAllocator::Deallocate();
            BSTArrayBase::size = 0;
        }
    }
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiThreadID;
    volatile uint32_t uiSem;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* spStackData;
};

class BGSInventoryList {
public:
    uint64_t aEventSourceState[11];
    BSTArray<BGSInventoryItem> kData;
    float fCachedWeight;
    uint32_t uiCachedFlags;
    BSReadWriteLock rwLock;
};

class TESContainer;
class TESObjectREFR;

TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRef);

namespace Scaleform {
    class RefCountVImpl {
    public:
        void AddRef();
    };

    namespace GFx {
        class Movie : public RefCountVImpl {
        public:
            void Release();
        };

        class Value;
    }

    template <class T>
    class Ptr {
    public:
        Ptr(T* apObj) {
            if (apObj)
                apObj->AddRef();
            pObject = apObj;
        }
        Ptr(const Ptr& arOther) {
            if (arOther.pObject)
                arOther.pObject->AddRef();
            pObject = arOther.pObject;
        }
        ~Ptr() {
            if (pObject)
                pObject->Release();
        }

        T* pObject;
    };
}

class FavoritesManager {
public:
    bool IsComponentFavorite(const TESBoundObject* apComponent) const;
};

extern FavoritesManager* BSTSingletonSDMBase_pinstanceS_121;

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> ComponentArray;
typedef BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > ScrapComponentArray;

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        void* pRecipe;
        void* pMod;
        ComponentArray* pComponents;
        void* pLooseMod;
        uint64_t aChoiceFlags[3];
    };

    bool GenerateBestRecipe(
        ComponentArray* apComponents,
        const BGSInventoryList& arInventory,
        ScrapComponentArray& arOutScrap);

    uint64_t aMenuBase[8];
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    uint64_t aMenuState[19];
    TESObjectREFR* pInventoryRef;
    uint64_t aWorkbenchState[45];
    BGSInventoryList kInventoryList;
    BSTArray<ModChoiceData> aModChoiceData;
    uint32_t uiCurrentModIndex;
};

struct MiscItemFinder;
BSContainer::ForEachResult MiscItemFinder_operator_call(MiscItemFinder* apFinder, BGSInventoryItem* apItem);

struct ContainerObjectAdapter {
    BGSInventoryItem* pScratch;
    MiscItemFinder* pFinder;
};

void TESContainer_ForEachContainerObject_lambda_56d307b5(TESContainer* apContainer, ContainerObjectAdapter& arFunc);

struct MiscItemFinder {
    MiscItemFinder(
        TESBoundObject* apForm,
        Scaleform::GFx::Value* apComponentsArr,
        Scaleform::GFx::Movie* apMovie,
        uint32_t auiIndex,
        WorkbenchMenuBase* apMenu,
        ComponentArray* apRecipeComponents,
        const BGSInventoryList& arInventory)
        : aComponents()
        , pForm(apForm)
        , pComponentsArr(apComponentsArr)
        , spMovie(apMovie)
        , uiIndex(auiIndex)
        , uiFoundCount(0) {
        apMenu->GenerateBestRecipe(apRecipeComponents, arInventory, aComponents);
    }

    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) {
        return MiscItemFinder_operator_call(this, &arItem);
    }

    ScrapComponentArray aComponents;
    TESBoundObject* pForm;
    Scaleform::GFx::Value* pComponentsArr;
    Scaleform::Ptr<Scaleform::GFx::Movie> spMovie;
    uint32_t uiIndex;
    uint32_t uiFoundCount;
};

class TESObjectREFR {
public:
    uint64_t aRefState[31];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 0x140b27840
struct ExamineComponentVisitor {
    WorkbenchMenuBase* pMenu;
    Scaleform::GFx::Value* pComponentsArr;
    uint32_t* pIndex;
    uint32_t* pFlags;

    // src: PC_PDB_2019 0x140b27840
    BSContainer::ForEachResult operator()(TESBoundObject* apForm, uint32_t auiCount) const;
};

// src: PC_PDB_2019 0x140b27840
BSContainer::ForEachResult ExamineComponentVisitor::operator()(TESBoundObject* apForm, uint32_t auiCount) const {
    if (apForm->IsBoundObject()) {
        const char* pFullName = TESFullName::GetFullName(apForm);
        if (strlen(pFullName)) {
            uint32_t uiIndex = (*pIndex)++;
            MiscItemFinder invfunc(
                apForm,
                pComponentsArr,
                pMenu->spMovie.pObject,
                uiIndex,
                pMenu,
                static_cast<WorkbenchMenuBase::ModChoiceData*>(pMenu->aModChoiceData.data)[pMenu->uiCurrentModIndex].pComponents,
                pMenu->kInventoryList);

            TESObjectREFR* pRef = pMenu->pInventoryRef;
            BGSInventoryList* pList = pRef->pInventoryList;
            if (pList) {
                BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(pList->rwLock);
                pList->kData.ForEach(invfunc);
            } else {
                TESContainer* pContainer = TESObjectREFR_HasContainer(pRef);
                if (pContainer) {
                    BGSInventoryItem& rScratch = BGSInventoryItem::GetScratchItem();
                    ContainerObjectAdapter kAdapter = { &rScratch, &invfunc };
                    TESContainer_ForEachContainerObject_lambda_56d307b5(pContainer, kAdapter);
                }
            }

            if (BSTSingletonSDMBase_pinstanceS_121->IsComponentFavorite(apForm)) {
                *pFlags |= 1;
            } else if (!BSTSingletonSDMBase_pinstanceS_121->IsComponentFavorite(apForm) && invfunc.uiFoundCount < auiCount) {
                *pFlags |= 2;
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_ee5c3f3a_operator_call
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
