// Functions of game/interface/menus/RobotModMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <type_traits>
#include "TESObjectREFR.h"
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <string.h>
#include "MemoryManager.h"
#include "shared/AllocatorStub.h"
#include "shared/ArenaPage.h"
#include "shared/BlockPool.h"
#include "shared/BucketNode.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/NodeQueue.h"
#include "shared/ObjectArena.h"
#include "shared/OwnedObject.h"
#include "shared/PointerBlockPool.h"
#include "shared/PoolBlock.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/QueueNode.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/TESEnchantableForm.h"
#include "shared/TableEntry.h"
#include "BSFixedString.h"
#include "shared/BSTArrayIterator.h"
#include "shared/HashEntry.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "Actor.h"
#include "BSTSingletonImplicit.h"
#include "shared/Output.h"
#include "types/BGSKeyword.h"
#include "types/BGSConstructibleObject.h"
#include "types/ExtraDataList.h"
#include "types/TESConditionItem.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSDamageType.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "types/Inventory3DManager.h"
#include "types/RobotModMenu.h"
#include "types/TESBoundObject.h"
#include "layout/BGSInventoryItem.h"
#include "layout/BGSInventoryItem_Stack.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/BSTArray_Mod.h"
#include "layout/BSTSmartPointer_ExtraDataList.h"
#include "layout/BSTSmartPointer_Stack.h"
#include "layout/BSTTuple_TESBoundObject.h"
#include "layout/BuildABot_ModTreeNode.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x140ba9f90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RobotModMenu_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_3917b636_operator_call

// @f4 0x140ba9fe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool RobotModMenu_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_RobotModMenu_lambda_4b841932_operator_call

// @f4 0x140baab60  game/interface/menus/RobotModMenu.cpp:1603
namespace ns_RobotModMenu_ProcessEvent {
struct Context;
void BuildABot_HandleActorCastPermanentMagicEvent(uint32_t* value);

// Hands a copy of the value on; returns 0.
int RobotModMenu_ProcessEvent(Context* context, const uint32_t* arEvt)
{
    uint32_t copy = *arEvt;
    BuildABot_HandleActorCastPermanentMagicEvent(&copy);
    return Continue;
}
}   // namespace ns_RobotModMenu_ProcessEvent

// @f4 0x140baab90  game/interface/menus/RobotModMenu.cpp:1081
namespace ns_RobotModMenu_SetCurrentModTreeNode {
struct InventoryItem;
struct InventoryEntry;

// src: modding community
namespace Scaleform {
namespace GFx {

struct Value;
struct ObjectInterface;

} // namespace GFx
} // namespace Scaleform

bool Scaleform_GFx_Value_ObjectInterface_GetMember(Scaleform::GFx::ObjectInterface* objectInterface, void* object,
                   const char* name, Scaleform::GFx::Value* result, bool displayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Scaleform::GFx::ObjectInterface* objectInterface,
                   Scaleform::GFx::Value* value, void* object);

namespace Scaleform {
namespace GFx {

struct Value
{
    enum Type
    {
        kUndefined = 0,
        kInt = 3,
        kDisplayObject = 10,
        kManaged = 0x40,
        kTypeMask = 0x8F
    };

    Value() : pObjectInterface(nullptr), type(kUndefined) {}

    void ReleaseManaged()
    {
        if (IsManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.object);
    }

    bool GetMember(const char* name, Value* result) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.object, name, result,
                             static_cast<uint8_t>(GetType()) == kDisplayObject);
    }

    uint32_t GetType() const { return type & kTypeMask; }
    bool IsManaged() const { return (type & kManaged) != 0; }

    ObjectInterface* pObjectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t integer;
        uint8_t byte;
    } mValue;
    void* DataAux;
};

} // namespace GFx
} // namespace Scaleform

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, InventoryItem* item, uint32_t seed);

extern InventoryEntry* BuildABot_pCurrentModNode;
extern bool BuildABot_ItemCardUpdateQueued;

// src: reasoned name, a displayed item and its associated list data.
struct InventoryListItem
{
    InventoryItem* item;
    void* listData;
};

// src: reasoned name, the list array uses the heap allocator and count.
struct InventoryList
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
};

// src: reasoned name, item lookup uses buckets with linked collisions.
struct InventoryEntryTable
{
    struct Entry
    {
        InventoryItem* item;
        InventoryEntry* value;
        Entry* next;
    };

    const Entry* Find(InventoryItem* const& item, uint32_t hash) const
    {
        const Entry* found = nullptr;
        if (buckets != nullptr) {
            const Entry* entry = &buckets[hash & (capacity - 1)];
            if (entry != nullptr && entry->next != nullptr) {
                do {
                    if (entry->item == item) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry != nullptr && entry != end);
            }
        }
        return found;
    }

    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* end;
    void* allocatorData;
    Entry* buckets;
};

// src: reasoned name, the menu supplies the inventory level and selected index.
struct RobotModMenu
{
    std::aligned_storage<0x20, 8>::type menuBase;
    Scaleform::GFx::Value MenuObj;
    std::aligned_storage<0x400, 8>::type inventoryDisplayState;
    InventoryList SlotObjects;
    void* spExtraDataList;
    uint32_t uiSlotObjectIndex;
    std::aligned_storage<0xA4, 4>::type selectionState;
    Scaleform::GFx::Value ModSlotList;
    std::aligned_storage<0x2F8, 8>::type inventoryState;
    InventoryEntryTable entries;
};

// src: reasoned name, updates the globally tracked entry for the selected inventory item.
void UpdateSelectedInventoryEntry(RobotModMenu* menu)
{
    Scaleform::GFx::Value inventoryLevel;
    if (menu->MenuObj.GetMember("inventoryLevel", &inventoryLevel) &&
        inventoryLevel.mValue.byte == 1) {
        menu->uiSlotObjectIndex = 0;
    } else {
        Scaleform::GFx::Value currentSlotObjectIndex;
        if (menu->ModSlotList.GetMember("selectedIndex", &currentSlotObjectIndex) &&
            currentSlotObjectIndex.GetType() == Scaleform::GFx::Value::kInt) {
            const int32_t index = currentSlotObjectIndex.mValue.integer;
            menu->uiSlotObjectIndex = static_cast<uint32_t>(index >= 0 ? index : 0);
        }
        currentSlotObjectIndex.ReleaseManaged();
    }

    InventoryEntry* pnode = nullptr;
    if (menu->uiSlotObjectIndex < menu->SlotObjects.count.size) {
        const InventoryListItem& item =
            static_cast<const InventoryListItem*>(menu->SlotObjects.storage.data)[menu->uiSlotObjectIndex];
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, item.item, 0);

        const InventoryEntryTable::Entry* entry = menu->entries.Find(item.item, hash);
        if (entry != nullptr)
            pnode = entry->value;
    }

    BuildABot_pCurrentModNode = pnode;
    BuildABot_ItemCardUpdateQueued = true;
    inventoryLevel.ReleaseManaged();
}
}   // namespace ns_RobotModMenu_SetCurrentModTreeNode

// @f4 0x140bab530  game/interface/menus/RobotModMenu.cpp:870
namespace ns_RobotModMenu_AdvanceMovie {
// src: RTTI (.?AVRobotModMenu@@, a workbench menu); fields from this function; slot 62 refreshes it
class RobotModMenu {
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
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual void GetCurrent3D();
    virtual void GetCurrent3DLoaded();
    virtual void GetIsValidInventoryItem();
    virtual void GetMenuName();
    virtual void OnSwitchBaseItem();
    virtual void PopulateInventoryItemObj();
    virtual void RegisterMenuComponents();
    virtual void RepairSelectedItem();
    virtual void SetFilter();
    virtual void SetMouseRotation();
    virtual void ToggleItemEquipped();
    virtual void UpdateModSlotList();

    uint8_t unk008[0x508];
    uint8_t valueType;   // 510 (a movie value's type)
};

extern bool BuildABot_ItemCardUpdateQueued;      // a refresh is waiting on BuildABot_QModPreviewQueued
extern bool BuildABot_bModSlotListDirty;      // a refresh is pending
extern float BuildABot_inputHandler_fTimeDelta;     // the last frame time
void ExamineMenu_AdvanceMovie(RobotModMenu* menu, float time);   // the base menu's update
bool BuildABot_QModPreviewQueued();                                    // whether loading is still in progress
void RobotModMenu_onUpdateItemCard(RobotModMenu* menu);              // the delayed refresh

// src: RTTI (slot 4 of RobotModMenu's vtable). Runs the base update, the delayed
// refresh once loading is done, the pending refresh (slot 62) once the movie value is set, and keeps the frame time.
void RobotModMenu_AdvanceMovie(RobotModMenu* menu, float afTimeDelta)
{
    ExamineMenu_AdvanceMovie(menu, afTimeDelta);
    if (BuildABot_ItemCardUpdateQueued && !BuildABot_QModPreviewQueued()) {
        BuildABot_ItemCardUpdateQueued = false;
        RobotModMenu_onUpdateItemCard(menu);
    }
    if ((menu->valueType & 0x8f) && BuildABot_bModSlotListDirty) {
        menu->UpdateModSlotList();
        BuildABot_bModSlotListDirty = false;
    }
    BuildABot_inputHandler_fTimeDelta = afTimeDelta;
}
}   // namespace ns_RobotModMenu_AdvanceMovie

// @f4 0x140babba0  game/interface/menus/RobotModMenu.cpp:623
namespace ns_RobotModMenu_RevertToInventoryItem {
class RobotModMenu;
void BuildABot_RevertMod(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_RevertToInventoryItem(RobotModMenu* apArg1)
{
    BuildABot_RevertMod(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace ns_RobotModMenu_RevertToInventoryItem

// @f4 0x140babdc0  game/interface/menus/RobotModMenu.cpp:461
namespace ns_RobotModMenu_UpdateModChoiceList {
// RobotModMenu control-menu handler (virtual function slot 63). src: RTTI class RobotModMenu.
struct RobotModMenu {
    virtual void vtableSlot0();
    virtual void vtableSlot1();
    virtual void vtableSlot2();
    virtual void vtableSlot3();
    virtual void vtableSlot4();
    virtual void vtableSlot5();
    virtual void vtableSlot6();
    virtual void vtableSlot7();
    virtual void vtableSlot8();
    virtual void vtableSlot9();
    virtual void vtableSlot10();
    virtual void vtableSlot11();
    virtual void vtableSlot12();
    virtual void vtableSlot13();
    virtual void vtableSlot14();
    virtual void vtableSlot15();
    virtual void vtableSlot16();
    virtual void vtableSlot17();
    virtual void vtableSlot18();
    virtual void vtableSlot19();
    virtual void vtableSlot20();
    virtual void vtableSlot21();
    virtual void vtableSlot22();
    virtual void vtableSlot23();
    virtual void vtableSlot24();
    virtual void vtableSlot25();
    virtual void vtableSlot26();
    virtual void vtableSlot27();
    virtual void vtableSlot28();
    virtual void vtableSlot29();
    virtual void vtableSlot30();
    virtual void vtableSlot31();
    virtual void vtableSlot32();
    virtual void vtableSlot33();
    virtual void vtableSlot34();
    virtual void vtableSlot35();
    virtual void vtableSlot36();
    virtual void vtableSlot37();
    virtual void vtableSlot38();
    virtual void vtableSlot39();
    virtual void vtableSlot40();
    virtual void vtableSlot41();
    virtual void vtableSlot42();
    virtual void vtableSlot43();
    virtual void vtableSlot44();
    virtual void vtableSlot45();
    virtual void vtableSlot46();
    virtual void vtableSlot47();
    virtual void vtableSlot48();
    virtual void vtableSlot49();
    virtual void vtableSlot50();
    virtual void vtableSlot51();
    virtual void vtableSlot52();
    virtual void vtableSlot53();
    virtual void vtableSlot54();
    virtual void vtableSlot55();
    virtual void vtableSlot56();
    virtual void vtableSlot57();
    virtual void vtableSlot58();
    virtual void vtableSlot59();
    virtual void vtableSlot60();
    virtual void vtableSlot61();
    // vtable offset 0x1f0 (slot index 62).
    virtual void UpdateModSlotList();
};

bool BuildABot_QModPreviewQueued(RobotModMenu* menu);
void RobotModMenu_SetCurrentModTreeNode(RobotModMenu* menu);
void ExamineMenu_UpdateModChoiceList(RobotModMenu* menu);

extern uint8_t BuildABot_bModSlotListDirty;

void RobotModMenu_UpdateModChoiceList(RobotModMenu* menu)
{
    if (!BuildABot_QModPreviewQueued(menu))
    {
        if (BuildABot_bModSlotListDirty)
        {
            menu->UpdateModSlotList();
            BuildABot_bModSlotListDirty = 0;
        }
        RobotModMenu_SetCurrentModTreeNode(menu);
        ExamineMenu_UpdateModChoiceList(menu);
    }
}
}   // namespace ns_RobotModMenu_UpdateModChoiceList

// @f4 0x140bac300  game/interface/menus/RobotModMenu.cpp:1071
namespace ns_RobotModMenu_PreviousItemPart {
class RobotModMenu;
void ExamineMenu_PreviousItemPart(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_PreviousItemPart(RobotModMenu* apArg1)
{
    ExamineMenu_PreviousItemPart(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace ns_RobotModMenu_PreviousItemPart

// @f4 0x140bac330  game/interface/menus/RobotModMenu.cpp:1061
namespace ns_RobotModMenu_NextItemPart {
class RobotModMenu;
void ExamineMenu_NextItemPart(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_NextItemPart(RobotModMenu* apArg1)
{
    ExamineMenu_NextItemPart(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace ns_RobotModMenu_NextItemPart

// @f4 0x140bac550  game/interface/menus/RobotModMenu.cpp:608
namespace ns_RobotModMenu_GetInitialObjectInstanceExtra {
class RobotModMenu;

int RobotModMenu_GetInitialObjectInstanceExtra(const RobotModMenu*)
{
    return 0;
}
}   // namespace ns_RobotModMenu_GetInitialObjectInstanceExtra

// @f4 0x140bac600  game/interface/menus/RobotModMenu.cpp:451
namespace ns_RobotModMenu_HighlightWeaponPart {
class RobotModMenu;

// src: RTTI (slot 40 of RobotModMenu's vtable). It does nothing (an empty virtual function).
void RobotModMenu_HighlightWeaponPart(RobotModMenu* object)
{
}
}   // namespace ns_RobotModMenu_HighlightWeaponPart

// @f4 0x140bac610  game/interface/menus/RobotModMenu.cpp:359
void RobotModMenu_ShouldShowModSlot_uchar(void*, void*, int);

void RobotModMenu_ShouldShowModSlot(void* apArg1, void* apKeyword)
{
    RobotModMenu_ShouldShowModSlot_uchar(apArg1, apKeyword, 0);
}

// @f4 0x140bac620  game/interface/menus/RobotModMenu.cpp:1756
namespace ns_RobotModMenu_ShowCurrent3D {
void UIUtils_SetText(char*, char*, uint32_t, uint32_t);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void RobotModMenu_ShowCurrent3D(char* self)
{
    char* result2 = (char *)((RobotModMenu *)self)->GetCurrentName();
    UIUtils_SetText((self + 0x4A8), result2, 0, 0);
    *((self + 0x558)) = 1;
}
}   // namespace ns_RobotModMenu_ShowCurrent3D

// @f4 0x140bac6e0  game/interface/menus/RobotModMenu.cpp:263
namespace ns_RobotModMenu_GetCurrentObj {
class TESBoundObject;
class TESObjectREFR;
class RobotModMenu;

// Intrusive reference-counted header stored inside game objects (vtable, then count).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};

// Stand-in for the object layout the function reads: refcount header at +0x20, base object at +0xe0.
class TESObjectREFR {
public:
    unsigned char pad_0000[0x20];
    NiRefObject refHeader;
    unsigned char pad_0030[0xb0];
    TESBoundObject* baseObject;
};

// Drops one reference taken by the handle resolver (the pointer is known to be non-null here).
inline void ReleaseRefLite(TESObjectREFR* ref) {
    NiRefObject* h = &ref->refHeader;
    long old = _InterlockedExchangeAdd(&h->m_uiRefCount, -1);
    if (((old - 1) & 0x3ff) == 0) {
        h->DeleteThis();
    }
}

const uint32_t* BuildABot_QBuildRobot(uint32_t* out);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** out);

class RobotModMenu {
public:
    virtual TESBoundObject* GetCurrentObj();
};

// src: PC_PDB_2019 0x140bac6e0
TESBoundObject* RobotModMenu::GetCurrentObj() {
    uint32_t sprobot;
    const uint32_t* h = BuildABot_QBuildRobot(&sprobot);
    TESObjectREFR* spRef = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, &spRef);
    TESBoundObject* result = spRef->baseObject;
    ReleaseRefLite(spRef);
    return result;
}
}   // namespace ns_RobotModMenu_GetCurrentObj

// @f4 0x140bacae0  game/interface/menus/RobotModMenu.cpp:1588
namespace ns_RobotModMenu_SetMouseRotation {
class RobotModMenu;
extern unsigned char BuildABot_inputHandler_bMouseRotation;
void RobotModMenu_SetMouseRotation(RobotModMenu* context, bool aRotation)
{
    BuildABot_inputHandler_bMouseRotation = aRotation;
}
}   // namespace ns_RobotModMenu_SetMouseRotation

// @f4 0x140bacaf0  game/interface/menus/RobotModMenu.cpp:1336
namespace ns_RobotModMenu_UpdateItemCard {
class RobotModMenu;

// src: RTTI (slot 46 of RobotModMenu's vtable). It does nothing (an empty virtual function).
void RobotModMenu_UpdateItemCard(RobotModMenu* object)
{
}
}   // namespace ns_RobotModMenu_UpdateItemCard

// @f4 0x140bacb00  game/interface/menus/RobotModMenu.cpp:1580
namespace ns_RobotModMenu_GetItemExtraDataList {
struct RobotCustomizationData;

struct NiRefObject {
    virtual void Slot0();
    virtual void DeleteThis();

    volatile long count;
};

struct RobotReference {
    char unknown0[0x20];
    NiRefObject referenceCount;
    char unknown1[0xd0];
    RobotCustomizationData* customization;
};

uint32_t* BuildABot_QBuildRobot(uint32_t* handle);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, RobotReference** reference);

struct RobotModMenu {
    RobotCustomizationData* GetItemExtraDataList();
};

RobotCustomizationData* RobotModMenu::GetItemExtraDataList()
{
    uint32_t handle;
    uint32_t* initializedHandle = BuildABot_QBuildRobot(&handle);
    RobotReference* sprobot = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(initializedHandle, &sprobot);
    if (sprobot) {
        RobotCustomizationData* result = sprobot->customization;
        NiRefObject& count = sprobot->referenceCount;
        if (((_InterlockedExchangeAdd(&count.count, -1) - 1) & 0x3ff) == 0) {
            count.DeleteThis();
        }
        return result;
    }
    return 0;
}
}   // namespace ns_RobotModMenu_GetItemExtraDataList

// @f4 0x140bacb70  game/interface/menus/RobotModMenu.cpp:1677
namespace ns_RobotModMenu_AddLooseModToModChoiceArray {

// A list of keywords of one type.  src: PC_PDB_2019 (class name)
template <int TYPE>
class BGSTypedKeywordValueArray {
public:
    // src: PC_PDB_2019 (bound name)
    bool HasKeyword(BGSKeyword* apKeyword) const;
    uint8_t pad00[0x10];
};

// The modifications of objects.  src: PC_PDB_2019 (namespace name)
namespace BGSMod {
namespace Attachment {
    // A modification.  src: PC_PDB_2019 (class name and field names)
    class Mod {
    public:
        uint8_t pad00[0xb0];
        BGSTypedKeywordValueArray<4> FilterKeywords;   // +B0
    };
}
}

// CRC-32 hashes.  src: PC_PDB_2019 (namespace name)
namespace BSCRC32 {
    // src: PC_PDB_2019 (bound name)
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aData, unsigned int aSeed);
}

// A hash set of mods.  src: reasoned; layout src: modding community (CommonLibF4 BSTScatterTable)
struct ModHashSet {
    struct Entry {
        BGSMod::Attachment::Mod* key;
        Entry* next;
    };
    // Tells whether the set holds a mod.  src: reasoned
    __forceinline bool Contains(BGSMod::Attachment::Mod* pmod) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(pmod), 0);
        Entry* entry = entries ? &entries[hash & (capacity - 1)] : 0;
        if (entry && entry->next) {
            do {
                if (entry->key == pmod) {
                    return true;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return false;
    }

    uint8_t pad00[0xc];
    uint32_t capacity;     // +0C
    uint32_t free;         // +10
    uint32_t good;         // +14
    Entry* sentinel;       // +18
    uint64_t pad20;
    Entry* entries;        // +28
};
// The mods the robot menu does not offer.  src: reasoned
extern ModHashSet BuildABot_SelectionDirectionalExcludedMods;

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // src: PC_PDB_2019 (bound name)
    bool CanModBePlacedAtIdx(const BGSMod::Attachment::Mod& arMod, unsigned char aucIdx);

    // One node of the robot's tree of mod slots.  src: PC_PDB_2019 (class name); layout src: reasoned (the mods +20,
    // their count +30, the current mod +48, the slot index +4C; the elements have Mod's FilterKeywords at +B0)
    class ModTreeNode {
    public:
        // The mod being shown, if any.  src: reasoned
        BGSMod::Attachment::Mod* GetCurrentMod() const { return currentIndex < modCount ? mods[currentIndex] : 0; }

        uint8_t pad00[0x20];
        BGSMod::Attachment::Mod** mods;   // +20
        uint32_t modCapacity;
        uint32_t pad2C;
        uint32_t modCount;         // +30
        uint8_t pad34[0x14];
        uint32_t currentIndex;     // +48
        uint8_t slotIndex;         // +4C
    };
}
// The root of the mod slot tree.  src: reasoned
extern BuildABot::ModTreeNode* BuildABot_pCurrentModNode;
// The keyword of the mods whose slot takes no loose mods.  src: reasoned
extern BGSKeyword* NoDetachKeyword_pForm;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x2c8];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the mod +0, the rank +30)
    struct ModChoiceData {
        BGSMod::Attachment::Mod* mod;            // +00
        uint8_t pad08[0x28];
        unsigned char cRank;                      // +30
        uint8_t pad31[7];
    };
    // src: PC_PDB_2019 (field type BSTArray<WorkbenchMenuBase::ModChoiceData>)
    struct ModChoiceDataArray {
        ModChoiceData* pBuffer;
        uint32_t iAllocSize;
        uint32_t pad0C;
        uint32_t iSize;
        uint32_t pad14;
    };

    ModChoiceDataArray ModChoiceArray;                // +2D0
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank);
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual bool AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank);
};

// Adds a loose mod to the choices, unless the current mod's slot takes no loose mods, the mod is one the menu does not
// offer or cannot go in the slot, or the choices hold it at that rank already.  src: PC_PDB_2019 0x140bacb70
bool RobotModMenu::AddLooseModToModChoiceArray(BGSMod::Attachment::Mod* pmod, unsigned char crank)
{
    BGSMod::Attachment::Mod* currentMod = BuildABot_pCurrentModNode ? BuildABot_pCurrentModNode->GetCurrentMod() : 0;
    if ((currentMod && NoDetachKeyword_pForm && currentMod->FilterKeywords.HasKeyword(NoDetachKeyword_pForm)) ||
        BuildABot_SelectionDirectionalExcludedMods.Contains(pmod) ||
        (BuildABot_pCurrentModNode && pmod && !BuildABot::CanModBePlacedAtIdx(*pmod, BuildABot_pCurrentModNode->slotIndex))) {
        return false;
    }
    int index = -1;
    for (uint32_t i = 0; i < ModChoiceArray.iSize && index == -1; ++i) {
        const ModChoiceData& choice = ModChoiceArray.pBuffer[i];
        if (choice.mod == pmod && choice.cRank == crank) {
            index = i;
        }
    }
    bool modValid = index == -1;
    if (modValid) {
        ExamineMenu::AddLooseModToModChoiceArray(pmod, 0);
    }
    return modValid;
}
}   // namespace ns_RobotModMenu_AddLooseModToModChoiceArray

// @f4 0x140bacd40  game/interface/menus/RobotModMenu.cpp:1596
class MouseMoveEvent;
void BuildABot_InputHandler_HandleEvent(char*);
extern char BuildABot_inputHandler_at_10[];

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void RobotModMenu_HandleEvent(char* self, void* apEvent)
{
    BuildABot_InputHandler_HandleEvent(BuildABot_inputHandler_at_10);
    char* value2 = *reinterpret_cast<char**>((self + 0x100));
    reinterpret_cast<Inventory3DManager*>(self + 0x100)->HandleEvent(reinterpret_cast<const ::MouseMoveEvent*>(apEvent));
}

// @f4 0x140badac0  game/interface/menus/RobotModMenu.cpp:616
namespace ns_RobotModMenu_PreDisplay {
class RobotModMenu;

// src: RTTI (slot 5 of RobotModMenu's vtable). It does nothing (an empty virtual function).
void RobotModMenu_PreDisplay(RobotModMenu* object)
{
}
}   // namespace ns_RobotModMenu_PreDisplay

// @f4 0x140badad0  game/interface/menus/RobotModMenu.cpp:1104
namespace ns_RobotModMenu_UpdateMenu {
struct TESObjectREFR;
struct Object2;
struct Object3;
struct RobotModMenu;
struct Object5;
struct NiRefObject;

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual void vf139();
    virtual void* Get3D();
};

struct Object2
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual void vf139();
    virtual Object3* Get3D();
};

struct Object3
{
    uint8_t pad0[0x108];
    unsigned __int64 m108; // +0x108
    uint8_t pad110[0x8];
    int m118; // +0x118
};

struct RobotModMenu
{
    uint8_t pad0[0x869];
    unsigned char bBotInitialized; // +0x869
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


namespace BuildABot { class ModTreeNode; }
extern BuildABot::ModTreeNode* BuildABot_pCurrentModNode;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* BuildABot_QBuildRobot(void*);
void* WorkbenchMenuBase_UpdateMenu(void*);

void RobotModMenu_UpdateMenu(RobotModMenu* apThis)
{
    int tmp;
    TESObjectREFR* sprobot;
    void* result = BuildABot_QBuildRobot(&tmp);
    sprobot = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(result, &sprobot);
    Object5* value8 = (Object5*)sprobot;
    if (BuildABot_pCurrentModNode != 0)
    {
        Object2* value3 = (Object2*)sprobot;
        void* result3 = sprobot->Get3D();
        if (result3 != 0)
        {
            Object3* result4 = value3->Get3D();
            if ((((uint8_t)(result4->m108 >> 37) & 1)) != 0)
            {
                WorkbenchMenuBase_UpdateMenu(apThis);
                if (apThis->bBotInitialized == 0)
                {
                    Object3* result6 = value3->Get3D();
                    result6->m118 = 0x3f800000;
                }
            }
        }
        value8 = (Object5*)value3;
    }
    if (value8 != 0)
    {
        NiRefObject* sub = (NiRefObject*)&value8->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
}
}   // namespace ns_RobotModMenu_UpdateMenu

// @f4 0x140badba0  game/interface/menus/RobotModMenu.cpp:1164
namespace ns_RobotModMenu_Call {
struct InventoryMenu;
void UpdateSelectedInventoryEntry(InventoryMenu* menu);

struct Message
{
    char pad[0x30];
    int type;                   // 0x30
};

// src: RTTI
struct RobotModMenu
{
    char pad[0x86a];
    bool bBaseBotBuilt;                  // 0x86a

    void Call(Message* message);
    void ExamineMenu_Call(Message* message);
    void ShowBaseBotConfirm(bool flag);
};

void RobotModMenu::Call(Message* arParams)
{
    int ifuncID = arParams->type;
    switch (ifuncID)
    {
    case 4:
    case 8:
        if (!bBaseBotBuilt)
        {
            ShowBaseBotConfirm(ifuncID == 4);
            return;
        }
        break;
    case 0x1e:
        return;
    case 0x23:
        UpdateSelectedInventoryEntry((InventoryMenu*)this);
        break;
    }
    ExamineMenu_Call(arParams);
}
}   // namespace ns_RobotModMenu_Call

// @f4 0x140bae2e0  game/ai/AIProcess.h:1380
namespace ns_RobotModMenu_lambda_157759e6_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RobotModMenu_lambda_157759e6_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_157759e6_operator_call

// @f4 0x140bae310  game/ai/AIProcess.h:1395
namespace ns_RobotModMenu_lambda_e5e00417_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RobotModMenu_lambda_e5e00417_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_e5e00417_operator_call

// @f4 0x140bae330  game/interface/menus/RobotModMenu.cpp:113
namespace ns_GetPrefixForKeywordAndIndex {
struct LocalState
{
    uint32_t hash;
    uint32_t unk04;
};

struct HashEntry
{
    void* key;
    uint32_t index;
    uint32_t unk0c;
    HashEntry* next;
};

struct Node
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

extern HashEntry* KeywordAndIndexIntoDefaultObj_pTable;
extern uint32_t KeywordAndIndexIntoDefaultObj_uiSize;
extern HashEntry* KeywordAndIndexIntoDefaultObj_pTerminator;
extern void* RobotWorkBench_ModIndexPrefixLists_pForm;
extern void* RobotWorkBench_ModIndexPrefix_ModSlotOnly_pForm;

extern "C" void BSCRC32_GenerateCRC_uint64(LocalState*, void*, int, uint8_t);
extern "C" Node* BGSListForm_GetItemAtIndex_2(void*, uint32_t);
extern "C" uint32_t BGSListForm_QSizeOfArray(Node*);
extern "C" int BGSListForm_GetItemIndex(Node*, void*);
extern "C" const char* BGSKeyword_GetDisplayName(Node*);
extern "C" void* BSFixedString_ctor_char(void*, const char*);
extern "C" void BSFixedString_operator_assign_2(void*, void*);
extern "C" void BSFixedString_dtor(void*);

// src: PC_PDB_2019 0x140bae330
bool GetPrefixForKeywordAndIndex(void* apKeyword, uint8_t acIndex, void* arPrefix, uint8_t aEmptyMod)
{
    LocalState local;
    BSCRC32_GenerateCRC_uint64(&local, apKeyword, 0, aEmptyMod);
    HashEntry* found = 0;
    HashEntry* table = KeywordAndIndexIntoDefaultObj_pTable;
    HashEntry* entry = table ? &table[(KeywordAndIndexIntoDefaultObj_uiSize - 1) & local.hash] : found;
    if (entry != found && entry->next != found)
    {
        HashEntry* sentinel = KeywordAndIndexIntoDefaultObj_pTerminator;
        do
        {
            if (entry->key == apKeyword)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry != found && entry != sentinel);
    }

    bool result = found != 0;
    if (result)
    {
        result = false;
        uint32_t listIndex = found->index;
        if (listIndex != 0xffffffffu)
        {
            Node* plistItem = BGSListForm_GetItemAtIndex_2(RobotWorkBench_ModIndexPrefixLists_pForm, listIndex);
            if (plistItem->cFormType == 0x5e)
            {
                uint32_t nextIndex = (uint32_t)acIndex + 1;
                if (BGSListForm_QSizeOfArray(plistItem) > nextIndex)
                {
                    Node* child = BGSListForm_GetItemAtIndex_2(plistItem, nextIndex);
                    if (child != 0 && child->cFormType == 4)
                    {
                        if (aEmptyMod != 0 || BGSListForm_GetItemIndex(plistItem, RobotWorkBench_ModIndexPrefix_ModSlotOnly_pForm) < 0)
                        {
                            const char* text = BGSKeyword_GetDisplayName(child);
                            void* constructed = BSFixedString_ctor_char(&local, text);
                            BSFixedString_operator_assign_2(arPrefix, constructed);
                            BSFixedString_dtor(&local);
                            result = true;
                        }
                    }
                }
            }
        }
    }
    if (!result)
        result = false;
    return result;
}
}   // namespace ns_GetPrefixForKeywordAndIndex

// @f4 0x140bae820  game/interface/menus/RobotModMenu.cpp:387
namespace ns_RobotModMenu_lambda_1b9e4786_operator_call {
namespace BSContainer {
enum ForEachResult {
	Stop = 0,
	Continue = 1
};
}


namespace BGSMod {
namespace Attachment {
class Mod;
}
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
	T* begin() const { return !size ? 0 : (T*)data; }
	T* end() const { return !size ? 0 : (T*)data + size; }
};

class TESDataHandler {
public:
	char unk000[0xde8];
	BSTArray<BGSMod::Attachment::Mod*> ModsA;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct InnerLambda {
	void* __this;
	void* sprobot;
	bool* bretVal;
	TESForm** pobj;
	void* apKeyword;
	void* pnode;

	BSContainer::ForEachResult RobotModMenu_lambda_9b253986_operator_call(BGSMod::Attachment::Mod* apMod) const;
};

struct OuterLambda {
	void* __this;
	void* sprobot;
	bool* bretVal;
	void* apKeyword;
	void* pnode;

	BSContainer::ForEachResult RobotModMenu_lambda_1b9e4786_operator_call(TESForm* const& arItem) const;
};

// src: PC_PDB_2019 0x140bae820
BSContainer::ForEachResult OuterLambda::RobotModMenu_lambda_1b9e4786_operator_call(TESForm* const& arItem) const
{
	TESForm* pobj = arItem;
	if (pobj && pobj->cFormType == MISC_ID && (bool)((pobj->iFormFlags >> 7) & 1)) {
		InnerLambda kInner = { __this, sprobot, bretVal, &pobj, apKeyword, pnode };
		TESDataHandler* pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
		BGSMod::Attachment::Mod* const* it = pDataHandler->ModsA.begin();
		BGSMod::Attachment::Mod* const* itEnd = pDataHandler->ModsA.end();
		for (; it != itEnd; ++it) {
			if (*it && kInner.RobotModMenu_lambda_9b253986_operator_call(*it) == BSContainer::Stop)
				break;
		}
		return *bretVal ? BSContainer::Stop : BSContainer::Continue;
	}
	return BSContainer::Stop;
}
}   // namespace ns_RobotModMenu_lambda_1b9e4786_operator_call

// @f4 0x140bae940  game/interface/menus/RobotModMenu.cpp:392
namespace ns_RobotModMenu_lambda_9b253986_operator_call {
extern "C" void* BuildABot_SelectionDirectionalExcludedMods_pTable;
extern "C" unsigned int BuildABot_SelectionDirectionalExcludedMods_uiSize;
extern "C" void* BuildABot_SelectionDirectionalExcludedMods_pTerminator;

class TESObjectMISC;

class TESForm {
public:
    char pad0[0xc0];
    unsigned short m_keywordIndex;
};

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
    bool CanBeUsedOnForm(TESForm*, ExtraDataList const&) const;
    TESObjectMISC* GetLooseMod() const;
};
}
}

class BGSKeyword {
public:
    enum KeywordType : unsigned int { kModAssociation = 2 };
    static BGSKeyword* GetTypedKeywordByIndex(BGSKeyword::KeywordType, unsigned short);
};

class BotObject {
public:
    char pad0[0x4c];
    unsigned char m_placementIndex;
};

class BuildABot {
public:
    static bool CanModBePlacedAtIdx(BGSMod::Attachment::Mod const&, unsigned char);
};

class RobotModMenu {
public:
    virtual void* f00(); virtual void* Call(); virtual void* MapCodeObjectFunctions(); virtual void* ProcessMessage();
    virtual void* AdvanceMovie(); virtual void* PreDisplay(); virtual void* PostDisplay(); virtual void* PassesRenderConditionText();
    virtual void* SetIsTopButtonBar(); virtual void* OnMenuStackChanged(); virtual void* OnMenuDisplayStateChanged(); virtual void* OnAddedToMenuStack();
    virtual void* OnRemovedFromMenuStack(); virtual void* CanAdvanceMovie(); virtual void* CanHandleWhenDisabled(); virtual void* OnButtonEventRelease();
    virtual void* CacheShaderFXQuadsForRenderer_Impl(); virtual void* TransferCachedShaderFXQuadsForRenderer(); virtual void* SetViewportRect(); virtual void* AppendShaderFXInfos();
    virtual void* OnHideMenu(); virtual void* UpdateMenu(); virtual void* BuildCanceled(); virtual void* BuildConfirmed();
    virtual void* GetWorkbenchHasInventory(); virtual void* QCurrentModChoiceData(); virtual void* ShowBuildFailureMessage(); virtual void* TryCreate();
    virtual void* GetInventoryEntryEquipState(); virtual void* ShowCurrent3D(); virtual TESForm* GetCurrentObj();
};

class TESObjectREFR {
public:
    char pad0[0x100];
    ExtraDataList* spExtraList;
};

enum ForEachResult { Stop = 0, Continue = 1 };

struct Entry {
    void* m_key;
    Entry* m_next;
};

struct CaptureFirst { RobotModMenu* object; };
struct BSPointerHandleSmartPointer { TESObjectREFR* m_pObject; };
struct ModHolder { TESObjectMISC* value; };
struct KeywordHolder { BGSKeyword* value; };
struct BotHolder { BotObject* value; };

extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int&, unsigned __int64, unsigned int);
extern "C" bool BuildABot_CanModBePlacedAtIdx(BGSMod::Attachment::Mod const&, unsigned char);

__forceinline bool IsModListed(void* form)
{
    unsigned int crc;
    BSCRC32_GenerateCRC_uint64(crc, (unsigned __int64)form, 0);
    Entry* buckets = (Entry*)BuildABot_SelectionDirectionalExcludedMods_pTable;
    if (!buckets)
        return false;
    unsigned int mask = BuildABot_SelectionDirectionalExcludedMods_uiSize - 1;
    Entry* node = (Entry*)((char*)buckets + ((unsigned __int64)(crc & mask) << 4));
    if (!node)
        return false;
    if (!node->m_next)
        return false;
    Entry* stop = (Entry*)BuildABot_SelectionDirectionalExcludedMods_pTerminator;
    do
    {
        if (node->m_key == form)
            return true;
        node = node->m_next;
        if (!node)
            return false;
    } while (node != stop);
    return false;
}

struct Lambda {
    CaptureFirst* __this;
    BSPointerHandleSmartPointer* sprobot;
    unsigned char* bretVal;
    ModHolder* pobj;
    KeywordHolder* apKeyword;
    BotHolder* pnode;
    ForEachResult operator()(BGSMod::Attachment::Mod* apForm) const;
};

// src: PC_PDB_2019 0x140bae940
ForEachResult Lambda::operator()(BGSMod::Attachment::Mod* apForm) const
{
    ExtraDataList* extra = this->sprobot->m_pObject->spExtraList;
    TESForm* form = this->__this->object->GetCurrentObj();
    bool canBeUsedOnForm = apForm->CanBeUsedOnForm(form, *extra);
    TESObjectMISC* loose = apForm->GetLooseMod();
    int ok = loose == this->pobj->value
           && BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kModAssociation, apForm->m_keywordIndex) == this->apKeyword->value
           && !IsModListed(apForm)
           && (!this->pnode->value || BuildABot_CanModBePlacedAtIdx(*apForm, this->pnode->value->m_placementIndex));
    *this->bretVal = (unsigned char)ok;
    return !(canBeUsedOnForm && *this->bretVal) ? Continue : Stop;
}
}   // namespace ns_RobotModMenu_lambda_9b253986_operator_call

// @f4 0x140baecd0  game/interface/menus/RobotModMenu.cpp:542
namespace ns_RobotModMenu_lambda_c1e4ca27_operator_call {
class TESBoundObject : public TESForm {};
namespace BGSMod { namespace Attachment {
class Mod : public TESForm {
public:
    bool CanBeUsedOnForm(TESForm*, const ExtraDataList&) const;
    char attachmentData[0xc0 - sizeof(TESForm)];
    unsigned short attachPoint;
};
}}
using BGSMod::Attachment::Mod;
struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR*, TESObjectREFR*, const TESForm*);
    char data[0x70];
};
class TESCondition {
public:
    TESConditionItem* pHead;
    bool IsTrueForAllButFunction(ConditionCheckParams&, unsigned) const;
};
class BGSConstructibleObject : public TESForm {
public:
    char components[0x50 - sizeof(TESForm)];
    void* pRequiredItemA;
    TESCondition Conditions;
    TESForm* pCreatedItem;
    TESForm* GetCreatedItem() const { return pCreatedItem; }
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    static TESForm* CreatedItem(BGSConstructibleObject* recipe) { return recipe ? recipe->GetCreatedItem() : 0; }
};
struct BSTTuple_NiAVObject_ptr_BGSKeyword_ptr { void* First; BGSKeyword* Second; };
struct RobotModMenu;
struct RobotMenuOperations {
    void* inherited[0x43];
    void (*SetDataForConditionCheck)(RobotModMenu*);
};
struct RobotModMenu {
    RobotMenuOperations* operations;
    char menuState[0x2d0 - 8];
    char ModChoiceArray[0x18];
    char examineState[0x440 - 0x2e8];
    BSTTuple_NiAVObject_ptr_BGSKeyword_ptr* SlotObjects_pBuffer;
    unsigned SlotObjects_iAllocSize;
    unsigned arrayPadding;
    unsigned SlotObjects_iSize;
    char selection[12];
    unsigned uiSlotObjectIndex;
};
struct ModTreeNode {
    char nodeData[0x4c];
    unsigned char index;
};
struct ModEntry { Mod* mod; ModEntry* next; };
extern ModTreeNode* BuildABot_pCurrentModNode;
extern unsigned BuildABot_SelectionDirectionalExcludedMods_uiSize;
extern ModEntry* BuildABot_SelectionDirectionalExcludedMods_pTerminator;
extern ModEntry* BuildABot_SelectionDirectionalExcludedMods_pTable;
extern TESObjectREFR* pPlayer;
extern void* nsUIUtils_pModdedObject;
extern void* nsUIUtils_pModdedInstanceData;
extern BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(int, unsigned short);
extern void BSCRC32_GenerateCRC_uint64(unsigned&, uint64_t, unsigned);
extern bool BuildABot_CanModBePlacedAtIdx(const Mod&, unsigned char);
extern unsigned char BGSMod_Attachment_Mod_CalculateRankForPlayerMadeMod(const TESBoundObject&, const Mod&);
extern unsigned BSTArray_Add_ExamineMenu(void*, BGSConstructibleObject*, Mod*, unsigned char);
__forceinline bool IsExcludedMod(Mod* mod) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(mod), 0);
    if (BuildABot_SelectionDirectionalExcludedMods_pTable) {
        ModEntry* entry = BuildABot_SelectionDirectionalExcludedMods_pTable + (hash & (BuildABot_SelectionDirectionalExcludedMods_uiSize - 1));
        if (entry && entry->next) {
            do {
                if (entry->mod == mod) return true;
                entry = entry->next;
            } while (entry && entry != BuildABot_SelectionDirectionalExcludedMods_pTerminator);
        }
    }
    return false;
}
inline const ExtraDataList& GetRobotExtraData(const TESObjectREFR* robot) {
    return *robot->spExtraList.pPtr;
}
struct lambda_c1e4ca27d5152c1e28d8761040ead055 {
    RobotModMenu* __this;
    TESObjectREFR** sprobot;
    Mod** pcurrentSelectedMod;
    TESBoundObject** apObj;
    int operator()(BGSConstructibleObject* apForm) const;
};
// src: PC_PDB_2019 0x140baecd0
int lambda_c1e4ca27d5152c1e28d8761040ead055::operator()(BGSConstructibleObject* apForm) const {
    BGSConstructibleObject* recipe = !apForm->IsDeleted() ? apForm : 0;
    TESForm* created = BGSConstructibleObject::CreatedItem(recipe);
    if (created && created->cFormType == 0x90) {
        Mod* mod = static_cast<Mod*>(recipe->pCreatedItem);
        if (mod && __this->uiSlotObjectIndex < __this->SlotObjects_iSize) {
            BGSKeyword* keyword = BGSKeyword_GetTypedKeywordByIndex(2, mod->attachPoint);
            if (keyword == __this->SlotObjects_pBuffer[__this->uiSlotObjectIndex].Second) {
                bool passes = true;
                if (recipe->Conditions.pHead) {
                    __this->operations->SetDataForConditionCheck(__this);
                    ConditionCheckParams params(pPlayer, pPlayer, 0);
                    passes = recipe->Conditions.IsTrueForAllButFunction(params, 0x11c0);
                    ConditionCheckParams robotParams(*sprobot, *sprobot, 0);
                    passes = passes && recipe->Conditions.IsTrueForAllButFunction(robotParams, 0x11c0);
                    nsUIUtils_pModdedObject = 0;
                    nsUIUtils_pModdedInstanceData = 0;
                }
                if ((*pcurrentSelectedMod && *pcurrentSelectedMod == mod) ||
                    (passes && !IsExcludedMod(mod) && (!BuildABot_pCurrentModNode || BuildABot_CanModBePlacedAtIdx(*mod, BuildABot_pCurrentModNode->index)) &&
                     mod->CanBeUsedOnForm(*apObj, GetRobotExtraData(*sprobot)))) {
                    if (recipe->pRequiredItemA) {
                        unsigned char rank = BGSMod_Attachment_Mod_CalculateRankForPlayerMadeMod(**apObj, *mod);
                        do { BSTArray_Add_ExamineMenu(__this->ModChoiceArray, recipe, mod, 1); } while (--rank);
                    } else {
                        BSTArray_Add_ExamineMenu(__this->ModChoiceArray, recipe, mod, 1);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_c1e4ca27_operator_call

// @f4 0x140baef70  game/interface/menus/RobotModMenu.cpp:650
namespace ns_RobotModMenu_lambda_8feaaf77_operator_call {
struct BSTArray_WorkbenchMenuBase_ModChoiceData { void* pBuffer; char pad08[0x10]; };   // the members used here
struct RobotModMenu   // the members used here
{
    char pad00[0x2d0];
    BSTArray_WorkbenchMenuBase_ModChoiceData ModChoiceArray;   // 0x2d0
    unsigned int uiModChoiceIndex;   // 0x2e8
};
struct lambda_8feaaf77 { RobotModMenu* __this; bool* foundLooseMod; };   // the members used here

int ExtraDataList_GetModRank(ExtraDataList*);
__int64 TESObjectMISC_GetDefaultMod(__int64);
void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(__int64, TESBoundObject*, int);

int RobotModMenu_lambda_8feaaf77_operator_call(lambda_8feaaf77* obj, layout::BGSInventoryItem* obj2)
{
    TESBoundObject* pobj;
    layout::BGSInventoryItem_Stack* ptr2;
    unsigned int value;
    unsigned int modRank;
    RobotModMenu* ptr3;
    __int64 ptr4;
    RobotModMenu* ptr5;
    pobj = obj2->pObject;
    ptr2 = obj2->spStackData.pPtr;
    value = 0;
    again:
    if (ptr2 != 0) {
        modRank = ExtraDataList_GetModRank(ptr2->spExtra.pPtr);
        ptr2 = ptr2->spNextStack.pPtr;
        value = modRank;
        if (modRank == 0) goto again;
    }
    if (pobj->cFormType == 35) {
        if (((unsigned char)((unsigned int)pobj->iFormFlags >> 7) & 1) != 0) {
            ptr3 = obj->__this;
            ptr4 = (__int64)(unsigned int)ptr3->uiModChoiceIndex * 56 + reinterpret_cast<__int64>(ptr3->ModChoiceArray.pBuffer);
            if (*(__int64*)ptr4 == TESObjectMISC_GetDefaultMod(reinterpret_cast<__int64>(pobj))) {
                ptr5 = obj->__this;
                if (*(unsigned char*)((char*)((__int64)(unsigned int)ptr5->uiModChoiceIndex * 56) + reinterpret_cast<__int64>(ptr5->ModChoiceArray.pBuffer) + 48) == value) {
                    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(reinterpret_cast<__int64>(ptr5), pobj, 1);
                    *(unsigned char*)obj->foundLooseMod = 1;
                }
            }
        }
    }
    return (unsigned int)(unsigned char)(*(unsigned char*)obj->foundLooseMod == 0);
}
}   // namespace ns_RobotModMenu_lambda_8feaaf77_operator_call

// @f4 0x140baf060  game/interface/menus/RobotModMenu.cpp:656
namespace ns_RobotModMenu_lambda_24e6f4dc_operator_call {
struct lambda_24e6f4dc { unsigned int* uirank; };   // the members used here

uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_24e6f4dc_operator_call(lambda_24e6f4dc* self, char* arExtra)
{
    uint32_t result1 = ExtraDataList_GetModRank(arExtra);
    char* value2 = reinterpret_cast<char*>(self->uirank);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = reinterpret_cast<char*>(self->uirank);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace ns_RobotModMenu_lambda_24e6f4dc_operator_call

// @f4 0x140baf0e0  game/interface/menus/RobotModMenu.cpp:763
namespace ns_RobotModMenu_lambda_fcd8abc5_operator_call {
// The script object whose name is looked up; only its name accessor is used here.
class BGSKeyword
{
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
    virtual const char* GetFormEditorID();  // slot 0x3A
};

class BoundObject;

// A reference-counted handle (count at +8; slot 1 deletes it).
class NiAVObject
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void* GetOwner();  // slot 0x04
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual BoundObject* FindBound(void* name);  // slot 0x2E

    long m_uiRefCount;
};

// One registered pair in the manager's list.
struct BoundEntry
{
    BoundObject* bound;
    BGSKeyword* object;
};

// The bound-object list: a BSTArray of BoundEntry.
struct BoundEntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BoundMap
{
    void* unk00;
    void* unk08;
    void* pTerminator;
    void* unk18;
    void* pTable;
};

class RobotModMenu
{
public:
    virtual void Unk00();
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
    virtual void ResetHighlight();
    virtual void CreateModdedInventoryItem();
    virtual void RevertToInventoryItem();
    virtual void GetCurrentName();
    virtual void RenameCurrent();
    virtual void UpdateItemCard();
    virtual void UpdateItemList();
    virtual void GetBuildConfirmButtonLabel();
    virtual void GetBuildConfirmQuestion();
    virtual void GetCanRepairSelectedItem();
    virtual NiAVObject* GetHandle();  // slot 0x33

    uint8_t unk008[0x440 - 0x8];
    BoundEntryArray SlotObjects;
    uint8_t unk458[0x820 - 0x458];
    BoundMap boundMap;
};

struct BuildABot_ModTreeNode
{
    uint8_t unk00[0x4C];
    uint8_t ucIndex;
};

struct BindContext
{
    RobotModMenu* __this;
    BuildABot_ModTreeNode** pmodNode;
};

extern BuildABot_ModTreeNode* BuildABot_pCurrentModNode;
extern void* TaskQueueInterface_pInstance;

void* NiAVObject_operator_new(size_t size);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
bool RobotModMenu_ShouldShowModSlot_uchar(RobotModMenu* manager, BGSKeyword* object, uint8_t variant);
bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(BoundMap* map, void* entries, uint32_t hash, BoundObject** key, BuildABot_ModTreeNode** value, uint8_t* slot);
void BSTScatterTableBase_Rehash_BuildABot(BoundMap* map);
void TaskQueueInterface_QueueNodeAttach(void* registry, BoundObject* bound, void* owner, bool flagA, bool flagB);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, BoundObject* key, uint32_t seed);
void** BSFixedString_ctor_char(void** name, const char* text);
void BSFixedString_dtor(void** name);
void NiObjectNET_SetName_2(BoundObject* bound, void** name);
BoundObject* NiNode_ctor(void* memory, void* parent);

static inline void AddEntry(BoundEntryArray* list, BoundObject* bound, BGSKeyword* object)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&list->allocator);
    uint32_t index = list->base.AddUninitialized(functor, list->allocator.capacity, sizeof(BoundEntry));
    BoundEntry* entry = &static_cast<BoundEntry*>(list->allocator.data)[index];
    if (entry)
    {
        entry->bound = bound;
        entry->object = object;
    }
}

// Binds a script object to the object named after the part of its name past the last '_': looks the name up through
// the manager's handle (creating and registering a new object when none exists), records the pair in the manager's
// list and hash map once, and remembers the first source used.
uint32_t RobotModMenu_lambda_fcd8abc5_operator_call(BindContext* context, BGSKeyword* object)
{
    const char* name = object->GetFormEditorID();
    const char* suffix = name;
    const char* cursor = name;
    for (int c = *cursor++; c; c = *cursor++)
    {
        if (c == '_')
            suffix = cursor;
    }

    NiAVObject* handle = context->__this->GetHandle();
    if (!handle)
        return BSContainer::Continue;
    _InterlockedIncrement(&handle->m_uiRefCount);

    if (suffix && *suffix)
    {
        char nodeName[0x104] = "\0";
        strcpy_s(nodeName, 0x104, "P-");
        strcat_s(nodeName, 0x104, suffix);

        uint8_t variant = 0;
        BuildABot_ModTreeNode* source = *context->pmodNode;
        if (source && source->ucIndex)
        {
            char indexSuffix[0x104];
            variant = source->ucIndex;
            BSsprintf_char_uint64(indexSuffix, 0x104, "|%u", source->ucIndex);
            strcat_s(nodeName, 0x104, indexSuffix);
        }

        if (RobotModMenu_ShouldShowModSlot_uchar(context->__this, object, variant))
        {
            void* fixedName;
            BoundObject* bound = handle->FindBound(BSFixedString_ctor_char(&fixedName, nodeName));
            BoundObject* pobj = bound;
            BSFixedString_dtor(&fixedName);

            BoundEntryArray* list = &context->__this->SlotObjects;
            uint32_t found = 0xFFFFFFFF;
            for (uint32_t i = 0; i < list->base.size; ++i)
            {
                if (found != 0xFFFFFFFF)
                    break;
                BoundEntry* entries = static_cast<BoundEntry*>(list->allocator.data);
                if (entries[i].bound == bound && entries[i].object == object)
                    found = i;
            }

            if (found == 0xFFFFFFFF)
            {
                if (bound)
                {
                    AddEntry(&context->__this->SlotObjects, bound, object);
                    BoundMap* map = &context->__this->boundMap;
                    BuildABot_ModTreeNode** sourceRef = context->pmodNode;
                    uint32_t hashValue;
                    BSCRC32_GenerateCRC_uint64(&hashValue, bound, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(map, map->pTable, hash, &pobj, sourceRef, &slot))
                        BSTScatterTableBase_Rehash_BuildABot(map);
                    if (!BuildABot_pCurrentModNode)
                        BuildABot_pCurrentModNode = *context->pmodNode;
                }
                else
                {
                    void* memory = NiAVObject_operator_new(0x140);
                    BoundObject* created = memory ? NiNode_ctor(memory, 0) : 0;
                    void* registry = TaskQueueInterface_pInstance;
                    TaskQueueInterface_QueueNodeAttach(registry, created, handle->GetOwner(), true, false);
                    void* createdName;
                    NiObjectNET_SetName_2(created, BSFixedString_ctor_char(&createdName, nodeName));
                    BSFixedString_dtor(&createdName);
                    AddEntry(&context->__this->SlotObjects, created, object);
                    BoundMap* map = &context->__this->boundMap;
                    BuildABot_ModTreeNode** sourceRef = context->pmodNode;
                    BoundObject* key = created;
                    uint32_t hashValue;
                    BSCRC32_GenerateCRC_uint64(&hashValue, key, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(map, map->pTable, hash, &key, sourceRef, &slot))
                        BSTScatterTableBase_Rehash_BuildABot(map);
                    if (!BuildABot_pCurrentModNode)
                        BuildABot_pCurrentModNode = *context->pmodNode;
                }
            }
        }
    }

    if (!_InterlockedDecrement(&handle->m_uiRefCount))
        handle->DeleteThis();
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_fcd8abc5_operator_call

// @f4 0x140baf510  game/interface/menus/RobotModMenu.cpp:822
namespace ns_RobotModMenu_lambda_6230ca1a_operator_call {
namespace BuildABot { class ModTreeNode; }

struct FilterClosure;
struct ModArena;


template <class T, class A, unsigned N>
struct BSTObjectArena : BSTObjectArenaScrapAllocBase {
    T* pHead;
    T** ppTail;
    T* pCurr;
    T* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
    BSTObjectArena() : pHead(nullptr), ppTail(&pHead), pCurr(nullptr),
                       pAvail(nullptr), pCurrAddPos(nullptr), pCurrHeadPos(nullptr), Size(0) {}
    ~BSTObjectArena();
};

typedef BSTObjectArena<BuildABot::ModTreeNode*, BSTObjectArenaScrapAlloc, 32> ModArenaT;

struct Outer {
    BuildABot::ModTreeNode** pmodNode;
    FilterClosure* addSlot;
};

struct ForEachModSlotLambda {
    void** pkeyword;
    ModArenaT* modNodeA;
};

extern BuildABot::ModTreeNode* BuildABot_pModRootNode;
extern "C" void BuildABot_ForEachModSlot_lambda_dc889d73(void* aOwner, ForEachModSlotLambda* aCallback);
extern "C" void RobotModMenu_lambda_fcd8abc5_operator_call(FilterClosure* aFilter, void* apForm);

int RobotModMenu_lambda_6230ca1a_operator_call(Outer* aThis, void* apForm)
{
    void* pkeyword = apForm;
    *aThis->pmodNode = nullptr;

    ModArenaT arena;
    ForEachModSlotLambda forEachModSlot;
    forEachModSlot.pkeyword = &pkeyword;
    forEachModSlot.modNodeA = &arena;
    BuildABot_ForEachModSlot_lambda_dc889d73(BuildABot_pModRootNode, &forEachModSlot);

    BuildABot::ModTreeNode** modNodeA = aThis->pmodNode;
    FilterClosure* filter = aThis->addSlot;
    BuildABot::ModTreeNode** it = arena.pCurrHeadPos;
    char* block = reinterpret_cast<char*>(arena.pHead);
    char* blockEnd = block + 0x100;
    uint32_t remaining = arena.Size;
    while (remaining) {
        BuildABot::ModTreeNode* node = *it;
        --remaining;
        *modNodeA = node;
        RobotModMenu_lambda_fcd8abc5_operator_call(filter, pkeyword);
        ++it;
        if (reinterpret_cast<char*>(it) >= blockEnd) {
            block = *reinterpret_cast<char**>(block + 0x100);
            if (block) {
                it = reinterpret_cast<BuildABot::ModTreeNode**>(block);
                blockEnd = block + 0x100;
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_6230ca1a_operator_call

// @f4 0x140baf640  game/interface/menus/RobotModMenu.cpp:829
namespace ns_RobotModMenu_lambda_dc889d73_operator_call {
struct Item
{
    char pad00[0xc0];
    uint16_t id;                    // 0xc0
};

struct BuildABot_ModTreeNode
{
    char pad00[0x20];
    Item** AvailableModA_pBuffer;          // 0x20
    uint32_t AvailableModA_iAllocSize;              // 0x28
    uint32_t pad2c;
    uint32_t AvailableModA_iSize;                  // 0x30

    Item** begin() { return AvailableModA_iSize == 0 ? 0 : AvailableModA_pBuffer; }
    Item** end() { return AvailableModA_iSize == 0 ? 0 : AvailableModA_pBuffer + AvailableModA_iSize; }
};

struct Segmented;

struct Ctx
{
    void** pkeyword;                     // 0x00
    Segmented* modNodeA;     // 0x08
};

void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint32_t id);
int Find_BuildABot(Segmented* array, BuildABot_ModTreeNode** obj, Ctx** ctx);
BuildABot_ModTreeNode** BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(Segmented* array);

int RobotModMenu_lambda_dc889d73_operator_call(Ctx* ctx, BuildABot_ModTreeNode* apModTreeNode)
{
    Ctx* scratch;
    void** key = ctx->pkeyword;
    Segmented* array = ctx->modNodeA;
    BuildABot_ModTreeNode* target = apModTreeNode;
    Item** it = target->begin();
    Item** last = target->end();
    for (; it != last; ++it)
    {
        Item* item = *it;
        if (item && BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, item->id) == *key && Find_BuildABot(array, &apModTreeNode, &scratch) == -1)
        {
            BuildABot_ModTreeNode** slot = BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(array);
            if (slot)
                *slot = target;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_dc889d73_operator_call

// @f4 0x140baf710  game/interface/menus/RobotModMenu.cpp:848
namespace ns_RobotModMenu_lambda_8ec9fe3a_operator_call {
class ModTreeNode;
class lambda_fcd8abc5;
struct lambda_8ec9fe3a { ModTreeNode** pmodNode; lambda_fcd8abc5* addSlot; BGSKeyword** pkeyword; };   // the members used here

void RobotModMenu_lambda_fcd8abc5_operator_call(lambda_fcd8abc5*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_8ec9fe3a_operator_call(lambda_8ec9fe3a* self, char* apModNode)
{
    char* value1 = reinterpret_cast<char*>(self->pmodNode);
    *reinterpret_cast<char**>(value1) = apModNode;
    char* value2 = reinterpret_cast<char*>(self->pkeyword);
    lambda_fcd8abc5* value3 = self->addSlot;
    char* value4 = *reinterpret_cast<char**>(value2);
    RobotModMenu_lambda_fcd8abc5_operator_call(value3, value4);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_8ec9fe3a_operator_call

// @f4 0x140baf760  game/interface/menus/RobotModMenu.cpp:831
namespace ns_RobotModMenu_lambda_e93a25ee_operator_call {
extern "C" void* BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint32_t b);
extern "C" int Find_BuildABot(void* a, void* b, void** out);
extern "C" void* BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(void* a);

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" int RobotModMenu_lambda_e93a25ee_operator_call(Cls* self, Cls* other)
{
    if (other != nullptr) {
        uint16_t v = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(other) + 0xc0);
        void* rax = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, v);
        void** rdx = *reinterpret_cast<void***>(self);
        if (rax == *rdx) {
            void* rdi = self->unk10;
            void* rbx = self->unk08;
            void* out;
            if (Find_BuildABot(rbx, rdi, &out) == -1) {
                void* rax2 = BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(rbx);
                if (rax2 != nullptr) {
                    *reinterpret_cast<void**>(rax2) = *reinterpret_cast<void**>(rdi);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_e93a25ee_operator_call

// @f4 0x140bb0180  game/interface/menus/RobotModMenu.cpp:1039
namespace ns_RobotModMenu_lambda_4b98dd3b_operator_call {
namespace Scaleform {
namespace GFx {

class Value {
public:
    struct ObjectInterface {
        bool SetMember(void* obj, const char* name, const Value& value, bool flag);
        bool PushBack(void* obj, const Value& value);
        void ObjectRelease(Value* value, void* p);
    };

    ObjectInterface* pObjectInterface;  // +0x00
    unsigned int Type;           // +0x08
    void* mValue;                // +0x10
    void* DataAux;                   // +0x18

    Value() : pObjectInterface(0), Type(0) {}
    Value(const char* text) : pObjectInterface(0), Type(6), mValue((void*)text) {}
};

} // namespace GFx
} // namespace Scaleform

class BGSKeyword {
    unsigned char pad[0x1a];
public:
    unsigned char cFormType;  // +0x1a
    const char* GetDisplayName() const;
};

struct GFxState {
    unsigned char pad[0x40];
    void* pfn;
};

extern "C" void Scaleform_GFx_Movie_CreateObject(void* self, void* value, void* a3, void* a4, int a5);

// The menu's keyword callback: captures the array to fill and the movie state.
struct RobotModFunctor {
    Scaleform::GFx::Value* pArray;   // +0x00
    void* pState;                    // +0x08

    int operator()(BGSKeyword* apObj);
};

// src: PC_PDB_2019 0x140bb0180
int RobotModFunctor::operator()(BGSKeyword* apObj)
{
    if (apObj->cFormType == 4 && (pArray->Type & 0x8f) == 9)
    {
    Scaleform::GFx::Value tmpObj;
    Scaleform_GFx_Movie_CreateObject(((GFxState*)pState)->pfn, &tmpObj, 0, 0, 0);

    Scaleform::GFx::Value arg(apObj->GetDisplayName());
    tmpObj.pObjectInterface->SetMember(tmpObj.mValue, "text", arg, (tmpObj.Type & 0x8f) == 0xa);
    if (((uint8_t)(arg.Type >> 6) & 1) != 0)
        (arg.pObjectInterface)->ObjectRelease(&arg, arg.mValue);

    pArray->pObjectInterface->PushBack(pArray->mValue, tmpObj);
    if (((uint8_t)(tmpObj.Type >> 6) & 1) != 0)
        (tmpObj.pObjectInterface)->ObjectRelease(&tmpObj, tmpObj.mValue);

    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_4b98dd3b_operator_call

// @f4 0x140bb02a0  game/interface/menus/RobotModMenu.cpp:1142
namespace ns_RobotModMenu_lambda_fec4ffef_operator_call {
uint8_t FavoritesManager_IsComponentFavorite(char*, TESBoundObject*);
void FavoritesManager_ToggleComponentFavorite(char*, TESBoundObject*);
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_fec4ffef_operator_call(char* self, layout::BSTTuple_TESBoundObject* RequiredItem)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
    TESBoundObject* value2 = RequiredItem->First;
    uint8_t result3 = FavoritesManager_IsComponentFavorite(value1, value2);
    if (result3 == 0) {
        TESBoundObject* value4 = RequiredItem->First;
        char* value5 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
        FavoritesManager_ToggleComponentFavorite(value5, value4);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_fec4ffef_operator_call

// @f4 0x140bb02e0  game/interface/menus/RobotModMenu.cpp:1142
namespace ns_RobotModMenu_lambda_fec4ffef_helper_func_cdecl {
uint8_t FavoritesManager_IsComponentFavorite(char*, TESBoundObject*);
void FavoritesManager_ToggleComponentFavorite(char*, TESBoundObject*);
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_fec4ffef_helper_func_cdecl(layout::BSTTuple_TESBoundObject* RequiredItem)
{
    TESBoundObject* value1 = RequiredItem->First;
    char* value2 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
    uint8_t result3 = FavoritesManager_IsComponentFavorite(value2, value1);
    if (result3 == 0) {
        char* value4 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
        FavoritesManager_ToggleComponentFavorite(value4, value1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_fec4ffef_helper_func_cdecl

// @f4 0x140bb0340  game/interface/menus/RobotModMenu.cpp:1207
namespace ns_RobotModMenu_lambda_573cf02c_operator_call {
char* BGSConstructibleObject_FindRecipe(char*);
void BSTArray_Add_ExamineMenu(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_573cf02c_operator_call(char* self, char* arMod, uint8_t ucIdx)
{
    char* pobj = BGSConstructibleObject_FindRecipe(arMod);
    char* value2 = *reinterpret_cast<char**>(self);
    BSTArray_Add_ExamineMenu(value2, pobj, arMod, ucIdx);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_573cf02c_operator_call

// @f4 0x140bb03a0  game/interface/menus/RobotModMenu.cpp:1227
namespace ns_RobotModMenu_lambda_797c9c56_operator_call {
struct lambda_797c9c56 { RobotModMenu* __this; };   // the members used here

void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(char*, TESBoundObject*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_797c9c56_operator_call(lambda_797c9c56* self, layout::BSTTuple_TESBoundObject* pObject)
{
    uint32_t value1 = pObject->Second;
    RobotModMenu* value2 = self->__this;
    TESBoundObject* value3 = pObject->First;
    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(reinterpret_cast<char*>(value2), value3, value1);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_797c9c56_operator_call

// @f4 0x140bb03e0  game/interface/menus/RobotModMenu.cpp:1234
namespace ns_RobotModMenu_lambda_20e1d13f_operator_call {
struct Target;
void WorkbenchMenuBase_QueueCraftingComponent(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RobotModMenu_lambda_20e1d13f_operator_call(Target** slot)
{
    WorkbenchMenuBase_QueueCraftingComponent(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_20e1d13f_operator_call

// @f4 0x140bb0420  game/interface/menus/RobotModMenu.cpp:1277
namespace ns_RobotModMenu_lambda_ffce3b7b_operator_call {
struct RobotModMenu {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual bool ShouldShowModSlot(__int64);
};

__int64 BGSKeyword_GetDisplayName(__int64);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(__int64, __int64, __int64);
void Scaleform_GFx_Value_ObjectInterface_PushBack(__int64, __int64, __int64);
void Scaleform_GFx_Value_ObjectInterface_SetMember(__int64, __int64, __int64, __int64, unsigned char);
void Scaleform_GFx_Movie_CreateObject(__int64, __int64, int, int, int);

int RobotModMenu_lambda_ffce3b7b_operator_call(__int64 self, __int64 apForm)
{
    struct { __int64 q[3]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    unsigned int v1012;
    unsigned int v1013;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    __int64 v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1033;
    unsigned char v1034;
    unsigned int v1048;
    unsigned int v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1066;
    __int64 displayName;
    __int64 v1080;
    unsigned int v1081;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned char v1087;
    unsigned int v1101;
    unsigned int v1102;
    __int64 v1103;
    __int64 v1104;
    __int64 v1105;
    __int64 v1119;
    __int64 v1120;
    __int64 v1121;
    unsigned char v1126;
    unsigned char v1135;
    __int64 v1136;
    __int64 v1137;
    unsigned int v1138;
    unsigned int v1139;
    __int64 v1140;
    unsigned int v1141;
    __int64 v1142;
    __int64 v1143;
    unsigned int v1144;
    unsigned char v1145;
    unsigned int v1159;
    unsigned int v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1163;
    __int64 v1177;
    __int64 v1178;
    __int64 v1179;
    __int64 v1180;
    unsigned int v1197;
    unsigned char t12;
    unsigned char t24;
    unsigned char t38;
    v1006 = (__int64)((__int64)(self));
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1008 = (__int64)((__int64)(apForm));
    v1009 = (__int64)(*(__int64*)((char*)(v1007) + 64));
    v1010 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1011 = (unsigned int)((unsigned int)0);
    v1012 = (unsigned int)((unsigned int)0);
    v1013 = (unsigned int)((unsigned int)0);
    Scaleform_GFx_Movie_CreateObject((__int64)(v1009), (__int64)(v1010), (int)((int)(v1013)), (int)((int)(v1012)), (int)((int)(v1011)));
    v1027 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)2);
    *(unsigned char*)((char*)((__int64)&lframe) + 16) = (unsigned char)((unsigned char)1);
    v1028 = (unsigned int)(*(int*)((char*)(v1027) + 8));
    v1029 = (__int64)(*(__int64*)((char*)(v1027) + 16));
    v1030 = (__int64)(*(__int64*)((char*)(v1027)));
    v1031 = (unsigned int)(v1028 & (unsigned int)143);
    v1032 = (__int64)((__int64)&lframe);
    v1033 = (__int64)(const char*)"enabled";
    v1034 = (unsigned char)(v1031 == (unsigned int)10);
    Scaleform_GFx_Value_ObjectInterface_SetMember((__int64)(v1030), (__int64)(v1029), (__int64)(v1033), (__int64)(v1032), (unsigned char)(v1034));
    v1048 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1049 = (unsigned int)(v1048 >> (unsigned char)6);
    t12 = (unsigned char)((unsigned char)(v1049) & (unsigned char)1);
    if (t12 != (unsigned char)0) {
        v1050 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1051 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1052 = (__int64)((__int64)&lframe);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((__int64)(v1051), (__int64)(v1052), (__int64)(v1050));
    }
    v1066 = (__int64)(v1008);
    displayName = (__int64)BGSKeyword_GetDisplayName((__int64)(v1066));
    v1080 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(displayName);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)6);
    v1081 = (unsigned int)(*(int*)((char*)(v1080) + 8));
    v1082 = (__int64)(*(__int64*)((char*)(v1080) + 16));
    v1083 = (__int64)(*(__int64*)((char*)(v1080)));
    v1084 = (unsigned int)(v1081 & (unsigned int)143);
    v1085 = (__int64)((__int64)&lframe);
    v1086 = (__int64)(const char*)"text";
    v1087 = (unsigned char)(v1084 == (unsigned int)10);
    Scaleform_GFx_Value_ObjectInterface_SetMember((__int64)(v1083), (__int64)(v1082), (__int64)(v1086), (__int64)(v1085), (unsigned char)(v1087));
    v1101 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1102 = (unsigned int)(v1101 >> (unsigned char)6);
    t24 = (unsigned char)((unsigned char)(v1102) & (unsigned char)1);
    if (t24 != (unsigned char)0) {
        v1103 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1104 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1105 = (__int64)((__int64)&lframe);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((__int64)(v1104), (__int64)(v1105), (__int64)(v1103));
    }
    v1119 = (__int64)(*(__int64*)((char*)(v1006)));
    v1120 = (__int64)(v1008);
    v1121 = (__int64)(*(__int64*)((char*)(v1119)));
    v1126 = (unsigned char)((RobotModMenu*)(v1119))->ShouldShowModSlot((__int64)(v1120));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(int*)((char*)((__int64)&lframe) + 8) = (int)((int)3);
    v1135 = (unsigned char)(-v1126);
    v1136 = (__int64)((__int64)&lframe);
    v1137 = (__int64)(const char*)"filterFlag";
    v1138 = (unsigned int)((v1126 != (unsigned char)0) ? (unsigned int)(-1) : (unsigned int)0);
    v1139 = (unsigned int)(v1138 + (unsigned int)2);
    *(int*)((char*)((__int64)&lframe) + 16) = (int)(v1139);
    v1140 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1141 = (unsigned int)(*(int*)((char*)(v1140) + 8));
    v1142 = (__int64)(*(__int64*)((char*)(v1140) + 16));
    v1143 = (__int64)(*(__int64*)((char*)(v1140)));
    v1144 = (unsigned int)(v1141 & (unsigned int)143);
    v1145 = (unsigned char)(v1144 == (unsigned int)10);
    Scaleform_GFx_Value_ObjectInterface_SetMember((__int64)(v1143), (__int64)(v1142), (__int64)(v1137), (__int64)(v1136), (unsigned char)(v1145));
    v1159 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 8));
    v1160 = (unsigned int)(v1159 >> (unsigned char)6);
    t38 = (unsigned char)((unsigned char)(v1160) & (unsigned char)1);
    if (t38 != (unsigned char)0) {
        v1161 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 16));
        v1162 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
        v1163 = (__int64)((__int64)&lframe);
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease((__int64)(v1162), (__int64)(v1163), (__int64)(v1161));
    }
    v1177 = (__int64)(*(__int64*)((char*)(v1006) + 16));
    v1178 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    v1179 = (__int64)(*(__int64*)((char*)(v1177) + 16));
    v1180 = (__int64)(*(__int64*)((char*)(v1177)));
    Scaleform_GFx_Value_ObjectInterface_PushBack((__int64)(v1180), (__int64)(v1179), (__int64)(v1178));
    v1197 = (unsigned int)((int)1);
    return (int)((int)(v1197));
}
}   // namespace ns_RobotModMenu_lambda_ffce3b7b_operator_call

// @f4 0x140bb0a60  game/interface/menus/RobotModMenu.cpp:1420
namespace ns_RobotModMenu_lambda_8f600430_operator_call {

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT : int { ENTRY_POINT_DUMMY = 0x5d };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

class ActorValueInfo;
class ActorValue {
public:
    char pad0[0xa8];
    ActorValueInfo* damageType;
};


namespace InventoryUserUIUtils {
    unsigned int GetDamageTypePosition(BGSDamageType const*);
}

struct TBO_InstanceData {
    virtual void Release(int flags) = 0;
    long uiRefCount;
};

struct Entry {
    unsigned int id;
    float value;
};

struct Group {
    char pad0[8];
    Entry* entries;
    char pad1[8];
    unsigned int count;
};

struct Source {
    void* unk00;
    float* unk08;
    float* unk10;
    Group* groups;
    unsigned int* countPtr;
};

struct Target {
    char pad0[0x20];
    void* damageType;
};

struct State {
    char pad0[8];
    TBO_InstanceData* spInstanceData;
};

extern "C" {
    class PlayerCharacter;
    extern PlayerCharacter* pPlayer;
}

// src: PC_PDB_2019 0x140bb0a60
int RobotModMenu_lambda_8f600430_operator_call(Source* source, Target* apForm, int amount)
{
    State damageTypeInstance;
    ((BGSObjectInstance*)&damageTypeInstance)->BGSObjectInstance::BGSObjectInstance((TESForm*)apForm, 0);

    float factor = 1.0f;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_DUMMY,
                                    (Actor*)pPlayer, source->unk00,
                                    &damageTypeInstance, 0ULL, &factor);

    float ftypedDamage = (float)amount * (*source->unk08) * factor;
    void* compared = apForm->damageType;
    void* singletonField = ((ActorValue*)&BSTSingletonImplicit<ActorValue>::QInstance())->damageType;
    if (compared == singletonField)
        ftypedDamage += *source->unk10;

    unsigned int damagePos = InventoryUserUIUtils::GetDamageTypePosition((BGSDamageType const*)apForm);
    Group* groups = source->groups;
    unsigned int groupIndex = *source->countPtr;
    const unsigned int& entryCount = groups[groupIndex].count;
    unsigned int found = 0xffffffff;
    if (entryCount)
    {
        for (unsigned int i = 0; i < entryCount; ++i)
        {
            if (found != 0xffffffff)
                break;
            if (damagePos == groups[groupIndex].entries[i].id)
                found = i;
        }
        if (found != 0xffffffff)
            groups[groupIndex].entries[found].value += ftypedDamage;
    }

    if (damageTypeInstance.spInstanceData)
    {
        TBO_InstanceData* ref = damageTypeInstance.spInstanceData;
        if (_InterlockedDecrement(&ref->uiRefCount) == 0)
            ref->Release(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_8f600430_operator_call

// @f4 0x140bb0cd0  game/interface/menus/RobotModMenu.cpp:1444
namespace ns_RobotModMenu_lambda_d99ea263_operator_call {
struct ItemOwner;

struct EffectSetting {
    void* unk00;
    void* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* strFullName;
    void* unk30;
    void* pMenuDispObject;
    void* unk40;
    void* unk48;
    void* pKeywordsA;
    void* unk58;
    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    uint32_t data_iFlags;

    bool IsSkipped() const { return (data_iFlags >> 15) & 1; }

    ItemOwner* EffectSetting_GetResistanceVariable();
};

struct EffectItem {
    float data_fMagnitude;
    uint32_t data_iArea;
    void* unk08;
    EffectSetting* pEffectSetting;

    float EffectItem_GetMagnitude();
};

void BGSEntryPoint_HandleEntryPoint(int entryPoint, void* perkOwner, ...);
uint32_t InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(ItemOwner* owner);

class PlayerCharacter;
extern PlayerCharacter* pPlayer;

struct ValuePair {
    uint32_t key;
    float value;
};

struct ValuePairArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ValueGroup {
    void* unk00;
    ValuePairArray pairs;
};

struct SumValuesFunctor {
    void* unk00;
    void* unk08;
    ValueGroup* groups;
    uint32_t* groupIndex;

    int RobotModMenu_lambda_d99ea263_operator_call(EffectItem& entry);
};

int SumValuesFunctor::RobotModMenu_lambda_d99ea263_operator_call(EffectItem& entry)
{
    EffectSetting* form = entry.pEffectSetting;
    if (form && !form->IsSkipped()) {
        ItemOwner* pinfo = form->EffectSetting_GetResistanceVariable();
        float mag = entry.EffectItem_GetMagnitude();
        BGSEntryPoint_HandleEntryPoint(0x1d, pPlayer, unk00, unk08, &mag);
        if (pinfo && mag > 0.0f) {
            uint32_t key = InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(pinfo);
            ValuePairArray& pairs = groups[*groupIndex].pairs;
            uint32_t index = 0xFFFFFFFF;
            for (uint32_t i = 0; i < pairs.size && index == 0xFFFFFFFF; ++i) {
                if (key == static_cast<ValuePair*>(pairs.data)[i].key)
                    index = i;
            }
            if (index != 0xFFFFFFFF)
                static_cast<ValuePair*>(pairs.data)[index].value += mag;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_d99ea263_operator_call

// @f4 0x140bb0df0  game/interface/menus/RobotModMenu.cpp:1620
namespace ns_RobotModMenu_lambda_d1db0db0_operator_call {
extern "C" void* BGSConstructibleObject_FindRecipe(void* self);
extern "C" void BSTArray_Add_ExamineMenu(void* self, void* a, void* b, uint8_t c);

extern "C" int RobotModMenu_lambda_d1db0db0_operator_call(void** self, void* arMod, uint8_t ucIdx)
{
    void* pobj = BGSConstructibleObject_FindRecipe(arMod);
    BSTArray_Add_ExamineMenu(*self, pobj, arMod, ucIdx);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_d1db0db0_operator_call

// @f4 0x140bb0e50  game/interface/menus/RobotModMenu.cpp:1638
namespace ns_RobotModMenu_lambda_e45f1b26_operator_call {
// src: PC_PDB_2019 0x140bb0e50

class TESForm;

namespace BSContainer {
    enum ForEachResult {
        Continue = 1,
        Stop = 0
    };
}

typedef struct {
    TESForm* first;
    uint32_t second;
} Tuple_Form_Uint;

typedef struct : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline uint32_t Add(TESForm* aP0, uint32_t aP1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(Tuple_Form_Uint));
        if (index != -1) {
            Tuple_Form_Uint* item = (Tuple_Form_Uint*)data + index;
            if (item) {
                item->first = aP0;
                item->second = aP1;
            }
        }
        return index;
    }
} Array_Form_Uint;

typedef struct {
    Array_Form_Uint& array;

    BSContainer::ForEachResult operator()(TESForm* apForm, uint32_t auiCount) const;
} Lambda;

BSContainer::ForEachResult Lambda::operator()(TESForm* apForm, uint32_t auiCount) const
{
    array.Add(apForm, auiCount);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_e45f1b26_operator_call

// @f4 0x140bb1030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RobotModMenu_lambda_7d21b1b7_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool RobotModMenu_lambda_7d21b1b7_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_RobotModMenu_lambda_7d21b1b7_operator_call

// @f4 0x140bb10b0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_3c462fb5_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* appObject)
{
	if (appObject->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, appObject->pEntry, *apValue);
	return false;
}

// @f4 0x140bb1130  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RobotModMenu_lambda_d9ecb120_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_d9ecb120_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_d9ecb120_operator_call

// @f4 0x140bb11b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RobotModMenu_lambda_bc704773_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_bc704773_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSShaderData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_bc704773_operator_call

// @f4 0x140bb1230  bsmain/BSQueuedResourceCollection.h:216
namespace ns_RobotModMenu_lambda_719a34a9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_719a34a9_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_719a34a9_operator_call

// @f4 0x140bb12c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_0ad667b0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RobotModMenu_lambda_0ad667b0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_RobotModMenu_lambda_0ad667b0_operator_call

// @f4 0x140bb1310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_0ad667b0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RobotModMenu_lambda_0ad667b0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_RobotModMenu_lambda_0ad667b0_helper_func_cdecl

// @f4 0x140bb1370  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_739b0492_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool RobotModMenu_lambda_739b0492_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_RobotModMenu_lambda_739b0492_operator_call

// @f4 0x140bb13c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_739b0492_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RobotModMenu_lambda_739b0492_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_RobotModMenu_lambda_739b0492_helper_func_cdecl

// @f4 0x140bb1420  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_6352efa1_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool RobotModMenu_lambda_6352efa1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_6352efa1_operator_call

// @f4 0x140bb1440  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool RobotModMenu_lambda_6352efa1_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, sink);
    return true;
}

// @f4 0x140bb1470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_d9761a68_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool RobotModMenu_lambda_d9761a68_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_d9761a68_operator_call

// @f4 0x140bb1490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_d9761a68_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool RobotModMenu_lambda_d9761a68_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_d9761a68_helper_func_cdecl

// @f4 0x140bb14e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_b34ab00b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool RobotModMenu_lambda_b34ab00b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_b34ab00b_operator_call

// @f4 0x140bb1500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_RobotModMenu_lambda_b34ab00b_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool RobotModMenu_lambda_b34ab00b_helper_func_cdecl(EventSink* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_b34ab00b_helper_func_cdecl

// @f4 0x140bb1570  game/ai/AIProcess.h:1441
namespace ns_RobotModMenu_lambda_cbb9c49b_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int RobotModMenu_lambda_cbb9c49b_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_cbb9c49b_operator_call

// @f4 0x140bb15b0  game/ai/AIProcess.h:1453
namespace ns_RobotModMenu_lambda_7cbc54c5_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int RobotModMenu_lambda_7cbc54c5_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_7cbc54c5_operator_call

// @f4 0x140bb15f0  game/interface/BuildABot.h:154
namespace ns_RobotModMenu_lambda_95a4d168_operator_call {
extern "C" uint32_t BuildABot_ForEachModSlot_lambda_7eea1bc8(void* self, void* param);

struct RobotModMenu_lambda_95a4d168_operator_call_Struct {
    uint32_t* retVal;
    void* arFunc;
};

extern "C" uint32_t RobotModMenu_lambda_95a4d168_operator_call(RobotModMenu_lambda_95a4d168_operator_call_Struct* self, void* apChildMod)
{
    if (apChildMod != nullptr) {
        uint32_t result = BuildABot_ForEachModSlot_lambda_7eea1bc8(apChildMod, self->arFunc);
        *self->retVal = result;
        return *self->retVal;
    }
    return *self->retVal;
}
}   // namespace ns_RobotModMenu_lambda_95a4d168_operator_call

// @f4 0x140bb1640  game/interface/BuildABot.h:169
namespace ns_RobotModMenu_lambda_9291efe4_operator_call {
// RobotModMenu_lambda_7a8aad27_operator_call is the shared helper this method delegates to.
void RobotModMenu_lambda_7a8aad27_operator_call(void* a1, void* a2);

// Stand-in for the object that owns this method; the first member is the
// delegate target passed to RobotModMenu_lambda_7a8aad27_operator_call.
class StandIn {
public:
    int RobotModMenu_lambda_9291efe4_operator_call(void* a2);

    void* arFunc;
};

int StandIn::RobotModMenu_lambda_9291efe4_operator_call(void* apAvailableMod) {
    if (apAvailableMod) {
        RobotModMenu_lambda_7a8aad27_operator_call(arFunc, apAvailableMod);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_9291efe4_operator_call

// @f4 0x140bb16f0  game/interface/BuildABot.h:169
extern "C" {
    void RobotModMenu_lambda_6541e57d_operator_call(void* param_rcx);
}

int32_t RobotModMenu_lambda_39a87ef5_operator_call(void* self, void* apAvailableMod)
{
    if (apAvailableMod != nullptr)
    {
        void* val = *(void**)self;
        RobotModMenu_lambda_6541e57d_operator_call(val);
    }

    return 1;
}

// @f4 0x140bb17b0  game/interface/BuildABot.h:154
namespace ns_RobotModMenu_lambda_8eacac76_operator_call {
extern "C" uint32_t BuildABot_ForEachModSlot_lambda_dc889d73(void* self, void* param);

struct RobotModMenu_lambda_95a4d168_operator_call_Struct {
    uint32_t* retVal;
    void* arFunc;
};

extern "C" uint32_t RobotModMenu_lambda_8eacac76_operator_call(RobotModMenu_lambda_95a4d168_operator_call_Struct* self, void* apChildMod)
{
    if (apChildMod != nullptr) {
        uint32_t result = BuildABot_ForEachModSlot_lambda_dc889d73(apChildMod, self->arFunc);
        *self->retVal = result;
        return *self->retVal;
    }
    return *self->retVal;
}
}   // namespace ns_RobotModMenu_lambda_8eacac76_operator_call

// @f4 0x140bb1870  shared/extradata/BGSObjectInstanceExtra.h:177
namespace ns_RobotModMenu_lambda_8c5fcc8b_operator_call {
struct Obj {
    uint8_t* abIgnoreCollections;
    void** arFunctor;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct BGSMod_ObjectIndexData {
    uint8_t unk00[0x04];
    uint8_t ucIndex;
    uint8_t ucRank;
    uint8_t bDisabled;
};

extern void* BGSConstructibleObject_FindRecipe(Arg2* a2);
extern void BSTArray_Add_ExamineMenu(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int RobotModMenu_lambda_8c5fcc8b_operator_call(Obj* obj, Arg2* arMod, BGSMod_ObjectIndexData* arData) {
    if (arData->bDisabled == 0 && (*obj->abIgnoreCollections == 0 || !arMod->HasBit7())) {
        uint8_t b = arData->ucIndex;
        void** p08 = obj->arFunctor;
        void* r = BGSConstructibleObject_FindRecipe(arMod);
        BSTArray_Add_ExamineMenu(*p08, r, arMod, b);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_8c5fcc8b_operator_call

// @f4 0x140bb1960  shared/extradata/BGSObjectInstanceExtra.h:177
namespace ns_RobotModMenu_lambda_19891e11_operator_call {
struct Obj {
    uint8_t* abIgnoreCollections;
    void** arFunctor;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct BGSMod_ObjectIndexData {
    uint8_t unk00[0x04];
    uint8_t ucIndex;
    uint8_t ucRank;
    uint8_t bDisabled;
};

extern void* BGSConstructibleObject_FindRecipe(Arg2* a2);
extern void BSTArray_Add_ExamineMenu(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int RobotModMenu_lambda_19891e11_operator_call(Obj* obj, Arg2* arMod, BGSMod_ObjectIndexData* arData) {
    if (arData->bDisabled == 0 && (*obj->abIgnoreCollections == 0 || !arMod->HasBit7())) {
        uint8_t b = arData->ucIndex;
        void** p08 = obj->arFunctor;
        void* r = BGSConstructibleObject_FindRecipe(arMod);
        BSTArray_Add_ExamineMenu(*p08, r, arMod, b);
    }
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_19891e11_operator_call

// @f4 0x140bb1a50  game/ai/AIProcess.h:1441
namespace ns_RobotModMenu_lambda_9df4f32c_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int RobotModMenu_lambda_9df4f32c_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_9df4f32c_operator_call

// @f4 0x140bb1aa0  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_RobotModMenu_lambda_42dfe06b_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct BGSMod_Attachment_Mod
{
    char unknown000[0x10];
    uint32_t iFormFlags;

    bool IsFlag7() const { return (iFormFlags >> 7) & 1; }
};

BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct BGSMod_ObjectIndexData
{
    uint32_t uiObjectID;
    bool ucIndex;
    uint8_t ucRank;
    uint8_t bDisabled;
};

struct Target;

int32_t RobotModMenu_lambda_3e9a314c_operator_call(Target* target, BGSMod_Attachment_Mod* form, bool option, uint8_t);

struct VisitContext
{
    bool* abIgnoreCollections;
    Target* arFunctor;

    int32_t Visit(BGSMod_Attachment_Mod* form, const BGSMod_ObjectIndexData* entry)
    {
        int32_t result = 1;
        if (!entry->bDisabled && (!*abIgnoreCollections || !form->IsFlag7()))
            result = RobotModMenu_lambda_3e9a314c_operator_call(arFunctor, form, entry->ucIndex, entry->ucRank);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* arFunctor;

    int32_t RobotModMenu_lambda_42dfe06b_operator_call(const BGSMod_ObjectIndexData* entry);
};

int32_t EntryVisitor::RobotModMenu_lambda_42dfe06b_operator_call(const BGSMod_ObjectIndexData* arData)
{
    int32_t eres = BSContainer::Continue;
    BGSMod_Attachment_Mod* pmod = BGSObjectInstanceExtra_GetModFromID(arData->uiObjectID);
    if (pmod)
        eres = arFunctor->Visit(pmod, arData);
    return eres;
}
}   // namespace ns_RobotModMenu_lambda_42dfe06b_operator_call

// @f4 0x140bb1b30  shared/extradata/BGSObjectInstanceExtra.h:164
namespace ns_RobotModMenu_lambda_3a1663c6_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int RobotModMenu_lambda_8c5fcc8b_operator_call(void* object, void* found, uint32_t* source);

int RobotModMenu_lambda_3a1663c6_operator_call(void** object, uint32_t* arData)
{
    void* pmod = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (pmod != NULL)
        return RobotModMenu_lambda_8c5fcc8b_operator_call(*object, pmod, arData);
    return BSContainer::Continue;
}
}   // namespace ns_RobotModMenu_lambda_3a1663c6_operator_call

// @f4 0x140bb1b90  shared/extradata/BGSObjectInstanceExtra.h:164
void* BGSObjectInstanceExtra_GetModFromID(int id);
int RobotModMenu_lambda_19891e11_operator_call(void* a, void* b, int* c);

int RobotModMenu_lambda_c3fe7db8_operator_call(void** a, int* arData) {
    void* pmod = BGSObjectInstanceExtra_GetModFromID(*arData);
    if (pmod) {
        return RobotModMenu_lambda_19891e11_operator_call(*a, pmod, arData);
    }
    return 1;
}

// @f4 0x140bb1be0  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_RobotModMenu {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment_2(void* pDst, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct BSTArray_WorkbenchMenuBase_ModChoiceData {
    void* pBuffer;
    uint32_t iAllocSize;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_Add_RobotModMenu(BSTArray_WorkbenchMenuBase_ModChoiceData* pThis, void* aP0, void* aP1, uint8_t aP2, uint8_t aP3) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t iindex = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->iAllocSize, 0x38);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (iindex != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->pBuffer) + static_cast<size_t>(iindex) * 0x38;
        if (pElem != nullptr) {
            WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment_2(pElem, aP0, aP1, aP2, aP3);
        }
    }

    return iindex;
}
}   // namespace ns_BSTArray_Add_RobotModMenu

// @f4 0x140bb1c80  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_TESObjectWEAP {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_TESObjectWEAP(ArrayWrapper* array, void* aP0, uint32_t aP1)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (iindex != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[iindex];
        if (entry != 0) {
            entry->field_00 = aP0;
            entry->field_08 = aP1;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_TESObjectWEAP

// @f4 0x140bb1d40  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSTTuple_RobotModMenu {
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned int, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140bb1d40
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* ploc = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_RobotModMenu

// @f4 0x140bb1ec0  bscore/bstarrayalg.h:197
namespace ns_Find_ActorCPMEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorCPMEvent_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<ActorCPMEvent>*,BSTEventSink<ActorCPMEvent>*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorCPMEvent_ArrayEqualFunctor

// @f4 0x140bb1f10  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_ActorCPMEvent {
struct BSTArray_BSTEventSink_ActorCPMEvent__ptr {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_ActorCPMEvent(BSTArray_BSTEventSink_ActorCPMEvent__ptr* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ActorCPMEvent

// @f4 0x140bb1f60  bscore/bstarrayalg.h:226
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int iretIndex = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return iretIndex;
        ++current;
        ++iretIndex;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}

// @f4 0x140bb20d0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_e510a0a6 {
struct WorkbenchMenuBase_ModChoiceData
{
    void* value;
    uint8_t unknown008[0x28];
    uint8_t cRank;
};

struct BSTArray_WorkbenchMenuBase_ModChoiceData
{
    WorkbenchMenuBase_ModChoiceData* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

struct BSTTuple_BGSMod_Attachment_Mod_ptr_unsigned_char
{
    void* First;
    uint8_t Second;
};

int Find_lambda_e510a0a6(BSTArray_WorkbenchMenuBase_ModChoiceData* arArray, BSTTuple_BGSMod_Attachment_Mod_ptr_unsigned_char* arValue, uint32_t aiStartIndex)
{
    uint32_t isize = arArray->iSize;
    int result = -1;
    for (; aiStartIndex < isize; ++aiStartIndex)
    {
        if (result != -1)
            break;
        if (arArray->pBuffer[aiStartIndex].value == arValue->First &&
            arArray->pBuffer[aiStartIndex].cRank == arValue->Second)
            result = (int)aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_lambda_e510a0a6

// @f4 0x140bb2130  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_RobotModMenu {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<uint32_t, float>, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>, BSScrapArrayAllocator, BSTTuple<uint32_t, float>>(BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator>& array, BSTTuple<uint32_t, float>& key, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<uint32_t, float>& item = static_cast<BSTTuple<uint32_t, float>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_RobotModMenu

// @f4 0x140bb21b0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_bool {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};


// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140bb21b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


typedef BSTTuple<unsigned int, float> KeyAndValue;

template unsigned int FindFirstGreaterEqualSorted<KeyAndValue, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSScrapArrayAllocator, KeyAndValue>(
    const BSTArray<KeyAndValue, BSScrapArrayAllocator>&, const KeyAndValue&, const TupleUtils::FirstObjectSortingFunctor<unsigned int, float>&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_bool

// @f4 0x140bb2250  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_RobotModMenu {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator>
template <>
class BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<uint32_t, float>, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>, BSTArrayHeapAllocator, BSTTuple<uint32_t, float>>(BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator>& array, BSTTuple<uint32_t, float>& key, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<uint32_t, float>& item = static_cast<BSTTuple<uint32_t, float>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_RobotModMenu

// @f4 0x140bb22d0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_bool {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140bb22d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


typedef BSTTuple<unsigned int, float> KeyAndValue;

template unsigned int FindFirstGreaterEqualSorted<KeyAndValue, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSTArrayHeapAllocator, KeyAndValue>(
    const BSTArray<KeyAndValue, BSTArrayHeapAllocator>&, const KeyAndValue&, const TupleUtils::FirstObjectSortingFunctor<unsigned int, float>&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_bool

// @f4 0x140bb2370  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786 {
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

uint32_t RobotModMenu_lambda_1b9e4786_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = RobotModMenu_lambda_1b9e4786_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786

// @f4 0x140bb23e0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_1b9e4786 {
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

    void BGSInventoryList_ForEach_lambda_1b9e4786(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_1b9e4786(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_1b9e4786

// @f4 0x140bb2430  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_39a87ef5 {
class BGSInstanceNamingRules_MergeWithTarget;

extern "C" void RobotModMenu_lambda_6541e57d_operator_call(void* object, void* element);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_lambda_39a87ef5(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_lambda_39a87ef5(ObjectArray* functor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            RobotModMenu_lambda_6541e57d_operator_call(*(void**)functor, item);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_39a87ef5

// @f4 0x140bb2490  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_5eb30346 {
struct VisitedItemb2490;

// The visitor call for one element; it returns 1 to go on.
int RobotModMenu_lambda_5eb30346_operator_call(void* a_visitor, VisitedItemb2490** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator
{
	void*               pScrapHeap;       // 00
	VisitedItemb2490**  pBuffer;      // 08
	uint32_t            uiAllocSize;  // 10
	uint32_t            unk14;       // 14
	uint32_t            iSize;      // 18

	bool empty() const { return iSize == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItemb2490** begin() { return empty() ? 0 : pBuffer; }
	VisitedItemb2490** end() { return empty() ? 0 : pBuffer + iSize; }

	int BSTArray_ForEach_lambda_5eb30346(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator::BSTArray_ForEach_lambda_5eb30346(void* functor)
{
	int result = 1;
	for (VisitedItemb2490*& item : *this) {
		result = RobotModMenu_lambda_5eb30346_operator_call(functor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5eb30346

// @f4 0x140bb2500  bscore/BSTArray.h:700
namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_69949924 {
struct Item;
struct Context;

uint32_t RobotModMenu_lambda_69949924_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_69949924(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = RobotModMenu_lambda_69949924_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_69949924

// @f4 0x140bb2570  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_fec4ffef {
struct Entry16 {
    void* item;
    uint64_t extra;
};

struct EntryList {
    Entry16* data;
    uint64_t capacity;
    uint32_t size;
};

struct Registry;
extern Registry* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
bool FavoritesManager_IsComponentFavorite(Registry* registry, void* item);
void FavoritesManager_ToggleComponentFavorite(Registry* registry, void* item);

struct Range {
    Range(EntryList* list)
    {
        end = 0;
        begin = 0;
        if (list->size) {
            begin = list->data;
            end = begin + list->size;
        }
    }
    Entry16* end;
    Entry16* begin;
};

uint32_t BSTArray_ForEach_lambda_fec4ffef(EntryList* list)
{
    Range range(list);
    for (Entry16* it = range.begin; it != range.end; ++it) {
        void* item = it->item;
        if (!FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, item))
            FavoritesManager_ToggleComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, item);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_fec4ffef

// @f4 0x140bb25f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_797c9c56 {
struct lambda_797c9c56 { RobotModMenu* __this; };   // the members used here

struct BSTTuple_TESBoundObject_ptr_unsigned_int
{
    uint64_t First;
    uint32_t Second;
};

struct BSTArray
{
    uint8_t unknown000[0x8];
    BSTTuple_TESBoundObject_ptr_unsigned_int* pBuffer;
    uint8_t unknown010[0x8];
    uint32_t iSize;
};

void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(uint64_t owner, uint64_t value, uint32_t code);

uint32_t BSTArray_ForEach_lambda_797c9c56(const BSTArray* array, const lambda_797c9c56* functor)
{
    uint32_t count = array->iSize;
    BSTTuple_TESBoundObject_ptr_unsigned_int* last = 0;
    BSTTuple_TESBoundObject_ptr_unsigned_int* first = 0;
    if (count != 0)
    {
        first = array->pBuffer;
        last = first + count;
    }
    for (BSTTuple_TESBoundObject_ptr_unsigned_int* entry = first; entry != last; ++entry)
        WorkbenchMenuBase_RemoveItemFromWorkshopContainers(reinterpret_cast<uint64_t>(functor->__this), entry->First, entry->Second);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_797c9c56

// @f4 0x140bb2650  bscore/BSTArray.h:712
namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f {
struct Item;
struct Context;

uint32_t RobotModMenu_lambda_8dff298f_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = RobotModMenu_lambda_8dff298f_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f

// @f4 0x140bb26c0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_8eacac76 {
struct Node {
    uint8_t x;
};

int BuildABot_ForEachModSlot_lambda_dc889d73(Node* node, void* arg);

struct Ctx {
    int* retVal;
    void* arFunc;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class BSTArray_BuildABot_ModTreeNode_ptr {
public:
    int Process(Ctx* ctx);

    NodeArray nodes;
};

int BSTArray_BuildABot_ModTreeNode_ptr::Process(Ctx* functor)
{
    int result = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = BuildABot_ForEachModSlot_lambda_dc889d73(node, functor->arFunc);
            *functor->retVal = v;
        }
        result = *functor->retVal;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_8eacac76

// @f4 0x140bb2740  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_BuildABot {
struct BSTObjectArena
{
    uint64_t pScrapHeap;
    uint8_t* pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

struct Context
{
    void** pmodNode;
    void* addSlot;
    void** pkeyword;
};

void RobotModMenu_lambda_fcd8abc5_operator_call(void* a, void* b);

int BSTObjectArena_ForEach_BuildABot(BSTObjectArena* queue, Context* aFunctor)
{
    uint8_t* chunk = queue->pHead;
    void** pobj = queue->pCurrHeadPos;
    uint32_t uinumObj = queue->Size;
    uint8_t* chunkEnd = chunk + 0x100;

    while (uinumObj != 0)
    {
        --uinumObj;
        *aFunctor->pmodNode = *pobj;
        RobotModMenu_lambda_fcd8abc5_operator_call(aFunctor->addSlot, *aFunctor->pkeyword);
        ++pobj;
        if ((uint8_t*)pobj >= chunkEnd)
        {
            chunk = *(uint8_t**)(chunk + 0x100);
            if (chunk != 0)
            {
                pobj = (void**)chunk;
                chunkEnd = chunk + 0x100;
            }
        }
    }

    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_BuildABot

// @f4 0x140bb27e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77 {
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

uint32_t RobotModMenu_lambda_8feaaf77_operator_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(EntryArray* entries, void* functor)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = RobotModMenu_lambda_8feaaf77_operator_call(functor, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77

// @f4 0x140bb2850  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_8feaaf77 {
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

    void BGSInventoryList_ForEach_lambda_8feaaf77(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_8feaaf77(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_8feaaf77

// @f4 0x140bb28a0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_9291efe4 {
class BGSInstanceNamingRules_MergeWithTarget;

extern "C" void RobotModMenu_lambda_7a8aad27_operator_call(void* object, void* element);

class ObjectArray
{
public:
    uint32_t BSTArray_ForEach_lambda_9291efe4(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::BSTArray_ForEach_lambda_9291efe4(ObjectArray* functor)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            RobotModMenu_lambda_7a8aad27_operator_call(*(void**)functor, item);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_9291efe4

// @f4 0x140bb2900  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_95a4d168 {
struct Node {
    uint8_t data;
};

int BuildABot_ForEachModSlot_lambda_7eea1bc8(Node* node, void* arg);

struct Ctx {
    int* retVal;
    void* arFunc;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class BSTArray_BuildABot_ModTreeNode_ptr {
public:
    int Run(Ctx* ctx);

    NodeArray nodes;
};

int BSTArray_BuildABot_ModTreeNode_ptr::Run(Ctx* functor)
{
    int r = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = BuildABot_ForEachModSlot_lambda_7eea1bc8(node, functor->arFunc);
            *functor->retVal = v;
        }
        r = *functor->retVal;
        if (r != 1)
            break;
    }
    return r;
}
}   // namespace ns_BSTArray_ForEach_lambda_95a4d168

// @f4 0x140bb2980  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_b2d2a9ef {
struct BSTTuple_NiAVObject_ptr_BGSKeyword_ptr
{
    BSTTuple_NiAVObject_ptr_BGSKeyword_ptr(const BSTTuple_NiAVObject_ptr_BGSKeyword_ptr& other) throw() : First(other.First), Second(other.Second) {}
    void* First;
    void* Second;
};

int RobotModMenu_lambda_b2d2a9ef_operator_call(void* visitor, BSTTuple_NiAVObject_ptr_BGSKeyword_ptr entry);

struct BSTArray_BSTTuple_NiAVObject_BGSKeyword
{
    BSTTuple_NiAVObject_ptr_BGSKeyword_ptr* pBuffer;      // 0x00
    uint32_t iAllocSize;          // 0x08
    uint32_t pad0c;
    uint32_t iSize;              // 0x10

    BSTTuple_NiAVObject_ptr_BGSKeyword_ptr* begin() { return iSize == 0 ? 0 : pBuffer; }
    BSTTuple_NiAVObject_ptr_BGSKeyword_ptr* end() { return iSize == 0 ? 0 : pBuffer + iSize; }
};

// Visits every entry; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_lambda_b2d2a9ef(BSTArray_BSTTuple_NiAVObject_BGSKeyword* list, void* functor)
{
    BSTTuple_NiAVObject_ptr_BGSKeyword_ptr* it = list->begin();
    BSTTuple_NiAVObject_ptr_BGSKeyword_ptr* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = RobotModMenu_lambda_b2d2a9ef_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b2d2a9ef

// @f4 0x140bb2a10  bscore/BSTArray.h:712
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_d99ea263 {
struct InventoryEntry;
struct InventoryVisitor;

int32_t RobotModMenu_lambda_d99ea263_operator_call(InventoryVisitor* visitor, InventoryEntry* entry);

struct BSTArray_EffectItem_ptr
{
    InventoryEntry** pBuffer;
    void* allocator;
    uint32_t iSize;

    InventoryEntry** GetIterator(uint32_t index) const
    {
        InventoryEntry** position = 0;
        if (iSize)
            position = pBuffer + index;
        return position;
    }
};

int32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_d99ea263(const BSTArray_EffectItem_ptr* inventory, InventoryVisitor* functor)
{
    InventoryEntry** current = inventory->GetIterator(0);
    InventoryEntry** end = inventory->GetIterator(inventory->iSize);

    int32_t result = 1;
    for (; current != end; ++current)
    {
        result = RobotModMenu_lambda_d99ea263_operator_call(functor, *current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_d99ea263

// @f4 0x140bb2a80  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_e93a25ee {
struct Mod;
struct Keyword;
struct Functor;
struct SegmentedArray;
struct Arena;
struct Node;

struct Mod
{
    void* keyword;
};

struct Keyword
{
    uint8_t pad0[0xc0];
    uint16_t index;
};

struct SegmentedArray
{
    void* first;
};

struct Arena
{
    void* pScrapHeap;
};

struct Functor
{
    Keyword** pkeyword;
    Arena* modNodeA;
    SegmentedArray* apModTreeNode;
};

struct Node
{
    void* value;
};

extern "C" void* BGSKeyword_GetTypedKeywordByIndex(int a, unsigned short b);
extern "C" int Find_BuildABot(Arena* arena, SegmentedArray* list, void** result);
extern "C" Node* BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(Arena* arena);

class ModArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    Mod** begin() const { return size == 0 ? 0 : (Mod**)data; }
    Mod** end() const { return size == 0 ? 0 : (Mod**)data + size; }
};

int BSTArray_ForEach_lambda_e93a25ee(const ModArray* mods, const Functor* functor)
{
    for (Mod* mod : *mods)
    {
        Keyword* keyword = (Keyword*)mod;
        if (keyword == 0)
            continue;
        void* typed = BGSKeyword_GetTypedKeywordByIndex(BGSKeyword::AttachPoint, keyword->index);
        if (typed != *functor->pkeyword)
            continue;
        SegmentedArray* list = functor->apModTreeNode;
        Arena* arena = functor->modNodeA;
        void* found;
        if (Find_BuildABot(arena, list, &found) != -1)
            continue;
        Node* node = BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(arena);
        if (node != 0)
            node->value = list->first;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_e93a25ee

// @f4 0x140bb2b30  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_544ecaf4 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int uFlags;
    int eAVType;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct LocalActorValue
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int RobotModMenu_lambda_544ecaf4_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void ActorValue_ForEachActorValue_lambda_544ecaf4(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!RobotModMenu_lambda_544ecaf4_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->eAVType == aeType) && !(bool)((info->uFlags >> 1) & 1))
            {
                if (!RobotModMenu_lambda_544ecaf4_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_544ecaf4

// @f4 0x140bb2c10  shared/ai/ActorValue.h:330
namespace ns_ActorValue_ForEachActorValue_lambda_5d7d6ba5 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int uFlags;
    int eAVType;
};

struct AVInfoArray
{
    ActorValueInfo** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct LocalActorValue
{
    char pad000[0x438];
    AVInfoArray avList;
};

struct ActorValueOwnerList
{
    char pad000[0x998];
    AVInfoArray avList;
};

struct Lambda;

// BSTSingletonImplicit<ActorValue>::QInstance
LocalActorValue& BSTSingletonImplicit_ActorValue_QInstance();
// lambda operator()
int RobotModMenu_lambda_5d7d6ba5_operator_call(const Lambda* functor, ActorValueInfo* info);
extern ActorValueOwnerList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void ActorValue_ForEachActorValue_lambda_5d7d6ba5(const Lambda& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray& arr = BSTSingletonImplicit_ActorValue_QInstance().avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info)
            {
                if (!RobotModMenu_lambda_5d7d6ba5_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray& arr = BSTSingletonSDMBase_pinstanceS_TESDataHandler->avList;
        ActorValueInfo** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo* info = *it;
            if (info && (aeType == 10 || info->eAVType == aeType) && !(bool)((info->uFlags >> 1) & 1))
            {
                if (!RobotModMenu_lambda_5d7d6ba5_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_5d7d6ba5

// @f4 0x140bb2cf0  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_573cf02c {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_573cf02c(void* object, void* arFunctor, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = arFunctor;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_573cf02c

// @f4 0x140bb2d20  shared/extradata/BGSObjectInstanceExtra.h:175
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_d1db0db0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_d1db0db0(void* object, void* arFunctor, uint8_t abIgnoreCollections)
{
    Holder holder;
    holder.flagPtr = &abIgnoreCollections;
    holder.unknown008 = arFunctor;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_d1db0db0

// @f4 0x140bb2d50  shared/extradata/BGSObjectInstanceExtra.h:188
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3e9a314c {
class BGSObjectInstanceExtra;

// The caller's lambda; only its address travels through the adapter and the callee invokes it.
class AttachmentIndexRankFunctor;

// Adapter the mod-index walk reports through: the ignore-collections flag and the caller's functor.
struct IndexRankAdapter
{
    bool* pbIgnoreCollections;
    AttachmentIndexRankFunctor* pFunctor;
};

// BGSObjectInstanceExtra::ForEachModIndexData  // src: PDB 1.10.155
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(BGSObjectInstanceExtra* apThis, IndexRankAdapter*& arpAdapter);

// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<lambda>  // src: PDB 1.10.155
void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3e9a314c(BGSObjectInstanceExtra* apThis, AttachmentIndexRankFunctor* arFunctor, bool abIgnoreCollections)
{
    IndexRankAdapter adapter;
    adapter.pbIgnoreCollections = &abIgnoreCollections;
    adapter.pFunctor = arFunctor;

    IndexRankAdapter* pAdapter = &adapter;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(apThis, pAdapter);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3e9a314c

// @f4 0x140bb2d80  game/interface/BuildABot.h:167
namespace ns_BuildABot_ForEachAvailableMod_lambda_6541e57d {
struct ModTreeNode
{
    uint8_t unknown000[0x20];
    void** AvailableModA_pBuffer;
    uint8_t unknown028[0x8];
    uint32_t AvailableModA_iSize;
};

extern "C" void RobotModMenu_lambda_6541e57d_operator_call(void* object, void* item);

void BuildABot_ForEachAvailableMod_lambda_6541e57d(ModTreeNode* apModTreeNode, void* arFunc)
{
    if (apModTreeNode)
    {
        void** begin = apModTreeNode->AvailableModA_iSize == 0 ? 0 : apModTreeNode->AvailableModA_pBuffer;
        void** end = apModTreeNode->AvailableModA_iSize == 0 ? 0 : apModTreeNode->AvailableModA_pBuffer + apModTreeNode->AvailableModA_iSize;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                RobotModMenu_lambda_6541e57d_operator_call(arFunc, *item);
        }
    }
}
}   // namespace ns_BuildABot_ForEachAvailableMod_lambda_6541e57d

// @f4 0x140bb2de0  game/interface/BuildABot.h:167
namespace ns_BuildABot_ForEachAvailableMod_lambda_7a8aad27 {
struct ModTreeNode
{
    uint8_t unknown000[0x20];
    void** AvailableModA_pBuffer;
    uint8_t unknown028[0x8];
    uint32_t AvailableModA_iSize;
};

extern "C" void RobotModMenu_lambda_7a8aad27_operator_call(void* object, void* item);

void BuildABot_ForEachAvailableMod_lambda_7a8aad27(ModTreeNode* apModTreeNode, void* arFunc)
{
    if (apModTreeNode)
    {
        void** begin = apModTreeNode->AvailableModA_iSize == 0 ? 0 : apModTreeNode->AvailableModA_pBuffer;
        void** end = apModTreeNode->AvailableModA_iSize == 0 ? 0 : apModTreeNode->AvailableModA_pBuffer + apModTreeNode->AvailableModA_iSize;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                RobotModMenu_lambda_7a8aad27_operator_call(arFunc, *item);
        }
    }
}
}   // namespace ns_BuildABot_ForEachAvailableMod_lambda_7a8aad27

// @f4 0x140bb2e40  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_95d881d9 {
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

uint32_t RobotModMenu_lambda_8feaaf77_operator_call(void* owner, BGSInventoryItem* target);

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
        result = RobotModMenu_lambda_8feaaf77_operator_call(holder->arFunctor, holder->ritem);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_95d881d9(TESContainer* list, Holder* arFunc)
{
    uint32_t eresult = 1;
    for (uint32_t i = 0; i < list->uiNumContainerObjects; ++i) {
        eresult = ApplyRecord(list->pContainerObjectsA[i], arFunc);
        if (eresult != 1)
            i = list->uiNumContainerObjects;
    }
    return eresult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_95d881d9

// @f4 0x140bb2ed0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_dc8f9f4f {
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

uint32_t RobotModMenu_lambda_1b9e4786_operator_call(void* owner, BGSInventoryItem* target);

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
        result = RobotModMenu_lambda_1b9e4786_operator_call(holder->arFunctor, holder->ritem);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_dc8f9f4f(TESContainer* list, Holder* arFunc)
{
    uint32_t eresult = 1;
    for (uint32_t i = 0; i < list->uiNumContainerObjects; ++i) {
        eresult = ApplyRecord(list->pContainerObjectsA[i], arFunc);
        if (eresult != 1)
            i = list->uiNumContainerObjects;
    }
    return eresult;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_dc8f9f4f

// @f4 0x140bb2f90  shared/formcomponents/TESEnchantableForm.h:84
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_8dff298f {
struct TBO_InstanceData {
    virtual void* slot_00();
    virtual void* GetKeywordData();
    virtual void* DeleteKeywordData();
    virtual void* CreateKeywordData();
    virtual void* GetBlockBashData();
    virtual void* DeleteBlockBashData();
    virtual void* CreateBlockBashData();
    virtual void* GetEnchantmentArray();
};


TBO_InstanceData* ExtraDataList_GetInstanceData(ExtraDataList* owner);
void* ExtraDataList_GetEnchantment(ExtraDataList* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f(void* target, Output* output);
void RobotModMenu_lambda_8dff298f_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_8dff298f(TESForm* apForm, ExtraDataList* apExtra, TBO_InstanceData* apData, Output* arFunc)
{
    TESEnchantableForm* pEF = dynamic_cast<TESEnchantableForm*>(apForm);
    if (pEF) {
        if (!apData && apExtra) {
            apData = ExtraDataList_GetInstanceData(apExtra);
        }
        if (apData) {
            void* pencharray = apData->GetEnchantmentArray();
            if (pencharray) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f(pencharray, arFunc);
            }
        }
        void* pench = pEF->field_08;
        if (!pench && apExtra) {
            pench = ExtraDataList_GetEnchantment(apExtra);
        }
        RobotModMenu_lambda_8dff298f_operator_call(arFunc, pench);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_8dff298f

// @f4 0x140bb3040  shared/misc/BGSInventoryItem.h:283
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Stack
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Stack* spNextStack;  // 10
	void*      spExtra;  // 18
};

// A list whose first node is at +8.
class TESBoundObject;
struct BGSInventoryItem
{
	TESBoundObject*      pObject;   // 00
	Stack* spStackData;  // 08

	int BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc(unsigned int** arFunctor)
{
	int eresult = 1;
	Stack* pstack = spStackData;
	while (eresult == 1 && pstack) {
		**arFunctor = ExtraDataList_GetModRank(pstack->spExtra);
		pstack = pstack->spNextStack;
		eresult = **arFunctor <= 0;
	}
	return eresult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc

// @f4 0x140bb3100  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b253986 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int RobotModMenu_lambda_9b253986_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* pform : list) {
        if (pform != nullptr && RobotModMenu_lambda_9b253986_operator_call(arFunc, pform) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b253986

// @f4 0x140bb3170  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_b556681e {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* aeType;
    void* arFunctor;
};

int RobotModMenu_lambda_544ecaf4_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_b556681e(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* pform : owner->lists[aeType]) {
        if (pform) {
            int kind = *arFunc->aeType;
            if (kind == 10 || pform->kind == kind) {
                bool disabled = ((pform->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (RobotModMenu_lambda_544ecaf4_operator_call(arFunc->arFunctor, pform) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_b556681e

// @f4 0x140bb3200  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_lambda_c1e4ca27 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int RobotModMenu_lambda_c1e4ca27_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && RobotModMenu_lambda_c1e4ca27_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_c1e4ca27

// @f4 0x140bb3270  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_c283e4a1 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t pObjectList;
    ItemList lists[1];
};

struct Query {
    const int* aeType;
    void* arFunctor;
};

int RobotModMenu_lambda_5d7d6ba5_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_c283e4a1(TESDataHandler* owner, int aeType, Query* arFunc) {
    for (Item* pform : owner->lists[aeType]) {
        if (pform) {
            int kind = *arFunc->aeType;
            if (kind == 10 || pform->kind == kind) {
                bool disabled = ((pform->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (RobotModMenu_lambda_5d7d6ba5_operator_call(arFunc->arFunctor, pform) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_c283e4a1

// @f4 0x140bb3300  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_6230ca1a {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct BGSListForm {
    char unk00[0x20];    // 00
    WalkItem** ArrayOfForms_pBuffer;     // 20
    uint32_t ArrayOfForms_iAllocSize;   // 28
    uint32_t pad2C;      // 2C
    uint32_t ArrayOfForms_iSize;       // 30
    void ForEachInList(WalkVisitor* visitor);
};

uint32_t RobotModMenu_lambda_6230ca1a_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm::ForEachInList(WalkVisitor* arFunc)
{
    WalkItem** it = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer;
    WalkItem** end = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize;
    for (; it != end; ++it) {
        if (!RobotModMenu_lambda_6230ca1a_operator_call(arFunc, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_6230ca1a

// @f4 0x140bb3360  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_ffce3b7b {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct BGSListForm {
    char unk00[0x20];    // 00
    WalkItem** ArrayOfForms_pBuffer;     // 20
    uint32_t ArrayOfForms_iAllocSize;   // 28
    uint32_t pad2C;      // 2C
    uint32_t ArrayOfForms_iSize;       // 30
    void ForEachInList(WalkVisitor* visitor);
};

uint32_t RobotModMenu_lambda_ffce3b7b_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm::ForEachInList(WalkVisitor* arFunc)
{
    WalkItem** it = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer;
    WalkItem** end = ArrayOfForms_iSize == 0 ? 0 : ArrayOfForms_pBuffer + ArrayOfForms_iSize;
    for (; it != end; ++it) {
        if (!RobotModMenu_lambda_ffce3b7b_operator_call(arFunc, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_ffce3b7b

// @f4 0x140bb33c0  shared/tesforms/world/TESObjectREFR.h:1031
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_1b9e4786 {
// TESObjectREFR_ForEachInventoryItem_lambda_1b9e4786: cleanup/dispatch helper for an owner object holding an optional subobject.
// src: reasoned name from the call graph (BSTArray-related destructor helpers).

extern "C" {
    void BSReadWriteLock_LockForRead(void* array);
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(void* field, void* arg);
    void BSReadWriteLock_UnlockRead(void* array);
    void* TESObjectREFR_HasContainer();
    void* BGSInventoryItem_GetScratchItem();
    void TESContainer_ForEachContainerObject_lambda_dc8f9f4f(void* allocator, void* pair);
}

struct BGSInventoryList {
    uint8_t pad58[0x58];
    uint8_t field58;
    uint8_t pad78[0x1f];
    uint8_t field78;
};

struct TESObjectREFR {
    uint8_t padF8[0xf8];
    BGSInventoryList* pInventoryList;
    void ForEachInventoryItem(void* arg, bool flag);
};

struct ArgPair {
    void* ritem;
    void* arFunctor;
};

void TESObjectREFR::ForEachInventoryItem(void* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* sub = pInventoryList;
    if (sub) {
        void* array = &sub->field78;
        BSReadWriteLock_LockForRead(array);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(&sub->field58, arFunctor);
        if (array) {
            BSReadWriteLock_UnlockRead(array);
        }
        return;
    }
    if (!abSkipIfOriginalContainer) {
        void* pcontainer = TESObjectREFR_HasContainer();
        if (pcontainer) {
            ArgPair pair;
            pair.ritem = BGSInventoryItem_GetScratchItem();
            pair.arFunctor = arFunctor;
            TESContainer_ForEachContainerObject_lambda_dc8f9f4f(pcontainer, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_1b9e4786

// @f4 0x140bb34e0  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_19891e11 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_19891e11(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_19891e11

// @f4 0x140bb3500  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8c5fcc8b {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_8c5fcc8b(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8c5fcc8b

// @f4 0x140bb3520  shared/extradata/BGSObjectInstanceExtra.h:162
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_a3a37862 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_a3a37862(void* owner, void* arFunctor)
{
    void* saved = arFunctor;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_a3a37862

// @f4 0x140bb3540  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6 {
// addr: 0x140bb3540
// src: reasoned, PC_PDB_2019 0x140bb3540
// BGSObjectInstanceExtra::ForEachModIndexData with the robot mod menu functor

class TESForm {};

// BGSMod::Attachment::Mod
class BGSMod_Attachment_Mod : public TESForm {
public:
    unsigned char pad[0x10];
    unsigned int iFormFlags; // +0x10
};

// BGSConstructibleObject
class LocalBGSConstructibleObject : public TESForm {
public:
};

// WorkbenchMenuBase::ModChoiceData
struct LocalModChoiceData {
    unsigned char data[8];
};

// BSTArray<WorkbenchMenuBase::ModChoiceData>
class ModChoiceArray;

struct ModIndexData {
    unsigned int uiModID;    // +0
    unsigned char ucIndex;   // +4
    unsigned char ucUnk5;    // +5
    unsigned char bDisabled; // +6
    unsigned char ucUnk7;    // +7
};

// BSTDataBuffer
struct BSTDataBuffer_1_BSDataBufferHeapAllocator {
    const unsigned char* pBuffer; // +0
    unsigned int uiSize;      // +8
};

// lambda captures
struct MenuState {
    const bool* abIgnoreCollections;                  // +0
    ModChoiceArray** arFunctor;  // +8
};

struct Functor {
    const MenuState* arFunctor; // +0
};

// BGSObjectInstanceExtra
class BGSObjectInstanceExtra {
public:
    unsigned char pad[0x18];
    const BSTDataBuffer_1_BSDataBufferHeapAllocator* pValues; // +0x18
    unsigned short usItemIndex;           // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(const Functor& arFunctor) const;
};

BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID); // BGSObjectInstanceExtra::GetModFromID
LocalBGSConstructibleObject* BGSConstructibleObject_FindRecipe(const TESForm* apForm); // BGSConstructibleObject::FindRecipe
unsigned int BSTArray_Add_ExamineMenu(ModChoiceArray* apArray, LocalBGSConstructibleObject* apRecipe,
    BGSMod_Attachment_Mod* apMod, unsigned char aucIndex); // BSTArray<WorkbenchMenuBase::ModChoiceData>::Add

void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(const Functor& arFunctor) const
{
    const BSTDataBuffer_1_BSDataBufferHeapAllocator* pBuffer = pValues;
    if (pBuffer) {
        const ModIndexData* pData = 0;
        unsigned int uiCount;
        if (pBuffer->pBuffer) {
            const unsigned int* pHeader = (const unsigned int*)(pBuffer->pBuffer + pBuffer->uiSize);
            if (pHeader) {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < 1; ++i) {
                    const unsigned char ucType = ((const unsigned char*)pHeader)[3];
                    if (ucType == 0) {
                        pData = (const ModIndexData*)(pBuffer->pBuffer + uiOffset);
                        uiCount = (*pHeader >> 3) & 0x1fffff;
                        goto found;
                    }
                    if (ucType == 0xff)
                        break;
                    uiOffset += *pHeader & 0xffffff;
                    ++pHeader;
                }
            }
        }
        uiCount = 0;
    found:
        for (unsigned int i = 0; i < uiCount; ++i) {
            BGSMod_Attachment_Mod* pMod = BGSObjectInstanceExtra_GetModFromID(pData[i].uiModID);
            if (pMod) {
                const MenuState* pState = arFunctor.arFunctor;
                if (!pData[i].bDisabled && (!*pState->abIgnoreCollections || !(bool)((pMod->iFormFlags >> 7) & 1))) {
                    const unsigned char ucIndex = pData[i].ucIndex;
                    ModChoiceArray** ppArray = pState->arFunctor;
                    LocalBGSConstructibleObject* pRecipe = BGSConstructibleObject_FindRecipe(pMod);
                    BSTArray_Add_ExamineMenu(*ppArray, pRecipe, pMod, ucIndex);
                }
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6

// @f4 0x140bb3650  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b {
struct Record
{
    uint32_t id;
    uint8_t arg1;
    uint8_t arg2;
    uint8_t skip;
    uint8_t unk_07;
};

struct Header
{
    uint32_t word;
};

struct Settings
{
    uint8_t mode;
};

struct Handler
{
    Settings* abIgnoreCollections;
    void* arFunctor;
};

struct Environment
{
    Handler* arFunctor;
};

struct BGSMod_Attachment_Mod
{
    uint8_t unk_00[0x10];
    uint32_t iFormFlags;

    bool IsHidden() const { return ((iFormFlags >> 7) & 1) != 0; }
};

struct BSTDataBuffer_1_BSDataBufferHeapAllocator
{
    uint8_t* pBuffer;
    uint32_t uiSize;
};

struct BGSObjectInstanceExtra
{
    uint8_t unk_00[0x18];
    BSTDataBuffer_1_BSDataBufferHeapAllocator* pValues;
};

extern BGSMod_Attachment_Mod* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int RobotModMenu_lambda_3e9a314c_operator_call(void* target, BGSMod_Attachment_Mod* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const BSTDataBuffer_1_BSDataBufferHeapAllocator* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->pBuffer;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->uiSize);
        if (header) {
            uint32_t offset = 0;
            for (uint32_t index = 0; index < 1; ++index) {
                uint8_t kind = reinterpret_cast<uint8_t*>(header)[3];
                if (kind == 0) {
                    records = reinterpret_cast<Record*>(data + offset);
                    count = (header->word >> 3) & 0x1fffff;
                    return;
                }
                if (kind == 0xff) {
                    break;
                }
                offset += header->word & 0xffffff;
                ++header;
            }
        }
    }
    records = 0;
    count = 0;
}

// Walks a packed table of records and applies each one to its item until one fails.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(BGSObjectInstanceExtra* holder, Environment* arFunctor)
{
    BSTDataBuffer_1_BSDataBufferHeapAllocator* stream = holder->pValues;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t i = 0; i < count; ++i) {
        BGSMod_Attachment_Mod* item = BGSObjectInstanceExtra_GetModFromID(records[i].id);
        if (!item) {
            continue;
        }
        Handler* handler = arFunctor->arFunctor;
        if (records[i].skip != 0) {
            continue;
        }
        if (handler->abIgnoreCollections->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!RobotModMenu_lambda_3e9a314c_operator_call(handler->arFunctor, item, records[i].arg1, records[i].arg2)) {
            break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b

// @f4 0x140bb3740  shared/extradata/BGSObjectInstanceExtra.h:144
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8 {
// addr: 0x140bb3740
// src: PC_PDB_2019 0x140bb3740
// src: reasoned BGSObjectInstanceExtra::ForEachModIndexData with the robot mod menu lambda

namespace BGSMod {
namespace Attachment {
class Mod
{
public:
    char m_pad00[0x10];
    unsigned int iFormFlags;   // +0x10

    bool GetFormFlag(unsigned int auiBit) const
    {
        return ((iFormFlags >> auiBit) & 1) != 0;
    }
};
}
}

class LocalBGSConstructibleObject;

// One typed block of a data buffer: byte size and type id packed together.
struct BSDataBufferBlock
{
    unsigned int uiSize : 24;
    unsigned int uiType : 8;
};

struct ModIndexData
{
    unsigned int uiModID;        // +0x00
    unsigned char ucAttachIndex; // +0x04
    unsigned char ucRank;        // +0x05
    bool bDisabled;              // +0x06
};

template <unsigned int N>
class BSTDataBuffer
{
public:
    char* pBuffer;            // +0x00
    unsigned int uiSize;    // +0x08

    template <class T>
    unsigned int GetData(unsigned int auiType, T*& arpData) const
    {
        arpData = 0;
        if (pBuffer)
        {
            const BSDataBufferBlock* pBlock = (const BSDataBufferBlock*)(pBuffer + uiSize);
            if (pBlock)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i, ++pBlock)
                {
                    if (pBlock->uiType == auiType)
                    {
                        arpData = (T*)(pBuffer + uiOffset);
                        return pBlock->uiSize / sizeof(T);
                    }
                    if (pBlock->uiType == 0xff)
                    {
                        break;
                    }
                    uiOffset += pBlock->uiSize;
                }
            }
        }
        return 0;
    }
};

class ModChoiceArray;

BGSMod::Attachment::Mod* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID);   // BGSObjectInstanceExtra::GetModFromID
LocalBGSConstructibleObject* BGSConstructibleObject_FindRecipe(const BGSMod::Attachment::Mod* apForm);   // BGSConstructibleObject::FindRecipe
unsigned int BSTArray_Add_ExamineMenu(ModChoiceArray* apArray, LocalBGSConstructibleObject* apRecipe,
    BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);   // BSTArray<WorkbenchMenuBase::ModChoiceData>::Add

struct ModChoiceArrayRef
{
    ModChoiceArray* pChoices;   // +0x00
};

// What the menu lambda captures by reference.
struct RobotModCaptures
{
    bool* pOnlyUnlocked;                     // +0x00
    ModChoiceArrayRef* pChoiceRef; // +0x08
};

struct RobotModLambda
{
    RobotModCaptures* pCaptures;   // +0x00

    void operator()(BGSMod::Attachment::Mod* apMod, const ModIndexData& arData) const
    {
        RobotModCaptures* pCapt = pCaptures;
        if (arData.bDisabled)
        {
            return;
        }
        if (*pCapt->pOnlyUnlocked && apMod->GetFormFlag(7))
        {
            return;
        }
        unsigned char ucAttachIndex = arData.ucAttachIndex;
        ModChoiceArrayRef* pRef = pCapt->pChoiceRef;
        LocalBGSConstructibleObject* pRecipe = BGSConstructibleObject_FindRecipe(apMod);
        BSTArray_Add_ExamineMenu(pRef->pChoices, pRecipe, apMod, ucAttachIndex);
    }
};

class BGSObjectInstanceExtra
{
public:
    char m_pad00[0x18];
    const BSTDataBuffer<1>* pValues;  // +0x18
    unsigned short usItemIndex;               // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(const RobotModLambda& arFunctor) const;
};

void BGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(const RobotModLambda& arFunctor) const
{
    if (pValues)
    {
        ModIndexData* pModData;
        unsigned int uimodcount = pValues->GetData(0, pModData);
        for (unsigned int i = 0; i < uimodcount; ++i)
        {
            const ModIndexData& rData = pModData[i];
            BGSMod::Attachment::Mod* pMod = BGSObjectInstanceExtra_GetModFromID(rData.uiModID);
            if (pMod)
            {
                arFunctor(pMod, rData);
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8

// @f4 0x140bb3850  game/interface/BuildABot.h:147
namespace ns_BuildABot_ForEachModSlot_lambda_7eea1bc8 {

namespace BGSMod {
namespace Attachment {
class Mod;
}
}


// src: PC_PDB_2019, dynamic array iterator
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item = nullptr) : item(item) {}

    T& operator*() const { return *item; }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    BSTArrayIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    T* item;
};

// src: PC_PDB_2019 0x140bb3850
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }

    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first;
        if (size) {
            first = BSTArrayIterator<T>(static_cast<T*>(this->data));
        }
        return first;
    }

    BSTArrayIterator<T> end()
    {
        BSTArrayIterator<T> last;
        if (size) {
            last = BSTArrayIterator<T>(static_cast<T*>(this->data) + size);
        }
        return last;
    }
};

namespace BSContainer {
// src: PC_PDB_2019 0x140bb3850
enum ForEachResult {
    Stop,
    Continue
};
}

namespace BuildABot {
// src: PC_PDB_2019 0x140bb3850
class ModTreeNode {
public:
    BSFixedString Name;
    BSTArray<ModTreeNode*> ChildrenA;
    BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    ModTreeNode* pParent;
    const BGSKeyword* pKeyword;
    unsigned int SelectedModIdx;
    unsigned char ucIndex;

    // src: reasoned name for a node with selectable mods
    unsigned int IsModSlot() const
    {
        return AvailableModA.GetSize() > 0u ? 1u : 0u;
    }

    bool MatchesSlot(const BGSKeyword* const& keyword, const unsigned char& index) const
    {
        return pKeyword == keyword && ucIndex == index;
    }
};

}

using BuildABot::ModTreeNode;

// src: PC_PDB_2019 0x140bb3850
class lambda_7eea1bc846f4533ea989cf1436c3bd7f {
public:
    const BGSKeyword*& apKeyword;
    const unsigned char& aIndex;
    ModTreeNode*& pnode;

    BSContainer::ForEachResult operator()(BuildABot::ModTreeNode& node) const
    {
        if (node.MatchesSlot(apKeyword, aIndex)) {
            pnode = &node;
        }
        return static_cast<BSContainer::ForEachResult>(pnode == nullptr);
    }
};

namespace BuildABot {
template <class Visitor>
BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, Visitor& arFunc);

// src: PC_PDB_2019 0x140bb3850
template <>
BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode,
                                         lambda_7eea1bc846f4533ea989cf1436c3bd7f& arFunc)
{
    BSContainer::ForEachResult result =
        static_cast<BSContainer::ForEachResult>(apModTreeNode != nullptr);
    if (result == BSContainer::Continue) {
        const unsigned int hasMods = apModTreeNode->IsModSlot();
        if (hasMods) {
            result = static_cast<BSContainer::ForEachResult>(arFunc(*apModTreeNode) && hasMods);
        }

        for (auto* child : apModTreeNode->ChildrenA) {
            if (child) {
                result = ForEachModSlot(child, arFunc);
            }
            if (result != BSContainer::Continue) {
                break;
            }
        }
    }
    return result;
}
}
}   // namespace ns_BuildABot_ForEachModSlot_lambda_7eea1bc8

// @f4 0x140bb3920  game/interface/BuildABot.h:147
namespace ns_BuildABot_ForEachModSlot_lambda_dc889d73 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}


namespace BGSMod { namespace Attachment { class Mod; } }


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }
};

namespace BuildABot {
    class ModTreeNode {
    public:
        BSFixedString Name;
        BSTArray<ModTreeNode*> ChildrenA;
        BSTArray<const BGSMod::Attachment::Mod*> AvailableModA;
    };
}

class lambda_dc889d73199331cf1c19b72f8be3ce41;
BSContainer::ForEachResult RobotModMenu_lambda_dc889d73_operator_call(lambda_dc889d73199331cf1c19b72f8be3ce41&, BuildABot::ModTreeNode*);

namespace BuildABot {
    template<class Func>
    BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, Func& arFunc);

    // src: PC_PDB_2019 0x140bb3920
    template<>
    BSContainer::ForEachResult ForEachModSlot(ModTreeNode* apModTreeNode, lambda_dc889d73199331cf1c19b72f8be3ce41& arFunc)
    {
        using namespace BSContainer;
        ForEachResult result = apModTreeNode ? Continue : Stop;
        const int hasMods = result == Continue ? apModTreeNode->AvailableModA.size > 0 : 0;
        if (result == Continue) {
            if (hasMods)
                result = RobotModMenu_lambda_dc889d73_operator_call(arFunc, apModTreeNode);
            for (auto child : apModTreeNode->ChildrenA) {
                if (child)
                    result = ForEachModSlot(child, arFunc);
                if (result != Continue)
                    break;
            }
        }
        return result;
    }
}
}   // namespace ns_BuildABot_ForEachModSlot_lambda_dc889d73

// @f4 0x140bb39d0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_20e1d13f {
struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal
{
    void* First;
    uint8_t unknown008[8];
};

struct BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal
{
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

struct Container
{
    void* __this;
};

extern "C" void WorkbenchMenuBase_QueueCraftingComponent(void* object, void* value);

void BGSTypedFormValuePair_ForEachPair_lambda_20e1d13f(Container* arFunc, const BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs)
{
    if (apPairs)
    {
        BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = apPairs->iSize == 0 ? 0 : apPairs->pBuffer;
        BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = apPairs->iSize == 0 ? 0 : apPairs->pBuffer + apPairs->iSize;
        for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* entry = begin; entry != end; ++entry)
            WorkbenchMenuBase_QueueCraftingComponent(arFunc->__this, entry->First);
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_20e1d13f

// @f4 0x140bb3a30  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4b98dd3b {
extern "C" int RobotModMenu_lambda_4b98dd3b_operator_call(void* self, void* a, uint32_t b);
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
void BGSTypedFormValuePair_ForEachPair_lambda_4b98dd3b(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!RobotModMenu_lambda_4b98dd3b_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4b98dd3b

// @f4 0x140bb3aa0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8f600430 {
extern "C" int RobotModMenu_lambda_8f600430_operator_call(void* self, void* a, uint32_t b);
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
void BGSTypedFormValuePair_ForEachPair_lambda_8f600430(void* arFunc, BSTArray_BSTTuple_TESForm_BGSTypedFormValuePair_SharedVal* apPairs) {
    if (!apPairs) return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    uint32_t n = apPairs->iSize;
    if (n) {
        begin = apPairs->pBuffer;
        end = begin + n;
    }
    for (BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin; it != end; ++it) {
        if (!RobotModMenu_lambda_8f600430_operator_call(arFunc, it->First, it->Second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8f600430

// @f4 0x140bb3b10  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26 {
// addr: 0x140bb3b10
// src: PC_PDB_2019 0x140bb3b10
// src: reasoned from disassembly

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

struct AllocatorFunctor {
    void* vtbl;
    void* allocator;
};

struct BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal {
    void* First;
    uint32_t Second;
};

struct Array {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Lambda {
    Array* requiredCopy;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

void BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26(Lambda* arFunc, Array* apPairs)
{
    if (!apPairs)
        return;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* begin = 0;
    if (apPairs->size)
        begin = static_cast<BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal*>(apPairs->data);
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* end = 0;
    if (apPairs->size)
        end = static_cast<BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal*>(apPairs->data) + apPairs->size;
    BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* it = begin;
    for (; it != end; ++it) {
        Array* out = arFunc->requiredCopy;
        uint32_t value = it->Second;
        void* form = it->First;
        uint32_t capacity = out->capacity;
        AllocatorFunctor functor;
        functor.vtbl = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = out;
        uint32_t index = BSTArrayBase_AddUninitialized(&out->size, functor, capacity, 16);
        functor.vtbl = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal* slot = static_cast<BSTTuple_TESForm_ptr_BGSTypedFormValuePair_SharedVal*>(out->data) + index;
            if (slot) {
                slot->First = form;
                slot->Second = value;
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26

// @f4 0x140bb3bf0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu {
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
bool BSTScatterTableKernel_GetAt_RobotModMenu(BSTScatterTableKernel* t, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu

// @f4 0x140bb3c60  bscore/BSTScatterTable.h:342
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}

// @f4 0x140bb3cd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ActorCPMEvent_ArrayEqualFunctor {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ActorCPMEvent>*, BSTEventSink<ActorCPMEvent>*>: tells whether two items are the same.
struct BSTEventSinkActorCPMEventEqualFunctor {
    bool operator()(const BSTEventSinkActorCPMEvent* a, const BSTEventSinkActorCPMEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& arArray, BSTEventSinkActorCPMEvent*& arValue, BSTEventSinkActorCPMEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkActorCPMEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ActorCPMEvent_ArrayEqualFunctor

// @f4 0x140bb3d30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_ActorCPMEvent {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& arArray, BSTEventSinkActorCPMEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorCPMEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ActorCPMEvent

// @f4 0x140bb3d90  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BuildABot {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BuildABot(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BuildABot

// @f4 0x140bb3e50  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSKeyword_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_uint

// @f4 0x140bb3f10  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BuildABot(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BuildABot(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor

// @f4 0x140bb4080  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor {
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

extern BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* entries);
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
bool BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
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
                BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor

// @f4 0x140bb41f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BuildABot(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BuildABot(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableKernel

// @f4 0x140bb4280  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSKeyword_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSKeyword_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableKernel

// @f4 0x140bb4310  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator(SortedArray* arArray, const ArrayEntry& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator(arArray, arValue);
    if (index != -1)
        BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator

// @f4 0x140bb4350  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_RobotModMenu {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_RobotModMenu(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_RobotModMenu(SortedArray* arArray, const ArrayEntry& arValue)
{
    const int32_t index = FindFirstGreaterEqualSorted_RobotModMenu(arArray, arValue);
    if (index != -1)
        BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_RobotModMenu

// @f4 0x140bb43c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_ctor_RobotModMenu {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_ctor_RobotModMenu(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_ctor_RobotModMenu

// @f4 0x140bb44d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_ctor

// @f4 0x140bb44f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_ctor

// @f4 0x140bb45e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x140bb4830  bsmenu/tmenufactory.h:39
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the RobotModMenu creator with the UI, creating the UI on first use.  src: STRING "RobotModMenu"
Registration* TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "RobotModMenu", TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_CreateMenu, argument);
    return registration;
}

// @f4 0x140bb4960  game/interface/menus/RobotModMenu.cpp:1136
void BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_RobotModMenu(char*, void*);
extern char FavoriteMissingComponentsConfirmCallback_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FavoriteMissingComponentsConfirmCallback_ctor(char* self, char* apThisMenu, void* aRequiredItems)
{
    *reinterpret_cast<char**>((self + 0x8)) = apThisMenu;
    *reinterpret_cast<char**>(self) = FavoriteMissingComponentsConfirmCallback_vftable;
    BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_RobotModMenu((self + 0x10), aRequiredItems);
    return self;
}

// @f4 0x140bb49e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESObjectWEAPUintArray::BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x140bb4a20  bscore/BSTArray.inl:155
namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_dtor {
extern void WorkbenchMenuBase_ModChoiceData_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                WorkbenchMenuBase_ModChoiceData_dtor(data);
                data += 0x38;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_WorkbenchMenuBase_ModChoiceData_BSTArrayHeapAllocator_dtor

// @f4 0x140bb4b00  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140bb4c40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BuildABot {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BuildABot(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BuildABot(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BuildABot(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BuildABot

// @f4 0x140bb4d00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSKeyword_uint {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BGSKeyword_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSKeyword_uint

// @f4 0x140bb4e30
namespace ns_FavoriteMissingComponentsConfirmCallback_dtor {
extern "C" void* ExamineConfirmMenu_ICallback_vftable[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct ExtraObj {
    void* vtbl;
    uint64_t pad08[1];
    Arr RequiredItems;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~ExtraObj();
};

ExtraObj::~ExtraObj() {
    RequiredItems.Clear();
    BSTArrayBase_dtor(&RequiredItems.base);
    BSTArrayHeapAllocator_dtor(&RequiredItems.alloc);
    vtbl = ExamineConfirmMenu_ICallback_vftable;
}
}   // namespace ns_FavoriteMissingComponentsConfirmCallback_dtor

// @f4 0x140bb4fac
namespace ns_RobotModMenu_vector_deleting_dtor {
struct RobotModMenuPrimaryBase {
    virtual ~RobotModMenuPrimaryBase();
    char pad[0x8];
};

struct RobotModMenuSecondaryBase {
    virtual ~RobotModMenuSecondaryBase();
};

class RobotModMenu : public RobotModMenuPrimaryBase, public RobotModMenuSecondaryBase {
public:
    // src: RTTI 0x140bb4fac
    virtual ~RobotModMenu();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<RobotModMenu>();
}   // namespace ns_RobotModMenu_vector_deleting_dtor

// @f4 0x140bb4fd0
namespace ns_BSTEventSink_ActorCPMEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct ActorCPMEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UActorCPMEvent@@@@)
template <>
class BSTEventSink<ActorCPMEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ActorCPMEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ActorCPMEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ActorCPMEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ActorCPMEvent_scalar_deleting_dtor

// @f4 0x140bb5020
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BuildABot {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BuildABot(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BuildABot

// @f4 0x140bb5070
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RobotModMenu {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_RobotModMenu(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RobotModMenu

// @f4 0x140bb50c0
namespace ns_BaseBotConfirmCallback_scalar_deleting_dtor {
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

// src: RTTI (.?AVBaseBotConfirmCallback@?A0x3f9d3bca@@; in an anonymous namespace in the original)
class BaseBotConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    virtual ~BaseBotConfirmCallback() {}
};

// src: RTTI (slot 0 of BaseBotConfirmCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BaseBotConfirmCallback* object, unsigned int flags)
{
    object->BaseBotConfirmCallback::~BaseBotConfirmCallback();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BaseBotConfirmCallback_scalar_deleting_dtor

// @f4 0x140bb5110
namespace ns_FavoriteMissingComponentsConfirmCallback_scalar_deleting_dtor {
// The callback's vtable is ??_7ICallback@ExamineConfirmMenu@@6B@ (src: RTTI), at 0x142c632e0.
extern "C" {
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ExamineConfirmMenu_ICallback_vftable[];
void MemoryManager_Deallocate(void* allocator, void* item, uint32_t flags);
void MemoryManager_UpdateInitState(void* allocator, void* state);
void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
}

// Callback object whose queue lives in a BSTArray at +0x10.
struct FavoriteMissingComponentsConfirmCallback {
    void* vptr;                       // +0x00
    uint64_t pThisMenu;                   // +0x08
    BSTArrayHeapAllocator queue;      // +0x10: data / capacity
    uint32_t RequiredItems_iSize;                   // +0x20
};

FavoriteMissingComponentsConfirmCallback* FavoriteMissingComponentsConfirmCallback_scalar_deleting_dtor(
    FavoriteMissingComponentsConfirmCallback* self, uint32_t flags)
{
    if (self->queue.data) {
        self->queue.Deallocate();
        self->RequiredItems_iSize = 0;
    }
    BSTArrayBase_dtor(&self->RequiredItems_iSize);
    BSTArrayHeapAllocator_dtor(&self->queue);
    self->vptr = ExamineConfirmMenu_ICallback_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_FavoriteMissingComponentsConfirmCallback_scalar_deleting_dtor

// @f4 0x140bb51a0
extern "C" void RobotModMenu_dtor(void *obj);

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *RobotModMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::RobotModMenu_scalar_deleting_dtor(unsigned int flag)
{
    RobotModMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}

// @f4 0x140bb51e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Add

// @f4 0x140bb5240  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Add {
// BSTTuple<uint,float>
struct BSTTupleUintFloat {
    BSTTupleUintFloat(const BSTTupleUintFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleUintFloat&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleUintFloatArrayScrap::Add(BSTTupleUintFloat&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    new (&static_cast<BSTTupleUintFloat*>(data)[iindex]) BSTTupleUintFloat(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Add

// @f4 0x140bb52a0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add_RobotModMenu {
// The same machine code as BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add(TESObjectARMO::ArmorAddon&&) (0x140335240); the declarations below are named after that copy's types.

// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add(TESObjectARMO_ArmorAddon&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[iindex]) TESObjectARMO_ArmorAddon(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add_RobotModMenu

// @f4 0x140bb5300  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Add {
void** BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140bb5330  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_ActorCPMEvent(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140bb5370  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_uint_float_BSScrapArrayAllocator {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
class ScrapHeap;

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
struct BSTTupleUintFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_uint_float_BSScrapArrayAllocator

// @f4 0x140bb53b0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESObjectWEAP {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESObjectWEAPUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESObjectWEAP*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectWEAP

// @f4 0x140bb53f0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BuildABot(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}

// @f4 0x140bb5440  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BSTScatterTableDefaultKVStorage

// @f4 0x140bb5490  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140bb5500  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESObjectWEAPUintArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x140bb5550  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Clear {
struct BSTObjectArena_Page {
    void* cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* list, BSTObjectArena_Page* block);

inline void DiscardBlock(BSTObjectArena* list, BSTObjectArena_Page* block, BSTObjectArena_Page* next, bool release)
{
    if (block == list->pCurr) {
        list->pCurrAddPos = 0;
        list->pCurrHeadPos = 0;
        list->ppTail = &list->pHead;
        list->pCurr = 0;
    } else {
        list->pCurrHeadPos = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->pNext = list->pAvail;
        list->pAvail = list->pHead;
    }
    list->pHead = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Clear(BSTObjectArena* list, bool abFreeMemory)
{
    if (list->Size != 0) {
        do {
            BSTObjectArena_Page* block = list->pHead;
            list->pCurrHeadPos += 1;
            if (list->pCurrHeadPos >= block->cBuffer + 32)
                DiscardBlock(list, block, block->pNext, abFreeMemory);
            --list->Size;
        } while (list->Size != 0);
    }
    if (list->pHead != 0) {
        do {
            DiscardBlock(list, list->pHead, list->pHead->pNext, abFreeMemory);
        } while (list->pHead != 0);
    }
    list->pCurr = 0;
    list->pCurrAddPos = 0;
    list->pCurrHeadPos = 0;
    list->ppTail = &list->pHead;
    if (abFreeMemory) {
        while (list->pAvail != 0) {
            BSTObjectArena_Page* pnext = list->pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->pAvail);
            list->pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140bb56a0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BuildABot {
// BSTObjectArena_ClearFront_BuildABot: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct BSTObjectArena_Page
{
    void* cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void BSTObjectArena_ClearFront_BuildABot(bool releaseBlock);

    uint8_t unknown000[8];
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* pool, BSTObjectArena_Page* block);

void BSTObjectArena::BSTObjectArena_ClearFront_BuildABot(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->cBuffer + 32)
    {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
        {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        }
        else
        {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BuildABot

// @f4 0x140bb5800  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BuildABot {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BuildABot(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BuildABot

// @f4 0x140bb5840  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_uint

// @f4 0x140bb5920  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2

// @f4 0x140bb5980  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu_2 {
struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int
{
    const void* Key;
    void* value;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pNext;
};

struct ArenaTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* chainEnd;
};

BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* BSTScatterTableKernel_GetAt_RobotModMenu_2(const ArenaTable* table, BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* apTable, uint32_t aHashValue,
                          const void* const& aKey)
{
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* presult = 0;
    if (apTable)
    {
        BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pentry = apTable + (static_cast<size_t>(table->capacity - 1) & aHashValue);
        if (pentry && pentry->pNext)
        {
            const void* searchKey = aKey;
            do
            {
                if (pentry->Key == searchKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->chainEnd);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu_2

// @f4 0x140bb59e0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BuildABot {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_NiAVObject_ptr_BuildABot_ModTreeNode_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_NiAVObject_ptr_BuildABot_ModTreeNode_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_NiAVObject_ptr_BuildABot_ModTreeNode_ptr *pTerminator;       // +0x10
    uint64_t unk018;      // +0x18
    BSTScatterTableEntry_NiAVObject_ptr_BuildABot_ModTreeNode_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BuildABot(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_NiAVObject_ptr_BuildABot_ModTreeNode_ptr *found = 0;
    BSTScatterTableEntry_NiAVObject_ptr_BuildABot_ModTreeNode_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_NiAVObject_ptr_BuildABot_ModTreeNode_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BuildABot

// @f4 0x140bb5a80  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSKeyword_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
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

// @f4 0x140bb5b20  game/interface/menus/RobotModMenu.h:58
namespace ns_RobotModMenu_GetCurrent3DLoaded {
class RobotModMenu;

bool RobotModMenu_GetCurrent3DLoaded(const RobotModMenu*)
{
    return true;
}
}   // namespace ns_RobotModMenu_GetCurrent3DLoaded

// @f4 0x140bb5b30  game/ai/ActorState.h:61
namespace ns_ActorState_GetHeadTracking {
// ActorState_GetHeadTracking: whether the signed value at +0x08 is negative (its sign bit, as 0 or 1).
// src: reasoned (name unknown)
struct ActorState {
    uint64_t unk00;  // 00
    int32_t  value;  // 08

    uint32_t ActorState_GetHeadTracking();
};

uint32_t ActorState::ActorState_GetHeadTracking()
{
    return static_cast<uint32_t>(value) >> 31;
}
}   // namespace ns_ActorState_GetHeadTracking

// @f4 0x140bb5b40  game/interface/BuildABot.h:85
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt30Positive(const layout::BuildABot_ModTreeNode* fields) {
    return fields->AvailableModA.iSize > 0;
}

// @f4 0x140bb5b50  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<NiAVObject*, BuildABot::ModTreeNode*>: one slot of the hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntry {
    void* Key;
    void* Value;
    NiAVObjectBuildABot_ModTreeNodeEntry* pNext;
};

// BSTScatterTableKernel for keys NiAVObject* and values BuildABot::ModTreeNode*: the counts of a hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiAVObjectBuildABot_ModTreeNodeEntry* GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiAVObjectBuildABot_ModTreeNodeEntry* NiAVObjectBuildABot_ModTreeNodeEntryKernel::GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* apTable)
{
    NiAVObjectBuildABot_ModTreeNodeEntry* presult = nullptr;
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

// @f4 0x140bb5bb0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint {
// BSTScatterTableEntry<BGSKeyword*, uint>: one slot of the hash table.
struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int {
    void* Key;
    uint32_t Value;
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* pNext;
};

// BSTScatterTableKernel for keys BGSKeyword* and values uint: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* apTable)
{
    BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* presult = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint

// @f4 0x140bb5c10  game/interface/menus/RobotModMenu.h:70
namespace ns_RobotModMenu_GetRankSuffix {

class BGSProcedureRangeExecState
{
public:
    const void* RobotModMenu_GetRankSuffix() const;
};

const void* BGSProcedureRangeExecState::RobotModMenu_GetRankSuffix() const
{
    return "";
}
}   // namespace ns_RobotModMenu_GetRankSuffix

// @f4 0x140bb5c20  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu {
// Hash-table bucket lookup: masks the hash with (capacity - 1), so capacity is a power of two,
// and returns the matching 24-byte entry of the caller's entry array.
// src: reasoned name unknown; kept as the placeholder.

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;   // power of two
};


HashEntry* BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu(BSTScatterTableKernel* table, HashEntry* apTable, uint32_t auiHashValue)
{
    return &apTable[auiHashValue & (table->uiSize - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu

// @f4 0x140bb5c40  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x140bb5c60  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_RobotModMenu(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x140bb5c80  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_RobotModMenu_2 {
struct BSTScatterTableKernel { char pad00[0x4]; unsigned int uiSize; };   // the members used here

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_RobotModMenu_2(BSTScatterTableKernel* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_RobotModMenu_2

// @f4 0x140bb5ca0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BuildABot(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x140bb5cb0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator(uint32_t auiHashValue) const
{
    return (count - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator

// @f4 0x140bb5cc0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t uiSize;
};

void BSTScatterTableKernel_InitializeTable_BuildABot(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->uiSize == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    int uisize = obj->uiSize;
    while (uisize--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x140bb5ce0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_BGSKeyword_uint {
// BSTScatterTableKernel_InitializeTable_BGSKeyword_uint: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int {
    uint64_t Key;  // 00
    uint64_t unk08;  // 08
    void*    pNext;  // 10
};
struct BSTScatterTableKernel {
    uint32_t unk00;  // 00
    uint32_t uiSize;  // 04

    void BSTScatterTableKernel_InitializeTable_BGSKeyword_uint(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* a_entries);
};

void BSTScatterTableKernel::BSTScatterTableKernel_InitializeTable_BGSKeyword_uint(BSTScatterTableEntry_BGSKeyword_ptr_unsigned_int* apTable)
{
    if (apTable) {
        for (uint32_t uisize = uiSize; uisize; --uisize, ++apTable) {
            apTable->pNext = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSKeyword_uint

// @f4 0x140bb5d00  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert {
// addr: 0x1409b90d0
// src: PC_PDB_2019 0x1409b90d0
// src: public symbol name BSTArray<BSTTuple<BSPointerHandle<Actor>,float>, BSScrapArrayAllocator>::Insert


// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) { handle = rhs.handle; }
    uint32_t handle;
};

struct HandleFloat
{
    ActorHandle First;
    float Second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return BSTArrayBase_InsertUninitialized(self, f, d, c, i, sz);
}

struct BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator
{
    bool BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(uint32_t aiIndex, const HandleFloat& aValue);

    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    BSTArrayBase base;
};

bool BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator::BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(uint32_t aiIndex, const HandleFloat& aValue)
{
    bool bres = InsertUninit(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), pBuffer, uiAllocSize, aiIndex, sizeof(HandleFloat));
    if (bres)
        new (&static_cast<HandleFloat*>(pBuffer)[aiIndex]) HandleFloat(aValue);
    return bres;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert

// @f4 0x140bb5d80  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert {
// addr: 0x140bb5d80
// src: PC_PDB_2019 0x140bb5d80
// src: public symbol name BSTArray<BSTTuple<unsigned int,float>, BSTArrayHeapAllocator>::Insert

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct BSTTuple_unsigned_int_float
{
    BSTTuple_unsigned_int_float(const BSTTuple_unsigned_int_float& rhs)
    {
        First = rhs.First;
        Second = rhs.Second;
    }

    uint32_t First;
    float Second;
};

struct UIntFloatArray
{
    bool BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(uint32_t aiIndex, const BSTTuple_unsigned_int_float& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool UIntFloatArray::BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(uint32_t aiIndex, const BSTTuple_unsigned_int_float& aValue)
{
    bool bres = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(BSTTuple_unsigned_int_float));
    if (bres)
        new (&((BSTTuple_unsigned_int_float*)alloc.data)[aiIndex]) BSTTuple_unsigned_int_float(aValue);
    return bres;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert

// @f4 0x140bb5e00  bscore/BSTArray.inl:1024
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_BSTTuple_float_BSScrapArrayAllocator_RobotModMenu(char* self, uint32_t aiIndex)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((self + 0x10));
    char* value2 = *reinterpret_cast<char**>((self + 0x8));
    out1.f8 = self;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((self + 0x18), &out1, value2, value1, aiIndex, 0x8);
    return result3;
}

// @f4 0x140bb5e40  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu

// @f4 0x140bb5e80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorCPMEventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkActorCPMEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140bb5eb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BuildABot {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BuildABot()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BuildABot

// @f4 0x140bb5ec0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint

// @f4 0x140bb5ed0  game/interface/menus/RobotModMenu.cpp:1127
namespace ns_BaseBotConfirmCallback_OnAccept {
class PinnedArrayAllocator;
void RobotModMenu_BaseBotBuildConfirmed(PinnedArrayAllocator* allocator);

class BaseBotConfirmCallback
{
public:
    void BaseBotConfirmCallback_OnAccept();

private:
    const void* vtable;
    PinnedArrayAllocator* pThisMenu;
};

void BaseBotConfirmCallback::BaseBotConfirmCallback_OnAccept()
{
    RobotModMenu_BaseBotBuildConfirmed(pThisMenu);
}
}   // namespace ns_BaseBotConfirmCallback_OnAccept

// @f4 0x140bb5ee0  game/interface/menus/RobotModMenu.cpp:1140
namespace ns_FavoriteMissingComponentsConfirmCallback_OnAccept {
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

bool FavoritesManager_IsComponentFavorite(void* manager, void* item);
void FavoritesManager_ToggleComponentFavorite(void* manager, void* item);

struct BSTTuple_TESBoundObject_ptr_unsigned_int
{
    void* First;
    uint64_t unk08;
};

struct FavoriteMissingComponentsConfirmCallback
{
    uint64_t unk00;
    uint64_t pThisMenu;
    BSTTuple_TESBoundObject_ptr_unsigned_int* RequiredItems_pBuffer;
    uint64_t unk18;
    uint32_t RequiredItems_iSize;
    void OnAccept();
};

void FavoriteMissingComponentsConfirmCallback::OnAccept()
{
    BSTTuple_TESBoundObject_ptr_unsigned_int* end = 0;
    BSTTuple_TESBoundObject_ptr_unsigned_int* begin = end;
    if (RequiredItems_iSize != 0)
    {
        begin = RequiredItems_pBuffer;
        end = begin + RequiredItems_iSize;
    }
    for (BSTTuple_TESBoundObject_ptr_unsigned_int* entry = begin; entry != end; ++entry)
    {
        void* item = entry->First;
        if (!FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, item))
            FavoritesManager_ToggleComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, item);
    }
}
}   // namespace ns_FavoriteMissingComponentsConfirmCallback_OnAccept

// @f4 0x140bb5f80  game/interface/menus/RobotModMenu.h:71
namespace ns_RobotModMenu_QIgnoreRank {
class RobotModMenu;

bool RobotModMenu_QIgnoreRank(const RobotModMenu*)
{
    return true;
}
}   // namespace ns_RobotModMenu_QIgnoreRank

// @f4 0x140bb5f90  bscore/BSTScatterTable.h:1615
class StartMenuBase;

// Returns the menu object it was handed unchanged.
StartMenuBase* BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QKey(StartMenuBase* self)
{
    return self;
}

// @f4 0x140bb5fa0  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QKey {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QKey(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QKey

// @f4 0x140bb5fb0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BuildABot {
struct UnkObject;

// Returns the object it was called on.
UnkObject* BSTScatterTableEntry_QKey_BuildABot(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BuildABot

// @f4 0x140bb5fc0  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_BGSKeyword_uint {
// src: reasoned name: the pointer is returned unchanged.
void *BSTScatterTableEntry_QKey_BGSKeyword_uint(void *value) { return value; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSKeyword_uint

// @f4 0x140bb5fd0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BGSKeyword_uint(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x140bb5fe0  bscore/BSTObjectArena.h:154
struct ObjectWithValue38 {
  void *pScrapHeap;
  void *pHead;
  void *ppTail;
  void *pCurr;
  void *pAvail;
  void *pCurrAddPos;
  void *pCurrHeadPos;
  uint32_t Size;
};

// src: reasoned name: reads the 32-bit value at offset 0x38.
uint32_t ReadValue38(const ObjectWithValue38 *object) {
  return object->Size;
}

// @f4 0x140bb5ff0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BGSKeyword_uint {
// BSTScatterTableBase_QSizeImpl_BGSKeyword_uint: the value at +0x04 minus the value at +0x08.
// src: reasoned (name unknown)
struct BSTScatterTableBase {
    uint32_t unk00;  // 00
    uint32_t uiSize;  // 04
    uint32_t uiFree;   // 08

    uint32_t BSTScatterTableBase_QSizeImpl_BGSKeyword_uint();
};

uint32_t BSTScatterTableBase::BSTScatterTableBase_QSizeImpl_BGSKeyword_uint()
{
    return uiSize - uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSKeyword_uint

// @f4 0x140bb6000  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BuildABot {
extern char BSTScatterTableKernel_deadbeef_BuildABot;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BuildABot() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BuildABot() const
{
    return &BSTScatterTableKernel_deadbeef_BuildABot;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BuildABot

// @f4 0x140bb6010  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_uint {
extern char BSTScatterTableKernel_deadbeef_BGSKeyword_uint;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_uint() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_uint() const
{
    return &BSTScatterTableKernel_deadbeef_BGSKeyword_uint;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSKeyword_uint

// @f4 0x140bb6020  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QValue {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QValue

// @f4 0x140bb6030  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QValue {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QValue

// @f4 0x140bb6040  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BuildABot {
struct UnkObject {
    uint64_t Key;
    void* Value;
};

void* BSTScatterTableEntry_QValue_BuildABot(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BuildABot

// @f4 0x140bb6050  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BGSKeyword_uint {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_BGSKeyword_uint(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSKeyword_uint

// @f4 0x140bb6060  bscore/bstevent.h:131
namespace ns_BSTEventSource_ActorCPMEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingRegistersA.Push(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pSinksA.Push(pSink);
        }
    }

    uint32_t unregIdx = pPendingUnregistersA.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingUnregistersA.RemoveFast(unregIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_RegisterSink

// @f4 0x140bb6210  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BuildABot {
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
extern "C" void BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_BuildABot();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BuildABot() {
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
                BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BuildABot

// @f4 0x140bb6320  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_uint {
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
extern "C" void BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator(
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
    void BSTScatterTableBase_Rehash_BGSKeyword_uint();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSKeyword_uint() {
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
                BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_uint

// @f4 0x140bb6430  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140bb6490  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BuildABot {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BuildABot(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BuildABot

// @f4 0x140bb6510  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140bb65c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator {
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
    bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BuildABot(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BuildABot(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator

// @f4 0x140bb6710  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator {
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
    bool BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = sentinel;
            --freeCount;
        } else {
            Entry* pentry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(this, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator

// @f4 0x140bb6860  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BuildABot(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BuildABot(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator

// @f4 0x140bb68f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSKeyword_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSKeyword_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableHeapAllocator

// @f4 0x140bb69e0  game/interface/menus/RobotModMenu.h:69
namespace ns_RobotModMenu_ShouldInitToFirstMod {
class RobotModMenu;

bool RobotModMenu_ShouldInitToFirstMod(const RobotModMenu*)
{
    return false;
}
}   // namespace ns_RobotModMenu_ShouldInitToFirstMod

// @f4 0x140bb69f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ActorCPMEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_UnregisterSink

// @f4 0x140bb6bd0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x142a8a390  bscore/bscoremath.h:47
extern float DEG_1_RobotModMenu;
extern float DEG_15_RobotModMenu;

// Derives one global setting from another at startup.
void init_DEG_15_RobotModMenu()
{
    DEG_15_RobotModMenu = DEG_1_RobotModMenu * 15.0f;
}

// @f4 0x142a8a3b0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_RobotModMenu {
extern float DEG_TO_RAD_RobotModMenu;
extern float DEG_1_RobotModMenu;

void init_DEG_1_RobotModMenu()
{
    DEG_1_RobotModMenu = DEG_TO_RAD_RobotModMenu;
}
}   // namespace ns_init_DEG_1_RobotModMenu

// @f4 0x142a8a3d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_RobotModMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RobotModMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_RobotModMenu, 0);
}

// @f4 0x142a8a3e0  game/interface/menus/RobotModMenu.cpp:111
namespace ns_init_KeywordAndIndexIntoDefaultObj {
void atexit_atonexit(void (*)());
void atexit_KeywordAndIndexIntoDefaultObj();

void init_KeywordAndIndexIntoDefaultObj()
{
    atexit_atonexit(atexit_KeywordAndIndexIntoDefaultObj);
}
}   // namespace ns_init_KeywordAndIndexIntoDefaultObj

// @f4 0x142a8a3f0  game/interface/menus/RobotModMenu.cpp:1304
namespace ns_init_RobotRenamed_AV {
extern unsigned char RobotRenamed_AV[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_RobotRenamed_AV();

void init_RobotRenamed_AV()
{
    BGSDefaultObject_ctor(RobotRenamed_AV, "RobotRenamed_AV", 0x62, "Actor value to indicate a renamed robot.");
    atexit_atonexit(atexit_RobotRenamed_AV);
}
}   // namespace ns_init_RobotRenamed_AV

// @f4 0x142a8a430  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_RobotModMenu {
extern float fHk2BSScaleSC_RobotModMenu;
extern float fBS2HkScaleSC_RobotModMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_RobotModMenu()
{
    fBS2HkScaleSC_RobotModMenu = 1.0f / fHk2BSScaleSC_RobotModMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_RobotModMenu

// @f4 0x142a8a450  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RobotModMenu {
extern float DEG_15_RobotModMenu;
extern float fMaxAngleToConsiderForwardC_RobotModMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_RobotModMenu()
{
    fMaxAngleToConsiderForwardC_RobotModMenu = DEG_15_RobotModMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RobotModMenu

// @f4 0x142a8a470  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu {
extern float DEG_15_RobotModMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu = DEG_15_RobotModMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu

// @f4 0x142a8a490  bspathfinding/MovementDefines.h:205
extern float DEG_1_RobotModMenu;
extern float fSmallAngleS_RobotModMenu;

void init_Movement_Constants_fSmallAngleS_RobotModMenu()
{
    fSmallAngleS_RobotModMenu = DEG_1_RobotModMenu;
}

// @f4 0x142a8a4b0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RobotModMenu {
extern float DEG_1_RobotModMenu;
extern float fSmallAngleSpeedS_RobotModMenu;

void init_Movement_Constants_fSmallAngleSpeedS_RobotModMenu()
{
    fSmallAngleSpeedS_RobotModMenu = DEG_1_RobotModMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RobotModMenu

// @f4 0x142a8a4d0  game/interface/menus/RobotModMenu.cpp:57
namespace ns_init_g_RobotModMenuFactory {
// Registers the "RobotModMenu" menu and its creation function with the UI, creating the UI singleton first if needed.
// src: reasoned name unknown; kept as the placeholder (string "RobotModMenu").

struct LocalUI;

extern LocalUI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;   // the UI singleton
extern uint8_t BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];      // its storage

LocalUI* UI_ctor(void* storage);
void* TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_CreateMenu();               // creates the menu
void UI_RegisterMenu(LocalUI* ui, const char* name, void* (*create)(), void* unknown);

void init_g_RobotModMenuFactory()
{
    LocalUI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    if (!ui) {
        ui = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = ui;
    }
    UI_RegisterMenu(ui, "RobotModMenu", TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_RobotModMenuFactory

// @f4 0x142a8a510  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_RobotModMenu {
extern float fBS2HkScaleSC_RobotModMenu;
extern float vBS2HkScaleSC_RobotModMenu;
extern float vBS2HkScaleSC_m128_f32_1_RobotModMenu;
extern float vBS2HkScaleSC_m128_f32_2_RobotModMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_RobotModMenu()
{
    vBS2HkScaleSC_RobotModMenu = fBS2HkScaleSC_RobotModMenu;
    vBS2HkScaleSC_m128_f32_1_RobotModMenu = fBS2HkScaleSC_RobotModMenu;
    vBS2HkScaleSC_m128_f32_2_RobotModMenu = fBS2HkScaleSC_RobotModMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_RobotModMenu

// @f4 0x142a8a540  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_RobotModMenu {
extern float fHk2BSScaleSC_RobotModMenu;
extern float vHk2BSScaleSC_RobotModMenu;
extern float vHk2BSScaleSC_m128_f32_1_RobotModMenu;
extern float vHk2BSScaleSC_m128_f32_2_RobotModMenu;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_RobotModMenu()
{
    vHk2BSScaleSC_RobotModMenu = fHk2BSScaleSC_RobotModMenu;
    vHk2BSScaleSC_m128_f32_1_RobotModMenu = fHk2BSScaleSC_RobotModMenu;
    vHk2BSScaleSC_m128_f32_2_RobotModMenu = fHk2BSScaleSC_RobotModMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_RobotModMenu

// @f4 0x142bcfd20
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RobotModMenu {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_RobotModMenu

// @f4 0x142bcfde0
namespace ns_atexit_KeywordAndIndexIntoDefaultObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordAndIndexIntoDefaultObj_at_8;
void BSTScatterTableBase_dtor_BGSKeyword_uint(void *object);

void atexit_KeywordAndIndexIntoDefaultObj() { BSTScatterTableBase_dtor_BGSKeyword_uint(&KeywordAndIndexIntoDefaultObj_at_8); }
}   // namespace ns_atexit_KeywordAndIndexIntoDefaultObj

// @f4 0x142bcfdf0
namespace ns_atexit_RobotRenamed_AV {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RobotRenamed_AV;
void BGSDefaultObject_dtor(void *object);

void atexit_RobotRenamed_AV() { BGSDefaultObject_dtor(&RobotRenamed_AV); }
}   // namespace ns_atexit_RobotRenamed_AV

// @f4 0x142bcfe00
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCarryWeightCS;
void BSFixedStringCS_dtor(void *object);

void atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS() { BSFixedStringCS_dtor(&strCarryWeightCS); }
