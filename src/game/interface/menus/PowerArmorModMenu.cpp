// Functions of game/interface/menus/PowerArmorModMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "shared/AllocatorStub.h"
#include "shared/ArrayCount.h"
#include "shared/DatabaseHandles.h"
#include "shared/EntryManager.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "shared/Form.h"
#include "shared/Handler.h"
#include "shared/HashEntry.h"
#include "shared/SWFToCodeFunctionHandler.h"
#include "shared/BSInputEventUser.h"
#include "shared/BSTArrayIterator.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "BSTArray_inst.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"
#include "types/IMenu.h"
#include "types/UIMessage.h"
#include "TESObjectREFR.h"
#include "enums/BSContainer.h"
#include "types/PowerArmorModMenu.h"
#include "types/BGSInventoryItem.h"
#include "layout/BGSInventoryItem_Stack.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/InventoryInterface_Handle.h"
#include "layout/PowerArmorModMenu.h"
#include "layout/Template_Item.h"
#include "layout/WorkbenchMenuBase_ModChoiceData.h"

// @f4 0x140ba2d70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmorModMenu_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PowerArmorModMenu_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_PowerArmorModMenu_lambda_3917b636_operator_call

// @f4 0x140ba2dc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PowerArmorModMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_4b841932_operator_call

// @f4 0x140ba2e10  game/interface/menus/PowerArmorModMenu.cpp:60
namespace ns_PowerArmorModMenu_ctor {
void ExamineMenu_ctor_WorkbenchMenuBase(char*, uint32_t);
void WorkbenchMenuBase_ModChoiceData_ctor_TESBoundObject(char*, uint32_t, uint32_t, uint32_t);
extern char PowerArmorModMenu_vftable_SWFToCodeFunctionHandler[];
extern char PowerArmorModMenu_vftable_BSInputEventUser[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* PowerArmorModMenu_ctor(char* self)
{
    ExamineMenu_ctor_WorkbenchMenuBase(self, WorkbenchMenuBase::Highlight_World);
    *reinterpret_cast<char**>(self) = PowerArmorModMenu_vftable_SWFToCodeFunctionHandler;
    *reinterpret_cast<char**>((self + 0x10)) = PowerArmorModMenu_vftable_BSInputEventUser;
    WorkbenchMenuBase_ModChoiceData_ctor_TESBoundObject((self + 0x810), 0, 0, 0);
    *((self + 0x848)) = 0x0;
    return self;
}
}   // namespace ns_PowerArmorModMenu_ctor

// @f4 0x140ba2e70  game/interface/menus/PowerArmorModMenu.cpp:65
namespace ns_PowerArmorModMenu_dtor {
struct PowerArmorModMenu;

struct ModChoiceData
{
	char data[0x8];
};

struct PowerArmorModMenu
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x2e0];
	unsigned __int64 spWorkbenchRef;
	char pad300[0x510];
	ModChoiceData RepairData;
};

extern unsigned __int64 TaskQueueInterface_pInstance;
extern unsigned __int64 pPlayer_2;
extern void* PowerArmorModMenu_vftable_SWFToCodeFunctionHandler[];
extern void* PowerArmorModMenu_vftable_BSInputEventUser[];
void TESObjectREFR_RemoveTemporaryInventoryItems(unsigned __int64);
void TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned char, unsigned char);
void WorkbenchMenuBase_ModChoiceData_dtor(void*);
void ExamineMenu_dtor(PowerArmorModMenu*);

void PowerArmorModMenu_dtor(PowerArmorModMenu* apThis)
{
	apThis->pVtable = PowerArmorModMenu_vftable_SWFToCodeFunctionHandler;
	apThis->pVtable10 = PowerArmorModMenu_vftable_BSInputEventUser;
	TESObjectREFR_RemoveTemporaryInventoryItems(apThis->spWorkbenchRef);
	unsigned __int64 u2f82 = apThis->spWorkbenchRef;
	TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface_pInstance, u2f82, 0, 0, 0, 0);
	TESObjectREFR_RemoveTemporaryInventoryItems(pPlayer_2);
	WorkbenchMenuBase_ModChoiceData_dtor(&apThis->RepairData);
	ExamineMenu_dtor(apThis);
}
}   // namespace ns_PowerArmorModMenu_dtor

// @f4 0x140ba2ef0  game/interface/menus/PowerArmorModMenu.cpp:153
namespace ns_PowerArmorModMenu_GetInventoryEntryEquipState {
enum EQUIP_TYPE { EQUIP_TYPE_NONE, EQUIP_TYPE_EQUIPPED };
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

class TESBoundObject;
class BGSInventoryItem {
public:
    struct Stack {
        char header[16];
        Stack* spNextStack;
        void* spExtra;
        unsigned uiCount;
        unsigned short usFlags;

        enum Flag { kPowerArmorEquipped = 5 };
        bool IsFlagSet(Flag flag) const { return (usFlags >> flag) & 1; }
    };
    TESBoundObject* pObject;
    Stack* spStackData;

    template<class Visitor>
    void ForEachStack(Visitor& visit) const {
        using namespace BSContainer;
        unsigned index = 0;
        ForEachResult result = kContinue;
        for (Stack* stack = spStackData; result == kContinue && stack; stack = stack->spNextStack)
            result = visit(*stack, index++);
    }
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned& handle) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

template <class T, unsigned Capacity>
struct SmallArrayStorage {
    unsigned capacityAndFlags;
    union { T local[Capacity]; T* heap; };
};

template <class T, unsigned Capacity>
struct BSTSmallArray : SmallArrayStorage<T, Capacity>, BSTArrayBase {
    const T& operator[](unsigned index) const {
        return (this->capacityAndFlags & 0x80000000u ? this->local : this->heap)[index];
    }
};

class InventoryUserUIInterfaceEntry {
public:
    unsigned hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;

    template<class Visitor>
    struct SelectedStacks {
        const InventoryUserUIInterfaceEntry& entry;
        const Visitor& visit;
        unsigned selectedIndex;
        BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack, unsigned index) {
            using namespace BSContainer;
            ForEachResult result = kContinue;
            if (entry.usStackIndexA[selectedIndex] == index) {
                result = visit(stack);
                ++selectedIndex;
                if (result == kContinue && selectedIndex == entry.usStackIndexA.size)
                    result = kStop;
            }
            return result;
        }
    };

    template<class Visitor>
    void ForEachEntryStack(const Visitor& visit) const {
        const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle);
        if (item) {
            SelectedStacks<Visitor> selected = { *this, visit, 0 };
            item->ForEachStack(selected);
        }
    }
};

class PowerArmorModMenu {
public:
    virtual EQUIP_TYPE GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const;
};

struct CheckEquipped {
    bool& equipped;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
        if (stack.IsFlagSet(BGSInventoryItem::Stack::kPowerArmorEquipped)) equipped = true;
        return equipped ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140ba2ef0
EQUIP_TYPE PowerArmorModMenu::GetInventoryEntryEquipState(const InventoryUserUIInterfaceEntry& arEntry) const {
    bool bequipped = false;
    CheckEquipped visitor = { bequipped };
    arEntry.ForEachEntryStack(visitor);
    return bequipped ? EQUIP_TYPE_EQUIPPED : EQUIP_TYPE_NONE;
}
}   // namespace ns_PowerArmorModMenu_GetInventoryEntryEquipState

// @f4 0x140ba2fb0  game/interface/menus/PowerArmorModMenu.cpp:78
// src: REASONED sets the field to the observed constant.
void SetByteAt2F0To0(layout::PowerArmorModMenu* fields) {
    fields->bRepairing = false;
}

// @f4 0x140ba2fc0  game/interface/menus/PowerArmorModMenu.cpp:85
namespace ns_PowerArmorModMenu_BuildConfirmed {
struct ReadGuard {
  BSReadWriteLock *pLock;
  ReadGuard(BSReadWriteLock &lock) : pLock(&lock) { lock.LockForRead(); }
  ~ReadGuard() {
    if (pLock)
      pLock->UnlockRead();
  }
};
class BGSInventoryItem {
public:
  class Stack {
  public:
    char stackState[0x24];
    unsigned short usFlags;
    bool Test(unsigned n) const { return ((usFlags >> n) & 1) != 0; }
  };
  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(uint32_t auiTargetIndex)
        : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }

    uint32_t uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  class SetHealthFunctor : public StackDataWriteFunctor {
  public:
    SetHealthFunctor(float health) : fHealth(health) {
      bShouldSplitStacks = true;
      bTransferEquippedToSplitStack = true;
    }
    virtual void WriteDataImpl(TESBoundObject &, Stack &);
    float fHealth;
  };
  const Stack *GetStackAt(unsigned) const;
  static BGSInventoryItem &GetScratchItem();
  TESBoundObject *pObject;
  Stack *spStackData;
};
class BGSInventoryList {
public:
  static bool StandardObjectCompareCallbackFn(TESBoundObject *,
                                              TESBoundObject *);
  char events[0x58];
  struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    struct IteratorBase {};
    struct Iterator : IteratorBase {
      BGSInventoryItem *cursor;
      explicit Iterator(BGSInventoryItem *p) : cursor(p) {}
      BGSInventoryItem &operator*() const { return *cursor; }
      bool operator!=(const Iterator &other) const {
        return cursor != other.cursor;
      }
      void operator++() { ++cursor; }
    };
    Iterator begin() {
      return Iterator(empty() ? 0 : static_cast<BGSInventoryItem *>(data));
    }
    Iterator end() {
      return Iterator(empty() ? 0
                              : static_cast<BGSInventoryItem *>(data) + size);
    }
  } DataA;
  float fCachedWeight;
  unsigned hOwner;
  BSReadWriteLock RWLock;
};
class TESObjectREFR : public TESForm {
public:
  char referenceState[0xf8 - sizeof(TESForm)];
  BGSInventoryList *pInventoryList;
};
class TESContainer;
class BGSSoundDescriptorForm;
class BGSInventoryInterface;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESObjectREFR *pPlayer_2;
extern BGSSoundDescriptorForm *ExamineMenuCraftingLoopSound_DO_pForm;
struct InventoryUserUIInterfaceEntry {
  unsigned handle, owner;
  unsigned capacity;
  union StackIDs {
    unsigned short local[4];
    unsigned short *remote;
  } stackIDs;
  unsigned size;
  unsigned FirstStack() const {
    return ((capacity & 0x80000000) ? stackIDs.local : stackIDs.remote)[0];
  }
};
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, void *, const char *, void *, size_t,
                          bool);
struct Value {
  void *pObjectInterface;
  unsigned Type;
  void *mValue;
  void Invoke(const char *name) {
    Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue, 0, name, 0, 0, (Type & 0x8f) == 10);
  }
};
class ExamineMenu;
class WorkbenchMenuBase {
public:
  virtual void BuildConfirmed(bool);

protected:
  void UpdateOptimizedAutoBuildInv();
};
struct MenuMethods {
  void (*beforeRefresh[42])();
  void (*Refresh)(ExamineMenu *);
  void (*beforePreview[3])();
  void (*UpdateItemCard)(ExamineMenu *, bool);
  void (*UpdateItemList)(ExamineMenu *, int);
};
class ExamineMenu : public WorkbenchMenuBase {
public:
protected:
  int GetSelectedIndex() const;
  void ConsumeSelectedItems(bool, const BGSSoundDescriptorForm *);

public:
  virtual void BuildConfirmed(bool);
  char menuState[0x20 - 8];
  Value root;
  char craftingState[0x2f0 - 0x38];
  bool bRepairing;
  TESObjectREFR *spWorkbenchRef;
  char inventoryInterface[0x3d0 - 0x300];
  struct : BSTArrayHeapAllocator, BSTArrayBase {
  } InvInterface_StackedEntriesA;
  bool InvInterface_bEntriesInvalid;
  char selectionState[0x488 - 0x3e9];
  Value ItemList;
};
class PowerArmorModMenu : public ExamineMenu {
  char previewState[0x810 - sizeof(ExamineMenu)];
  struct {
    TESBoundObject *pObj;
    const class BGSConstructibleObject *pRecipe;
  } RepairData;

protected:
  virtual void BuildConfirmed(bool);
};
extern const BGSInventoryItem *BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface *,
                                             const unsigned &);
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *);
struct FindEquippedItem {
  const BGSInventoryItem *const &selected;
  const BGSInventoryItem *&equipped;
  bool operator()(const BGSInventoryItem &entry) const {
    if (entry.pObject == selected->pObject)
      equipped = &entry;
    return !equipped;
  }
};
struct FindContainerItem {
  BGSInventoryItem &ritem;
  FindEquippedItem &arFunctor;
};
extern void TESContainer_ForEachContainerObject_lambda_6651f1b0(TESContainer *, const FindContainerItem &);
typedef bool (*CompareObjects)(TESBoundObject *, TESBoundObject *);
extern void TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(TESObjectREFR *, TESBoundObject *, void *, void *,
                          CompareObjects, bool);

// src: PC_PDB_2019 0x140ba2fc0
void PowerArmorModMenu::BuildConfirmed(bool) {
  int selected = GetSelectedIndex();
  InventoryUserUIInterfaceEntry &entry =
      (!InvInterface_bEntriesInvalid && selected >= 0 && unsigned(selected) < InvInterface_StackedEntriesA.size)
          ? static_cast<InventoryUserUIInterfaceEntry *>(
                InvInterface_StackedEntriesA.data)[unsigned(selected)]
          : InventoryUserUIInterface_INVALID_ENTRY;
  const BGSInventoryItem *pitem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry.handle);
  if (pitem) {
    const BGSInventoryItem *pequippedItem = 0;
    bool equipped = false;
    if (pitem->GetStackAt(entry.FirstStack())->Test(5)) {
      equipped = true;
      FindEquippedItem find = {pitem, pequippedItem};
      if (BGSInventoryList *inventory = spWorkbenchRef->pInventoryList) {
        ReadGuard guard(inventory->RWLock);
        for (BGSInventoryItem &entry : inventory->DataA)
          if (!find(entry))
            break;

      } else if (TESContainer *container = TESObjectREFR_HasContainer(spWorkbenchRef)) {
        FindContainerItem visit = {BGSInventoryItem::GetScratchItem(), find};
        TESContainer_ForEachContainerObject_lambda_6651f1b0(container, visit);
      }
    }
    if (bRepairing) {
      BGSInventoryItem::CheckStackIDFunctor findStackFunctor(
          entry.FirstStack());
      BGSInventoryItem::SetHealthFunctor setHealthFunctor(1.0f);
      TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(pPlayer_2, pitem->pObject, &findStackFunctor,
                    &setHealthFunctor,
                    BGSInventoryList::StandardObjectCompareCallbackFn, false);
      if (pequippedItem) {
        BGSInventoryItem::CheckStackIDFunctor findEquippedStackFunctor(0);
        TESObjectREFR_FindAndWriteStackDataForInventoryItem_TESBoundObject(spWorkbenchRef, pitem->pObject, &findEquippedStackFunctor,
                      &setHealthFunctor,
                      BGSInventoryList::StandardObjectCompareCallbackFn, false);
      }
      ConsumeSelectedItems(true, ExamineMenuCraftingLoopSound_DO_pForm);
      UpdateOptimizedAutoBuildInv();
      (*reinterpret_cast<MenuMethods **>(this))
          ->UpdateItemList(this, GetSelectedIndex());
      ItemList.Invoke("RefreshList");
      (*reinterpret_cast<MenuMethods **>(this))->Refresh(this);
      (*reinterpret_cast<MenuMethods **>(this))->UpdateItemCard(this, false);
      bRepairing = false;
      RepairData.pRecipe = 0;
      root.Invoke("UpdateButtons");
    } else {
      ExamineMenu::BuildConfirmed(equipped);
    }
  }
}
}   // namespace ns_PowerArmorModMenu_BuildConfirmed

// @f4 0x140ba3300  game/interface/menus/PowerArmorModMenu.cpp:142
namespace ns_PowerArmorModMenu_CreateModdedInventoryItem {
struct PowerArmorModMenu
{
    void PowerArmorModMenu_CreateModdedInventoryItem();
    void ExamineMenu_CreateModdedInventoryItem(); // the base class step

    uint8_t unk000[0x848];
    bool    bQueuedPreviewedPieceAttach; // 0x848
};

// Runs the base step and marks the object done.
void PowerArmorModMenu::PowerArmorModMenu_CreateModdedInventoryItem()
{
    ExamineMenu_CreateModdedInventoryItem();
    bQueuedPreviewedPieceAttach = true;
}
}   // namespace ns_PowerArmorModMenu_CreateModdedInventoryItem

// @f4 0x140ba3330  game/interface/menus/PowerArmorModMenu.cpp:669
char* ExamineMenu_GetBuildConfirmButtonLabel();
extern char* pRepairConfirmButtonLabelC;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PowerArmorModMenu_GetBuildConfirmButtonLabel(layout::PowerArmorModMenu* self)
{
    uint8_t value1 = self->bRepairing;
    if (value1 != 0) {
        char* value2 = pRepairConfirmButtonLabelC;
        return value2;
    }
    return ExamineMenu_GetBuildConfirmButtonLabel();
}

// @f4 0x140ba3350  game/interface/menus/PowerArmorModMenu.cpp:657
namespace ns_PowerArmorModMenu_GetBuildConfirmQuestion {
// PowerArmorModMenu::GetBuildConfirmQuestion (PDB 1.10.155)


struct TESFullName
{
    static const char* __cdecl GetFullName(const TESForm* form);
};

int __cdecl FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

struct EquippedItem
{
    unsigned char unk0[0x60];
    TESForm* form;
};

struct EquipResult
{
    unsigned char unk0[8];
    EquippedItem* item;
};

struct PowerArmorModMenu
{
    virtual void Virtual00() = 0;
    virtual void Call() = 0;
    virtual void MapCodeObjectFunctions() = 0;
    virtual void ProcessMessage() = 0;
    virtual void AdvanceMovie() = 0;
    virtual void PreDisplay() = 0;
    virtual void PostDisplay() = 0;
    virtual void PassesRenderConditionText() = 0;
    virtual void SetIsTopButtonBar() = 0;
    virtual void OnMenuStackChanged() = 0;
    virtual void OnMenuDisplayStateChanged() = 0;
    virtual void OnAddedToMenuStack() = 0;
    virtual void OnRemovedFromMenuStack() = 0;
    virtual void CanAdvanceMovie() = 0;
    virtual void CanHandleWhenDisabled() = 0;
    virtual void OnButtonEventRelease() = 0;
    virtual void CacheShaderFXQuadsForRenderer_Impl() = 0;
    virtual void TransferCachedShaderFXQuadsForRenderer() = 0;
    virtual void SetViewportRect() = 0;
    virtual void AppendShaderFXInfos() = 0;
    virtual void OnHideMenu() = 0;
    virtual void UpdateMenu() = 0;
    virtual void BuildCanceled() = 0;
    virtual void BuildConfirmed() = 0;
    virtual void GetWorkbenchHasInventory() = 0;
    virtual EquipResult* QCurrentModChoiceData() = 0;

    unsigned char unk0[0x2e8];
    bool bRepairing;
};

void PowerArmorModMenu_GetBuildConfirmQuestion(PowerArmorModMenu* self, char* apBufferA, unsigned int aBufferLength)
{
    EquipResult* equipped = self->QCurrentModChoiceData();
    if (equipped->item != 0)
    {
        EquippedItem* item = self->QCurrentModChoiceData()->item;
        TESForm* form = item->form;
        const char* name = TESFullName::GetFullName(form);
        const char* verb = self->bRepairing ? "$$Repair" : "$$Make";
        FormatTextBuffer(apBufferA, aBufferLength, "%s %s?", verb, name);
    }
}
}   // namespace ns_PowerArmorModMenu_GetBuildConfirmQuestion

// @f4 0x140ba33e0  game/interface/menus/PowerArmorModMenu.cpp:166
namespace ns_PowerArmorModMenu_GetCanRepairSelectedItem {
class BGSInventoryItem;
struct WorkbenchMenuBase { struct ModChoiceData { char data[1]; }; };
typedef WorkbenchMenuBase::ModChoiceData ModChoiceData;

struct StackIndexArray {
    unsigned int flags;
    unsigned int pad04;
    union {
        unsigned short* pHeap;
        unsigned short local[4];
    } buffer;
    unsigned long long size;

    const unsigned short* GetData() const { return (flags & 0x80000000) ? buffer.local : buffer.pHeap; }
};

struct InventoryUserUIInterfaceEntry {
    unsigned int hInvHandle;
    unsigned int pad04;
    StackIndexArray usStackIndexA;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& id) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
void* GetIndexedStackNodeValue(const void* item, unsigned int index);
bool IsEntry25ValueBelowThreshold(void* value);

struct InventoryUIEntries {
    InventoryUserUIInterfaceEntry* StackedEntriesA_pBuffer;
    unsigned long long pad08;
    unsigned int StackedEntriesA_iSize;
    unsigned int pad14;
    bool bEntriesInvalid;

    const InventoryUserUIInterfaceEntry& GetEntry(unsigned int index) const
    {
        if (!bEntriesInvalid && (int)index >= 0 && index < StackedEntriesA_iSize)
            return StackedEntriesA_pBuffer[index];
        return InventoryUserUIInterface_INVALID_ENTRY;
    }
};

class ExamineMenuBase {
public:
    virtual ~ExamineMenuBase();
    char pad[0x3d0 - 8];
};

class ExamineMenu : public ExamineMenuBase {
protected:

    int GetSelectedIndex() const;
    bool CheckRequirements(const ModChoiceData& data, bool flag);

    InventoryUIEntries entries;
    char pad3f0[0x810 - 0x3f0];
};

class PowerArmorModMenu : public ExamineMenu {
public:
    virtual bool GetCanRepairSelectedItem();
    ModChoiceData RepairData;
};

// src: PC_PDB_2019 0x140ba33e0
bool PowerArmorModMenu::GetCanRepairSelectedItem()
{
    const InventoryUserUIInterfaceEntry* entry = &entries.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(entry->hInvHandle);
    if (pitem) {
        if (GetIndexedStackNodeValue(pitem, entry->usStackIndexA.GetData()[0])) {
            if (IsEntry25ValueBelowThreshold(GetIndexedStackNodeValue(pitem, entry->usStackIndexA.GetData()[0])) && CheckRequirements(RepairData, true))
                return true;
        }
    }
    return false;
}
}   // namespace ns_PowerArmorModMenu_GetCanRepairSelectedItem

// @f4 0x140ba34c0  game/interface/menus/PowerArmorModMenu.cpp:176
namespace ns_PowerArmorModMenu_GetCurrent3D {
// PowerArmorModMenu_GetCurrent3D: calls virtual function 140 of the object held at +0x2F8.
// src: reasoned (name unknown)
class TESObjectREFR {
public:
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk32();
    virtual void Unk33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk8B();
    virtual void Get3D();  // 460
};

struct PowerArmorModMenu {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t MenuObj_pObjectInterface;  // 20
    uint64_t unk28;  // 28
    uint64_t MenuObj_mValue;  // 30
    uint64_t MenuObj_DataAux;  // 38
    uint64_t pUIMovie;  // 40
    uint64_t CustomRendererName;  // 48
    uint64_t MenuName;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t ShaderFXObjectsA_pBuffer;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t pFilterHolder;  // 88
    uint64_t pButtonHintBar_mc;  // 90
    uint64_t CachedColorFXInfosA_pBuffer;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t CachedBackgroundFXInfosA_pBuffer;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t CachedQuadsLock;  // C8
    uint64_t MenuHUDMode_AlignedBuffer;  // D0
    uint64_t unkD8;  // D8
    uint64_t spSharedContainerRef;  // E0
    uint64_t spWorkbenchContainerRef;  // E8
    uint64_t SharedContainersA_pBuffer;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t _3DModelManager_LoadedModelsA_pBuffer;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t _3DModelManager_PreviousInput;  // 1B0
    uint64_t _3DModelManager_spLoadTask;  // 1B8
    uint64_t _3DModelManager_pTempRef;  // 1C0
    uint64_t _3DModelManager_spOriginalExtra;  // 1C8
    uint64_t _3DModelManager_str3DRendererName;  // 1D0
    uint64_t _3DModelManager_QueuedDisplayItem_pObject;  // 1D8
    uint64_t _3DModelManager_QueuedDisplayItem_spStackData;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t _3DModelManager_pItemBase;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t _3DModelManager_DisableRendererUsers_pTerminator;  // 218
    uint64_t unk220;  // 220
    uint64_t _3DModelManager_DisableRendererUsers_pTable;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t OptimizedAutoBuildInv_mLock;  // 250
    uint64_t OptimizedAutoBuildInv_pSinksA_pBuffer;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t OptimizedAutoBuildInv_pPendingRegistersA_pBuffer;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t OptimizedAutoBuildInv_pPendingUnregistersA_pBuffer;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t OptimizedAutoBuildInv_DataA_pBuffer;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t OptimizedAutoBuildInv_RWLock;  // 2C8
    uint64_t ModChoiceArray_pBuffer;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    TESObjectREFR* spWorkbenchRef;  // 2F8

    void PowerArmorModMenu_GetCurrent3D();
};

void PowerArmorModMenu::PowerArmorModMenu_GetCurrent3D()
{
    spWorkbenchRef->Get3D();
}
}   // namespace ns_PowerArmorModMenu_GetCurrent3D

// @f4 0x140ba34e0  game/interface/menus/PowerArmorModMenu.cpp:184
namespace ns_PowerArmorModMenu_GetIsValidInventoryItem {
// src: PC_PDB_2019 0x140ba34e0


class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm {
public:
    char pad08[0x1A];
    unsigned char cFormType;
};

class TESBoundObject : public TESForm {};

class TESObjectARMO : public TESBoundObject {
public:
    char pad1b[0x210 - 0x1B];
    BGSKeywordForm KeywordForm;
};

enum { ARMO_ID = 0x1D };

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* spStackData;
    TBO_InstanceData* GetInstanceData(unsigned int auiStackID) const;
};

namespace InventoryUserUIUtils {
    bool IsValidItem(const BGSInventoryItem& arItem, unsigned int auiStackID);
}
// PowerArmor::GetFrameKeyword
extern BGSKeyword* PowerArmor_GetArmorKeyword();

class PowerArmorModMenu {
public:
    virtual bool GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const;
};

bool PowerArmorModMenu::GetIsValidInventoryItem(const BGSInventoryItem& arItem, unsigned int auiStackID) const
{
    bool isValid = InventoryUserUIUtils::IsValidItem(arItem, auiStackID);
    if (isValid) {
        TESBoundObject* pObject = arItem.pObject;
        isValid = pObject && pObject->cFormType == ARMO_ID
            && static_cast<TESObjectARMO*>(pObject)->KeywordForm.HasKeyword(PowerArmor_GetArmorKeyword(), arItem.GetInstanceData(auiStackID));
    }
    return isValid;
}
}   // namespace ns_PowerArmorModMenu_GetIsValidInventoryItem

// @f4 0x140ba3580  game/interface/menus/PowerArmorModMenu.cpp:198
struct Arg;
struct Result;
Result* InterfaceStrings_QPowerArmorModMenu(Arg* arg);
void BSFixedString_QString(Result* result);

// Passes what the first helper finds for the argument to the second.
void PowerArmorModMenu_GetMenuName(Arg* arg)
{
    BSFixedString_QString(InterfaceStrings_QPowerArmorModMenu(arg));
}

// @f4 0x140ba35a0  game/interface/menus/PowerArmorModMenu.cpp:204
namespace ns_PowerArmorModMenu_GetWorkbenchHasInventory {
class PowerArmorModMenu;

bool PowerArmorModMenu_GetWorkbenchHasInventory(const PowerArmorModMenu*)
{
    return true;
}
}   // namespace ns_PowerArmorModMenu_GetWorkbenchHasInventory

// @f4 0x140ba36c0  game/interface/menus/PowerArmorModMenu.cpp:676
namespace ns_PowerArmorModMenu_ResetHighlight {
struct PowerArmorModMenu;

struct PowerArmorModMenu
{
    virtual void vf0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void HighlightWeaponPart();
};


void PowerArmorModMenu_ResetHighlight(PowerArmorModMenu* apArg1)
{
    apArg1->HighlightWeaponPart();
}
}   // namespace ns_PowerArmorModMenu_ResetHighlight

// @f4 0x140ba36d0  game/interface/menus/PowerArmorModMenu.cpp:254
namespace ns_PowerArmorModMenu_OnSwitchBaseItem {

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(this->data);
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(this->data) + size;
        }
        return iterator(item);
    }
};
// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};
// Lists of forms with a count or a value.  src: PC_PDB_2019 (namespace name)
namespace BGSTypedFormValuePair {
    // The count or value of one form.  src: PC_PDB_2019 (union name)
    union SharedVal {
        unsigned int i;
        float f;
    };
    // src: PC_PDB_2019 (bound name)
    void Clear(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& list);
}
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemList;

// A recipe.  src: PC_PDB_2019 (class name); layout src: reasoned (the created object at +60)
class BGSConstructibleObject {
public:
    // src: PC_PDB_2019 (bound name)
    void CalcRequiredItemListForTier(RequiredItemList*& list, unsigned int tier) const;

    uint8_t pad00[0x60];
    TESForm* pCreatedItem;   // +60
};

// The game's data.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipes at +DD0)
class TESDataHandler {
public:
    uint8_t pad000[0xdd0];
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> recipes;   // +DD0
};
// The data handler singleton.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    TESForm* pObject;
    void* spStackData;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }
    unsigned int hInvHandle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !bEntriesInvalid && index >= 0 && unsigned int(index) < StackedEntriesA_iSize ? StackedEntriesA_pBuffer[unsigned int(index)]
                                                                            : InventoryUserUIInterface_INVALID_ENTRY;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* StackedEntriesA_pBuffer;   // +60
    uint32_t StackedEntriesA_iAllocSize;
    uint32_t pad6C;
    uint32_t StackedEntriesA_iSize;                      // +70
    uint32_t pad74;
    bool bEntriesInvalid;                            // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x368];
};

// The base of the workbench menus.  src: PC_PDB_2019 (class name)
class WorkbenchMenuBase : public IMenu {
public:
    // One modification the menu offers.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct ModChoiceData {
        const void* mod;                         // +00
        BGSConstructibleObject* pRecipe;          // +08
        RequiredItemList* pRequiredItems;         // +10
        uint8_t pad18[0x20];
    };
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    int GetSelectedIndex() const;

public:
    InventoryUserUIInterface InvInterface;   // +370  src: PC_PDB_2019 (field names)
    uint8_t pad3F0[0x420];
};

// The menu that modifies a suit of power armor.  src: PC_PDB_2019 (class name)
class PowerArmorModMenu : public ExamineMenu {
    friend struct FindRepairRecipe;

protected:
    // src: PC_PDB_2019 (bound name)
    virtual void OnSwitchBaseItem();

    ModChoiceData RepairData;               // +810  src: PC_PDB_2019 (field names)
    bool bQueuedPreviewedPieceAttach;       // +848
};

// Finds the recipe that makes the selected item.  src: reasoned (an inlined functor)
struct FindRepairRecipe {
    __forceinline bool operator()(BGSConstructibleObject* recipe) const
    {
        if (recipe->pCreatedItem == item->pObject) {
            menu->RepairData.pRecipe = recipe;
            recipe->CalcRequiredItemListForTier(menu->RepairData.pRequiredItems, 0);
            return false;
        }
        return true;
    }
    PowerArmorModMenu* menu;
    const BGSInventoryItem* item;
};

// A new item is selected: finds the recipe that makes it, and the items its repair needs.
// src: PC_PDB_2019 0x140ba36d0
void PowerArmorModMenu::OnSwitchBaseItem()
{
    BGSTypedFormValuePair::Clear(RepairData.pRequiredItems);
    RepairData.pRecipe = 0;
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(InvInterface.GetEntry(GetSelectedIndex()).hInvHandle);
    if (item) {
        FindRepairRecipe find = { this, item };
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>& recipes = BSTSingletonSDMBase_pinstanceS_TESDataHandler->recipes;
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>::iterator it = recipes.begin();
        BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator>::iterator end = recipes.end();
        for (; it != end; ++it) {
            if (*it && !find(*it)) {
                break;
            }
        }
    }
}
}   // namespace ns_PowerArmorModMenu_OnSwitchBaseItem

// @f4 0x140ba37c0  game/interface/menus/PowerArmorModMenu.cpp:281
namespace ns_PowerArmorModMenu_PopulateInventoryItemObj {
namespace Scaleform {
namespace GFx {

// src: Scaleform GFx SDK, value layout and type constants
class Value {
public:
    enum {
        UIntType = 4,
        DisplayObjectType = 10,
        ManagedBitShift = 6,
        TypeMask = 0x8F
    };

    class ObjectInterface {
    public:
        bool SetMember(void* object, const char* name, const Value* value, bool displayObject) throw();
        void ObjectRelease(Value* value, void* object) throw();
    };

    explicit Value(unsigned int number) throw() : pObjectInterface(0), Type(UIntType) {
        mValue.integer = number;
    }

    ~Value() throw() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.object);
        }
    }

    bool IsManagedValue() const throw() {
        return (Type >> ManagedBitShift) & 1;
    }

    bool IsDisplayObject() const throw() {
        return (Type & TypeMask) == DisplayObjectType;
    }

    bool SetMember(const char* name, const Value& value) throw() {
        return pObjectInterface->SetMember(mValue.object, name, &value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union {
        unsigned int integer;
        void* object;
    } mValue;
};

}
}

struct SelectionKey {
    unsigned int iBits;
};

struct SelectionContext;

class PowerArmorModMenu {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual unsigned int GetInventoryEntryEquipState(SelectionContext* context);
};

void ExamineMenu_PopulateInventoryItemObj(PowerArmorModMenu* menu, const SelectionKey* key) throw();

void PowerArmorModMenu_PopulateInventoryItemObj(PowerArmorModMenu* menu, const SelectionKey* ahOwner, SelectionContext* arEntry,
    Scaleform::GFx::Value* arItemObj) {
    const SelectionKey selected = *ahOwner;
    ExamineMenu_PopulateInventoryItemObj(menu, &selected);
    Scaleform::GFx::Value value(menu->GetInventoryEntryEquipState(arEntry));
    arItemObj->SetMember("equipState", value);
}
}   // namespace ns_PowerArmorModMenu_PopulateInventoryItemObj

// @f4 0x140ba3870  game/interface/menus/PowerArmorModMenu.cpp:288
namespace ns_PowerArmorModMenu_PreDisplay {
class ProcessLists;

// src: RTTI (.?AVPowerArmorModMenu@@, a workbench menu); fields from this function; slot 40 is called with +0x548 set
class TESObjectREFR;
class TESBoundObject;
class PowerArmorModMenu {
public:
    virtual void v00();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void GetCurrentObj();
    virtual void FindWeaponMods();
    virtual void BuildPossibleModList();
    virtual void SwitchMod();
    virtual void NextItemPart();
    virtual void PreviousItemPart();
    virtual void AttachModToPreview();
    virtual void GetInitialObjectInstanceExtra();
    virtual void GetObjectInstanceExtra();
    virtual void GetItemExtraDataList();
    virtual void HighlightWeaponPart();

    uint8_t unk008[0x2f0];
    TESObjectREFR* spWorkbenchRef;       // 2F8 (the power armor reference)
    uint8_t unk300[0x248];
    TESBoundObject* ModdedInventoryItem_pObject;         // 548 (the pending change)
    uint8_t unk550[0x2f8];
    bool bQueuedPreviewedPieceAttach;            // 848
};

extern ProcessLists* TaskQueueInterface_pInstance;   // the process lists (modding-community name)
void VatsEffectControl_ClearTargets();                 // ends the current inventory batch
void VatsEffectControl_Disable(bool flag);        // refreshes the inventory
void TESObjectREFR_RemoveTemporaryInventoryItems(void* reference);  // updates the reference's 3D
void TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(ProcessLists* lists, void* reference, bool flag, void* change, bool a, bool b);  // queues the update

// src: RTTI (slot 5 of PowerArmorModMenu's vtable); the function's name is not known. When the menu is dirty,
// refreshes the inventory and the power armor's 3D, applies a pending change through slot 40, queues the update
// and clears the flag.
void PowerArmorModMenu_PreDisplay(PowerArmorModMenu* menu)
{
    if (menu->bQueuedPreviewedPieceAttach) {
        VatsEffectControl_ClearTargets();
        VatsEffectControl_Disable(true);
        TESObjectREFR_RemoveTemporaryInventoryItems(menu->spWorkbenchRef);
        if (menu->ModdedInventoryItem_pObject) {
            menu->HighlightWeaponPart();
        }
        TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(TaskQueueInterface_pInstance, menu->spWorkbenchRef, true, &menu->ModdedInventoryItem_pObject, false, false);
        menu->bQueuedPreviewedPieceAttach = false;
    }
}
}   // namespace ns_PowerArmorModMenu_PreDisplay

// @f4 0x140ba3900  game/interface/menus/PowerArmorModMenu.cpp:314
char* WorkbenchMenuBase_QCurrentModChoiceData();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* PowerArmorModMenu_QCurrentModChoiceData(layout::PowerArmorModMenu* self)
{
    uint8_t value1 = self->bRepairing;
    if (value1 != 0) {
        return (reinterpret_cast<char*>(&self->RepairData));
    }
    return WorkbenchMenuBase_QCurrentModChoiceData();
}

// @f4 0x140ba3a80  game/interface/menus/PowerArmorModMenu.cpp:589
namespace ns_PowerArmorModMenu_RepairSelectedItem {
// Placeholders stand for addresses the shared symbol map does not name.
extern "C" {
void* BGSInventoryInterface_RequestInventoryItem(void* table, const void* entry);
void* BGSInventoryItem_GetExtraDataAt(void* strings, uint16_t code);
bool ExtraDataList_IsDamaged(void* entry);
void SendHUDMessage_ShowHUDMessage(void* messageBox, int kind, bool confirm, bool enabled);
}

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern void* sNoNeedToRepairMessage_uValue_str;

// One 32-byte entry of the menu's option list.
struct ModEntry
{
    uint64_t ident;
    uint32_t flags;          // bit 31: the name code lives in this entry
    uint32_t reserved;
    union {
        const uint16_t* externalCode;
        uint64_t inlineCode;
    } name;
};

extern ModEntry InventoryUserUIInterface_INVALID_ENTRY;

struct PowerArmorModMenu
{
    void (**vtable)(PowerArmorModMenu* self);   // entry 27 is the selection handler
    char padding[0x2f0 - sizeof(void*)];
    uint8_t bRepairing;
    char gap[0x3d0 - 0x2f1];
    ModEntry* InvInterface_StackedEntriesA_pBuffer;
    char gap2[8];
    uint32_t InvInterface_StackedEntriesA_iSize;
    char tail[4];
    uint8_t InvInterface_bEntriesInvalid;

    int ExamineMenu_GetSelectedIndex();
    void onModSelected();
};

// src: RTTI (PowerArmorModMenu, virtual slot 58)
void PowerArmorModMenu::onModSelected()
{
    const ModEntry* entry;
    int index = ExamineMenu_GetSelectedIndex();
    if (!InvInterface_bEntriesInvalid && index >= 0 && static_cast<uint32_t>(index) < InvInterface_StackedEntriesA_iSize)
        entry = reinterpret_cast<const ModEntry*>(
            reinterpret_cast<uintptr_t>(InvInterface_StackedEntriesA_pBuffer) + (static_cast<uint64_t>(static_cast<uint32_t>(index)) << 5));
    else
        entry = &InventoryUserUIInterface_INVALID_ENTRY;

    void* strings = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry);
    if (strings)
    {
        const uint16_t* code;
        if (entry->flags & 0x80000000u)
            code = reinterpret_cast<const uint16_t*>(&entry->name.inlineCode);
        else
            code = entry->name.externalCode;
        void* found = BGSInventoryItem_GetExtraDataAt(strings, *code);
        if (ExtraDataList_IsDamaged(found))
        {
            bRepairing = 1;
            vtable[27](this);
            return;
        }
        SendHUDMessage_ShowHUDMessage(sNoNeedToRepairMessage_uValue_str, 0, true, true);
    }
}
}   // namespace ns_PowerArmorModMenu_RepairSelectedItem

// @f4 0x140ba3c30  game/interface/menus/PowerArmorModMenu.cpp:360
namespace ns_PowerArmorModMenu_ShowBuildFailureMessage {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();

__forceinline void* HeapAllocate(unsigned __int64 aSize) throw()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
}

class ExamineMenu;
class BGSInventoryItem;
class BGSInventoryInterface;
class ExtraDataList;

template<class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

class BGSTypedFormValuePair {
public:
    union SharedVal {
        unsigned int i;
        float f;
    };
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const throw() { return !size ? 0 : static_cast<const T*>(data); }
    const T* end() const throw() { return !size ? 0 : static_cast<const T*>(data) + size; }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RequiredItemArray;

class ExamineConfirmMenu {
public:
    struct InitData {
        char pad[0x58];
        static void* operator new(size_t aSize) throw() { return HeapAllocate(aSize); }
    };
    struct InitDataRepairFailure : InitData {
        InitDataRepairFailure(const RequiredItemArray& arRequiredItems) throw();
    };
    class ICallback {
    public:
        const void* vtable;
    };
};

extern const void* RepairFailureCallback_vftable[];

struct InventoryUserUIInterfaceEntry {
    unsigned int invHandle;
    unsigned int pad04;
    unsigned int stackCapacityAndLocal;
    unsigned int pad0c;
    union {
        unsigned short* heapStackIndex;
        unsigned short localStackIndex[4];
    };
    unsigned int stackCount;
    const unsigned short* QStackIndex() const throw() {
        return (stackCapacityAndLocal & 0x80000000) ? localStackIndex : heapStackIndex;
    }
};

extern InventoryUserUIInterfaceEntry InventoryUserUIInterface_INVALID_ENTRY;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern const char* sNoNeedToRepairMessage_uValue_str;

extern int ExamineMenu_GetSelectedIndex(const ExamineMenu* self) throw();
extern const BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(const BGSInventoryInterface* self, const unsigned int& arHandleID) throw();
extern const ExtraDataList* BGSInventoryItem_GetExtraDataAt(const BGSInventoryItem* self, unsigned int auiIndex) throw();
extern bool ExtraDataList_IsDamaged(const ExtraDataList* self) throw();
extern void SendHUDMessage_ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning) throw();
extern void ExamineMenu_ShowConfirmMenu(ExamineMenu* self, ExamineConfirmMenu::InitData* apData, ExamineConfirmMenu::ICallback* apCallback) throw();

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        char pad0[0x10];
        const RequiredItemArray* pRequiredItems;
        char pad18[0x20];
    };
    virtual ~WorkbenchMenuBase();
protected:
    virtual void ShowBuildFailureMessage();
};

class ExamineMenu : public WorkbenchMenuBase {
public:
    char pad008[0x2e8];
    bool bShowingBuildFailure;
    char pad2f1[0xdf];
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> invInterfaceEntries;
    bool bInvalidSelection;
    char pad3e9[0x427];
};

class PowerArmorModMenu;

struct ExamineConfirmMenu_ICallback : ExamineConfirmMenu::ICallback {
    PowerArmorModMenu* pThisMenu;
    __forceinline ExamineConfirmMenu_ICallback(PowerArmorModMenu* apMenu) throw() : pThisMenu(apMenu) { vtable = RepairFailureCallback_vftable; }
    static void* operator new(size_t aSize) throw() { return HeapAllocate(aSize); }
};

struct RepairFailureLambda {
    ExamineConfirmMenu::InitData** pinitData;
    PowerArmorModMenu* __this;
};
extern int PowerArmorModMenu_lambda_d42321dd_operator_call(const RepairFailureLambda* self, TESForm* apForm, BGSTypedFormValuePair::SharedVal aValue) throw();

class PowerArmorModMenu : public ExamineMenu {
public:
    WorkbenchMenuBase::ModChoiceData RepairData;
    bool bQueuedPreviewedPieceAttach;
protected:
    virtual void ShowBuildFailureMessage();
};

// src: PC_PDB_2019 0x140ba3c30
void PowerArmorModMenu::ShowBuildFailureMessage()
{
    if (bShowingBuildFailure) {
        int index = ExamineMenu_GetSelectedIndex(this);
        const InventoryUserUIInterfaceEntry& entry =
            (!bInvalidSelection && index >= 0 && (unsigned)index < invInterfaceEntries.size)
                ? static_cast<InventoryUserUIInterfaceEntry*>(invInterfaceEntries.data)[(unsigned)index]
                : InventoryUserUIInterface_INVALID_ENTRY;
        const BGSInventoryItem* item = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry.invHandle);
        if (item) {
            if (!ExtraDataList_IsDamaged(BGSInventoryItem_GetExtraDataAt(item, entry.QStackIndex()[0]))) {
                SendHUDMessage_ShowHUDMessage(sNoNeedToRepairMessage_uValue_str, 0, true, true);
            } else {
                ExamineConfirmMenu::InitData* pinitData = new ExamineConfirmMenu::InitDataRepairFailure(*RepairData.pRequiredItems);
                RepairFailureLambda lambda = { &pinitData, this };
                if (const RequiredItemArray* pItems = RepairData.pRequiredItems) {
                    for (const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = pItems->begin(), *last = pItems->end(); it != last; ++it) {
                        if (!PowerArmorModMenu_lambda_d42321dd_operator_call(&lambda, it->first, it->second))
                            break;
                    }
                }
                ExamineMenu_ShowConfirmMenu(this, pinitData, new ExamineConfirmMenu_ICallback(this));
            }
            bShowingBuildFailure = false;
        }
    } else {
        WorkbenchMenuBase::ShowBuildFailureMessage();
    }
}
}   // namespace ns_PowerArmorModMenu_ShowBuildFailureMessage

// @f4 0x140ba3e20  game/interface/menus/PowerArmorModMenu.cpp:445
namespace ns_PowerArmorModMenu_ShowCurrent3D {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence) throw();
public:
    void Deallocate(void* apMem, bool abAligned) throw();

    static MemoryManager& GetSingleton() throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
};


template <class CharT, int Size, class AllocPolicy>
class BSStringT {
public:
    BSStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() throw() {
        CharT* str = pString;
        if (str) {
            MemoryManager::GetSingleton().Deallocate(str, false);
        }
    }
    CharT* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};


class TESDescription {
public:
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol>& arOut, const TESForm* apForm) const throw();
};

namespace BGSMod {
    namespace Attachment {
        class Mod {
        public:
            uint8_t pad[0x30];
            TESDescription kDescription;
        };
    }
}

class ExtraDataList {
public:
    BGSMod::Attachment::Mod* GetLegendaryMod() const throw();
};

class BGSInventoryItem {
public:
    const char* GetDisplayFullName(unsigned int auiStackID) const throw();
    const ExtraDataList* GetExtraDataAt(unsigned int auiStackID) const throw();
};

namespace Scaleform {
    namespace GFx {
        class Value {
        public:
            enum ValueType {
                VT_Undefined = 0,
                VT_String = 6,
                VT_DisplayObject = 10,
                VT_ManagedBit = 0x40,
                VT_TypeMask = 0x8F
            };

            class ObjectInterface {
            public:
                void ObjectRelease(Value* pval, void* pdata) throw();
                bool SetMember(void* pdata, const char* name, const Value& val, bool isdobj) throw();
            };

            Value(const char* pstr) throw() : pObjectInterface(0), Type(VT_String) {
                mValue.pString = pstr;
            }

            ~Value() throw() {
                if (IsManagedValue()) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                }
            }

            bool IsManagedValue() const throw() {
                return managed != 0;
            }

            bool SetMember(const char* name, const Value& val) throw() {
                return pObjectInterface->SetMember(
                    mValue.pData,
                    name,
                    val,
                    (Type & VT_TypeMask) == VT_DisplayObject);
            }

            ObjectInterface* pObjectInterface;
            union {
                uint32_t Type;
                struct {
                    uint32_t typeLow : 6;
                    uint32_t managed : 1;
                };
            };
            union {
                void* pData;
                const char* pString;
            } mValue;
        };
    }
}

namespace UIUtils {
    void SetText(Scaleform::GFx::Value& arValue, const char* apText, bool abHTML, bool abSetFromCode) throw();
}

class ExamineMenu {
protected:
    BGSInventoryItem* GetModdedInventoryItem() throw();

public:
    virtual ~ExamineMenu();
    uint8_t pad0[0x18];
    Scaleform::GFx::Value MenuObj;
    uint8_t pad1[0x470];
    Scaleform::GFx::Value ItemName_tf;
};

class PowerArmorModMenu : public ExamineMenu {
protected:
    virtual void ShowCurrent3D();
};

// src: PC_PDB_2019 0x140ba3e20
void PowerArmorModMenu::ShowCurrent3D() {
    const char* itemName = GetModdedInventoryItem() ? GetModdedInventoryItem()->GetDisplayFullName(0) : "";
    UIUtils::SetText(ItemName_tf, itemName, true, true);

    BSStringT<char, -1, DynamicMemoryManagementPol> description;
    BGSInventoryItem* pmoddedInventoryItem = GetModdedInventoryItem();
    if (pmoddedInventoryItem) {
        const ExtraDataList* extra = pmoddedInventoryItem->GetExtraDataAt(0);
        BGSMod::Attachment::Mod* plegendaryMod = extra->GetLegendaryMod();
        if (plegendaryMod) {
            plegendaryMod->kDescription.GetDescription(description, 0);
        }
        MenuObj.SetMember("legendaryItemDescription", Scaleform::GFx::Value(description.pString ? description.pString : ""));
    }
}
}   // namespace ns_PowerArmorModMenu_ShowCurrent3D

// @f4 0x140ba3f70  game/interface/menus/PowerArmorModMenu.cpp:463
namespace ns_PowerArmorModMenu_ToggleItemEquipped {
struct PowerArmorModEntry {
    char unknown[0x20];
};

struct PowerArmorModEntries {
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;
};

extern const PowerArmorModEntry InventoryUserUIInterface_INVALID_ENTRY;

struct PowerArmorModMenu {
    virtual void Slot0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual int SelectMod(const PowerArmorModEntry& entry);

    char unknown[0x3c8];
    PowerArmorModEntries InvInterface_StackedEntriesA;
    bool InvInterface_bEntriesInvalid;

    void ToggleItemEquipped();
};

int ExamineMenu_GetSelectedIndex(PowerArmorModMenu* menu);
void PowerArmorModMenu_UnequipSelectedItem(PowerArmorModMenu* menu);
void PowerArmorModMenu_EquipSelectedItem(PowerArmorModMenu* menu);

void PowerArmorModMenu::ToggleItemEquipped()
{
    const int selectedIndex = ExamineMenu_GetSelectedIndex(this);
    const PowerArmorModEntry* entry;
    if (!InvInterface_bEntriesInvalid && selectedIndex >= 0 && static_cast<unsigned>(selectedIndex) < InvInterface_StackedEntriesA.elements.size) {
        entry = static_cast<const PowerArmorModEntry*>(InvInterface_StackedEntriesA.storage.data) + static_cast<unsigned>(selectedIndex);
    } else {
        entry = &InventoryUserUIInterface_INVALID_ENTRY;
    }
    if (SelectMod(*entry) == 1) {
        PowerArmorModMenu_UnequipSelectedItem(this);
    } else {
        PowerArmorModMenu_EquipSelectedItem(this);
    }
}
}   // namespace ns_PowerArmorModMenu_ToggleItemEquipped

// @f4 0x140ba3fe0  game/interface/menus/PowerArmorModMenu.cpp:471
namespace ns_PowerArmorModMenu_UpdateModChoiceList {
class PowerArmorModMenu
{
public:
    virtual void v0();
    virtual void Call();
    virtual void MapCodeObjectFunctions();
    virtual void ProcessMessage();
    virtual void AdvanceMovie();
    virtual void PreDisplay();
    virtual void PostDisplay();
    virtual void PassesRenderConditionText();
    virtual void SetIsTopButtonBar();
    virtual void OnMenuStackChanged();
    virtual void OnMenuDisplayStateChanged();
    virtual void OnAddedToMenuStack();
    virtual void OnRemovedFromMenuStack();
    virtual void CanAdvanceMovie();
    virtual void CanHandleWhenDisabled();
    virtual void OnButtonEventRelease();
    virtual void CacheShaderFXQuadsForRenderer_Impl();
    virtual void TransferCachedShaderFXQuadsForRenderer();
    virtual void SetViewportRect();
    virtual void AppendShaderFXInfos();
    virtual void OnHideMenu();
    virtual void UpdateMenu();
    virtual void BuildCanceled();
    virtual void BuildConfirmed();
    virtual void GetWorkbenchHasInventory();
    virtual void QCurrentModChoiceData();
    virtual void ShowBuildFailureMessage();
    virtual void TryCreate();
    virtual void GetInventoryEntryEquipState();
    virtual void ShowCurrent3D();
    virtual void* Get();
    virtual void Apply(void* a, void* b);

    void PowerArmorModMenu_UpdateModChoiceList();
    void ExamineMenu_UpdateModChoiceList();

    char pad08[0x440 - 0x8];
    void* SlotObjects_pBuffer;         // 0x440
    char pad448[0x450 - 0x448];
    uint32_t SlotObjects_iSize;      // 0x450
    char pad454[0x508 - 0x454];
    char ModSlotList_pObjectInterface[8];         // 0x508
};

void PowerArmorModMenu::PowerArmorModMenu_UpdateModChoiceList()
{
    if (SlotObjects_pBuffer)
        SlotObjects_iSize = 0;
    Apply(Get(), ModSlotList_pObjectInterface);
    ExamineMenu_UpdateModChoiceList();
}
}   // namespace ns_PowerArmorModMenu_UpdateModChoiceList

// @f4 0x140ba4ab0  game/interface/menus/PowerArmorModMenu.cpp:215
namespace ns_PowerArmorModMenu_lambda_f659dd12_operator_call {
struct Handle {
    void* possibleObjectModsA;
};

void BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(void* owner, Handle* handle);

// PowerArmorModMenu_lambda_f659dd12_operator_call: passes a copy of a handle to the owner and reports success.  src: reasoned name (placeholder kept)
int PowerArmorModMenu_lambda_f659dd12_operator_call(const Handle* handle, void* apItem)
{
    Handle copy = *handle;
    BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(apItem, &copy);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmorModMenu_lambda_f659dd12_operator_call

// @f4 0x140ba4c40  game/interface/menus/PowerArmorModMenu.cpp:216
namespace ns_PowerArmorModMenu_lambda_cf9576ac_operator_call {
struct Target;
void AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_PowerArmorModMenu(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PowerArmorModMenu_lambda_cf9576ac_operator_call(Target** slot)
{
    AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_PowerArmorModMenu(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmorModMenu_lambda_cf9576ac_operator_call

// @f4 0x140ba4c80  game/interface/menus/PowerArmorModMenu.cpp:262
namespace ns_PowerArmorModMenu_lambda_bfd0e16a_operator_call {
struct lambda_bfd0e16a { const BGSInventoryItem** pitem; layout::PowerArmorModMenu* __this; };   // the members used here

void BGSConstructibleObject_CalcRequiredItemListForTier(uint64_t, uint64_t, uint64_t);

uint64_t PowerArmorModMenu_lambda_bfd0e16a_operator_call(lambda_bfd0e16a* self,int64_t apForm)

{

  if (*(int64_t *)(apForm + 0x60) == **(int64_t **)self->pitem) {

    self->__this->RepairData.pRecipe = reinterpret_cast<const BGSConstructibleObject*>(apForm);

    BGSConstructibleObject_CalcRequiredItemListForTier((uint64_t)(apForm),(uint64_t)(&self->__this->RepairData.pRequiredItems),(uint64_t)(0));

    return 0;

  }

  return 1;

}
}   // namespace ns_PowerArmorModMenu_lambda_bfd0e16a_operator_call

// @f4 0x140ba4fb0  game/interface/menus/PowerArmorModMenu.cpp:387
namespace ns_PowerArmorModMenu_lambda_e5813745_operator_call {
struct Form
{
    char pad00[0x1a];
    uint8_t cFormType;               // 0x1a
    char pad1b[0x158 - 0x1b];
    void* field158;             // 0x158
};

struct BGSInventoryItem_Stack
{
    char pad00[0x10];
    BGSInventoryItem_Stack* spNextStack;   // 0x10
    char pad18[8];
    int uiCount;                  // 0x20
};

struct BGSInventoryItem
{
    Form* pObject;       // 0x00
    BGSInventoryItem_Stack* spStackData;   // 0x08
};

struct Source
{
    Form* form;       // 0x00
};

int BGSTypedFormValuePair_GetFormValue(void* a, Form* b);

template <class F>
inline int VisitList(BGSInventoryItem_Stack* node, F& visitor)
{
    int result = 1;
    do {
        if (!node)
            break;
        result = visitor(node);
        node = node->spNextStack;
    } while (result == 1);
    return result;
}

struct SumValues
{
    int* total;
    int operator()(BGSInventoryItem_Stack* node) { *total += node->uiCount; return 1; }
};

struct Owner
{
    Source* pingredient;   // 0x00
    int* totalAvailable;                  // 0x08
    int PowerArmorModMenu_lambda_e5813745_operator_call(BGSInventoryItem* args);
};

int Owner::PowerArmorModMenu_lambda_e5813745_operator_call(BGSInventoryItem* arItem)
{
    Form* a = arItem->pObject;
    int available = 0;
    Form* first = (a && a->cFormType == 0x23) ? a : 0;
    Form* b = pingredient->form;
    Form* second = (b && b->cFormType == 8) ? b : 0;
    if (first && second)
    {
        available = BGSTypedFormValuePair_GetFormValue(first->field158, second);
        if (available)
        {
            int sum = 0;
            SumValues f = { &sum };
            VisitList(arItem->spStackData, f);
            available *= sum;
        }
    }
    else if (a == b)
    {
        SumValues f = { &available };
        VisitList(arItem->spStackData, f);
    }
    *totalAvailable += available;
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmorModMenu_lambda_e5813745_operator_call

// @f4 0x140ba50d0  game/interface/menus/PowerArmorModMenu.cpp:490
namespace ns_PowerArmorModMenu_lambda_765d97b0_operator_call {

// A temporary built and destroyed around the call.
struct Temp
{
    uint8_t unk00[0x10];
};

void BGSInventoryItem_ctor(Temp* temp); // constructor
void BGSInventoryItem_dtor(Temp* temp); // destructor
void TESObjectREFR_AddTemporaryInventoryItem(void* manager, Temp* temp);

extern void* pPlayer_2;

struct Object
{
    int PowerArmorModMenu_lambda_765d97b0_operator_call(Form** form);
};

int Object::PowerArmorModMenu_lambda_765d97b0_operator_call(Form** arItem)
{
    if ((*arItem)->formType == 0x1d)
    {
        Temp newItem;
        BGSInventoryItem_ctor(&newItem);
        TESObjectREFR_AddTemporaryInventoryItem(pPlayer_2, &newItem);
        BGSInventoryItem_dtor(&newItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmorModMenu_lambda_765d97b0_operator_call

// @f4 0x140ba5120  game/interface/menus/PowerArmorModMenu.cpp:497
namespace ns_PowerArmorModMenu_lambda_765d97b0_helper_func_cdecl {
// The object being inspected.
struct TESBoundObject
{
    unsigned char pad1a[0x1a];
    uint8_t cFormType;             // 0x1a
};

// The owner.
struct BGSInventoryItem
{
    TESBoundObject* pObject;           // 0x00
};

// The temporary reference pair.
struct Temp
{
    void* pObject;             // 0x00
    void* spStackData;                // 0x08
};

extern "C" void* pPlayer_2;
extern "C" void BGSInventoryItem_ctor(Temp* temp, BGSInventoryItem* self);
extern "C" void BGSInventoryItem_dtor(Temp* temp);
extern "C" void TESObjectREFR_AddTemporaryInventoryItem(void* owner, Temp* temp);

// Reports the object when it is the expected type.
extern "C" int32_t PowerArmorModMenu_lambda_765d97b0_helper_func_cdecl(BGSInventoryItem* arItem)
{
    TESBoundObject* object = arItem->pObject;
    if (object->cFormType == ARMO_ID)
    {
        Temp temp;
        BGSInventoryItem_ctor(&temp, arItem);
        TESObjectREFR_AddTemporaryInventoryItem(pPlayer_2, &temp);
        BGSInventoryItem_dtor(&temp);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmorModMenu_lambda_765d97b0_helper_func_cdecl

// @f4 0x140ba5190  game/interface/menus/PowerArmorModMenu.cpp:524
namespace ns_PowerArmorModMenu_lambda_636a6957_operator_call {
struct lambda_636a6957 { unsigned int* equippableStack; };   // the members used here

uint8_t ExtraDataList_IsBroken(ExtraDataList*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PowerArmorModMenu_lambda_636a6957_operator_call(lambda_636a6957* self, layout::BGSInventoryItem_Stack* arStack, uint32_t aStackIndex)
{
    ExtraDataList* value1 = arStack->spExtra.pPtr;
    uint8_t result2 = ExtraDataList_IsBroken(value1);
    if (result2 == 0) {
        char* value3 = reinterpret_cast<char*>(self->equippableStack);
        *reinterpret_cast<uint32_t*>(value3) = aStackIndex;
    }
    char* value5 = reinterpret_cast<char*>(self->equippableStack);
    uint32_t value6 = *reinterpret_cast<uint32_t*>(value5);
    bool value7 = value6 == 0xFFFFFFFF;
    return value7;
}
}   // namespace ns_PowerArmorModMenu_lambda_636a6957_operator_call

// @f4 0x140ba51f0  game/interface/menus/PowerArmorModMenu.cpp:554
namespace ns_PowerArmorModMenu_lambda_018e1382_operator_call {
struct InventoryUserUIInterfaceEntry { layout::InventoryInterface_Handle hInvHandle; };   // the members used here

// addr: 0x140ba51f0
// src: public symbol name, PC_PDB_2019 0x140ba51f0 (Game/Interface/Menus/PowerArmorModMenu.cpp)
// Lambda operator for each inventory handle: when the handle's item is the captured item, walks its stacks
// with a second lambda, then advances the captured index and keeps going while no entry has been selected.

struct LocalBGSInventoryItem;
struct LocalBGSInventoryInterface;

// BGSInventoryInterface::RequestInventoryItem
const LocalBGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(const LocalBGSInventoryInterface* apThis, const uint32_t& auiHandleID);

extern LocalBGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;   // BGSInventoryInterface singleton

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// the outer lambda's captures, all by reference
struct ModEntryCaptures
{
    const LocalBGSInventoryItem** pitem;   // 00
    void* spextra;                              // 08
    int* newindex;                        // 10
    int* curindex;                         // 18
};

// the stack lambda's view of the outer captures
struct ModEntryContext
{
    void* pEntries;          // 00
    int* piSelectedIndex;    // 08
    int* piCurrentIndex;     // 10
};

// the captures of the lambda passed to ForEachStack, all by reference
struct StackCaptures
{
    const uint32_t* __this;                  // 00
    uint32_t* uiourStackID;                    // 08
    uint32_t* uiitemStackID;                    // 10
    ModEntryContext* arFunctor;        // 18
};

// BGSInventoryItem::ForEachStack with the stack lambda (template instance)
void BGSInventoryItem_ForEachStack_lambda_8a9ad0e5(const LocalBGSInventoryItem* apItem, StackCaptures& arFunctor);

ForEachResult PowerArmorModMenu_lambda_018e1382_operator_call(const ModEntryCaptures* apCaptures, const InventoryUserUIInterfaceEntry* apEntry)
{
    const uint32_t& arEntry = apEntry->hInvHandle.uiID;
    if (BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry) == *apCaptures->pitem)
    {
        ModEntryContext context = { apCaptures->spextra, apCaptures->newindex, apCaptures->curindex };
        const LocalBGSInventoryItem* pItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, arEntry);
        if (pItem)
        {
            uint32_t uiStackIndex = 0;
            uint32_t uiStackCount = 0;
            StackCaptures functor = { &arEntry, &uiStackIndex, &uiStackCount, &context };
            BGSInventoryItem_ForEachStack_lambda_8a9ad0e5(pItem, functor);
        }
    }
    ++*apCaptures->curindex;
    return *apCaptures->newindex == -1 ? kContinue : kStop;
}
}   // namespace ns_PowerArmorModMenu_lambda_018e1382_operator_call

// @f4 0x140ba52d0  game/interface/menus/PowerArmorModMenu.cpp:558
namespace ns_PowerArmorModMenu_lambda_4bb371bd_operator_call {
bool ExtraDataList_CompareListForUI(void* a, void* b);

struct BGSInventoryItem_Stack
{
    uint8_t unk00[0x18];
    void*   spExtra; // 0x18
};

// A search functor: copies the fallback into the result unless the item matches; stops once the result is set.
struct Finder
{
    int PowerArmorModMenu_lambda_4bb371bd_operator_call(BGSInventoryItem_Stack* item);

    void**   target;   // 0x00
    int32_t* result;   // 0x08
    int32_t* fallback; // 0x10
};

int Finder::PowerArmorModMenu_lambda_4bb371bd_operator_call(BGSInventoryItem_Stack* arStack)
{
    void* t = *target;
    if (!ExtraDataList_CompareListForUI(arStack->spExtra, t))
    {
        *result = *fallback;
    }
    return *result == -1;
}
}   // namespace ns_PowerArmorModMenu_lambda_4bb371bd_operator_call

// @f4 0x140ba5380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmorModMenu_lambda_72b34d25_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool PowerArmorModMenu_lambda_72b34d25_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PowerArmorModMenu_lambda_72b34d25_operator_call

// @f4 0x140ba5400  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmorModMenu_lambda_8a42e430_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PowerArmorModMenu_lambda_8a42e430_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PowerArmorModMenu_lambda_8a42e430_operator_call

// @f4 0x140ba5480  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmorModMenu_lambda_79b31cbf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool PowerArmorModMenu_lambda_79b31cbf_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PowerArmorModMenu_lambda_79b31cbf_operator_call

// @f4 0x140ba5500  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmorModMenu_lambda_18068cee_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool PowerArmorModMenu_lambda_18068cee_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSShaderData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PowerArmorModMenu_lambda_18068cee_operator_call

// @f4 0x140ba5580  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PowerArmorModMenu_lambda_a7228b2d_operator_call {
struct Manager
{
    uint8_t unk000[0x200];
    uint8_t queue[1]; // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, void* item, uint32_t id);

struct Visitor
{
    bool PowerArmorModMenu_lambda_a7228b2d_operator_call(void* const& item);

    uint32_t id; // 0x00
};

// Queues the item under this visitor's id, when there is one; always asks to continue.
bool Visitor::PowerArmorModMenu_lambda_a7228b2d_operator_call(void* const& aHandle)
{
    if (aHandle)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->queue, aHandle, id);
    }
    return false;
}
}   // namespace ns_PowerArmorModMenu_lambda_a7228b2d_operator_call

// @f4 0x140ba5610  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_fea6ddc8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PowerArmorModMenu_lambda_fea6ddc8_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_fea6ddc8_operator_call

// @f4 0x140ba5660  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_fea6ddc8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmorModMenu_lambda_fea6ddc8_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_fea6ddc8_helper_func_cdecl

// @f4 0x140ba56c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_471349ac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmorModMenu_lambda_471349ac_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_471349ac_operator_call

// @f4 0x140ba5710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_471349ac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PowerArmorModMenu_lambda_471349ac_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_471349ac_helper_func_cdecl

// @f4 0x140ba5770  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_89754773_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool PowerArmorModMenu_lambda_89754773_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_89754773_operator_call

// @f4 0x140ba5790  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_89754773_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PowerArmorModMenu_lambda_89754773_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_89754773_helper_func_cdecl

// @f4 0x140ba57c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_9bd3cf75_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool PowerArmorModMenu_lambda_9bd3cf75_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_9bd3cf75_operator_call

// @f4 0x140ba57e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_9bd3cf75_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PowerArmorModMenu_lambda_9bd3cf75_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_9bd3cf75_helper_func_cdecl

// @f4 0x140ba5830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_82e9d54e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PowerArmorModMenu_lambda_82e9d54e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_82e9d54e_operator_call

// @f4 0x140ba5850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PowerArmorModMenu_lambda_82e9d54e_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool PowerArmorModMenu_lambda_82e9d54e_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PowerArmorModMenu_lambda_82e9d54e_helper_func_cdecl

// @f4 0x140ba59e0  shared/formcomponents/BGSMod_Template.h:276
namespace ns_PowerArmorModMenu_lambda_9189089c_operator_call {
class BGSKeyword {
public:
    enum KeywordType {
        kTypeAttachPoint = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType type, uint16_t index);
};

namespace BGSMod {
namespace Attachment {
class Mod {
public:
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk70;
    uint64_t pSwapForm;
    uint64_t unk80;
    uint64_t pBuffer;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t AttachParents_pArray;
    uint64_t unkA8;
    uint64_t FilterKeywords_pArray;
    uint64_t unkB8;
    uint16_t pAttachPoint;
};
}
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}

template <class T, class Allocator> uint32_t AddUnique(BSTArray<T, Allocator>& array, T const& item);

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static uint32_t ComputeHash(Key const& key) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, (uint64_t)key, 0);
        return crc;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};
template <class Key, class Value, class Storage, class Hash, class Alloc, int N> struct BSTScatterTableTraits {};

template <class Traits> struct BSTScatterTableKernel {
    struct NoOpPreviousValueFunctor {};
    template <class Functor>
    bool SetAt(BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage>* entries, uint32_t hash,
               BGSKeyword* const& key, const uint32_t& value, Functor& functor);
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
private:
    void Rehash();
public:
    typedef BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage> Entry;
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t pThreadScrapHeap;
    Entry* pTable;

    Entry* FindEntry(BGSKeyword* const& key) const {
        uint32_t h = BSTScatterTableDefaultHashPolicy<BGSKeyword*>::ComputeHash(key);
        Entry* e = 0;
        if (pTable) {
            Entry* p = &pTable[h & (uiSize - 1)];
            if (p && p->pNext) {
                do {
                    if (p->key == key) {
                        e = p;
                        break;
                    }
                    p = p->pNext;
                } while (p && p != pTerminator);
            }
        }
        return e;
    }

    bool GetAt(BGSKeyword* const& key, uint32_t& out) const {
        Entry* e = FindEntry(key);
        bool found = (e != 0);
        if (found) {
            out = e->value;
        }
        return found;
    }

    __forceinline void Insert(BGSKeyword* key, BGSKeyword* const& keyRef, uint32_t const& value) {
        uint32_t h = BSTScatterTableDefaultHashPolicy<BGSKeyword*>::ComputeHash(key);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor f;
        if (!SetAt(pTable, h, keyRef, value, f)) {
            do {
                Rehash();
            } while (!SetAt(pTable, h, keyRef, value, f));
        }
    }
};

typedef BSTScatterTableTraits<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSKeyword*>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSKeyword*, uint32_t, BSTScatterTableDefaultKVStorage> >, 8> KeywordTraits;

struct PowerArmorModOwner {
    void* vftable;
    BSTScatterTableBase<KeywordTraits> attachPointMap;
};

struct PowerArmorModFilter {
    PowerArmorModOwner* usedattachpointmap;
    uint32_t* uiindex;
    uint32_t* eresult;
    BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>** arFunc;

    // src: PC_PDB_2019 0x140ba59e0
    uint32_t operator()(BGSMod::Attachment::Mod* const& arInst) const;
};

uint32_t PowerArmorModFilter::operator()(BGSMod::Attachment::Mod* const& arInst) const {
    if (arInst) {
        bool shouldAdd = true;
        BGSKeyword* pkeyword = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kTypeAttachPoint, arInst->pAttachPoint);
        BGSKeyword* keyRef = pkeyword;
        if (pkeyword) {
            uint32_t uiusedindex;
            if (usedattachpointmap->attachPointMap.GetAt(pkeyword, uiusedindex)) {
                shouldAdd = (uiusedindex == 0xFFFFFFFFu || uiusedindex == *uiindex);
            } else {
                usedattachpointmap->attachPointMap.Insert(pkeyword, keyRef, *uiindex);
            }
        }
        if (shouldAdd) {
            AddUnique(**arFunc, arInst);
            *eresult = 1;
        }
    }
    return *eresult;
}
}   // namespace ns_PowerArmorModMenu_lambda_9189089c_operator_call

// @f4 0x140ba5c00  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_PowerArmorModMenu_lambda_ba7a0f48_operator_call {
struct Object;
struct ContainerObject;
struct BGSInventoryItem;
struct BGSInventoryItem_Stack;
struct TESBoundObject;

struct Object
{
    BGSInventoryItem* ritem; // +0x0
};

struct ContainerObject
{
    int i_count; // +0x0
    uint8_t pad4[0x4];
    void* pObj; // +0x8
};

struct BGSInventoryItem
{
    TESBoundObject* pObject; // +0x0
    BGSInventoryItem_Stack* spStackData; // +0x8
};

struct BGSInventoryItem_Stack
{
    uint8_t pad0[0x20];
    int uiCount; // +0x20
};

struct TESBoundObject
{
    uint8_t pad0[0x1a];
    unsigned char cFormType; // +0x1a
};

extern void* pPlayer_2;
void* BGSInventoryItem_ctor(void*, void*, void*);
void* BGSInventoryItem_dtor(void*);
void* TESObjectREFR_AddTemporaryInventoryItem(void*, void*);

int PowerArmorModMenu_lambda_ba7a0f48_operator_call(Object* apArg1, ContainerObject* apContObj)
{
    unsigned char tmp[16];
    if (apContObj != 0)
    {
        BGSInventoryItem* value = apArg1->ritem;
        int value2 = apContObj->i_count;
        apArg1->ritem->pObject = (TESBoundObject*)apContObj->pObj;
        if (value->spStackData != 0)
        {
            value->spStackData->uiCount = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        if (apArg1->ritem->pObject->cFormType == 0x1d)
        {
            BGSInventoryItem_ctor(tmp, apArg1->ritem, value);
            TESObjectREFR_AddTemporaryInventoryItem(pPlayer_2, tmp);
            BGSInventoryItem_dtor(tmp);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PowerArmorModMenu_lambda_ba7a0f48_operator_call

// @f4 0x140ba5ca0  game/interface/InventoryUserUIInterface.h:105
uint32_t HasNonpositiveType25Value(void* extraList);

struct SmallU16Arr {
    uint8_t pad00[0x08];
    uint32_t capacity;
    uint32_t pad0C;
    union {
        uint16_t* ptr;
        uint16_t inlineData[4];
    };
    uint32_t usStackIndexA_iSize;

    const uint16_t* GetData() const {
        return (capacity & 0x80000000u) ? inlineData : ptr;
    }
};

struct StackNode {
    uint8_t pad00[0x18];
    void* spExtra;
};

struct VisitorCtx {
    const SmallU16Arr* __this;
    uint32_t* uiourStackID;
    uint32_t* uiitemStackID;
    uint32_t** arFunctor;
};

extern "C" uint32_t PowerArmorModMenu_lambda_02fae3ed_operator_call(VisitorCtx* self, const StackNode* stack) {
    uint32_t cont = 1;
    const uint16_t* data = self->__this->GetData();
    uint32_t curStack = *self->uiitemStackID;
    if (data[*self->uiourStackID] == curStack) {
        uint32_t** outPtr = self->arFunctor;
        if (!static_cast<uint8_t>(HasNonpositiveType25Value(stack->spExtra))) {
            **outPtr = curStack;
        }
        cont = (**outPtr == 0xFFFFFFFFu) ? 1u : 0u;
        ++(*self->uiourStackID);
        if (cont == 1 && *self->uiourStackID == self->__this->usStackIndexA_iSize) {
            cont = 0;
        }
    }
    ++(*self->uiitemStackID);
    return cont;
}

// @f4 0x140ba5d70  game/interface/InventoryUserUIInterface.h:105
namespace ns_PowerArmorModMenu_lambda_8a9ad0e5_operator_call {
extern "C" bool ExtraDataList_CompareListForUI(void* a, void* b);

struct Cls {
    uint8_t* __this;
    uint32_t* uiourStackID;
    uint32_t* uiitemStackID;
    uint8_t* arFunctor;
};

struct Inner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t flags;
    uint16_t* data;
};

extern "C" uint32_t PowerArmorModMenu_lambda_8a9ad0e5_operator_call(Cls* self, layout::BGSInventoryItem_Stack* arStack)
{
    uint32_t r8d = 1;
    Inner* inner = reinterpret_cast<Inner*>(self->__this);
    uint16_t* data2;
    if (inner->flags & 0x80000000U) {
        data2 = reinterpret_cast<uint16_t*>(&inner->data);
    } else {
        data2 = inner->data;
    }
    uint32_t ecx = *self->uiourStackID;
    uint32_t* rax = self->uiitemStackID;
    uint16_t edx = data2[ecx];
    if (edx == *rax) {
        ExtraDataList* rcx = arStack->spExtra.pPtr;
        uint8_t* rdi = self->arFunctor;
        uint8_t* rax2 = *reinterpret_cast<uint8_t**>(rdi);
        uint8_t* rdx = *reinterpret_cast<uint8_t**>(rax2);
        bool al = ExtraDataList_CompareListForUI(rcx, rdx);
        if (!al) {
            uint32_t* rax3 = *reinterpret_cast<uint32_t**>(rdi + 0x10);
            uint32_t* rcx2 = *reinterpret_cast<uint32_t**>(rdi + 8);
            *rcx2 = *rax3;
        }
        uint32_t* rax4 = *reinterpret_cast<uint32_t**>(rdi + 8);
        uint32_t r9d = 0;
        r8d = (*rax4 == 0xFFFFFFFFU) ? 1 : 0;
        uint32_t* rax5 = self->uiourStackID;
        ++(*rax5);
        if (r8d == 1) {
            uint8_t* rcx3 = self->__this;
            uint32_t* rdx2 = self->uiourStackID;
            uint32_t ecx2 = *reinterpret_cast<uint32_t*>(rcx3 + 0x18);
            if (*rdx2 == ecx2) {
                r8d = r9d;
            }
        }
    }
    uint32_t* rcx4 = self->uiitemStackID;
    uint32_t eax = r8d;
    ++(*rcx4);
    return eax;
}
}   // namespace ns_PowerArmorModMenu_lambda_8a9ad0e5_operator_call

// @f4 0x140ba5ea0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_PowerArmorModMenu {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_PowerArmorModMenu(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_BGSMod_Attachment_Mod_BSScrapArrayAllocator_PowerArmorModMenu

// @f4 0x140ba5f50  bscore/bstarrayalg.h:197
int32_t Find_BGSMod_Attachment_Mod_PowerArmorModMenu(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t isize = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < isize && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140ba5fa0  bscore/bstarrayalg.h:197
int32_t Find_BGSMod_Attachment_Mod_PowerArmorModMenu_2(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t isize = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < isize && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140ba5ff0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_PowerArmorModMenu {
struct BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    const void** pBuffer;
    signed char pad10[8];
    uint32_t iSize;
};

int Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_PowerArmorModMenu(BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->iSize; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->pBuffer + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_PowerArmorModMenu

// @f4 0x140ba6040  bscore/bstarrayalg.h:220
namespace ns_Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_PowerArmorModMenu_2 {
struct BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    const void** pBuffer;
    signed char pad10[8];
    uint32_t iSize;
};

int Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_PowerArmorModMenu_2(BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->iSize; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->pBuffer + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSMod_Attachment_Mod_BSScrapArrayAllocator_BGSMod_Attachment_Mod_PowerArmorModMenu_2

// @f4 0x140ba6100  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_6fac978e {


struct TESBoundObject {};
struct BGSInventoryItem {
    TESBoundObject* object;
    void* spStackData;
};

template <class T>
class BSTArray {
public:
    T* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0C;
    uint32_t iSize;

    bool empty() const { return iSize == 0; }
    T* begin() { return empty() ? nullptr : pBuffer; }
    const T* begin() const { return empty() ? nullptr : pBuffer; }
    T* end() { return empty() ? nullptr : pBuffer + iSize; }
    const T* end() const { return empty() ? nullptr : pBuffer + iSize; }
};

struct LambdaFunctor {
    TESBoundObject** const* target;
    BGSInventoryItem** pequippedItem;
};

struct BGSInventoryList {
    char eventSource[0x58];
    BSTArray<BGSInventoryItem> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;

    void ForEach(const LambdaFunctor& functor);
};

// src: PC_PDB_2019 0x140ba6100
// BGSInventoryList::ForEach<<lambda_6fac978e7fbdd4a1c15f65c7c27d1521> >
void BGSInventoryList::ForEach(const LambdaFunctor& arFunctor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(RWLock);
    for (auto it = DataA.begin(), end = DataA.end(); it != end; ++it) {
        if (it->object == **arFunctor.target) {
            *arFunctor.pequippedItem = it;
        }
        if (*arFunctor.pequippedItem) break;
    }
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_6fac978e

// @f4 0x140ba6190  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0 {
struct TESBoundObject
{
    char pad00[0x1a];
    uint8_t cFormType;               // 0x1a
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;       // 0x00
    void* spStackData;                    // 0x08
};

struct Temp
{
    char pad[0x10];
};

struct List
{
    BGSInventoryItem* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    BGSInventoryItem* begin() { return size == 0 ? 0 : data; }
    BGSInventoryItem* end() { return size == 0 ? 0 : data + size; }
};

void BGSInventoryItem_ctor(Temp* out, BGSInventoryItem* entry) throw();
void BGSInventoryItem_dtor(Temp* temp) throw();
void TESObjectREFR_AddTemporaryInventoryItem(void* target, Temp* temp) throw();
extern void* pPlayer_2;

int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0(List* list)
{
    BGSInventoryItem* it = list->begin();
    BGSInventoryItem* last = list->end();
    for (; it != last; ++it)
    {
        if (it->pObject->cFormType == 0x1d)
        {
            Temp temp;
            BGSInventoryItem_ctor(&temp, it);
            TESObjectREFR_AddTemporaryInventoryItem(pPlayer_2, &temp);
            BGSInventoryItem_dtor(&temp);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0

// @f4 0x140ba6200  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_765d97b0 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_lambda_765d97b0(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_765d97b0(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_765d97b0(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_765d97b0

// @f4 0x140ba62c0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_d5ab705b {
struct BGSInventoryItem {
    uint64_t pObject;
    uint64_t spStackData;
};

struct BGSInventoryList {
    char reserved[0x58];
    void* DataA_pBuffer;
    uint32_t DataA_iAllocSize;
    uint32_t reserved2;
    uint32_t DataA_iSize;
    uint32_t reserved3;
    uint64_t reserved4;
    BSSpinLock RWLock;
};

struct SearchQuery {
    void** pitem;
    BGSInventoryItem** pequippedItem;
};

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the owner's spin lock for the duration of a lookup.
struct ScopedLock {
    BSSpinLock* lock;

    ScopedLock(BSSpinLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ScopedLock() {
        if (lock != nullptr) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

void BGSInventoryList_ForEach_lambda_d5ab705b(BGSInventoryList* owner, SearchQuery* arFunctor)
{
    ScopedLock guard(&owner->RWLock);

    uint32_t count = owner->DataA_iSize;
    BGSInventoryItem* bounds[2];
    bounds[1] = nullptr;
    bounds[0] = nullptr;
    if (count != 0) {
        bounds[0] = static_cast<BGSInventoryItem*>(owner->DataA_pBuffer);
        bounds[1] = bounds[0] + count;
    }
    BGSInventoryItem* first = bounds[0];
    BGSInventoryItem* last = bounds[1];

    while (first != last) {
        uint64_t wanted = *static_cast<uint64_t*>(*arFunctor->pitem);
        if (first->pObject == wanted) {
            *arFunctor->pequippedItem = first;
        }
        if (*arFunctor->pequippedItem != nullptr) {
            break;
        }
        ++first;
    }
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_d5ab705b

// @f4 0x140ba6350  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t pObject;
    uint64_t spStackData;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t PowerArmorModMenu_lambda_e5813745_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = PowerArmorModMenu_lambda_e5813745_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745

// @f4 0x140ba63c0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_e5813745 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_lambda_e5813745(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_e5813745(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e5813745(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_e5813745

// @f4 0x140ba6410  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_f659dd12 {
class Item;

extern "C" void BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(Item* item, void** context);

class BSTArray_BGSMod_Template_Item_ptr
{
public:
    uint32_t BSTArray_ForEach_lambda_f659dd12(void** context);

    Item** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_BGSMod_Template_Item_ptr::BSTArray_ForEach_lambda_f659dd12(void** functor)
{
    Item** current = iSize == 0 ? 0 : pBuffer;
    Item** end = iSize == 0 ? 0 : pBuffer + iSize;
    for (; current != end; ++current)
    {
        void* contextValue = *functor;
        BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(*current, &contextValue);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_f659dd12

// @f4 0x140ba6480  shared/formcomponents/BGSMod_Container.h:282
namespace ns_BGSMod_Container_ForEachAttachment_lambda_9189089c {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

// src: PDB 1.10.155
struct __declspec(align(8)) Container {
    char* pBuffer;        // +0
    unsigned int uiSize;  // +8
    ForEachResult ForEachAttachment(const void* arFunctor) const;
};

// src: PDB 1.10.155
struct __declspec(align(8)) AttachmentInstance {
    void* pMod;             // +0
    unsigned char ucIndex;  // +8
};

// src: PDB 1.10.155
extern "C" ForEachResult PowerArmorModMenu_lambda_9189089c_operator_call(const void* apFunctor, const AttachmentInstance* apInstance);

// src: PC_PDB_2019 0x140ba6480
ForEachResult Container::ForEachAttachment(const void* arFunctor) const
{
    char* pBuffer = this->pBuffer;
    unsigned int i = 0;

    char* pEntry;
    AttachmentInstance* pInstances;
    unsigned int instanceCount;

    if (pBuffer != nullptr && (pEntry = pBuffer + uiSize) != nullptr)
    {
        unsigned int offset = 0;
        unsigned int steps = 0;
        while (true)
        {
            unsigned char tag = pEntry[3];
            if (tag == 0)
            {
                pInstances = reinterpret_cast<AttachmentInstance*>(pBuffer + offset);
                instanceCount = (*reinterpret_cast<const unsigned int*>(pEntry) >> 4) & 0xFFFFF;
                break;
            }
            if (tag != 0xFF)
            {
                unsigned int value = *reinterpret_cast<const unsigned int*>(pEntry);
                ++steps;
                pEntry += 4;
                offset += value & 0xFFFFFF;
                if (steps < 2)
                    continue;
            }
            instanceCount = 0;
            pInstances = nullptr;
            break;
        }
    }
    else
    {
        instanceCount = 0;
        pInstances = nullptr;
    }

    ForEachResult eres = kContinue;
    do
    {
        if (i >= instanceCount)
            break;
        eres = PowerArmorModMenu_lambda_9189089c_operator_call(arFunctor, &pInstances[i]);
        ++i;
    } while (eres == kContinue);
    return eres;
}
}   // namespace ns_BGSMod_Container_ForEachAttachment_lambda_9189089c

// @f4 0x140ba66a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_6651f1b0 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

 // src: reasoned

struct ContainerObject // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct Stack // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BSTSmartPointer_BGSInventoryItem_Stack // src: reasoned
{
    Stack* pPtr; // offset 0
};

struct BGSInventoryItem // src: reasoned
{
    TESForm* pObject; // offset 0
    BSTSmartPointer_BGSInventoryItem_Stack spStackData; // offset 8
};

struct lambda_6fac978e7fbdd4a1c15f65c7c27d1521 // src: reasoned
{
    BGSInventoryItem** pitem;         // offset 0
    BGSInventoryItem** pequippedItem; // offset 8
};

// src: PDB 1.10.155
struct lambda_6651f1b074625757a25a06ba8226ff6c
{
    BGSInventoryItem* ritem; // offset 0
    const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor; // offset 8

    ForEachResult operator()(ContainerObject* apContObj) const
    {
        ForEachResult result = kContinue;
        if (apContObj != nullptr)
        {
            unsigned int i_count = (unsigned int)apContObj->i_count;
            BGSInventoryItem* ritem = this->ritem;
            ritem->pObject = apContObj->pObj;
            Stack* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1)
                    i_count = 1;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor = this->arFunctor;
            if (this->ritem->pObject == (*arFunctor->pitem)->pObject)
                *arFunctor->pequippedItem = this->ritem;
            result = (*arFunctor->pequippedItem == nullptr) ? kContinue : kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140ba66a0
ForEachResult TESContainer_ForEachContainerObject_lambda_6651f1b0(TESContainer* thisPtr, const lambda_6651f1b074625757a25a06ba8226ff6c* arFunc)
{
    ForEachResult eresult = kContinue;
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        eresult = (*arFunc)(thisPtr->pContainerObjectsA[i]);
        if (eresult != kContinue)
            i = thisPtr->uiNumContainerObjects;
    }
    return eresult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_6651f1b0

// @f4 0x140ba6740  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_73d632c2 {
struct Stack {
    uint8_t field_00[0x20];
    uint32_t uiCount;
};

class TESBoundObject;
struct BGSInventoryItem {
    TESBoundObject* pObject;
    Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint32_t field_04;
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t field_00;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

struct Holder {
    BGSInventoryItem* ritem;
    void* arFunctor;
};

uint32_t PowerArmorModMenu_lambda_e5813745_operator_call(void* owner, BGSInventoryItem* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(ContainerObject* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        BGSInventoryItem* target = holder->ritem;
        uint32_t count = record->i_count;
        target->pObject = record->pObj;
        if (target->spStackData)
            target->spStackData->uiCount = count < 1 ? 1 : count;
        result = PowerArmorModMenu_lambda_e5813745_operator_call(holder->arFunctor, holder->ritem);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_73d632c2(TESContainer* list, Holder* arFunc)
{
    uint32_t eresult = 1;
    for (uint32_t i = 0; i < list->uiNumContainerObjects; ++i) {
        eresult = ApplyRecord(list->pContainerObjectsA[i], arFunc);
        if (eresult != 1)
            i = list->uiNumContainerObjects;
    }
    return eresult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_73d632c2

// @f4 0x140ba67d0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_b549ae02 {
// BSContainer::ForEachResult  // src: PDB 1.10.155
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};

 // src: reasoned

struct ContainerObject // src: PDB 1.10.155
{
    int i_count; // offset 0
    TESForm* pObj; // offset 8
};

// src: PDB 1.10.155
struct __declspec(align(8)) TESContainer : BaseFormComponent
{
    ContainerObject** pContainerObjectsA; // offset 8
    unsigned int uiNumContainerObjects;   // offset 16
};

struct Stack // src: reasoned
{
    char pad0[0x20];
    int uiCount; // offset 0x20
};

struct BSTSmartPointer_BGSInventoryItem_Stack // src: reasoned
{
    Stack* pPtr; // offset 0
};

struct BGSInventoryItem // src: reasoned
{
    TESForm* pObject; // offset 0
    BSTSmartPointer_BGSInventoryItem_Stack spStackData; // offset 8
};

struct lambda_6fac978e7fbdd4a1c15f65c7c27d1521 // src: reasoned
{
    BGSInventoryItem** pitem;         // offset 0
    BGSInventoryItem** pequippedItem; // offset 8
};

// src: PDB 1.10.155
struct lambda_6651f1b074625757a25a06ba8226ff6c
{
    BGSInventoryItem* ritem; // offset 0
    const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor; // offset 8

    ForEachResult operator()(ContainerObject* apContObj) const
    {
        ForEachResult result = kContinue;
        if (apContObj != nullptr)
        {
            unsigned int i_count = (unsigned int)apContObj->i_count;
            BGSInventoryItem* ritem = this->ritem;
            ritem->pObject = apContObj->pObj;
            Stack* pPtr = ritem->spStackData.pPtr;
            if (pPtr != nullptr)
            {
                if (i_count < 1)
                    i_count = 1;
                pPtr->uiCount = (int)i_count;
            }
            const lambda_6fac978e7fbdd4a1c15f65c7c27d1521* arFunctor = this->arFunctor;
            if (this->ritem->pObject == (*arFunctor->pitem)->pObject)
                *arFunctor->pequippedItem = this->ritem;
            result = (*arFunctor->pequippedItem == nullptr) ? kContinue : kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140ba66a0
ForEachResult TESContainer_ForEachContainerObject_lambda_b549ae02(TESContainer* thisPtr, const lambda_6651f1b074625757a25a06ba8226ff6c* arFunc)
{
    ForEachResult eresult = kContinue;
    for (unsigned int i = 0; i < thisPtr->uiNumContainerObjects; ++i)
    {
        eresult = (*arFunc)(thisPtr->pContainerObjectsA[i]);
        if (eresult != kContinue)
            i = thisPtr->uiNumContainerObjects;
    }
    return eresult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_b549ae02

// @f4 0x140ba6870  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_ba7a0f48 {
struct BGSInventoryItem_Stack {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    uint64_t pad18;
    uint32_t uiCount;
};

struct TESBoundObject {
    uint64_t pad0;
    uint64_t SourceFiles;
    uint64_t pad10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct Context {
    TESBoundObject* pObject;
    BGSInventoryItem_Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    uint8_t pad4[0x4];
    TESBoundObject* pObj;
};

struct TESContainer {
    uint64_t pad0;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    uint32_t ForEachContainerObject(Context** pctx);
};

struct Local {
    uint64_t pObject;
    uint64_t spStackData;
};

extern void* pPlayer_2;

void BGSInventoryItem_ctor(Local* local, Context* ctx);
void TESObjectREFR_AddTemporaryInventoryItem(void* global, Local* local);
void BGSInventoryItem_dtor(Local* local);

uint32_t TESContainer::ForEachContainerObject(Context** arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; i++)
    {
        ContainerObject* item = pContainerObjectsA[i];
        if (item)
        {
            uint32_t val = item->i_count;
            Context* ctx = *arFunc;
            ctx->pObject = item->pObj;
            BGSInventoryItem_Stack* target = ctx->spStackData;
            if (target)
            {
                target->uiCount = val < 1 ? 1 : val;
            }
            if ((*arFunc)->pObject->cFormType == ARMO_ID)
            {
                Local local;
                BGSInventoryItem_ctor(&local, *arFunc);
                TESObjectREFR_AddTemporaryInventoryItem(pPlayer_2, &local);
                BGSInventoryItem_dtor(&local);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_ba7a0f48

// @f4 0x140ba6930  game/interface/InventoryUserUIInterface.h:199
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_018e1382 {
struct Entry32 {
    uint8_t data[0x20];
};

struct InventoryUserUIInterface {
    uint8_t field_0[0x60];
    Entry32* StackedEntriesA_pBuffer;
    uint8_t field_68[0x8];
    uint32_t StackedEntriesA_iSize;
    uint8_t pad_74[0x4];
    bool bEntriesInvalid;
    void ForEachEntry(void* context);
};

int PowerArmorModMenu_lambda_018e1382_operator_call(void* context, Entry32* entry);

void InventoryUserUIInterface::ForEachEntry(void* arForEachFunc)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (StackedEntriesA_iSize != 0) {
        begin = StackedEntriesA_pBuffer;
        end = begin + StackedEntriesA_iSize;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (bEntriesInvalid)
            break;
        if (PowerArmorModMenu_lambda_018e1382_operator_call(arForEachFunc, it) == 0)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_018e1382

// @f4 0x140ba69a0  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_4bb371bd {


// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* __this;
    uint32_t* uiourStackID;
    uint32_t* uiitemStackID;
    void* arFunctor;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_8a9ad0e5(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_4bb371bd(Form* form_, void* arFunctor)
{
    Form* form = form_;
    Handler* apItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (apItem) {
        uint32_t first = 0;
        uint32_t uiitemStackID = 0;
        VisitPack pack = { form, &first, &uiitemStackID, arFunctor };
        BGSInventoryItem_ForEachStack_lambda_8a9ad0e5(apItem, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_4bb371bd

// @f4 0x140ba6a10  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_636a6957 {


// Captures handed to the visitor by reference.  src: reasoned name
struct VisitPack {
    Form* __this;
    uint32_t* uiourStackID;
    uint32_t* uiitemStackID;
    void* arFunctor;
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
Handler* BGSInventoryInterface_RequestInventoryItem(void* registry, Form* form);
void BGSInventoryItem_ForEachStack_lambda_02fae3ed(Handler* handler, VisitPack* pack);

// Looks up the form's handler and visits it with two zeroed counters.
void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_636a6957(Form* form_, void* arFunctor)
{
    Form* form = form_;
    Handler* apItem = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, form);
    if (apItem) {
        uint32_t first = 0;
        uint32_t uiitemStackID = 0;
        VisitPack pack = { form, &first, &uiitemStackID, arFunctor };
        BGSInventoryItem_ForEachStack_lambda_02fae3ed(apItem, &pack);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_636a6957

// @f4 0x140ba6a80  game/interface/InventoryUserUIInterface.h:95
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_bab3e3c5 {
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the capacity flag is set.
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        const void* data = (this->uiCapacity & 0x80000000u) ? this->local : this->pHeap;
        return static_cast<const T*>(data)[index];
    }
};

class TESBoundObject;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int&) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

namespace InventoryInterface {
class Handle {
public:
    unsigned int uiID; // meaning unknown
};
}

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

class InventoryUserUIInterfaceEntry {
public:
    template <class F> void ForEachEntryStack(const F& arFunctor) const;

    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

struct lambda_bab3e3c5d5d41fa98a95d029c69cd6b9 {
    bool& found; // Capture name inferred.

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& stack) const {
        const bool bFlagBit5 = ((stack.usFlags >> 5) & 1) != 0; // meaning of usFlags bit 5 unknown
        if (bFlagBit5)
            found = true;
        return found ? BSContainer::kStop : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x140ba6a80
template <>
void InventoryUserUIInterfaceEntry::ForEachEntryStack<lambda_bab3e3c5d5d41fa98a95d029c69cd6b9>(
    const lambda_bab3e3c5d5d41fa98a95d029c69cd6b9& arFunctor) const
{
    using namespace BSContainer;
    const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(hInvHandle.uiID);
    if (item) {
        unsigned int index = 0;
        unsigned int stackID = 0;
        ForEachResult result = kContinue;
        const BGSInventoryItem::Stack* stack = item->spStackData.ptr;
        while (result == kContinue && stack) {
            ForEachResult stackResult = kContinue;
            if (usStackIndexA[index] == stackID) {
                stackResult = arFunctor(*stack);
                ++index;
                if (stackResult == kContinue && index == usStackIndexA.size)
                    stackResult = kStop;
            }
            result = stackResult;
            ++stackID;
            stack = stack->spNextStack.ptr;
        }
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_bab3e3c5

// @f4 0x140ba6b90  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6fac978e {
extern "C" void BGSInventoryList_ForEach_lambda_6fac978e(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_6651f1b0(void* self, void* param);

class BGSInventoryList;

extern "C" void TESObjectREFR_ForEachInventoryItem_lambda_6fac978e(TESObjectREFR* self, void* arFunctor, uint8_t abSkipIfOriginalContainer)
{
    void* p = self->pInventoryList;
    if (p != nullptr) {
        BGSInventoryList_ForEach_lambda_6fac978e(p, arFunctor);
        return;
    }
    if (abSkipIfOriginalContainer != 0) {
        return;
    }
    void* pcontainer = TESObjectREFR_HasContainer(self);
    if (pcontainer != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = arFunctor;
        TESContainer_ForEachContainerObject_lambda_6651f1b0(pcontainer, local);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_6fac978e

// @f4 0x140ba6c90  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d5ab705b {
extern "C" void BGSInventoryList_ForEach_lambda_d5ab705b(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject_lambda_b549ae02(void* self, void* param);

class BGSInventoryList;

extern "C" void TESObjectREFR_ForEachInventoryItem_lambda_d5ab705b(TESObjectREFR* self, void* arFunctor, uint8_t abSkipIfOriginalContainer)
{
    void* p = self->pInventoryList;
    if (p != nullptr) {
        BGSInventoryList_ForEach_lambda_d5ab705b(p, arFunctor);
        return;
    }
    if (abSkipIfOriginalContainer != 0) {
        return;
    }
    void* pcontainer = TESObjectREFR_HasContainer(self);
    if (pcontainer != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = arFunctor;
        TESContainer_ForEachContainerObject_lambda_b549ae02(pcontainer, local);
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_d5ab705b

// @f4 0x140ba6d90  shared/formcomponents/BGSMod_Template.h:409
namespace ns_BGSMod_Template_Items_ForEachItem_lambda_f659dd12 {
class Element;
class Value;

extern "C" void BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(Element* element, Value*& value);

class Items
{
public:
    void BGSMod_Template_Items_ForEachItem_lambda_f659dd12(Value* const& source);

    uint8_t unknown000[0x8];
    Element** ItemA_pBuffer;
    uint8_t unknown010[0x8];
    uint32_t ItemA_iSize;
};

void Items::BGSMod_Template_Items_ForEachItem_lambda_f659dd12(Value* const& arFunctor)
{
    Element** current = ItemA_iSize == 0 ? 0 : ItemA_pBuffer;
    Element** end = ItemA_iSize == 0 ? 0 : ItemA_pBuffer + ItemA_iSize;
    for (; current != end; ++current)
    {
        Value* value = arFunctor;
        BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(*current, value);
    }
}
}   // namespace ns_BGSMod_Template_Items_ForEachItem_lambda_f659dd12

// @f4 0x140ba6df0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_d42321dd {
extern "C" int PowerArmorModMenu_lambda_d42321dd_operator_call(void* self, void* a, uint32_t b);
struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal {
    void* First;
    uint32_t Second;
};
struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal {
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk;
    uint32_t iSize;
};
void BGSTypedFormValuePair_ForEachPair_lambda_d42321dd(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!PowerArmorModMenu_lambda_d42321dd_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_d42321dd

// @f4 0x140ba6e60  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_02fae3ed {
bool ExtraDataList_IsBroken(void* item);

struct InventoryUserUIInterfaceEntry
{
    void* unknown00;
    uint32_t flags;
    uint32_t unknown0C;
    union
    {
        wchar_t* usStackIndexA_ExtendedBuffer_Core_Buffer;
        wchar_t inlineData[1];
    };
    uint32_t usStackIndexA_iSize;
    uint32_t unknown1C;
};

struct ScanState
{
    InventoryUserUIInterfaceEntry* __this;
    uint32_t* uiourStackID;
    int* uiitemStackID;
    int** arFunctor;
};

struct Stack
{
    void* unknown00;
    void* unknown08;
    Stack* spNextStack;
    void* spExtra;
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* spStackData;
};

int BGSInventoryItem_ForEachStack_lambda_02fae3ed(BGSInventoryItem* scan, ScanState* arFunctor)
{
    Stack* node = scan->spStackData;
    int keepGoing = 1;

    do
    {
        if (!node)
            break;

        InventoryUserUIInterfaceEntry* text = arFunctor->__this;
        keepGoing = 1;
        const wchar_t* characters = (text->flags & 0x80000000) ? text->inlineData : text->usStackIndexA_ExtendedBuffer_Core_Buffer;
        int value = *arFunctor->uiitemStackID;
        uint32_t index = *arFunctor->uiourStackID;

        int character = characters[index];
        if (character == value)
        {
            int** result = arFunctor->arFunctor;
            if (!ExtraDataList_IsBroken(node->spExtra))
                **result = value;

            keepGoing = (**result == -1);
            ++*arFunctor->uiourStackID;

            if (keepGoing == 1 && *arFunctor->uiourStackID == arFunctor->__this->usStackIndexA_iSize)
                keepGoing = 0;
        }

        ++*arFunctor->uiitemStackID;
        node = node->spNextStack;
    }
    while (keepGoing == 1);

    return keepGoing;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_02fae3ed

// @f4 0x140ba6f50  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_8a9ad0e5 {
// BGSInventoryItem::ForEachStack<<lambda_8a9ad0e58934075848bbf27337d2ca79> > (src: PC_PDB_2019 0x140ba6f50)
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }


struct IndexArray
{
    const unsigned short* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (const unsigned short*)&pHeap : pHeap; }
    void* pad00;
    unsigned int uiCapacityAndFlag;   // +0x08
    unsigned int pad0c;
    unsigned short* pHeap;            // +0x10 (or inline data)
    unsigned int uiSize;              // +0x18
};

class TESBoundObject;
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad00[0x10];
        Stack* spNextStack;            // +0x10
        ExtraDataList* spExtra;        // +0x18
    };
    template <class F> BSContainer::ForEachResult ForEachStack(const F& arFunc) const;
    TESBoundObject* pObject;
    Stack* spStackData;                // +0x08
};

struct ExtraPtr
{
    ExtraDataList& operator*() const { return *p; }
    ExtraDataList* p;
};

struct InnerLambda
{
    const ExtraPtr* ppExtra;
    unsigned int* puiResult;
    const unsigned int* puiValue;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.spExtra->CompareListForUI(**ppExtra))
            *puiResult = *puiValue;
        return (BSContainer::ForEachResult)(*puiResult == 0xFFFFFFFF);
    }
};

struct Lambda
{
    const IndexArray* pIndices;
    unsigned int* puiIndex;
    unsigned int* puiCount;
    const InnerLambda* pInner;
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (pIndices->GetData()[*puiIndex] == *puiCount)
        {
            eResult = (*pInner)(arStack);
            ++*puiIndex;
            if (eResult == BSContainer::kContinue && *puiIndex == pIndices->uiSize)
                eResult = BSContainer::kStop;
        }
        ++*puiCount;
        return eResult;
    }
};

template <class F> BSContainer::ForEachResult BGSInventoryItem::ForEachStack(const F& arFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (Stack* pStack = spStackData; eResult == BSContainer::kContinue && pStack; pStack = pStack->spNextStack)
        eResult = arFunctor(*pStack);
    return eResult;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachStack<Lambda>(const Lambda&) const;
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_8a9ad0e5

// @f4 0x140ba70d0  shared/formcomponents/BGSMod_Template.h:265
namespace ns_BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac {
extern unsigned char BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
layout::Template_Item* BGSMod_Template_Item_GetParentItem(__int64);
int PowerArmorModMenu_lambda_9189089c_operator_call(__int64, __int64);
void BSTScatterTableBase_dtor_BGSKeyword_BSTScatterTableScrapAllocator(__int64);
__int64 MemoryManager_GetThreadScrapHeap(__int64);
void MemoryManager_UpdateInitState(__int64, __int64);

void BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac(layout::Template_Item* self, __int64 arFunc)
{
    struct { __int64 q[10]; } lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    layout::Template_Item* v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1026;
    __int64 threadScrapHeap;
    __declspec(align(16)) int eresult;
    int uiindex;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    unsigned int v1046;
    unsigned int v1047;
    unsigned int v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1052;
    unsigned int v1053;
    __int64 v1054;
    __int64 v1055;
    __int64 v1056;
    __int64 v1057;
    unsigned int v1062;
    layout::Template_Item* v1071;
    layout::Template_Item* parentItem;
    __int64 v1088;
    unsigned int v1105;
    __int64 v1106;
    unsigned int v1107;
    v1007 = (unsigned int)((unsigned int)0);
    v1008 = (__int64)((__int64)BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator);
    v1009 = (__int64)((__int64)(arFunc));
    v1010 = self;
    *(__int64*)((char*)((__int64)&lframe) + 44) = (__int64)(v1007);
    *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1008);
    *(int*)((char*)((__int64)&lframe) + 52) = (int)((unsigned int)(v1007));
    if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
        v1011 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
        v1012 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        MemoryManager_UpdateInitState((__int64)(v1012), (__int64)(v1011));
    }
    v1026 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
    threadScrapHeap = (__int64)MemoryManager_GetThreadScrapHeap((__int64)(v1026));
    *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1007);
    eresult = (int)((int)1);
    uiindex = (int)((unsigned int)(v1007));
    *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(threadScrapHeap);
    if (v1010 == (__int64)0) goto L140ba7225;
    LocalL:;
    v1040 = (__int64)(v1010->pBuffer);
    v1041 = (__int64)((__int64)&lframe + (__int64)32);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1009);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1041);
    v1042 = ((__int64)&uiindex);
    v1043 = (__int64)((__int64)&eresult);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1042);
    v1043 = (__int64)((__int64)&eresult);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1043);
    if (v1040 != (__int64)0) {
        v1044 = (unsigned int)(static_cast<int>(v1010->uiSize));
        v1045 = (__int64)(v1044 + v1040);
        if (v1045 != (__int64)0) {
            v1046 = (unsigned int)((unsigned int)(v1007));
            v1047 = (unsigned int)((unsigned int)(v1007));
            LCopy:;
            v1048 = (unsigned int)(*(unsigned char*)((char*)(v1045) + 3));
            if ((unsigned char)(v1048) == (unsigned char)0) goto L140ba723c;
            if ((unsigned char)(v1048) != (unsigned char)255) {
                v1049 = (unsigned int)(*(int*)((char*)(v1045)));
                v1047 = (unsigned int)(v1047 + (unsigned int)1);
                v1045 = (__int64)(v1045 + (__int64)4);
                v1050 = (unsigned int)(v1049 & (unsigned int)16777215);
                v1046 = (unsigned int)(v1046 + v1050);
                if (v1047 < (unsigned int)2) goto LCopy;
            }
        }
    }
    v1051 = (__int64)(v1007);
    v1052 = (unsigned int)((unsigned int)(v1007));
    LType:;
    v1053 = (unsigned int)((unsigned int)(v1007));
    L140ba71d0:;
    if (v1053 < v1052) {
        v1054 = (unsigned int)(v1053);
        v1055 = (__int64)((__int64)&lframe);
        v1056 = (__int64)(v1054 << (unsigned char)4);
        v1057 = (__int64)(v1056 + v1051);
        v1062 = (int)PowerArmorModMenu_lambda_9189089c_operator_call((__int64)(v1055), (__int64)(v1057));
        v1053 = (unsigned int)(v1053 + (unsigned int)1);
        if (v1062 == (unsigned int)1) goto L140ba71d0;
    }
    if (eresult == (int)1) {
        uiindex = (int)(uiindex + (int)1);
        v1071 = v1010;
        parentItem = BGSMod_Template_Item_GetParentItem((__int64)(v1071));
        v1010 = parentItem;
        if (parentItem != (__int64)0) goto LocalL;
    }
    L140ba7225:;
    v1088 = (__int64)((__int64)&lframe + (__int64)40);
    BSTScatterTableBase_dtor_BGSKeyword_BSTScatterTableScrapAllocator((__int64)(v1088));
    return;
    L140ba723c:;
    v1105 = (unsigned int)(*(int*)((char*)(v1045)));
    v1106 = (unsigned int)(v1046);
    v1107 = (unsigned int)(v1105 >> (unsigned char)4);
    v1051 = (__int64)(v1106 + v1040);
    v1052 = (unsigned int)(v1107 & (unsigned int)1048575);
    goto LType;
}
}   // namespace ns_BGSMod_Template_Item_ForEachUniqueAttachmentInHierarchy_lambda_cf9576ac

// @f4 0x140ba7260  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_PowerArmorModMenu {
struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int {
    uint64_t Key;
    uint32_t Value;
    uint32_t pad;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pNext;
};
struct BSTScatterTableKernel {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pTerminator;
};
bool BSTScatterTableKernel_GetAt_PowerArmorModMenu(BSTScatterTableKernel* t, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* found = 0;
    if (apTable) {
        BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint64_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PowerArmorModMenu

// @f4 0x140ba72d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESBoundObject_NoOpPreviousValueFunctor {

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_TESBoundObject_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESBoundObject_NoOpPreviousValueFunctor

// @f4 0x140ba7340  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int {
    uint64_t key;
    uint64_t val;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pNext;
};
struct BSTScatterTableBase {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pTable;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_BGSKeyword_BSTScatterTableScrapAllocator(BSTScatterTableBase* m, DestroyFn aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pentry = m->pTable;
    if (pentry) {
        uint32_t uisize = m->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->val);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->pThreadScrapHeap, m->pTable);
            m->uiSize = 0;
            m->pTable = 0;
        }
    } else {
        m->uiSize = 0;
    }
    m->uiFree = m->uiSize;
    m->uiLastFree = m->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_BSTScatterTableScrapAllocator

// @f4 0x140ba73e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int
{
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_BGSKeyword_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* entry, const uint64_t* key, const uint32_t* value, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* next)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* start, const uint64_t* key)
{
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Construct(phead, aKey, aValue, table->pTerminator);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_BSTScatterTableScrapAllocator(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Construct(pentry, aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Construct(phead, aKey, aValue, table->pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140ba7550  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_PowerArmorModMenu {
struct BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int
{
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_PowerArmorModMenu(BSTScatterTableKernel* table, BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* entry, const uint64_t* key, const uint32_t* value, BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* next)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* start, const uint64_t* key)
{
    BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_PowerArmorModMenu(BSTScatterTableKernel* table, BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Construct(phead, aKey, aValue, table->pTerminator);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_PowerArmorModMenu(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Construct(pentry, aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Construct(phead, aKey, aValue, table->pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PowerArmorModMenu

// @f4 0x140ba76c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x140ba7750  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_PowerArmorModMenu {
void BSTScatterTableBase_Rehash_PowerArmorModMenu(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_PowerArmorModMenu(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_PowerArmorModMenu(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PowerArmorModMenu(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_PowerArmorModMenu(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_PowerArmorModMenu

// @f4 0x140ba77e0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BGSMod_Attachment_Mod_ctor_PowerArmorModMenu {
// Stand-in (Q5 flagged until include/ has the class).
class BSScrapArray_BGSMod_Attachment_Mod_ptr {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSScrapArray_BGSMod_Attachment_Mod_ptr* BSScrapArray_BGSMod_Attachment_Mod_ctor_PowerArmorModMenu();
};

extern void BSTArrayBase_ctor(void*);

BSScrapArray_BGSMod_Attachment_Mod_ptr* BSScrapArray_BGSMod_Attachment_Mod_ptr::BSScrapArray_BGSMod_Attachment_Mod_ctor_PowerArmorModMenu()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BGSMod_Attachment_Mod_ctor_PowerArmorModMenu

// @f4 0x140ba7810  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_ctor_PowerArmorModMenu {
// Stand-in (Q5 flagged until include/ has the class).
class BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator* BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_ctor_PowerArmorModMenu();
};

extern void BSTArrayBase_ctor(void*);

BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator* BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator::BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_ctor_PowerArmorModMenu()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_ctor_PowerArmorModMenu

// @f4 0x140ba7840  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BGSKeyword_unsigned_int_ctor {
extern const char BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable_BGSKeyword_ptr_unsigned_int {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable_BGSKeyword_ptr_unsigned_int* BSTDefaultScrapScatterTable_BGSKeyword_unsigned_int_ctor(BSTDefaultScrapScatterTable_BGSKeyword_ptr_unsigned_int* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BGSKeyword_unsigned_int_ctor

// @f4 0x140ba78a0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSKeyword_BSTDefaultScrapScatterTable {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BGSKeyword_BSTDefaultScrapScatterTable(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSKeyword_BSTDefaultScrapScatterTable

// @f4 0x140ba7900  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BGSKeyword_BSTScatterTableScrapAllocator {
extern const char BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_BGSKeyword_BSTScatterTableScrapAllocator(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSKeyword_BSTScatterTableScrapAllocator

// @f4 0x140ba79e0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BGSKeyword_uint {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BGSKeyword(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BGSKeyword_uint

// @f4 0x140ba7a20  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BGSKeyword_unsigned_int_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BGSKeyword_unsigned_int_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSKeyword_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BGSKeyword_unsigned_int_ctor

// @f4 0x140ba7a80  bsmenu/tmenufactory.h:39
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_PowerArmorModMenu_g_pPowerArmorModMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the PowerArmorModMenu creator with the UI, creating the UI on first use.  src: STRING "PowerArmorModMenu"
Registration* TMenuFactory_PowerArmorModMenu_g_pPowerArmorModMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PowerArmorModMenu", TMenuFactory_PowerArmorModMenu_g_pPowerArmorModMenuNameA_CreateMenu, argument);
    return registration;
}

// @f4 0x140ba7b00
namespace ns_BSScrapArray_BGSMod_Attachment_Mod_dtor_PowerArmorModMenu {
struct BGSMod_Attachment_Mod;  // BGSMod::Attachment::Mod
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSMod::Attachment::Mod*, BSScrapArrayAllocator>
struct BGSMod_Attachment_ModPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSMod_Attachment_Mod_dtor_PowerArmorModMenu();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSMod_Attachment_ModPtrArrayScrap::BSScrapArray_BGSMod_Attachment_Mod_dtor_PowerArmorModMenu()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSMod_Attachment_Mod_dtor_PowerArmorModMenu

// @f4 0x140ba7b30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_dtor_PowerArmorModMenu {
struct BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_dtor_PowerArmorModMenu();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BGSMod_Attachment_Mod_ptr_BSScrapArrayAllocator::BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_dtor_PowerArmorModMenu()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_dtor_PowerArmorModMenu

// @f4 0x140ba7b80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSKeyword_BSTScatterTableScrapAllocator {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BSTScatterTableScrapAllocator(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_BGSKeyword_BSTScatterTableScrapAllocator(BSTScatterTableBase* table)
{
    Entry* entry = table->pTable;
    if (entry) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BSTScatterTableScrapAllocator(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
        return;
    }
    table->uiSize = 0;
    table->uiFree = 0;
    table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSKeyword_BSTScatterTableScrapAllocator

// @f4 0x140ba7c70  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_PowerArmorModMenu {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void ExtraDataList_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_PowerArmorModMenu(void** self, long* apRhs) {
    long* old = static_cast<long*>(*self);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(apRhs);
        }
        *self = apRhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            ExtraDataList_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PowerArmorModMenu

// @f4 0x140ba7d3c
namespace ns_PowerArmorModMenu_vector_deleting_dtor {



class PowerArmorModMenu : public IMenu
{
public:
    virtual ~PowerArmorModMenu();
};

// src: PC_PDB_2019 0x140ba7f10
extern char* g_pPowerArmorModMenuNameA;

template <class Menu, char** Name>
class TMenuFactory
{
public:
    static IMenu* CreateMenu(const UIMessage&)
    {
        return new Menu;
    }
};

template class TMenuFactory<PowerArmorModMenu, &g_pPowerArmorModMenuNameA>;
}   // namespace ns_PowerArmorModMenu_vector_deleting_dtor

// @f4 0x140ba7d50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PowerArmorModMenu {
struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int { char pad00[0x10]; BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pNext; };   // the members used here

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

void* BSTScatterTableEntry_scalar_deleting_dtor_PowerArmorModMenu(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PowerArmorModMenu

// @f4 0x140ba7da0
namespace ns_PowerArmorModMenu_scalar_deleting_dtor {
extern "C" void PowerArmorModMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct PowerArmorModMenu
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *PowerArmorModMenu_scalar_deleting_dtor(unsigned int flag);
};

void *PowerArmorModMenu::PowerArmorModMenu_scalar_deleting_dtor(unsigned int flag)
{
    PowerArmorModMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_PowerArmorModMenu_scalar_deleting_dtor

// @f4 0x140ba7de0
namespace ns_RepairFailureCallback_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVICallback@ExamineConfirmMenu@@)
class ExamineConfirmMenu {
public:
    class ICallback {
    public:
        virtual ~ICallback() {}
    };
};

// src: RTTI (.?AVRepairFailureCallback@?A0x29cd812f@@; in an anonymous namespace in the original)
class RepairFailureCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~RepairFailureCallback() {}
};

// src: RTTI (slot 0 of RepairFailureCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RepairFailureCallback* object, unsigned int flags)
{
    object->RepairFailureCallback::~RepairFailureCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RepairFailureCallback_scalar_deleting_dtor

// @f4 0x140ba7e30  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PowerArmorModMenu {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PowerArmorModMenu(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PowerArmorModMenu

// @f4 0x140ba7ea0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Clear_PowerArmorModMenu {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Clear_PowerArmorModMenu(bool enable);
};

void NiCamera::BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Clear_PowerArmorModMenu(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSMod_Attachment_Mod_BSScrapArrayAllocator_Clear_PowerArmorModMenu

// @f4 0x140ba8010  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_PowerArmorModMenu_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_PowerArmorModMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_PowerArmorModMenu_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_PowerArmorModMenu_2

// @f4 0x140ba8070  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSKeyword_BSTScatterTableScrapAllocator(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x140ba8110  game/interface/menus/PowerArmorModMenu.h:38
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PowerArmorModMenu_GetCurrent3DLoaded(char* self)
{
    char* result2 = reinterpret_cast<char*>(reinterpret_cast<PowerArmorModMenu*>(self)->GetCurrent3D());
    bool value3 = result2 != 0;
    return value3;
}

// @f4 0x140ba8130  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BGSKeyword*, uint>: one slot of the hash table.
struct BGSKeywordUintEntry {
    void* Key;
    uint32_t Value;
    BGSKeywordUintEntry* pNext;
};

// BSTScatterTableKernel for keys BGSKeyword* and values uint: the counts of a hash table.
struct BGSKeywordUintEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSKeywordUintEntry* GetNewEntry(BGSKeywordUintEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordUintEntry* BGSKeywordUintEntryKernel::GetNewEntry(BGSKeywordUintEntry* apTable)
{
    BGSKeywordUintEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x140ba8190  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PowerArmorModMenu {
// One bucket of the table. The bucket is free while its item pointer is null.
struct BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int {
    void* Key;
    void* value;
    void* pNext;
};

// The table header. capacity is a power of two; the scan walks back from cursor.
struct BSTScatterTableKernel {
    uint32_t reserved;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
};

BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_PowerArmorModMenu(BSTScatterTableKernel* table, BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* apTable)
{
    uint32_t count = table->uiFree;
    BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* presult = 0;
    if (count != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            if (apTable[table->uiLastFree].pNext == 0)
                presult = &apTable[table->uiLastFree];
        } while (presult == 0);
        table->uiFree = count - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PowerArmorModMenu

// @f4 0x140ba82a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_BSTScatterTableScrapAllocator

// @f4 0x140ba82b0  game/interface/menus/PowerArmorModMenu.cpp:49
// Does nothing (an empty override or callback).
void RepairFailureCallback_OnAccept()
{
}

// @f4 0x140ba82c0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_TESBoundObject {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_TESBoundObject(void*);

void BSTHashMapBase_QContainsKey_TESBoundObject(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_TESBoundObject(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_TESBoundObject

// @f4 0x140ba82d0  bscore/BSTScatterTable.h:360
namespace ns_BSTScatterTableKernel_QContainsKey_TESBoundObject {

struct BSTScatterTableKernel
{
    unsigned int pad00;         // 00
    unsigned int uiSize;      // 04
    unsigned long long pad08;   // 08
    HashEntry* pTerminator;        // 10
};

bool BSTScatterTableKernel_QContainsKey_TESBoundObject(BSTScatterTableKernel* table, HashEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey)
{
    HashEntry* found = 0;
    if (apTable) {
        HashEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_TESBoundObject

// @f4 0x140ba8340  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_TESBoundObject {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int
{
	unsigned __int64 Key;           // 00
	unsigned __int64 m_value;         // 08
	BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* pNext;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct BSTScatterTableBase
{
	unsigned int m_unk00;                  // 00
	unsigned int uiSize;               // 04
	unsigned int uiFree;                   // 08
	unsigned int uiLastFree;                   // 0C
	BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* pTerminator;    // 10
	void* m_unk18;                         // 18
	BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* pTable;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_TESBoundObject(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool BSTScatterTableBase::BSTScatterTableBase_QContainsKeyImpl_TESBoundObject(const unsigned __int64& aKey) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* found = 0;
	if (pTable)
	{
		BSTScatterTableEntry_TESBoundObject_ptr_unsigned_int* entry = &pTable[hash & (uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
				if (!entry)
					break;
			} while (entry != pTerminator);
		}
	}
	return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_TESBoundObject

// @f4 0x140ba8420  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int {
    void* Key;
    void* f08;
    void* pNext;
};

// Stand-in (Q5 flagged until include/ has the class).
class BSTScatterTableBase {
public:
    uint32_t unk00;         // +0x00
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08
    uint32_t uiLastFree;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* pThreadScrapHeap;              // +0x18 allocator context
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pTable;     // +0x20 data

    void BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(BSTScatterTableBase*, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int*, int, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int*);
extern void ScrapHeap_Deallocate(void*, void*);

void BSTScatterTableBase::BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator()
{
    uint32_t count = uiSize;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* poldTable = pTable;
    uint32_t uinewsize = count ? count * 2 : 8;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* data = (BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int*)ScrapHeap_Allocate(pThreadScrapHeap, (uint64_t)uinewsize * sizeof(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int), 16);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = data;
    uiLastFree = uinewsize;
    if (data) {
        BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* q = data;
        for (uint32_t i = uinewsize; i != 0; --i) {
            q->pNext = 0;
            ++q;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pentry = poldTable;
        uint32_t uioldsize = count;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator

// @f4 0x140ba84f0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PowerArmorModMenu {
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
extern "C" void BSTScatterTableKernel_SetAt_PowerArmorModMenu_2(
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
    void BSTScatterTableBase_Rehash_PowerArmorModMenu();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PowerArmorModMenu() {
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
                BSTScatterTableKernel_SetAt_PowerArmorModMenu_2(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PowerArmorModMenu

// @f4 0x140ba8620  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_BSTScatterTableScrapAllocator(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_BSTScatterTableScrapAllocator(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x140ba8770  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_PowerArmorModMenu_2 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t Key;
        uint64_t value;
        Entry* pNext;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_PowerArmorModMenu_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_PowerArmorModMenu(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_PowerArmorModMenu_2(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_PowerArmorModMenu(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_PowerArmorModMenu_2

// @f4 0x140ba88c0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSKeyword_uint {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSKeyword_uint(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSKeyword_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSKeyword_uint

// @f4 0x140ba8950  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_PowerArmorModMenu_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PowerArmorModMenu(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_PowerArmorModMenu(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_PowerArmorModMenu_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_PowerArmorModMenu(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_PowerArmorModMenu(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_TESBoundObject_uint_PowerArmorModMenu_2

// @f4 0x142a89f50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PowerArmorModMenu {
extern float DEG_1_PowerArmorModMenu;
extern float DEG_15_PowerArmorModMenu;

// Derives one global setting from another at startup.
void init_DEG_15_PowerArmorModMenu()
{
    DEG_15_PowerArmorModMenu = DEG_1_PowerArmorModMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_PowerArmorModMenu

// @f4 0x142a89f70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PowerArmorModMenu {
extern float DEG_TO_RAD_PowerArmorModMenu;
extern float DEG_1_PowerArmorModMenu;

void init_DEG_1_PowerArmorModMenu()
{
    DEG_1_PowerArmorModMenu = DEG_TO_RAD_PowerArmorModMenu;
}
}   // namespace ns_init_DEG_1_PowerArmorModMenu

// @f4 0x142a89f90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PowerArmorModMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PowerArmorModMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PowerArmorModMenu, 0);
}

// @f4 0x142a89fa0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PowerArmorModMenu {
extern float fHk2BSScaleSC_PowerArmorModMenu;
extern float fBS2HkScaleSC_PowerArmorModMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_PowerArmorModMenu()
{
    fBS2HkScaleSC_PowerArmorModMenu = 1.0f / fHk2BSScaleSC_PowerArmorModMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PowerArmorModMenu

// @f4 0x142a89fc0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmorModMenu {
extern float DEG_15_PowerArmorModMenu;
extern float fMaxAngleToConsiderForwardC_PowerArmorModMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmorModMenu()
{
    fMaxAngleToConsiderForwardC_PowerArmorModMenu = DEG_15_PowerArmorModMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PowerArmorModMenu

// @f4 0x142a89fe0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PowerArmorModMenu {
extern float DEG_1_PowerArmorModMenu;
extern float fSmallAngleS_PowerArmorModMenu;

void init_Movement_Constants_fSmallAngleS_PowerArmorModMenu()
{
    fSmallAngleS_PowerArmorModMenu = DEG_1_PowerArmorModMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PowerArmorModMenu

// @f4 0x142a8a000  bspathfinding/MovementDefines.h:208
extern float DEG_1_PowerArmorModMenu;
extern float fSmallAngleSpeedS_PowerArmorModMenu;

void init_Movement_Constants_fSmallAngleSpeedS_PowerArmorModMenu()
{
    fSmallAngleSpeedS_PowerArmorModMenu = DEG_1_PowerArmorModMenu;
}

// @f4 0x142a8a020  game/interface/menus/PowerArmorModMenu.cpp:29
namespace ns_init_g_PowerArmorModMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_PowerArmorModMenu_g_pPowerArmorModMenuNameA_CreateMenu();

uint64_t init_g_PowerArmorModMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "PowerArmorModMenu", (void*)&TMenuFactory_PowerArmorModMenu_g_pPowerArmorModMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_PowerArmorModMenuFactory

// @f4 0x142a8a060  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PowerArmorModMenu {
extern float fBS2HkScaleSC_PowerArmorModMenu;
extern float vBS2HkScaleSC_PowerArmorModMenu;
extern float vBS2HkScaleSC_m128_f32_1_PowerArmorModMenu;
extern float vBS2HkScaleSC_m128_f32_2_PowerArmorModMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_PowerArmorModMenu()
{
    vBS2HkScaleSC_PowerArmorModMenu = fBS2HkScaleSC_PowerArmorModMenu;
    vBS2HkScaleSC_m128_f32_1_PowerArmorModMenu = fBS2HkScaleSC_PowerArmorModMenu;
    vBS2HkScaleSC_m128_f32_2_PowerArmorModMenu = fBS2HkScaleSC_PowerArmorModMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PowerArmorModMenu

// @f4 0x142a8a090  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PowerArmorModMenu {
extern float fHk2BSScaleSC_PowerArmorModMenu;
extern float vHk2BSScaleSC_PowerArmorModMenu;
extern float vHk2BSScaleSC_m128_f32_1_PowerArmorModMenu;
extern float vHk2BSScaleSC_m128_f32_2_PowerArmorModMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_PowerArmorModMenu()
{
    vHk2BSScaleSC_PowerArmorModMenu = fHk2BSScaleSC_PowerArmorModMenu;
    vHk2BSScaleSC_m128_f32_1_PowerArmorModMenu = fHk2BSScaleSC_PowerArmorModMenu;
    vHk2BSScaleSC_m128_f32_2_PowerArmorModMenu = fHk2BSScaleSC_PowerArmorModMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PowerArmorModMenu

// @f4 0x142bcfb10
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
