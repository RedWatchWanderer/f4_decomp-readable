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

// @f4 0x140ba9f90
namespace ns_RobotModMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_3917b636_operator_call

// @f4 0x140ba9fe0
namespace ns_RobotModMenu_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool RobotModMenu_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_RobotModMenu_lambda_4b841932_operator_call

// @f4 0x140baab60
namespace ns_RobotModMenu_ProcessEvent {
struct Context;
void BuildABot_HandleActorCastPermanentMagicEvent(uint32_t* value);

// Hands a copy of the value on; returns 0.
int RobotModMenu_ProcessEvent(Context* context, const uint32_t* value)
{
    uint32_t copy = *value;
    BuildABot_HandleActorCastPermanentMagicEvent(&copy);
    return 0;
}
}   // namespace ns_RobotModMenu_ProcessEvent

// @f4 0x140baab90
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

    Value() : objectInterface(nullptr), type(kUndefined) {}

    void ReleaseManaged()
    {
        if (IsManaged())
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
    }

    bool GetMember(const char* name, Value* result) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, name, result,
                             static_cast<uint8_t>(GetType()) == kDisplayObject);
    }

    uint32_t GetType() const { return type & kTypeMask; }
    bool IsManaged() const { return (type & kManaged) != 0; }

    ObjectInterface* objectInterface;
    uint32_t type;
    union
    {
        void* object;
        int32_t integer;
        uint8_t byte;
    } data;
    void* auxiliaryData;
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
struct InventoryMenu
{
    std::aligned_storage<0x20, 8>::type menuBase;
    Scaleform::GFx::Value menuObject;
    std::aligned_storage<0x400, 8>::type inventoryDisplayState;
    InventoryList items;
    void* itemListData;
    uint32_t selectedIndex;
    std::aligned_storage<0xA4, 4>::type selectionState;
    Scaleform::GFx::Value listObject;
    std::aligned_storage<0x2F8, 8>::type inventoryState;
    InventoryEntryTable entries;
};

// src: reasoned name, updates the globally tracked entry for the selected inventory item.
void UpdateSelectedInventoryEntry(InventoryMenu* menu)
{
    Scaleform::GFx::Value inventoryLevel;
    if (menu->menuObject.GetMember("inventoryLevel", &inventoryLevel) &&
        inventoryLevel.data.byte == 1) {
        menu->selectedIndex = 0;
    } else {
        Scaleform::GFx::Value selectedIndex;
        if (menu->listObject.GetMember("selectedIndex", &selectedIndex) &&
            selectedIndex.GetType() == Scaleform::GFx::Value::kInt) {
            const int32_t index = selectedIndex.data.integer;
            menu->selectedIndex = static_cast<uint32_t>(index >= 0 ? index : 0);
        }
        selectedIndex.ReleaseManaged();
    }

    InventoryEntry* selectedEntry = nullptr;
    if (menu->selectedIndex < menu->items.count.size) {
        const InventoryListItem& item =
            static_cast<const InventoryListItem*>(menu->items.storage.data)[menu->selectedIndex];
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, item.item, 0);

        const InventoryEntryTable::Entry* entry = menu->entries.Find(item.item, hash);
        if (entry != nullptr)
            selectedEntry = entry->value;
    }

    BuildABot_pCurrentModNode = selectedEntry;
    BuildABot_ItemCardUpdateQueued = true;
    inventoryLevel.ReleaseManaged();
}
}   // namespace ns_RobotModMenu_SetCurrentModTreeNode

// @f4 0x140bab530
namespace ns_RobotModMenu_AdvanceMovie {
// src: RTTI (.?AVRobotModMenu@@, a workbench menu); fields from this function; slot 62 refreshes it
class RobotModMenuView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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

    uint8_t unk008[0x508];
    uint8_t valueType;   // 510 (a movie value's type)
};

extern bool BuildABot_ItemCardUpdateQueued;      // a refresh is waiting on BuildABot_QModPreviewQueued
extern bool BuildABot_bModSlotListDirty;      // a refresh is pending
extern float BuildABot_inputHandler_fTimeDelta;     // the last frame time
void ExamineMenu_AdvanceMovie(RobotModMenuView* menu, float time);   // the base menu's update
bool BuildABot_QModPreviewQueued();                                    // whether loading is still in progress
void RobotModMenu_onUpdateItemCard(RobotModMenuView* menu);              // the delayed refresh

// src: RTTI (slot 4 of RobotModMenu's vtable); the function's name is not known. Runs the base update, the delayed
// refresh once loading is done, the pending refresh (slot 62) once the movie value is set, and keeps the frame time.
void RobotModMenu_AdvanceMovie(RobotModMenuView* menu, float time)
{
    ExamineMenu_AdvanceMovie(menu, time);
    if (BuildABot_ItemCardUpdateQueued && !BuildABot_QModPreviewQueued()) {
        BuildABot_ItemCardUpdateQueued = false;
        RobotModMenu_onUpdateItemCard(menu);
    }
    if ((menu->valueType & 0x8f) && BuildABot_bModSlotListDirty) {
        menu->v62();
        BuildABot_bModSlotListDirty = false;
    }
    BuildABot_inputHandler_fTimeDelta = time;
}
}   // namespace ns_RobotModMenu_AdvanceMovie

// @f4 0x140babba0
namespace ns_RobotModMenu_RevertToInventoryItem {
void BuildABot_RevertMod(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_RevertToInventoryItem(void* apArg1)
{
    BuildABot_RevertMod(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace ns_RobotModMenu_RevertToInventoryItem

// @f4 0x140babdc0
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
    virtual void refreshMenuState();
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
            menu->refreshMenuState();
            BuildABot_bModSlotListDirty = 0;
        }
        RobotModMenu_SetCurrentModTreeNode(menu);
        ExamineMenu_UpdateModChoiceList(menu);
    }
}
}   // namespace ns_RobotModMenu_UpdateModChoiceList

// @f4 0x140bac300
namespace ns_RobotModMenu_PreviousItemPart {
void ExamineMenu_PreviousItemPart(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_PreviousItemPart(void* apArg1)
{
    ExamineMenu_PreviousItemPart(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace ns_RobotModMenu_PreviousItemPart

// @f4 0x140bac330
namespace ns_RobotModMenu_NextItemPart {
void ExamineMenu_NextItemPart(void*);
void RobotModMenu_SetCurrentModTreeNode(void*);

void RobotModMenu_NextItemPart(void* apArg1)
{
    ExamineMenu_NextItemPart(apArg1);
    RobotModMenu_SetCurrentModTreeNode(apArg1);
}
}   // namespace ns_RobotModMenu_NextItemPart

// @f4 0x140bac550
namespace ns_RobotModMenu_GetInitialObjectInstanceExtra {
class RobotModMenu;

int RobotModMenu_GetInitialObjectInstanceExtra(const RobotModMenu*)
{
    return 0;
}
}   // namespace ns_RobotModMenu_GetInitialObjectInstanceExtra

// @f4 0x140bac600
namespace ns_RobotModMenu_HighlightWeaponPart {
class RobotModMenu;

// src: RTTI (slot 40 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RobotModMenu_HighlightWeaponPart(RobotModMenu* object)
{
}
}   // namespace ns_RobotModMenu_HighlightWeaponPart

// @f4 0x140bac610
namespace ns_RobotModMenu_ShouldShowModSlot {
void RobotModMenu_ShouldShowModSlot_uchar(void*, void*, int);

void RobotModMenu_ShouldShowModSlot(void* apArg1, void* apArg2)
{
    RobotModMenu_ShouldShowModSlot_uchar(apArg1, apArg2, 0);
}
}   // namespace ns_RobotModMenu_ShouldShowModSlot

// @f4 0x140bac620
namespace ns_RobotModMenu_ShowCurrent3D {
void UIUtils_SetText(char*, char*, uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void RobotModMenu_ShowCurrent3D(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg0))[44](arg0);
    UIUtils_SetText((arg0 + 0x4A8), result2, 0, 0);
    *reinterpret_cast<uint8_t*>((arg0 + 0x558)) = 1;
}
}   // namespace ns_RobotModMenu_ShowCurrent3D

// @f4 0x140bac6e0
namespace ns_RobotModMenu_GetCurrentObj {
class TESBoundObject;
class TESObjectREFR;
class RobotModMenu;

// Intrusive reference-counted header stored inside game objects (vtable, then count).
class NiRefCountedLite {
public:
    virtual ~NiRefCountedLite();
    virtual void Free();
    long refCount;
};

// Stand-in for the object layout the function reads: refcount header at +0x20, base object at +0xe0.
class TESObjectREFR {
public:
    unsigned char pad_0000[0x20];
    NiRefCountedLite refHeader;
    unsigned char pad_0030[0xb0];
    TESBoundObject* baseObject;
};

// Drops one reference taken by the handle resolver (the pointer is known to be non-null here).
inline void ReleaseRefLite(TESObjectREFR* ref) {
    NiRefCountedLite* h = &ref->refHeader;
    long old = _InterlockedExchangeAdd(&h->refCount, -1);
    if (((old - 1) & 0x3ff) == 0) {
        h->Free();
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

// @f4 0x140bacae0
namespace ns_RobotModMenu_SetMouseRotation {
extern unsigned char BuildABot_inputHandler_bMouseRotation;
void RobotModMenu_SetMouseRotation(const void* context, unsigned char value)
{
    BuildABot_inputHandler_bMouseRotation = value;
}
}   // namespace ns_RobotModMenu_SetMouseRotation

// @f4 0x140bacaf0
namespace ns_RobotModMenu_UpdateItemCard {
class RobotModMenu;

// src: RTTI (slot 46 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RobotModMenu_UpdateItemCard(RobotModMenu* object)
{
}
}   // namespace ns_RobotModMenu_UpdateItemCard

// @f4 0x140bacb00
namespace ns_RobotModMenu_GetItemExtraDataList {
struct RobotCustomizationData;

struct RobotReferenceCount {
    virtual void Slot0();
    virtual void DeleteThis();

    volatile long count;
};

struct RobotReference {
    char unknown0[0x20];
    RobotReferenceCount referenceCount;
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
    RobotReference* reference = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(initializedHandle, &reference);
    if (reference) {
        RobotCustomizationData* result = reference->customization;
        RobotReferenceCount& count = reference->referenceCount;
        if (((_InterlockedExchangeAdd(&count.count, -1) - 1) & 0x3ff) == 0) {
            count.DeleteThis();
        }
        return result;
    }
    return 0;
}
}   // namespace ns_RobotModMenu_GetItemExtraDataList

// @f4 0x140bacb70
namespace ns_RobotModMenu_AddLooseModToModChoiceArray {
class BGSKeyword;
class BGSConstructibleObject;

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
        unsigned char rank;                      // +30
        uint8_t pad31[7];
    };
    // src: PC_PDB_2019 (field type BSTArray<WorkbenchMenuBase::ModChoiceData>)
    struct ModChoiceDataArray {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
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
    for (uint32_t i = 0; i < ModChoiceArray.size && index == -1; ++i) {
        const ModChoiceData& choice = ModChoiceArray.data[i];
        if (choice.mod == pmod && choice.rank == crank) {
            index = i;
        }
    }
    bool added = index == -1;
    if (added) {
        ExamineMenu::AddLooseModToModChoiceArray(pmod, 0);
    }
    return added;
}
}   // namespace ns_RobotModMenu_AddLooseModToModChoiceArray

// @f4 0x140bacd40
namespace ns_RobotModMenu_HandleEvent {
void BuildABot_InputHandler_HandleEvent(char*);
extern char BuildABot_inputHandler_at_10[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void RobotModMenu_HandleEvent(char* arg0, void* arg1)
{
    BuildABot_InputHandler_HandleEvent(BuildABot_inputHandler_at_10);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x100));
    (*reinterpret_cast<void (***)(char*, void*)>((arg0 + 0x100)))[6]((arg0 + 0x100), arg1);
}
}   // namespace ns_RobotModMenu_HandleEvent

// @f4 0x140badac0
namespace ns_RobotModMenu_PreDisplay {
class RobotModMenu;

// src: RTTI (slot 5 of RobotModMenu's vtable); the function's name is not known. It does nothing (an empty virtual function).
void RobotModMenu_PreDisplay(RobotModMenu* object)
{
}
}   // namespace ns_RobotModMenu_PreDisplay

// @f4 0x140badad0
namespace ns_RobotModMenu_UpdateMenu {
struct Object;
struct Object2;
struct Object3;
struct RobotModMenu;
struct Object5;
struct Object6;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void* vf140();
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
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
    unsigned char m869; // +0x869
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern void* BuildABot_pCurrentModNode;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* BuildABot_QBuildRobot(void*);
void* WorkbenchMenuBase_UpdateMenu(void*);

void RobotModMenu_UpdateMenu(RobotModMenu* apThis)
{
    int tmp;
    Object* tmp2;
    void* result = BuildABot_QBuildRobot(&tmp);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(result, &tmp2);
    Object5* value8 = (Object5*)tmp2;
    if (BuildABot_pCurrentModNode != 0)
    {
        Object2* value3 = (Object2*)tmp2;
        void* result3 = tmp2->vf140();
        if (result3 != 0)
        {
            Object3* result4 = (Object3*)value3->vf140();
            if ((((uint8_t)(result4->m108 >> 37) & 1)) != 0)
            {
                WorkbenchMenuBase_UpdateMenu(apThis);
                if (apThis->m869 == 0)
                {
                    Object3* result6 = (Object3*)value3->vf140();
                    result6->m118 = 0x3f800000;
                }
            }
        }
        value8 = (Object5*)value3;
    }
    if (value8 != 0)
    {
        Object6* sub = (Object6*)&value8->m20;
        long result7 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result7 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace ns_RobotModMenu_UpdateMenu

// @f4 0x140badba0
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
    bool busy;                  // 0x86a

    void Call(Message* message);
    void ExamineMenu_Call(Message* message);
    void ShowBaseBotConfirm(bool flag);
};

void RobotModMenu::Call(Message* message)
{
    int type = message->type;
    switch (type)
    {
    case 4:
    case 8:
        if (!busy)
        {
            ShowBaseBotConfirm(type == 4);
            return;
        }
        break;
    case 0x1e:
        return;
    case 0x23:
        UpdateSelectedInventoryEntry((InventoryMenu*)this);
        break;
    }
    ExamineMenu_Call(message);
}
}   // namespace ns_RobotModMenu_Call

// @f4 0x140bae2e0
namespace ns_RobotModMenu_lambda_157759e6_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RobotModMenu_lambda_157759e6_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_157759e6_operator_call

// @f4 0x140bae310
namespace ns_RobotModMenu_lambda_e5e00417_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RobotModMenu_lambda_e5e00417_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_e5e00417_operator_call

// @f4 0x140bae330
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
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t kind;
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
bool GetPrefixForKeywordAndIndex(void* key, uint8_t mode, void* out, uint8_t flag)
{
    LocalState local;
    BSCRC32_GenerateCRC_uint64(&local, key, 0, flag);
    HashEntry* found = 0;
    HashEntry* table = KeywordAndIndexIntoDefaultObj_pTable;
    HashEntry* entry = table ? &table[(KeywordAndIndexIntoDefaultObj_uiSize - 1) & local.hash] : found;
    if (entry != found && entry->next != found)
    {
        HashEntry* sentinel = KeywordAndIndexIntoDefaultObj_pTerminator;
        do
        {
            if (entry->key == key)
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
        uint32_t index = found->index;
        if (index != 0xffffffffu)
        {
            Node* node = BGSListForm_GetItemAtIndex_2(RobotWorkBench_ModIndexPrefixLists_pForm, index);
            if (node->kind == 0x5e)
            {
                uint32_t nextIndex = (uint32_t)mode + 1;
                if (BGSListForm_QSizeOfArray(node) > nextIndex)
                {
                    Node* child = BGSListForm_GetItemAtIndex_2(node, nextIndex);
                    if (child != 0 && child->kind == 4)
                    {
                        if (flag != 0 || BGSListForm_GetItemIndex(node, RobotWorkBench_ModIndexPrefix_ModSlotOnly_pForm) < 0)
                        {
                            const char* text = BGSKeyword_GetDisplayName(child);
                            void* constructed = BSFixedString_ctor_char(&local, text);
                            BSFixedString_operator_assign_2(out, constructed);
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

// @f4 0x140bae820
namespace ns_RobotModMenu_lambda_1b9e4786_operator_call {
namespace BSContainer {
enum ForEachResult {
	kStop = 0,
	kContinue = 1
};
}

class TESForm {
public:
	void* vtbl;
	void* unk08;
	unsigned int iFormFlags;
	unsigned int iFormID;
	unsigned short sInGameFormFlags;
	unsigned char cFormType;
};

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
	void* pCapture0;
	void* pCapture1;
	bool* pbResult;
	TESForm** ppObj;
	void* pCapture3;
	void* pCapture4;

	BSContainer::ForEachResult RobotModMenu_lambda_9b253986_operator_call(BGSMod::Attachment::Mod* apMod) const;
};

struct OuterLambda {
	void* pCapture0;
	void* pCapture1;
	bool* pbResult;
	void* pCapture3;
	void* pCapture4;

	BSContainer::ForEachResult RobotModMenu_lambda_1b9e4786_operator_call(TESForm* const& arItem) const;
};

// src: PC_PDB_2019 0x140bae820
BSContainer::ForEachResult OuterLambda::RobotModMenu_lambda_1b9e4786_operator_call(TESForm* const& arItem) const
{
	TESForm* pobj = arItem;
	if (pobj && pobj->cFormType == 0x23 && (bool)((pobj->iFormFlags >> 7) & 1)) {
		InnerLambda kInner = { pCapture0, pCapture1, pbResult, &pobj, pCapture3, pCapture4 };
		TESDataHandler* pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
		BGSMod::Attachment::Mod* const* it = pDataHandler->ModsA.begin();
		BGSMod::Attachment::Mod* const* itEnd = pDataHandler->ModsA.end();
		for (; it != itEnd; ++it) {
			if (*it && kInner.RobotModMenu_lambda_9b253986_operator_call(*it) == BSContainer::kStop)
				break;
		}
		return *pbResult ? BSContainer::kStop : BSContainer::kContinue;
	}
	return BSContainer::kStop;
}
}   // namespace ns_RobotModMenu_lambda_1b9e4786_operator_call

// @f4 0x140bae940
namespace ns_RobotModMenu_lambda_9b253986_operator_call {
extern "C" void* BuildABot_SelectionDirectionalExcludedMods_pTable;
extern "C" unsigned int BuildABot_SelectionDirectionalExcludedMods_uiSize;
extern "C" void* BuildABot_SelectionDirectionalExcludedMods_pTerminator;

class ExtraDataList;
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

class FirstObject {
public:
    virtual void* f00(); virtual void* f01(); virtual void* f02(); virtual void* f03();
    virtual void* f04(); virtual void* f05(); virtual void* f06(); virtual void* f07();
    virtual void* f08(); virtual void* f09(); virtual void* f10(); virtual void* f11();
    virtual void* f12(); virtual void* f13(); virtual void* f14(); virtual void* f15();
    virtual void* f16(); virtual void* f17(); virtual void* f18(); virtual void* f19();
    virtual void* f20(); virtual void* f21(); virtual void* f22(); virtual void* f23();
    virtual void* f24(); virtual void* f25(); virtual void* f26(); virtual void* f27();
    virtual void* f28(); virtual void* f29(); virtual TESForm* getExtra();
};

class SecondObject {
public:
    char pad0[0x100];
    ExtraDataList* m_extra;
};

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Entry {
    void* m_key;
    Entry* m_next;
};

struct CaptureFirst { FirstObject* object; };
struct CaptureSecond { SecondObject* object; };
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
    CaptureFirst* first;
    CaptureSecond* second;
    unsigned char* result;
    ModHolder* mod;
    KeywordHolder* keyword;
    BotHolder* bot;
    ForEachResult operator()(BGSMod::Attachment::Mod* apForm) const;
};

// src: PC_PDB_2019 0x140bae940
ForEachResult Lambda::operator()(BGSMod::Attachment::Mod* apForm) const
{
    ExtraDataList* extra = this->second->object->m_extra;
    TESForm* form = this->first->object->getExtra();
    bool usable = apForm->CanBeUsedOnForm(form, *extra);
    TESObjectMISC* loose = apForm->GetLooseMod();
    int ok = loose == this->mod->value
           && BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kModAssociation, apForm->m_keywordIndex) == this->keyword->value
           && !IsModListed(apForm)
           && (!this->bot->value || BuildABot_CanModBePlacedAtIdx(*apForm, this->bot->value->m_placementIndex));
    *this->result = (unsigned char)ok;
    return !(usable && *this->result) ? kContinue : kStop;
}
}   // namespace ns_RobotModMenu_lambda_9b253986_operator_call

// @f4 0x140baecd0
namespace ns_RobotModMenu_lambda_c1e4ca27_operator_call {
class BGSKeyword;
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
    void* head;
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
struct AttachPointChoice { void* object; BGSKeyword* keyword; };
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
    AttachPointChoice* attachPoints;
    unsigned capacity;
    unsigned arrayPadding;
    unsigned size;
    char selection[12];
    unsigned selectedIndex;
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
extern TESObjectREFR* pPlayer_2;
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
    RobotModMenu* menu;
    TESObjectREFR** robot;
    Mod** currentMod;
    TESBoundObject** object;
    int operator()(BGSConstructibleObject* apForm) const;
};
// src: PC_PDB_2019 0x140baecd0
int lambda_c1e4ca27d5152c1e28d8761040ead055::operator()(BGSConstructibleObject* apForm) const {
    BGSConstructibleObject* recipe = !apForm->IsDeleted() ? apForm : 0;
    TESForm* created = BGSConstructibleObject::CreatedItem(recipe);
    if (created && created->cFormType == 0x90) {
        Mod* mod = static_cast<Mod*>(recipe->pCreatedItem);
        if (mod && menu->selectedIndex < menu->size) {
            BGSKeyword* keyword = BGSKeyword_GetTypedKeywordByIndex(2, mod->attachPoint);
            if (keyword == menu->attachPoints[menu->selectedIndex].keyword) {
                bool passes = true;
                if (recipe->Conditions.head) {
                    menu->operations->SetDataForConditionCheck(menu);
                    ConditionCheckParams params(pPlayer_2, pPlayer_2, 0);
                    passes = recipe->Conditions.IsTrueForAllButFunction(params, 0x11c0);
                    ConditionCheckParams robotParams(*robot, *robot, 0);
                    passes = passes && recipe->Conditions.IsTrueForAllButFunction(robotParams, 0x11c0);
                    nsUIUtils_pModdedObject = 0;
                    nsUIUtils_pModdedInstanceData = 0;
                }
                if ((*currentMod && *currentMod == mod) ||
                    (passes && !IsExcludedMod(mod) && (!BuildABot_pCurrentModNode || BuildABot_CanModBePlacedAtIdx(*mod, BuildABot_pCurrentModNode->index)) &&
                     mod->CanBeUsedOnForm(*object, GetRobotExtraData(*robot)))) {
                    if (recipe->pRequiredItemA) {
                        unsigned char rank = BGSMod_Attachment_Mod_CalculateRankForPlayerMadeMod(**object, *mod);
                        do { BSTArray_Add_ExamineMenu(menu->ModChoiceArray, recipe, mod, 1); } while (--rank);
                    } else {
                        BSTArray_Add_ExamineMenu(menu->ModChoiceArray, recipe, mod, 1);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_c1e4ca27_operator_call

// @f4 0x140baef70
namespace ns_RobotModMenu_lambda_8feaaf77_operator_call {
int ExtraDataList_GetModRank(__int64);
__int64 TESObjectMISC_GetDefaultMod(__int64);
void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(__int64, __int64, int);

int RobotModMenu_lambda_8feaaf77_operator_call(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 ptr2;
    unsigned int value;
    unsigned int value2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    ptr = *(__int64*)obj2;
    ptr2 = *(__int64*)((char*)obj2 + 8);
    value = 0;
    again:
    if (ptr2 != 0) {
        value2 = ExtraDataList_GetModRank(*(__int64*)((char*)ptr2 + 0x18));
        ptr2 = *(__int64*)((char*)ptr2 + 0x10);
        value = value2;
        if (value2 == 0) goto again;
    }
    if (*(unsigned char*)((char*)ptr + 0x1a) == 35) {
        if (((unsigned char)((unsigned int)*(int*)((char*)ptr + 0x10) >> 7) & 1) != 0) {
            ptr3 = *(__int64*)obj;
            ptr4 = (__int64)(unsigned int)*(int*)((char*)ptr3 + 0x2e8) * 56 + *(__int64*)((char*)ptr3 + 0x2d0);
            if (*(__int64*)ptr4 == TESObjectMISC_GetDefaultMod(ptr)) {
                ptr5 = *(__int64*)obj;
                if (*(unsigned char*)((char*)((__int64)(unsigned int)*(int*)((char*)ptr5 + 0x2e8) * 56) + *(__int64*)((char*)ptr5 + 0x2d0) + 48) == value) {
                    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(ptr5, ptr, 1);
                    *(unsigned char*)*(__int64*)((char*)obj + 8) = 1;
                }
            }
        }
    }
    return (unsigned int)(unsigned char)(*(unsigned char*)*(__int64*)((char*)obj + 8) == 0);
}
}   // namespace ns_RobotModMenu_lambda_8feaaf77_operator_call

// @f4 0x140baf060
namespace ns_RobotModMenu_lambda_24e6f4dc_operator_call {
uint32_t ExtraDataList_GetModRank(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_24e6f4dc_operator_call(char* arg0, char* arg1)
{
    uint32_t result1 = ExtraDataList_GetModRank(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<uint32_t*>(value2) = result1;
    char* value3 = *reinterpret_cast<char**>(arg0);
    uint32_t value4 = *reinterpret_cast<uint32_t*>(value3);
    bool value5 = value4 <= 0;
    return value5;
}
}   // namespace ns_RobotModMenu_lambda_24e6f4dc_operator_call

// @f4 0x140baf0e0
namespace ns_RobotModMenu_lambda_fcd8abc5_operator_call {
// The script object whose name is looked up; only its name accessor is used here.
class ScriptObject
{
public:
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual const char* GetName();  // slot 0x3A
};

class BoundObject;

// A reference-counted handle (count at +8; slot 1 deletes it).
class ObjectHandle
{
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void Unk02();
    virtual void Unk03();
    virtual void* GetOwner();  // slot 0x04
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual BoundObject* FindBound(void* name);  // slot 0x2E

    long refCount;
};

// One registered pair in the manager's list.
struct BoundEntry
{
    BoundObject* bound;
    ScriptObject* object;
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
    void* unk10;
    void* unk18;
    void* entries;
};

class BindManager
{
public:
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual ObjectHandle* GetHandle();  // slot 0x33

    uint8_t unk008[0x440 - 0x8];
    BoundEntryArray boundList;
    uint8_t unk458[0x820 - 0x458];
    BoundMap boundMap;
};

struct BindSource
{
    uint8_t unk00[0x4C];
    uint8_t variant;
};

struct BindContext
{
    BindManager* manager;
    BindSource** source;
};

extern const char str_P[];
extern const char str_u_2[];
extern BindSource* BuildABot_pCurrentModNode;
extern void* TaskQueueInterface_pInstance;

void* NiAVObject_operator_new(size_t size);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
bool RobotModMenu_ShouldShowModSlot_uchar(BindManager* manager, ScriptObject* object, uint8_t variant);
bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(BoundMap* map, void* entries, uint32_t hash, BoundObject** key, BindSource** value, uint8_t* slot);
void BSTScatterTableBase_Rehash_BuildABot(BoundMap* map);
void TaskQueueInterface_QueueNodeAttach(void* registry, BoundObject* bound, void* owner, bool flagA, bool flagB);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, BoundObject* key, uint32_t seed);
void** BSFixedString_ctor_char(void** name, const char* text);
void BSFixedString_dtor(void** name);
void NiObjectNET_SetName_2(BoundObject* bound, void** name);
BoundObject* NiNode_ctor(void* memory, void* parent);

static inline void AddEntry(BoundEntryArray* list, BoundObject* bound, ScriptObject* object)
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
uint32_t RobotModMenu_lambda_fcd8abc5_operator_call(BindContext* context, ScriptObject* object)
{
    const char* name = object->GetName();
    const char* suffix = name;
    const char* cursor = name;
    for (int c = *cursor++; c; c = *cursor++)
    {
        if (c == '_')
            suffix = cursor;
    }

    ObjectHandle* handle = context->manager->GetHandle();
    if (!handle)
        return 1;
    _InterlockedIncrement(&handle->refCount);

    if (suffix && *suffix)
    {
        char path[0x104] = "\0";
        strcpy_s(path, 0x104, str_P);
        strcat_s(path, 0x104, suffix);

        uint8_t variant = 0;
        BindSource* source = *context->source;
        if (source && source->variant)
        {
            char number[0x104];
            variant = source->variant;
            BSsprintf_char_uint64(number, 0x104, str_u_2, source->variant);
            strcat_s(path, 0x104, number);
        }

        if (RobotModMenu_ShouldShowModSlot_uchar(context->manager, object, variant))
        {
            void* fixedName;
            BoundObject* bound = handle->FindBound(BSFixedString_ctor_char(&fixedName, path));
            BoundObject* boundKey = bound;
            BSFixedString_dtor(&fixedName);

            BoundEntryArray* list = &context->manager->boundList;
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
                    AddEntry(&context->manager->boundList, bound, object);
                    BoundMap* map = &context->manager->boundMap;
                    BindSource** sourceRef = context->source;
                    uint32_t hashValue;
                    BSCRC32_GenerateCRC_uint64(&hashValue, bound, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(map, map->entries, hash, &boundKey, sourceRef, &slot))
                        BSTScatterTableBase_Rehash_BuildABot(map);
                    if (!BuildABot_pCurrentModNode)
                        BuildABot_pCurrentModNode = *context->source;
                }
                else
                {
                    void* memory = NiAVObject_operator_new(0x140);
                    BoundObject* created = memory ? NiNode_ctor(memory, 0) : 0;
                    void* registry = TaskQueueInterface_pInstance;
                    TaskQueueInterface_QueueNodeAttach(registry, created, handle->GetOwner(), true, false);
                    void* createdName;
                    NiObjectNET_SetName_2(created, BSFixedString_ctor_char(&createdName, path));
                    BSFixedString_dtor(&createdName);
                    AddEntry(&context->manager->boundList, created, object);
                    BoundMap* map = &context->manager->boundMap;
                    BindSource** sourceRef = context->source;
                    BoundObject* key = created;
                    uint32_t hashValue;
                    BSCRC32_GenerateCRC_uint64(&hashValue, key, 0);
                    uint32_t hash = hashValue;
                    uint8_t slot;
                    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(map, map->entries, hash, &key, sourceRef, &slot))
                        BSTScatterTableBase_Rehash_BuildABot(map);
                    if (!BuildABot_pCurrentModNode)
                        BuildABot_pCurrentModNode = *context->source;
                }
            }
        }
    }

    if (!_InterlockedDecrement(&handle->refCount))
        handle->DeleteThis();
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_fcd8abc5_operator_call

// @f4 0x140baf510
namespace ns_RobotModMenu_lambda_6230ca1a_operator_call {
namespace BuildABot { class ModTreeNode; }

struct FilterClosure;
struct ModArena;

// The arena's storage allocator base has a non-trivial constructor.
struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    void* arenaStorage;
};
struct BSTObjectArenaScrapAlloc {};

template <class T, class A, unsigned N>
struct BSTObjectArena : BSTObjectArenaScrapAllocBase {
    T* firstBlock;
    T** tailLink;
    T* freeBlock;
    T* currentBlock;
    T* writeCursor;
    T* beginPtr;
    uint32_t count;
    BSTObjectArena() : firstBlock(nullptr), tailLink(&firstBlock), freeBlock(nullptr),
                       currentBlock(nullptr), writeCursor(nullptr), beginPtr(nullptr), count(0) {}
    ~BSTObjectArena();
};

typedef BSTObjectArena<BuildABot::ModTreeNode*, BSTObjectArenaScrapAlloc, 32> ModArenaT;

struct Outer {
    BuildABot::ModTreeNode** modNodeA;
    FilterClosure* filter;
};

struct ForEachModSlotLambda {
    void** pkeyword;
    ModArenaT* arena;
};

extern void* BuildABot_pModRootNode;
extern "C" void BuildABot_ForEachModSlot_lambda_dc889d73(void* aOwner, ForEachModSlotLambda* aCallback);
extern "C" void RobotModMenu_lambda_fcd8abc5_operator_call(FilterClosure* aFilter, void* apForm);

int RobotModMenu_lambda_6230ca1a_operator_call(Outer* aThis, void* apForm)
{
    void* pkeyword = apForm;
    *aThis->modNodeA = nullptr;

    ModArenaT arena;
    ForEachModSlotLambda forEachModSlot;
    forEachModSlot.pkeyword = &pkeyword;
    forEachModSlot.arena = &arena;
    BuildABot_ForEachModSlot_lambda_dc889d73(BuildABot_pModRootNode, &forEachModSlot);

    BuildABot::ModTreeNode** modNodeA = aThis->modNodeA;
    FilterClosure* filter = aThis->filter;
    BuildABot::ModTreeNode** it = arena.beginPtr;
    char* block = reinterpret_cast<char*>(arena.firstBlock);
    char* blockEnd = block + 0x100;
    uint32_t remaining = arena.count;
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
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_6230ca1a_operator_call

// @f4 0x140baf640
namespace ns_RobotModMenu_lambda_dc889d73_operator_call {
struct Item
{
    char pad00[0xc0];
    uint16_t id;                    // 0xc0
};

struct Obj
{
    char pad00[0x20];
    Item** data;          // 0x20
    uint32_t capacity;              // 0x28
    uint32_t pad2c;
    uint32_t size;                  // 0x30

    Item** begin() { return size == 0 ? 0 : data; }
    Item** end() { return size == 0 ? 0 : data + size; }
};

struct Segmented;

struct Ctx
{
    void** key;                     // 0x00
    Segmented* array;     // 0x08
};

void* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint32_t id);
int Find_BuildABot(Segmented* array, Obj** obj, Ctx** ctx);
Obj** BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(Segmented* array);

int RobotModMenu_lambda_dc889d73_operator_call(Ctx* ctx, Obj* obj)
{
    Ctx* scratch;
    void** key = ctx->key;
    Segmented* array = ctx->array;
    Obj* target = obj;
    Item** it = target->begin();
    Item** last = target->end();
    for (; it != last; ++it)
    {
        Item* item = *it;
        if (item && BGSKeyword_GetTypedKeywordByIndex(2, item->id) == *key && Find_BuildABot(array, &obj, &scratch) == -1)
        {
            Obj** slot = BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(array);
            if (slot)
                *slot = target;
        }
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_dc889d73_operator_call

// @f4 0x140baf710
namespace ns_RobotModMenu_lambda_8ec9fe3a_operator_call {
void RobotModMenu_lambda_fcd8abc5_operator_call(char*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_8ec9fe3a_operator_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>(value1) = arg1;
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value4 = *reinterpret_cast<char**>(value2);
    RobotModMenu_lambda_fcd8abc5_operator_call(value3, value4);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_8ec9fe3a_operator_call

// @f4 0x140baf760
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
        void* rax = BGSKeyword_GetTypedKeywordByIndex(2, v);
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
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_e93a25ee_operator_call

// @f4 0x140bb0180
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

    ObjectInterface* pInterface;  // +0x00
    unsigned int Flags;           // +0x08
    void* pObject;                // +0x10
    void* tail;                   // +0x18

    Value() : pInterface(0), Flags(0) {}
    Value(const char* text) : pInterface(0), Flags(6), pObject((void*)text) {}
};

} // namespace GFx
} // namespace Scaleform

class BGSKeyword {
    unsigned char pad[0x1a];
public:
    unsigned char formType;  // +0x1a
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
    if (apObj->formType == 4 && (pArray->Flags & 0x8f) == 9)
    {
    Scaleform::GFx::Value tmpObj;
    Scaleform_GFx_Movie_CreateObject(((GFxState*)pState)->pfn, &tmpObj, 0, 0, 0);

    Scaleform::GFx::Value arg(apObj->GetDisplayName());
    tmpObj.pInterface->SetMember(tmpObj.pObject, "text", arg, (tmpObj.Flags & 0x8f) == 0xa);
    if (((uint8_t)(arg.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)arg.pInterface)->ObjectRelease(&arg, arg.pObject);

    pArray->pInterface->PushBack(pArray->pObject, tmpObj);
    if (((uint8_t)(tmpObj.Flags >> 6) & 1) != 0)
        ((Scaleform::GFx::Value::ObjectInterface*)tmpObj.pInterface)->ObjectRelease(&tmpObj, tmpObj.pObject);

    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_4b98dd3b_operator_call

// @f4 0x140bb02a0
namespace ns_RobotModMenu_lambda_fec4ffef_operator_call {
uint8_t FavoritesManager_IsComponentFavorite(char*, char*);
void FavoritesManager_ToggleComponentFavorite(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_fec4ffef_operator_call(char* arg0, char* arg1)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
    char* value2 = *reinterpret_cast<char**>(arg1);
    uint8_t result3 = FavoritesManager_IsComponentFavorite(value1, value2);
    if (result3 == 0) {
        char* value4 = *reinterpret_cast<char**>(arg1);
        char* value5 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
        FavoritesManager_ToggleComponentFavorite(value5, value4);
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_fec4ffef_operator_call

// @f4 0x140bb02e0
namespace ns_RobotModMenu_lambda_fec4ffef_helper_func_cdecl {
uint8_t FavoritesManager_IsComponentFavorite(char*, char*);
void FavoritesManager_ToggleComponentFavorite(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_fec4ffef_helper_func_cdecl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* value2 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
    uint8_t result3 = FavoritesManager_IsComponentFavorite(value2, value1);
    if (result3 == 0) {
        char* value4 = BSTSingletonSDMBase_pinstanceS_FavoritesManager;
        FavoritesManager_ToggleComponentFavorite(value4, value1);
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_fec4ffef_helper_func_cdecl

// @f4 0x140bb0340
namespace ns_RobotModMenu_lambda_573cf02c_operator_call {
char* BGSConstructibleObject_FindRecipe(char*);
void BSTArray_Add_ExamineMenu(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_573cf02c_operator_call(char* arg0, char* arg1, uint8_t arg2)
{
    char* result1 = BGSConstructibleObject_FindRecipe(arg1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    BSTArray_Add_ExamineMenu(value2, result1, arg1, arg2);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_573cf02c_operator_call

// @f4 0x140bb03a0
namespace ns_RobotModMenu_lambda_797c9c56_operator_call {
void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(char*, char*, uint32_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t RobotModMenu_lambda_797c9c56_operator_call(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    char* value2 = *reinterpret_cast<char**>(arg0);
    char* value3 = *reinterpret_cast<char**>(arg1);
    WorkbenchMenuBase_RemoveItemFromWorkshopContainers(value2, value3, value1);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_797c9c56_operator_call

// @f4 0x140bb03e0
namespace ns_RobotModMenu_lambda_20e1d13f_operator_call {
struct Target;
void WorkbenchMenuBase_QueueCraftingComponent(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int RobotModMenu_lambda_20e1d13f_operator_call(Target** slot)
{
    WorkbenchMenuBase_QueueCraftingComponent(*slot);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_20e1d13f_operator_call

// @f4 0x140bb0420
namespace ns_RobotModMenu_lambda_ffce3b7b_operator_call {
struct vc0 {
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
    virtual unsigned char s69(__int64);
};

__int64 BGSKeyword_GetDisplayName(__int64);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(__int64, __int64, __int64);
void Scaleform_GFx_Value_ObjectInterface_PushBack(__int64, __int64, __int64);
void Scaleform_GFx_Value_ObjectInterface_SetMember(__int64, __int64, __int64, __int64, unsigned char);
void Scaleform_GFx_Movie_CreateObject(__int64, __int64, int, int, int);

int RobotModMenu_lambda_ffce3b7b_operator_call(__int64 a0, __int64 a1)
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
    __int64 v1071;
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
    v1006 = (__int64)((__int64)(a0));
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1008 = (__int64)((__int64)(a1));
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
    v1071 = (__int64)BGSKeyword_GetDisplayName((__int64)(v1066));
    v1080 = (__int64)(*(__int64*)((char*)(v1006) + 8));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1071);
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
    v1126 = (unsigned char)((vc0*)(v1119))->s69((__int64)(v1120));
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

// @f4 0x140bb0a60
namespace ns_RobotModMenu_lambda_8f600430_operator_call {
class TESForm;
class TBO_InstanceData;
class Actor;
class BGSDamageType;

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
};

class BGSEntryPoint {
public:
    enum ENTRY_POINT : int { ENTRY_POINT_DUMMY = 0x5d };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

class ActorValue {
public:
    char pad0[0xa8];
    void* damageType;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace InventoryUserUIUtils {
    unsigned int GetDamageTypePosition(BGSDamageType const*);
}

struct RefCounted {
    virtual void Release(int flags) = 0;
    long refCount;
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
    RefCounted* ref;
};

extern "C" {
    extern void* pPlayer_2;
    extern float real_3f800000;
}

// src: PC_PDB_2019 0x140bb0a60
int RobotModMenu_lambda_8f600430_operator_call(Source* source, Target* target, int amount)
{
    State state;
    ((BGSObjectInstance*)&state)->BGSObjectInstance::BGSObjectInstance((TESForm*)target, 0);

    float factor = real_3f800000;
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::ENTRY_POINT_DUMMY,
                                    (Actor*)pPlayer_2, source->unk00,
                                    &state, 0ULL, &factor);

    float value = (float)amount * (*source->unk08) * factor;
    void* compared = target->damageType;
    void* singletonField = ((ActorValue*)&BSTSingletonImplicit<ActorValue>::QInstance())->damageType;
    if (compared == singletonField)
        value += *source->unk10;

    unsigned int damagePos = InventoryUserUIUtils::GetDamageTypePosition((BGSDamageType const*)target);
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
            groups[groupIndex].entries[found].value += value;
    }

    if (state.ref)
    {
        RefCounted* ref = state.ref;
        if (_InterlockedDecrement(&ref->refCount) == 0)
            ref->Release(1);
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_8f600430_operator_call

// @f4 0x140bb0cd0
namespace ns_RobotModMenu_lambda_d99ea263_operator_call {
struct ItemOwner;

struct ItemForm {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    uint32_t flags;

    bool IsSkipped() const { return (flags >> 15) & 1; }

    ItemOwner* EffectSetting_GetResistanceVariable();
};

struct ItemEntry {
    float value;
    uint32_t unk04;
    void* unk08;
    ItemForm* form;

    float EffectItem_GetMagnitude();
};

void BGSEntryPoint_HandleEntryPoint(int entryPoint, void* perkOwner, ...);
uint32_t InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(ItemOwner* owner);

extern void* pPlayer_2;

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

    int RobotModMenu_lambda_d99ea263_operator_call(ItemEntry& entry);
};

int SumValuesFunctor::RobotModMenu_lambda_d99ea263_operator_call(ItemEntry& entry)
{
    ItemForm* form = entry.form;
    if (form && !form->IsSkipped()) {
        ItemOwner* owner = form->EffectSetting_GetResistanceVariable();
        float value = entry.EffectItem_GetMagnitude();
        BGSEntryPoint_HandleEntryPoint(0x1d, pPlayer_2, unk00, unk08, &value);
        if (owner && value > 0.0f) {
            uint32_t key = InventoryUserUIUtils_GetDamageTypePosition_ActorValueInfo(owner);
            ValuePairArray& pairs = groups[*groupIndex].pairs;
            uint32_t index = 0xFFFFFFFF;
            for (uint32_t i = 0; i < pairs.size && index == 0xFFFFFFFF; ++i) {
                if (key == static_cast<ValuePair*>(pairs.data)[i].key)
                    index = i;
            }
            if (index != 0xFFFFFFFF)
                static_cast<ValuePair*>(pairs.data)[index].value += value;
        }
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_d99ea263_operator_call

// @f4 0x140bb0df0
namespace ns_RobotModMenu_lambda_d1db0db0_operator_call {
extern "C" void* BGSConstructibleObject_FindRecipe(void* self);
extern "C" void BSTArray_Add_ExamineMenu(void* self, void* a, void* b, uint8_t c);

extern "C" int RobotModMenu_lambda_d1db0db0_operator_call(void** self, void* arg, uint8_t flag)
{
    void* result = BGSConstructibleObject_FindRecipe(arg);
    BSTArray_Add_ExamineMenu(*self, result, arg, flag);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_d1db0db0_operator_call

// @f4 0x140bb0e50
namespace ns_RobotModMenu_lambda_e45f1b26_operator_call {
// src: PC_PDB_2019 0x140bb0e50

class TESForm;

namespace BSContainer {
    enum ForEachResult {
        kContinue = 1,
        kStop = 0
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
    return BSContainer::kContinue;
}
}   // namespace ns_RobotModMenu_lambda_e45f1b26_operator_call

// @f4 0x140bb1030
namespace ns_RobotModMenu_lambda_7d21b1b7_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool RobotModMenu_lambda_7d21b1b7_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_RobotModMenu_lambda_7d21b1b7_operator_call

// @f4 0x140bb10b0
namespace ns_RobotModMenu_lambda_3c462fb5_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_3c462fb5_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_3c462fb5_operator_call

// @f4 0x140bb1130
namespace ns_RobotModMenu_lambda_d9ecb120_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_d9ecb120_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_d9ecb120_operator_call

// @f4 0x140bb11b0
namespace ns_RobotModMenu_lambda_bc704773_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_bc704773_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_bc704773_operator_call

// @f4 0x140bb1230
namespace ns_RobotModMenu_lambda_719a34a9_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool RobotModMenu_lambda_719a34a9_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_RobotModMenu_lambda_719a34a9_operator_call

// @f4 0x140bb12c0
namespace ns_RobotModMenu_lambda_0ad667b0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RobotModMenu_lambda_0ad667b0_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RobotModMenu_lambda_0ad667b0_operator_call

// @f4 0x140bb1310
namespace ns_RobotModMenu_lambda_0ad667b0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RobotModMenu_lambda_0ad667b0_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RobotModMenu_lambda_0ad667b0_helper_func_cdecl

// @f4 0x140bb1370
namespace ns_RobotModMenu_lambda_739b0492_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool RobotModMenu_lambda_739b0492_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_RobotModMenu_lambda_739b0492_operator_call

// @f4 0x140bb13c0
namespace ns_RobotModMenu_lambda_739b0492_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool RobotModMenu_lambda_739b0492_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_RobotModMenu_lambda_739b0492_helper_func_cdecl

// @f4 0x140bb1420
namespace ns_RobotModMenu_lambda_6352efa1_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool RobotModMenu_lambda_6352efa1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_6352efa1_operator_call

// @f4 0x140bb1440
namespace ns_RobotModMenu_lambda_6352efa1_helper_func_cdecl {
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
}   // namespace ns_RobotModMenu_lambda_6352efa1_helper_func_cdecl

// @f4 0x140bb1470
namespace ns_RobotModMenu_lambda_d9761a68_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool RobotModMenu_lambda_d9761a68_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_d9761a68_operator_call

// @f4 0x140bb1490
namespace ns_RobotModMenu_lambda_d9761a68_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool RobotModMenu_lambda_d9761a68_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, sink);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_d9761a68_helper_func_cdecl

// @f4 0x140bb14e0
namespace ns_RobotModMenu_lambda_b34ab00b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool RobotModMenu_lambda_b34ab00b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_b34ab00b_operator_call

// @f4 0x140bb1500
namespace ns_RobotModMenu_lambda_b34ab00b_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool RobotModMenu_lambda_b34ab00b_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_RobotModMenu_lambda_b34ab00b_helper_func_cdecl

// @f4 0x140bb1570
namespace ns_RobotModMenu_lambda_cbb9c49b_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int RobotModMenu_lambda_cbb9c49b_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_cbb9c49b_operator_call

// @f4 0x140bb15b0
namespace ns_RobotModMenu_lambda_7cbc54c5_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int RobotModMenu_lambda_7cbc54c5_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_7cbc54c5_operator_call

// @f4 0x140bb15f0
namespace ns_RobotModMenu_lambda_95a4d168_operator_call {
extern "C" uint32_t BuildABot_ForEachModSlot_lambda_7eea1bc8(void* self, void* param);

struct RobotModMenu_lambda_95a4d168_operator_call_Struct {
    uint32_t* unk00;
    void* unk08;
};

extern "C" uint32_t RobotModMenu_lambda_95a4d168_operator_call(RobotModMenu_lambda_95a4d168_operator_call_Struct* self, void* param)
{
    if (param != nullptr) {
        uint32_t result = BuildABot_ForEachModSlot_lambda_7eea1bc8(param, self->unk08);
        *self->unk00 = result;
        return *self->unk00;
    }
    return *self->unk00;
}
}   // namespace ns_RobotModMenu_lambda_95a4d168_operator_call

// @f4 0x140bb1640
namespace ns_RobotModMenu_lambda_9291efe4_operator_call {
// RobotModMenu_lambda_7a8aad27_operator_call is the shared helper this method delegates to.
void RobotModMenu_lambda_7a8aad27_operator_call(void* a1, void* a2);

// Stand-in for the object that owns this method; the first member is the
// delegate target passed to RobotModMenu_lambda_7a8aad27_operator_call.
class StandIn {
public:
    int RobotModMenu_lambda_9291efe4_operator_call(void* a2);

    void* target;
};

int StandIn::RobotModMenu_lambda_9291efe4_operator_call(void* a2) {
    if (a2) {
        RobotModMenu_lambda_7a8aad27_operator_call(target, a2);
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_9291efe4_operator_call

// @f4 0x140bb16f0
namespace ns_RobotModMenu_lambda_39a87ef5_operator_call {
extern "C" {
    void RobotModMenu_lambda_6541e57d_operator_call(void* param_rcx);
}

int32_t RobotModMenu_lambda_39a87ef5_operator_call(void* param_rcx, void* param_rdx)
{
    if (param_rdx != nullptr)
    {
        void* val = *(void**)param_rcx;
        RobotModMenu_lambda_6541e57d_operator_call(val);
    }

    return 1;
}
}   // namespace ns_RobotModMenu_lambda_39a87ef5_operator_call

// @f4 0x140bb17b0
namespace ns_RobotModMenu_lambda_8eacac76_operator_call {
extern "C" uint32_t BuildABot_ForEachModSlot_lambda_dc889d73(void* self, void* param);

struct RobotModMenu_lambda_95a4d168_operator_call_Struct {
    uint32_t* unk00;
    void* unk08;
};

extern "C" uint32_t RobotModMenu_lambda_8eacac76_operator_call(RobotModMenu_lambda_95a4d168_operator_call_Struct* self, void* param)
{
    if (param != nullptr) {
        uint32_t result = BuildABot_ForEachModSlot_lambda_dc889d73(param, self->unk08);
        *self->unk00 = result;
        return *self->unk00;
    }
    return *self->unk00;
}
}   // namespace ns_RobotModMenu_lambda_8eacac76_operator_call

// @f4 0x140bb1870
namespace ns_RobotModMenu_lambda_8c5fcc8b_operator_call {
struct Obj {
    uint8_t* flag;
    void** p08;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct Arg3 {
    uint8_t unk00[0x04];
    uint8_t b04;
    uint8_t unk05;
    uint8_t b06;
};

extern void* BGSConstructibleObject_FindRecipe(Arg2* a2);
extern void BSTArray_Add_ExamineMenu(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int RobotModMenu_lambda_8c5fcc8b_operator_call(Obj* obj, Arg2* a2, Arg3* a3) {
    if (a3->b06 == 0 && (*obj->flag == 0 || !a2->HasBit7())) {
        uint8_t b = a3->b04;
        void** p08 = obj->p08;
        void* r = BGSConstructibleObject_FindRecipe(a2);
        BSTArray_Add_ExamineMenu(*p08, r, a2, b);
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_8c5fcc8b_operator_call

// @f4 0x140bb1960
namespace ns_RobotModMenu_lambda_19891e11_operator_call {
struct Obj {
    uint8_t* flag;
    void** p08;
};

struct Arg2 {
    uint8_t unk00[0x10];
    uint32_t unk_bits : 7;
    uint32_t bit7 : 1;

    bool HasBit7() const { return bit7 != 0; }
};

struct Arg3 {
    uint8_t unk00[0x04];
    uint8_t b04;
    uint8_t unk05;
    uint8_t b06;
};

extern void* BGSConstructibleObject_FindRecipe(Arg2* a2);
extern void BSTArray_Add_ExamineMenu(void* p, void* r, Arg2* a2, uint8_t b04);

// src: reasoned from disassembly
int RobotModMenu_lambda_19891e11_operator_call(Obj* obj, Arg2* a2, Arg3* a3) {
    if (a3->b06 == 0 && (*obj->flag == 0 || !a2->HasBit7())) {
        uint8_t b = a3->b04;
        void** p08 = obj->p08;
        void* r = BGSConstructibleObject_FindRecipe(a2);
        BSTArray_Add_ExamineMenu(*p08, r, a2, b);
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_19891e11_operator_call

// @f4 0x140bb1a50
namespace ns_RobotModMenu_lambda_9df4f32c_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int RobotModMenu_lambda_9df4f32c_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_9df4f32c_operator_call

// @f4 0x140bb1aa0
namespace ns_RobotModMenu_lambda_42dfe06b_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t RobotModMenu_lambda_3e9a314c_operator_call(Target* target, LookupForm* form, bool option, uint8_t);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = RobotModMenu_lambda_3e9a314c_operator_call(target, form, entry->unk04, entry->unk05);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t RobotModMenu_lambda_42dfe06b_operator_call(const Entry* entry);
};

int32_t EntryVisitor::RobotModMenu_lambda_42dfe06b_operator_call(const Entry* entry)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace ns_RobotModMenu_lambda_42dfe06b_operator_call

// @f4 0x140bb1b30
namespace ns_RobotModMenu_lambda_3a1663c6_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int RobotModMenu_lambda_8c5fcc8b_operator_call(void* object, void* found, uint32_t* source);

int RobotModMenu_lambda_3a1663c6_operator_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return RobotModMenu_lambda_8c5fcc8b_operator_call(*object, found, source);
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_3a1663c6_operator_call

// @f4 0x140bb1b90
namespace ns_RobotModMenu_lambda_c3fe7db8_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(int id);
int RobotModMenu_lambda_19891e11_operator_call(void* a, void* b, int* c);

int RobotModMenu_lambda_c3fe7db8_operator_call(void** a, int* b) {
    void* p = BGSObjectInstanceExtra_GetModFromID(*b);
    if (p) {
        return RobotModMenu_lambda_19891e11_operator_call(*a, p, b);
    }
    return 1;
}
}   // namespace ns_RobotModMenu_lambda_c3fe7db8_operator_call

// @f4 0x140bb1be0
namespace ns_BSTArray_Add_RobotModMenu {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t uiAlloc, uint32_t uiElemSize);
extern void WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment_2(void* pDst, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5);

struct BSTArrayAllocatorFunctor {
    void* vftable;
    void* m_pArray;
};

struct Array {
    void* m_o0;
    uint32_t m_o8;
    uint8_t m_oC[0x4];
    uint8_t m_o10[0x8];
};

uint32_t BSTArray_Add_RobotModMenu(Array* pThis, void* pArg2, void* pArg3, uint8_t uArg4, uint8_t uArg5) {
    BSTArrayAllocatorFunctor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_pArray = pThis;

    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o10, &functor, pThis->m_o8, 0x38);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if (idx != 0xFFFFFFFFu) {
        void* pElem = reinterpret_cast<uint8_t*>(pThis->m_o0) + static_cast<size_t>(idx) * 0x38;
        if (pElem != nullptr) {
            WorkbenchMenuBase_ModChoiceData_ctor_BGSConstructibleObject_BGSMod_Attachment_2(pElem, pArg2, pArg3, uArg4, uArg5);
        }
    }

    return idx;
}
}   // namespace ns_BSTArray_Add_RobotModMenu

// @f4 0x140bb1c80
namespace ns_BSTArray_Add_TESObjectWEAP {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_TESObjectWEAP(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESObjectWEAP

// @f4 0x140bb1d40
namespace ns_BSTArray_ConstructItems_BSTTuple_RobotModMenu {
class ScrapHeap;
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
    Entry* next = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSTTuple_RobotModMenu

// @f4 0x140bb1ec0
namespace ns_Find_ActorCPMEvent_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_ActorCPMEvent_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_ActorCPMEvent_ArrayEqualFunctor

// @f4 0x140bb1f10
namespace ns_Find_BSTEventSink_ActorCPMEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_ActorCPMEvent(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_ActorCPMEvent

// @f4 0x140bb1f60
namespace ns_Find_BuildABot {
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
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_BuildABot

// @f4 0x140bb20d0
namespace ns_Find_lambda_e510a0a6 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x28];
    uint8_t key;
};

struct Collection
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Key
{
    void* value;
    uint8_t key;
};

int Find_lambda_e510a0a6(Collection* object, Key* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_lambda_e510a0a6

// @f4 0x140bb2130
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

// @f4 0x140bb21b0
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_bool {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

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

// @f4 0x140bb2250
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

// @f4 0x140bb22d0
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

// @f4 0x140bb2370
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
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
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = RobotModMenu_lambda_1b9e4786_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786

// @f4 0x140bb23e0
namespace ns_BGSInventoryList_ForEach_lambda_1b9e4786 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_1b9e4786(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_1b9e4786(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_1b9e4786

// @f4 0x140bb2430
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

uint32_t ObjectArray::BSTArray_ForEach_lambda_39a87ef5(ObjectArray* target)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            RobotModMenu_lambda_6541e57d_operator_call(*(void**)target, item);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_39a87ef5

// @f4 0x140bb2490
namespace ns_BSTArray_ForEach_lambda_5eb30346 {
struct VisitedItemb2490;

// The visitor call for one element; it returns 1 to go on.
int RobotModMenu_lambda_5eb30346_operator_call(void* a_visitor, VisitedItemb2490** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArrayb2490
{
	void*               unk00;       // 00
	VisitedItemb2490**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItemb2490** begin() { return empty() ? 0 : m_data; }
	VisitedItemb2490** end() { return empty() ? 0 : m_data + m_size; }

	int BSTArray_ForEach_lambda_5eb30346(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArrayb2490::BSTArray_ForEach_lambda_5eb30346(void* a_visitor)
{
	int result = 1;
	for (VisitedItemb2490*& item : *this) {
		result = RobotModMenu_lambda_5eb30346_operator_call(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_5eb30346

// @f4 0x140bb2500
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
uint32_t BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_69949924(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = RobotModMenu_lambda_69949924_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_TESBoundObject_BSTArrayHeapAllocator_ForEach_lambda_69949924

// @f4 0x140bb2570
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
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_fec4ffef

// @f4 0x140bb25f0
namespace ns_BSTArray_ForEach_lambda_797c9c56 {
struct Entry
{
    uint64_t first;
    uint32_t second;
};

struct EntryArray
{
    uint8_t unknown000[0x8];
    Entry* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void WorkbenchMenuBase_RemoveItemFromWorkshopContainers(uint64_t owner, uint64_t value, uint32_t code);

uint32_t BSTArray_ForEach_lambda_797c9c56(const EntryArray* array, const uint64_t* owner)
{
    uint32_t count = array->count;
    Entry* last = 0;
    Entry* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
        WorkbenchMenuBase_RemoveItemFromWorkshopContainers(*owner, entry->first, entry->second);
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_797c9c56

// @f4 0x140bb2650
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
uint32_t BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = RobotModMenu_lambda_8dff298f_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f

// @f4 0x140bb26c0
namespace ns_BSTArray_ForEach_lambda_8eacac76 {
struct Node {
    uint8_t x;
};

int BuildABot_ForEachModSlot_lambda_dc889d73(Node* node, void* arg);

struct Ctx {
    int* result;
    void* arg;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class Holder {
public:
    int Process(Ctx* ctx);

    NodeArray nodes;
};

int Holder::Process(Ctx* ctx)
{
    int result = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = BuildABot_ForEachModSlot_lambda_dc889d73(node, ctx->arg);
            *ctx->result = v;
        }
        result = *ctx->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_8eacac76

// @f4 0x140bb2740
namespace ns_BSTObjectArena_ForEach_BuildABot {
struct ChunkedQueue
{
    uint64_t unk00;
    uint8_t* chunk;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** cursor;
    uint32_t remaining;
};

struct Context
{
    void** unk00;
    void* unk08;
    void** unk10;
};

void RobotModMenu_lambda_fcd8abc5_operator_call(void* a, void* b);

int BSTObjectArena_ForEach_BuildABot(ChunkedQueue* queue, Context* context)
{
    uint8_t* chunk = queue->chunk;
    void** cursor = queue->cursor;
    uint32_t remaining = queue->remaining;
    uint8_t* chunkEnd = chunk + 0x100;

    while (remaining != 0)
    {
        --remaining;
        *context->unk00 = *cursor;
        RobotModMenu_lambda_fcd8abc5_operator_call(context->unk08, *context->unk10);
        ++cursor;
        if ((uint8_t*)cursor >= chunkEnd)
        {
            chunk = *(uint8_t**)(chunk + 0x100);
            if (chunk != 0)
            {
                cursor = (void**)chunk;
                chunkEnd = chunk + 0x100;
            }
        }
    }

    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_BuildABot

// @f4 0x140bb27e0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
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
uint32_t BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = RobotModMenu_lambda_8feaaf77_operator_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77

// @f4 0x140bb2850
namespace ns_BGSInventoryList_ForEach_lambda_8feaaf77 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_8feaaf77(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_8feaaf77(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_8feaaf77(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_8feaaf77

// @f4 0x140bb28a0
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

uint32_t ObjectArray::BSTArray_ForEach_lambda_9291efe4(ObjectArray* target)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            RobotModMenu_lambda_7a8aad27_operator_call(*(void**)target, item);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_9291efe4

// @f4 0x140bb2900
namespace ns_BSTArray_ForEach_lambda_95a4d168 {
struct Node {
    uint8_t data;
};

int BuildABot_ForEachModSlot_lambda_7eea1bc8(Node* node, void* arg);

struct Ctx {
    int* result;
    void* arg;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class Holder {
public:
    int Run(Ctx* ctx);

    NodeArray nodes;
};

int Holder::Run(Ctx* ctx)
{
    int r = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = BuildABot_ForEachModSlot_lambda_7eea1bc8(node, ctx->arg);
            *ctx->result = v;
        }
        r = *ctx->result;
        if (r != 1)
            break;
    }
    return r;
}
}   // namespace ns_BSTArray_ForEach_lambda_95a4d168

// @f4 0x140bb2980
namespace ns_BSTArray_ForEach_lambda_b2d2a9ef {
struct Entry
{
    Entry(const Entry& other) throw() : first(other.first), second(other.second) {}
    void* first;
    void* second;
};

int RobotModMenu_lambda_b2d2a9ef_operator_call(void* visitor, Entry entry);

struct EntryList
{
    Entry* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

// Visits every entry; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_lambda_b2d2a9ef(EntryList* list, void* visitor)
{
    Entry* it = list->begin();
    Entry* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = RobotModMenu_lambda_b2d2a9ef_operator_call(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b2d2a9ef

// @f4 0x140bb2a10
namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_d99ea263 {
struct InventoryEntry;
struct InventoryVisitor;

int32_t RobotModMenu_lambda_d99ea263_operator_call(InventoryVisitor* visitor, InventoryEntry* entry);

struct InventoryEntries
{
    InventoryEntry** entries;
    void* allocator;
    uint32_t count;

    InventoryEntry** GetIterator(uint32_t index) const
    {
        InventoryEntry** position = 0;
        if (count)
            position = entries + index;
        return position;
    }
};

int32_t BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_d99ea263(const InventoryEntries* inventory, InventoryVisitor* visitor)
{
    InventoryEntry** current = inventory->GetIterator(0);
    InventoryEntry** end = inventory->GetIterator(inventory->count);

    int32_t result = 1;
    for (; current != end; ++current)
    {
        result = RobotModMenu_lambda_d99ea263_operator_call(visitor, *current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EffectItem_BSTArrayHeapAllocator_ForEach_lambda_d99ea263

// @f4 0x140bb2a80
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
    void* data;
};

struct Functor
{
    Keyword** match;
    Arena* arena;
    SegmentedArray* list;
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
        void* typed = BGSKeyword_GetTypedKeywordByIndex(2, keyword->index);
        if (typed != *functor->match)
            continue;
        SegmentedArray* list = functor->list;
        Arena* arena = functor->arena;
        void* found;
        if (Find_BuildABot(arena, list, &found) != -1)
            continue;
        Node* node = BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(arena);
        if (node != 0)
            node->value = list->first;
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_e93a25ee

// @f4 0x140bb2b30
namespace ns_ActorValue_ForEachActorValue_lambda_544ecaf4 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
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
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!RobotModMenu_lambda_544ecaf4_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_544ecaf4

// @f4 0x140bb2c10
namespace ns_ActorValue_ForEachActorValue_lambda_5d7d6ba5 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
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
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!RobotModMenu_lambda_5d7d6ba5_operator_call(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace ns_ActorValue_ForEachActorValue_lambda_5d7d6ba5

// @f4 0x140bb2cf0
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_573cf02c {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_573cf02c(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_573cf02c

// @f4 0x140bb2d20
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_d1db0db0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_d1db0db0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_d1db0db0

// @f4 0x140bb2d50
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
void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3e9a314c(BGSObjectInstanceExtra* apThis, AttachmentIndexRankFunctor* apFunctor, bool abIgnoreCollections)
{
    IndexRankAdapter adapter;
    adapter.pbIgnoreCollections = &abIgnoreCollections;
    adapter.pFunctor = apFunctor;

    IndexRankAdapter* pAdapter = &adapter;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(apThis, pAdapter);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_3e9a314c

// @f4 0x140bb2d80
namespace ns_BuildABot_ForEachAvailableMod_lambda_6541e57d {
struct ObjectArray
{
    uint8_t unknown000[0x20];
    void** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

extern "C" void RobotModMenu_lambda_6541e57d_operator_call(void* object, void* item);

void BuildABot_ForEachAvailableMod_lambda_6541e57d(ObjectArray* array, void* object)
{
    if (array)
    {
        void** begin = array->count == 0 ? 0 : array->data;
        void** end = array->count == 0 ? 0 : array->data + array->count;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                RobotModMenu_lambda_6541e57d_operator_call(object, *item);
        }
    }
}
}   // namespace ns_BuildABot_ForEachAvailableMod_lambda_6541e57d

// @f4 0x140bb2de0
namespace ns_BuildABot_ForEachAvailableMod_lambda_7a8aad27 {
struct ObjectArray
{
    uint8_t unknown000[0x20];
    void** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

extern "C" void RobotModMenu_lambda_7a8aad27_operator_call(void* object, void* item);

void BuildABot_ForEachAvailableMod_lambda_7a8aad27(ObjectArray* array, void* object)
{
    if (array)
    {
        void** begin = array->count == 0 ? 0 : array->data;
        void** end = array->count == 0 ? 0 : array->data + array->count;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                RobotModMenu_lambda_7a8aad27_operator_call(object, *item);
        }
    }
}
}   // namespace ns_BuildABot_ForEachAvailableMod_lambda_7a8aad27

// @f4 0x140bb2e40
namespace ns_TESContainer_ForEachContainerObject_lambda_95d881d9 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t RobotModMenu_lambda_8feaaf77_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = RobotModMenu_lambda_8feaaf77_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_95d881d9(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_95d881d9

// @f4 0x140bb2ed0
namespace ns_TESContainer_ForEachContainerObject_lambda_dc8f9f4f {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t RobotModMenu_lambda_1b9e4786_operator_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = RobotModMenu_lambda_1b9e4786_operator_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_lambda_dc8f9f4f(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_dc8f9f4f

// @f4 0x140bb2f90
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_8dff298f {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f(void* target, Output* output);
void RobotModMenu_lambda_8dff298f_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_8dff298f(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_8dff298f(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        RobotModMenu_lambda_8dff298f_operator_call(output, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_8dff298f

// @f4 0x140bb3040
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc {
unsigned int ExtraDataList_GetModRank(void* a_data);

// A list node: the next node at +0x10, its data at +0x18.
struct Nodeb3040
{
	void*      unk00;   // 00
	void*      unk08;   // 08
	Nodeb3040* m_next;  // 10
	void*      m_data;  // 18
};

// A list whose first node is at +8.
struct Listb3040
{
	void*      unk00;   // 00
	Nodeb3040* m_head;  // 08

	int BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc(unsigned int** a_out);
};

// Stores ExtraDataList_GetModRank of each node's data through a_out in turn, going on while it is 0; returns 1 when every
// value was 0 (or the list is empty), else 0.
int Listb3040::BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc(unsigned int** a_out)
{
	int result = 1;
	Nodeb3040* node = m_head;
	while (result == 1 && node) {
		**a_out = ExtraDataList_GetModRank(node->m_data);
		node = node->m_next;
		result = **a_out <= 0;
	}
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_24e6f4dc

// @f4 0x140bb3100
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b253986 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int RobotModMenu_lambda_9b253986_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_9b253986(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && RobotModMenu_lambda_9b253986_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b253986

// @f4 0x140bb3170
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

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int RobotModMenu_lambda_544ecaf4_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_b556681e(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (RobotModMenu_lambda_544ecaf4_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_b556681e

// @f4 0x140bb3200
namespace ns_TESDataHandler_ForEachFormOfType_lambda_c1e4ca27 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int RobotModMenu_lambda_c1e4ca27_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_c1e4ca27(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && RobotModMenu_lambda_c1e4ca27_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_c1e4ca27

// @f4 0x140bb3270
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

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int RobotModMenu_lambda_5d7d6ba5_operator_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_lambda_c283e4a1(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (RobotModMenu_lambda_5d7d6ba5_operator_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_c283e4a1

// @f4 0x140bb3300
namespace ns_BGSListForm_ForEachInList_lambda_6230ca1a {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t RobotModMenu_lambda_6230ca1a_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList_lambda_6230ca1a(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!RobotModMenu_lambda_6230ca1a_operator_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_6230ca1a

// @f4 0x140bb3360
namespace ns_BGSListForm_ForEachInList_lambda_ffce3b7b {
class WalkVisitor;
class WalkItem;

// src: reasoned name. An object holding a BSTArray of item pointers at +0x20 (block +0x20, count +0x30).
struct ItemListOwner {
    char unk00[0x20];    // 00
    WalkItem** data;     // 20
    uint32_t capacity;   // 28
    uint32_t pad2C;      // 2C
    uint32_t size;       // 30
};

uint32_t RobotModMenu_lambda_ffce3b7b_operator_call(WalkVisitor* visitor, WalkItem* item);  // visits one item; 0 stops the walk

// src: reasoned name (one instance of a walk template). Hands each item to the visitor until it answers 0.
void BGSListForm_ForEachInList_lambda_ffce3b7b(ItemListOwner* owner, WalkVisitor* visitor)
{
    WalkItem** it = owner->size == 0 ? 0 : owner->data;
    WalkItem** end = owner->size == 0 ? 0 : owner->data + owner->size;
    for (; it != end; ++it) {
        if (!RobotModMenu_lambda_ffce3b7b_operator_call(visitor, *it)) {
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_ffce3b7b

// @f4 0x140bb33c0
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

struct SubObject {
    uint8_t pad58[0x58];
    uint8_t field58;
    uint8_t pad78[0x1f];
    uint8_t field78;
};

struct Owner {
    uint8_t padF8[0xf8];
    SubObject* sub;
};

struct ArgPair {
    void* first;
    void* second;
};

void TESObjectREFR_ForEachInventoryItem_lambda_1b9e4786(Owner* self, void* arg, bool flag)
{
    SubObject* sub = self->sub;
    if (sub) {
        void* array = &sub->field78;
        BSReadWriteLock_LockForRead(array);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_1b9e4786(&sub->field58, arg);
        if (array) {
            BSReadWriteLock_UnlockRead(array);
        }
        return;
    }
    if (!flag) {
        void* allocator = TESObjectREFR_HasContainer();
        if (allocator) {
            ArgPair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = arg;
            TESContainer_ForEachContainerObject_lambda_dc8f9f4f(allocator, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_1b9e4786

// @f4 0x140bb34e0
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_19891e11 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_19891e11(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_19891e11

// @f4 0x140bb3500
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8c5fcc8b {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_8c5fcc8b(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_8c5fcc8b

// @f4 0x140bb3520
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_a3a37862 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_a3a37862(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_a3a37862

// @f4 0x140bb3540
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6 {
// addr: 0x140bb3540
// src: reasoned, PC_PDB_2019 0x140bb3540
// BGSObjectInstanceExtra::ForEachModIndexData with the robot mod menu functor

class TESForm {};

// BGSMod::Attachment::Mod
class LocalMod : public TESForm {
public:
    unsigned char pad[0x10];
    unsigned int uiFlags; // +0x10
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
struct DataBuffer {
    const unsigned char* pData; // +0
    unsigned int uiLength;      // +8
};

// lambda captures
struct MenuState {
    const bool* pCheck;                  // +0
    ModChoiceArray** ppArray;  // +8
};

struct Functor {
    const MenuState* pMenu; // +0
};

// BGSObjectInstanceExtra
class LocalBGSObjectInstanceExtra {
public:
    unsigned char pad[0x18];
    const DataBuffer* spValues; // +0x18
    unsigned short usItemIndex;           // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(const Functor& arFunctor) const;
};

LocalMod* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID); // BGSObjectInstanceExtra::GetModFromID
LocalBGSConstructibleObject* BGSConstructibleObject_FindRecipe(const TESForm* apForm); // BGSConstructibleObject::FindRecipe
unsigned int BSTArray_Add_ExamineMenu(ModChoiceArray* apArray, LocalBGSConstructibleObject* apRecipe,
    LocalMod* apMod, unsigned char aucIndex); // BSTArray<WorkbenchMenuBase::ModChoiceData>::Add

void LocalBGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6(const Functor& arFunctor) const
{
    const DataBuffer* pBuffer = spValues;
    if (pBuffer) {
        const ModIndexData* pData = 0;
        unsigned int uiCount;
        if (pBuffer->pData) {
            const unsigned int* pHeader = (const unsigned int*)(pBuffer->pData + pBuffer->uiLength);
            if (pHeader) {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < 1; ++i) {
                    const unsigned char ucType = ((const unsigned char*)pHeader)[3];
                    if (ucType == 0) {
                        pData = (const ModIndexData*)(pBuffer->pData + uiOffset);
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
            LocalMod* pMod = BGSObjectInstanceExtra_GetModFromID(pData[i].uiModID);
            if (pMod) {
                const MenuState* pState = arFunctor.pMenu;
                if (!pData[i].bDisabled && (!*pState->pCheck || !(bool)((pMod->uiFlags >> 7) & 1))) {
                    const unsigned char ucIndex = pData[i].ucIndex;
                    ModChoiceArray** ppArray = pState->ppArray;
                    LocalBGSConstructibleObject* pRecipe = BGSConstructibleObject_FindRecipe(pMod);
                    BSTArray_Add_ExamineMenu(*ppArray, pRecipe, pMod, ucIndex);
                }
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_3a1663c6

// @f4 0x140bb3650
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
    Settings* settings;
    void* target;
};

struct Environment
{
    Handler* handler;
};

struct Item
{
    uint8_t unk_00[0x10];
    uint32_t flags;

    bool IsHidden() const { return ((flags >> 7) & 1) != 0; }
};

struct Stream
{
    uint8_t* data;
    uint32_t size;
};

struct Holder
{
    uint8_t unk_00[0x18];
    Stream* stream;
};

extern Item* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int RobotModMenu_lambda_3e9a314c_operator_call(void* target, Item* item, uint8_t arg1, uint8_t arg2);

inline void Locate(const Stream* stream, Record*& records, uint32_t& count)
{
    uint8_t* data = stream->data;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + stream->size);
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
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b(Holder* holder, Environment* environment)
{
    Stream* stream = holder->stream;
    if (!stream) {
        return;
    }
    Record* records;
    uint32_t count;
    Locate(stream, records, count);
    for (uint32_t index = 0; index < count; ++index) {
        Item* item = BGSObjectInstanceExtra_GetModFromID(records[index].id);
        if (!item) {
            continue;
        }
        Handler* handler = environment->handler;
        if (records[index].skip != 0) {
            continue;
        }
        if (handler->settings->mode != 0 && item->IsHidden()) {
            continue;
        }
        if (!RobotModMenu_lambda_3e9a314c_operator_call(handler->target, item, records[index].arg1, records[index].arg2)) {
            break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_42dfe06b

// @f4 0x140bb3740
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
    unsigned int uiFormFlags;   // +0x10

    bool GetFormFlag(unsigned int auiBit) const
    {
        return ((uiFormFlags >> auiBit) & 1) != 0;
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
    char* pData;            // +0x00
    unsigned int uiSize;    // +0x08

    template <class T>
    unsigned int GetData(unsigned int auiType, T*& arpData) const
    {
        arpData = 0;
        if (pData)
        {
            const BSDataBufferBlock* pBlock = (const BSDataBufferBlock*)(pData + uiSize);
            if (pBlock)
            {
                unsigned int uiOffset = 0;
                for (unsigned int i = 0; i < N; ++i, ++pBlock)
                {
                    if (pBlock->uiType == auiType)
                    {
                        arpData = (T*)(pData + uiOffset);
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

class LocalBGSObjectInstanceExtra
{
public:
    char m_pad00[0x18];
    const BSTDataBuffer<1>* pData;  // +0x18
    unsigned short usItemIndex;               // +0x20

    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(const RobotModLambda& arFunctor) const;
};

void LocalBGSObjectInstanceExtra::BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(const RobotModLambda& arFunctor) const
{
    if (pData)
    {
        ModIndexData* pModData;
        unsigned int uiCount = pData->GetData(0, pModData);
        for (unsigned int i = 0; i < uiCount; ++i)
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

// @f4 0x140bb3850
namespace ns_BuildABot_ForEachModSlot_lambda_7eea1bc8 {
class BGSKeyword;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

// src: modding community
class BSFixedString {
    const char* data;
};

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
    kStop,
    kContinue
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
    const BGSKeyword*& keyword;
    const unsigned char& index;
    ModTreeNode*& foundSlot;

    BSContainer::ForEachResult operator()(BuildABot::ModTreeNode& node) const
    {
        if (node.MatchesSlot(keyword, index)) {
            foundSlot = &node;
        }
        return static_cast<BSContainer::ForEachResult>(foundSlot == nullptr);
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
    if (result == BSContainer::kContinue) {
        const unsigned int hasMods = apModTreeNode->IsModSlot();
        if (hasMods) {
            result = static_cast<BSContainer::ForEachResult>(arFunc(*apModTreeNode) && hasMods);
        }

        for (auto* child : apModTreeNode->ChildrenA) {
            if (child) {
                result = ForEachModSlot(child, arFunc);
            }
            if (result != BSContainer::kContinue) {
                break;
            }
        }
    }
    return result;
}
}
}   // namespace ns_BuildABot_ForEachModSlot_lambda_7eea1bc8

// @f4 0x140bb3920
namespace ns_BuildABot_ForEachModSlot_lambda_dc889d73 {
namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

class BSFixedString {
    const char* data;
};

namespace BGSMod { namespace Attachment { class Mod; } }

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
    T* current;
};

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

// @f4 0x140bb39d0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_20e1d13f {
struct Entry
{
    void* value;
    uint8_t unknown008[8];
};

struct EntryArray
{
    Entry* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Container
{
    void* object;
};

extern "C" void WorkbenchMenuBase_QueueCraftingComponent(void* object, void* value);

void BGSTypedFormValuePair_ForEachPair_lambda_20e1d13f(Container* container, const EntryArray* entries)
{
    if (entries)
    {
        Entry* begin = entries->count == 0 ? 0 : entries->data;
        Entry* end = entries->count == 0 ? 0 : entries->data + entries->count;
        for (Entry* entry = begin; entry != end; ++entry)
            WorkbenchMenuBase_QueueCraftingComponent(container->object, entry->value);
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_20e1d13f

// @f4 0x140bb3a30
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4b98dd3b {
extern "C" int RobotModMenu_lambda_4b98dd3b_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_4b98dd3b(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!RobotModMenu_lambda_4b98dd3b_operator_call(self, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_4b98dd3b

// @f4 0x140bb3aa0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8f600430 {
extern "C" int RobotModMenu_lambda_8f600430_operator_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_lambda_8f600430(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!RobotModMenu_lambda_8f600430_operator_call(self, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_8f600430

// @f4 0x140bb3b10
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

struct Pair {
    void* form;
    uint32_t value;
};

struct Array {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

struct Lambda {
    Array* result;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

void BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26(Lambda* arFunc, Array* apPairs)
{
    if (!apPairs)
        return;
    Pair* begin = 0;
    if (apPairs->size)
        begin = static_cast<Pair*>(apPairs->data);
    Pair* end = 0;
    if (apPairs->size)
        end = static_cast<Pair*>(apPairs->data) + apPairs->size;
    Pair* it = begin;
    for (; it != end; ++it) {
        Array* out = arFunc->result;
        uint32_t value = it->value;
        void* form = it->form;
        uint32_t capacity = out->capacity;
        AllocatorFunctor functor;
        functor.vtbl = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = out;
        uint32_t index = BSTArrayBase_AddUninitialized(&out->size, functor, capacity, 16);
        functor.vtbl = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            Pair* slot = static_cast<Pair*>(out->data) + index;
            if (slot) {
                slot->form = form;
                slot->value = value;
            }
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26

// @f4 0x140bb3bf0
namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_RobotModMenu(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu

// @f4 0x140bb3c60
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu

// @f4 0x140bb3cd0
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
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& array, BSTEventSinkActorCPMEvent*& key, BSTEventSinkActorCPMEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkActorCPMEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_ActorCPMEvent_ArrayEqualFunctor

// @f4 0x140bb3d30
namespace ns_IsInArray_BSTEventSink_ActorCPMEvent {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkActorCPMEventPtrArray& array, BSTEventSinkActorCPMEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkActorCPMEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_ActorCPMEvent

// @f4 0x140bb3d90
namespace ns_BSTScatterTableBase_KillTable_BuildABot {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BuildABot(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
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

// @f4 0x140bb3e50
namespace ns_BSTScatterTableBase_KillTable_BGSKeyword_uint {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSKeyword_uint(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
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

// @f4 0x140bb3f10
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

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
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BuildABot(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor

// @f4 0x140bb4080
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor

// @f4 0x140bb41f0
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BuildABot(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BuildABot(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableKernel

// @f4 0x140bb4280
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSKeyword_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSKeyword_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableKernel

// @f4 0x140bb4310
namespace ns_SortedInsert_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator(entries, entry);
    if (index != -1)
        BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_BSTTuple_uint_float_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator

// @f4 0x140bb4350
namespace ns_SortedInsert_RobotModMenu {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_RobotModMenu(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_RobotModMenu(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_RobotModMenu(entries, entry);
    if (index != -1)
        BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_RobotModMenu

// @f4 0x140bb43c0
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

// @f4 0x140bb44d0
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

// @f4 0x140bb44f0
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

// @f4 0x140bb45e0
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

// @f4 0x140bb4830
namespace ns_TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_ctor {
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
}   // namespace ns_TMenuFactory_RobotModMenu_g_pRobotModMenuNameA_ctor

// @f4 0x140bb4960
namespace ns_FavoriteMissingComponentsConfirmCallback_ctor {
void BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_RobotModMenu(char*, void*);
extern char FavoriteMissingComponentsConfirmCallback_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FavoriteMissingComponentsConfirmCallback_ctor(char* arg0, char* arg1, void* arg2)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
    *reinterpret_cast<char**>(arg0) = FavoriteMissingComponentsConfirmCallback_vftable;
    BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_ctor_RobotModMenu((arg0 + 0x10), arg2);
    return arg0;
}
}   // namespace ns_FavoriteMissingComponentsConfirmCallback_ctor

// @f4 0x140bb49e0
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

// @f4 0x140bb4a20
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

// @f4 0x140bb4b00
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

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

// @f4 0x140bb4c40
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

// @f4 0x140bb4d00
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
    Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~ExtraObj();
};

ExtraObj::~ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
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

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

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

void* BSTScatterTableEntry_scalar_deleting_dtor_RobotModMenu(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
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
    uint64_t unk08;                   // +0x08
    BSTArrayHeapAllocator queue;      // +0x10: data / capacity
    uint32_t count;                   // +0x20
};

FavoriteMissingComponentsConfirmCallback* FavoriteMissingComponentsConfirmCallback_scalar_deleting_dtor(
    FavoriteMissingComponentsConfirmCallback* self, uint32_t flags)
{
    if (self->queue.data) {
        self->queue.Deallocate();
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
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
namespace ns_RobotModMenu_scalar_deleting_dtor {
extern "C" void RobotModMenu_dtor(void *obj);

struct AllocatorStub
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
    virtual void Free(void *block);
};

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
}   // namespace ns_RobotModMenu_scalar_deleting_dtor

// @f4 0x140bb51e0
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Add

// @f4 0x140bb5240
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
uint32_t BSTTupleUintFloatArrayScrap::Add(BSTTupleUintFloat&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    new (&static_cast<BSTTupleUintFloat*>(data)[index]) BSTTupleUintFloat(static_cast<BSTTupleUintFloat&&>(item));
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Add

// @f4 0x140bb52a0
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
uint32_t TESObjectARMO_ArmorAddonArray::BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add(TESObjectARMO_ArmorAddon&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(static_cast<TESObjectARMO_ArmorAddon&&>(item));
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_NiAVObject_BGSKeyword_BSTArrayHeapAllocator_Add_RobotModMenu

// @f4 0x140bb5300
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Add {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140bb5330
namespace ns_BSTArray_AddUninitialized_ActorCPMEvent {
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
}   // namespace ns_BSTArray_AddUninitialized_ActorCPMEvent

// @f4 0x140bb5370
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

// @f4 0x140bb53b0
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

// @f4 0x140bb53f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BuildABot {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BuildABot(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BuildABot

// @f4 0x140bb5440
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSKeyword_BSTScatterTableDefaultKVStorage

// @f4 0x140bb5490
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Begin {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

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

// @f4 0x140bb5500
namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_Clear {
struct BSTTupleTESObjectWEAPUint;  // BSTTuple<TESObjectWEAP*,uint>

// BSTArray<BSTTuple<TESObjectWEAP*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESObjectWEAPUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESObjectWEAPUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESObjectWEAP_unsigned_int_BSTArrayHeapAllocator_Clear

// @f4 0x140bb5550
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140bb56a0
namespace ns_BSTObjectArena_ClearFront_BuildABot {
// BSTObjectArena_ClearFront_BuildABot: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BuildABot(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BuildABot(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BuildABot

// @f4 0x140bb5800
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BuildABot {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BuildABot(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BuildABot

// @f4 0x140bb5840
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_uint(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSKeyword_uint

// @f4 0x140bb5920
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2

// @f4 0x140bb5980
namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu_2 {
struct ArenaEntry
{
    const void* key;
    void* value;
    ArenaEntry* next;
};

struct ArenaTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ArenaEntry* chainEnd;
};

ArenaEntry* BSTScatterTableKernel_GetAt_RobotModMenu_2(const ArenaTable* table, ArenaEntry* entries, uint32_t hash,
                          const void* const& key)
{
    ArenaEntry* found = 0;
    if (entries)
    {
        ArenaEntry* entry = entries + (static_cast<size_t>(table->capacity - 1) & hash);
        if (entry && entry->next)
        {
            const void* searchKey = key;
            do
            {
                if (entry->key == searchKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RobotModMenu_2

// @f4 0x140bb59e0
namespace ns_BSTScatterTableBase_GetAtImpl_BuildABot {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BuildABot(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BuildABot

// @f4 0x140bb5a80
namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeyword_uint {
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
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSKeyword_uint

// @f4 0x140bb5b20
namespace ns_RobotModMenu_GetCurrent3DLoaded {
class RobotModMenu;

bool RobotModMenu_GetCurrent3DLoaded(const RobotModMenu*)
{
    return true;
}
}   // namespace ns_RobotModMenu_GetCurrent3DLoaded

// @f4 0x140bb5b30
namespace ns_ActorState_GetHeadTracking {
// ActorState_GetHeadTracking: whether the signed value at +0x08 is negative (its sign bit, as 0 or 1).
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    int32_t  value;  // 08

    uint32_t ActorState_GetHeadTracking();
};

uint32_t Object::ActorState_GetHeadTracking()
{
    return static_cast<uint32_t>(value) >> 31;
}
}   // namespace ns_ActorState_GetHeadTracking

// @f4 0x140bb5b40
namespace ns_BuildABot_ModTreeNode_GetModsAvailable {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt30Positive(const uint32_t* fields) {
    return fields[12] > 0;
}
}   // namespace ns_BuildABot_ModTreeNode_GetModsAvailable

// @f4 0x140bb5b50
namespace ns_BSTScatterTableKernel_GetNewEntry_BuildABot {
// BSTScatterTableEntry<NiAVObject*, BuildABot::ModTreeNode*>: one slot of the hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntry {
    void* key;
    void* value;
    NiAVObjectBuildABot_ModTreeNodeEntry* next;
};

// BSTScatterTableKernel for keys NiAVObject* and values BuildABot::ModTreeNode*: the counts of a hash table.
struct NiAVObjectBuildABot_ModTreeNodeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    NiAVObjectBuildABot_ModTreeNodeEntry* GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
NiAVObjectBuildABot_ModTreeNodeEntry* NiAVObjectBuildABot_ModTreeNodeEntryKernel::GetNewEntry(NiAVObjectBuildABot_ModTreeNodeEntry* entries)
{
    NiAVObjectBuildABot_ModTreeNodeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BuildABot

// @f4 0x140bb5bb0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint {
// BSTScatterTableEntry<BGSKeyword*, uint>: one slot of the hash table.
struct BGSKeywordUintEntry {
    void* key;
    uint32_t value;
    BGSKeywordUintEntry* next;
};

// BSTScatterTableKernel for keys BGSKeyword* and values uint: the counts of a hash table.
struct BGSKeywordUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint  // src: modding community (Buffout 4 PDB)
    BGSKeywordUintEntry* BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(BGSKeywordUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSKeywordUintEntry* BGSKeywordUintEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(BGSKeywordUintEntry* entries)
{
    BGSKeywordUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint

// @f4 0x140bb5c10
namespace ns_RobotModMenu_GetRankSuffix {
extern char str_empty;

class BGSProcedureRangeExecState
{
public:
    const void* RobotModMenu_GetRankSuffix() const;
};

const void* BGSProcedureRangeExecState::RobotModMenu_GetRankSuffix() const
{
    return &str_empty;
}
}   // namespace ns_RobotModMenu_GetRankSuffix

// @f4 0x140bb5c20
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu {
// Hash-table bucket lookup: masks the hash with (capacity - 1), so capacity is a power of two,
// and returns the matching 24-byte entry of the caller's entry array.
// src: reasoned name unknown; kept as the placeholder.

struct HashTableHeader {
    uint32_t unk00;
    uint32_t capacity;   // power of two
};

struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

HashEntry* BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu(HashTableHeader* table, HashEntry* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu

// @f4 0x140bb5c40
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_NiAVObject_BuildABot_RobotModMenu_2

// @f4 0x140bb5c60
namespace ns_BSTScatterTableKernel_HashToEntry_RobotModMenu {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_RobotModMenu(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_RobotModMenu

// @f4 0x140bb5c80
namespace ns_BSTScatterTableKernel_HashToEntry_RobotModMenu_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_RobotModMenu_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_RobotModMenu_2

// @f4 0x140bb5ca0
namespace ns_BSTScatterTableKernel_HashToIndex_BuildABot {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BuildABot(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BuildABot

// @f4 0x140bb5cb0
namespace ns_BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSKeyword_BSTScatterTableHeapAllocator

// @f4 0x140bb5cc0
namespace ns_BSTScatterTableKernel_InitializeTable_BuildABot {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BuildABot(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BuildABot

// @f4 0x140bb5ce0
namespace ns_BSTScatterTableKernel_InitializeTable_BGSKeyword_uint {
// BSTScatterTableKernel_InitializeTable_BGSKeyword_uint: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BGSKeyword_uint(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BGSKeyword_uint(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSKeyword_uint

// @f4 0x140bb5d00
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert {
// addr: 0x1409b90d0
// src: PC_PDB_2019 0x1409b90d0
// src: public symbol name BSTArray<BSTTuple<BSPointerHandle<Actor>,float>, BSScrapArrayAllocator>::Insert

class BSScrapArrayAllocator;

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) { handle = rhs.handle; }
    uint32_t handle;
};

struct HandleFloat
{
    ActorHandle first;
    float second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return BSTArrayBase_InsertUninitialized(self, f, d, c, i, sz);
}

struct HandleFloatScrapArray
{
    bool BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(uint32_t aiIndex, const HandleFloat& aValue);

    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

bool HandleFloatScrapArray::BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert(uint32_t aiIndex, const HandleFloat& aValue)
{
    bool inserted = InsertUninit(&base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(this)), data, capacity, aiIndex, sizeof(HandleFloat));
    if (inserted)
        new (&static_cast<HandleFloat*>(data)[aiIndex]) HandleFloat(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_Insert

// @f4 0x140bb5d80
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert {
// addr: 0x140bb5d80
// src: PC_PDB_2019 0x140bb5d80
// src: public symbol name BSTArray<BSTTuple<unsigned int,float>, BSTArrayHeapAllocator>::Insert

// BSTArrayBase::InsertUninitialized
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct UIntFloat
{
    UIntFloat(const UIntFloat& rhs)
    {
        key = rhs.key;
        value = rhs.value;
    }

    uint32_t key;
    float value;
};

struct UIntFloatArray
{
    bool BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(uint32_t aiIndex, const UIntFloat& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool UIntFloatArray::BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert(uint32_t aiIndex, const UIntFloat& aValue)
{
    bool inserted = BSTArrayBase_InsertUninitialized(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(UIntFloat));
    if (inserted)
        new (&((UIntFloat*)alloc.data)[aiIndex]) UIntFloat(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Insert

// @f4 0x140bb5e00
namespace ns_BSTArray_InsertUninitialized_BSTTuple_float_BSScrapArrayAllocator_RobotModMenu {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_BSTTuple_float_BSScrapArrayAllocator_RobotModMenu(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x8);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_BSTTuple_float_BSScrapArrayAllocator_RobotModMenu

// @f4 0x140bb5e40
namespace ns_BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_BSTTuple_float_RobotModMenu

// @f4 0x140bb5e80
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorCPMEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorCPMEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x140bb5eb0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BuildABot {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BuildABot()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BuildABot

// @f4 0x140bb5ec0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSKeyword_uint

// @f4 0x140bb5ed0
namespace ns_BaseBotConfirmCallback_OnAccept {
class PinnedArrayAllocator;
void RobotModMenu_BaseBotBuildConfirmed(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BaseBotConfirmCallback_OnAccept();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BaseBotConfirmCallback_OnAccept()
{
    RobotModMenu_BaseBotBuildConfirmed(allocator);
}
}   // namespace ns_BaseBotConfirmCallback_OnAccept

// @f4 0x140bb5ee0
namespace ns_FavoriteMissingComponentsConfirmCallback_OnAccept {
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;

bool FavoritesManager_IsComponentFavorite(void* manager, void* item);
void FavoritesManager_ToggleComponentFavorite(void* manager, void* item);

struct Entry
{
    void* item;
    uint64_t unk08;
};

struct Container
{
    uint64_t unk00;
    uint64_t unk08;
    Entry* entries;
    uint64_t unk18;
    uint32_t count;
};

void FavoriteMissingComponentsConfirmCallback_OnAccept(Container* container)
{
    Entry* end = 0;
    Entry* begin = end;
    if (container->count != 0)
    {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry* entry = begin; entry != end; ++entry)
    {
        void* item = entry->item;
        if (!FavoritesManager_IsComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, item))
            FavoritesManager_ToggleComponentFavorite(BSTSingletonSDMBase_pinstanceS_FavoritesManager, item);
    }
}
}   // namespace ns_FavoriteMissingComponentsConfirmCallback_OnAccept

// @f4 0x140bb5f80
namespace ns_RobotModMenu_QIgnoreRank {
class RobotModMenu;

bool RobotModMenu_QIgnoreRank(const RobotModMenu*)
{
    return true;
}
}   // namespace ns_RobotModMenu_QIgnoreRank

// @f4 0x140bb5f90
namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QKey {
class StartMenuBase;

// Returns the menu object it was handed unchanged.
StartMenuBase* BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QKey(StartMenuBase* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QKey

// @f4 0x140bb5fa0
namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QKey {
// Returns the object pointer handed to it.
// src: reasoned name from the instruction sequence (returns its first argument)
struct UnkObject;

UnkObject* BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QKey(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QKey

// @f4 0x140bb5fb0
namespace ns_BSTScatterTableEntry_QKey_BuildABot {
struct UnkObject;

// Returns the object it was called on.
UnkObject* BSTScatterTableEntry_QKey_BuildABot(UnkObject* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BuildABot

// @f4 0x140bb5fc0
namespace ns_BSTScatterTableEntry_QKey_BGSKeyword_uint {
// src: reasoned name: the pointer is returned unchanged.
void *BSTScatterTableEntry_QKey_BGSKeyword_uint(void *value) { return value; }
}   // namespace ns_BSTScatterTableEntry_QKey_BGSKeyword_uint

// @f4 0x140bb5fd0
namespace ns_BSTHashMapBase_QSize_BGSKeyword_uint {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BGSKeyword_uint(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTHashMapBase_QSize_BGSKeyword_uint

// @f4 0x140bb5fe0
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_QSize {
struct ObjectWithValue38 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  uint32_t value38;
};

// src: reasoned name: reads the 32-bit value at offset 0x38.
uint32_t ReadValue38(const ObjectWithValue38 *object) {
  return object->value38;
}
}   // namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x140bb5ff0
namespace ns_BSTScatterTableBase_QSizeImpl_BGSKeyword_uint {
// BSTScatterTableBase_QSizeImpl_BGSKeyword_uint: the value at +0x04 minus the value at +0x08.
// src: reasoned (name unknown)
struct Object {
    uint32_t unk00;  // 00
    uint32_t total;  // 04
    uint32_t used;   // 08

    uint32_t BSTScatterTableBase_QSizeImpl_BGSKeyword_uint();
};

uint32_t Object::BSTScatterTableBase_QSizeImpl_BGSKeyword_uint()
{
    return total - used;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSKeyword_uint

// @f4 0x140bb6000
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

// @f4 0x140bb6010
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

// @f4 0x140bb6020
namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_NiAVObject_BuildABot_ModTreeNode_QValue

// @f4 0x140bb6030
namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSKeyword_unsigned_int_QValue

// @f4 0x140bb6040
namespace ns_BSTScatterTableEntry_QValue_BuildABot {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BuildABot(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BuildABot

// @f4 0x140bb6050
namespace ns_BSTScatterTableEntry_QValue_BGSKeyword_uint {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSKeyword_uint(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSKeyword_uint

// @f4 0x140bb6060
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_RegisterSink

// @f4 0x140bb6210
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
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
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BuildABot

// @f4 0x140bb6320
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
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
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSKeyword_uint

// @f4 0x140bb6430
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140bb6490
namespace ns_BSTObjectArena_RemoveHeadPage_BuildABot {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BuildABot(NodeQueue* queue, bool release)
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
	if (release)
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

// @f4 0x140bb6510
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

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

// @f4 0x140bb65c0
namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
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

bool BSTScatterTable::BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BuildABot(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator

// @f4 0x140bb6710
namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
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

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSKeyword_uint(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSKeyword_BSTScatterTableHeapAllocator

// @f4 0x140bb6860
namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BuildABot(HashMap* map);

void BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_NiAVObject_BuildABot_ModTreeNode_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BuildABot(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiAVObject_BuildABot_ModTreeNode_BSTScatterTableHeapAllocator

// @f4 0x140bb68f0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSKeyword_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSKeyword_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSKeyword_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSKeyword_uint_BSTScatterTableHeapAllocator

// @f4 0x140bb69e0
namespace ns_RobotModMenu_ShouldInitToFirstMod {
class RobotModMenu;

bool RobotModMenu_ShouldInitToFirstMod(const RobotModMenu*)
{
    return false;
}
}   // namespace ns_RobotModMenu_ShouldInitToFirstMod

// @f4 0x140bb69f0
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorCPMEvent_UnregisterSink

// @f4 0x140bb6bd0
namespace ns_BSTObjectArena_BuildABot_ModTreeNode_BSTObjectArenaScrapAlloc_32_begin {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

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

// @f4 0x142a8a390
namespace ns_init_DEG_15_RobotModMenu {
extern float DEG_1_RobotModMenu;
extern float DEG_15_RobotModMenu;

// Derives one global setting from another at startup.
void init_DEG_15_RobotModMenu()
{
    DEG_15_RobotModMenu = DEG_1_RobotModMenu * 15.0f;
}
}   // namespace ns_init_DEG_15_RobotModMenu

// @f4 0x142a8a3b0
namespace ns_init_DEG_1_RobotModMenu {
extern float DEG_TO_RAD_RobotModMenu;
extern float DEG_1_RobotModMenu;

void init_DEG_1_RobotModMenu()
{
    DEG_1_RobotModMenu = DEG_TO_RAD_RobotModMenu;
}
}   // namespace ns_init_DEG_1_RobotModMenu

// @f4 0x142a8a3d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RobotModMenu {
extern unsigned char EmptyIdentifierSC_RobotModMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_RobotModMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_RobotModMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_RobotModMenu

// @f4 0x142a8a3e0
namespace ns_init_KeywordAndIndexIntoDefaultObj {
void atexit_atonexit(void (*)());
void atexit_KeywordAndIndexIntoDefaultObj();

void init_KeywordAndIndexIntoDefaultObj()
{
    atexit_atonexit(atexit_KeywordAndIndexIntoDefaultObj);
}
}   // namespace ns_init_KeywordAndIndexIntoDefaultObj

// @f4 0x142a8a3f0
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

// @f4 0x142a8a430
namespace ns_init_bhkConvert_fBS2HkScaleSC_RobotModMenu {
extern float fHk2BSScaleSC_RobotModMenu;
extern float fBS2HkScaleSC_RobotModMenu;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_RobotModMenu()
{
    fBS2HkScaleSC_RobotModMenu = 1.0f / fHk2BSScaleSC_RobotModMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_RobotModMenu

// @f4 0x142a8a450
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RobotModMenu {
extern float DEG_15_RobotModMenu;
extern float fMaxAngleToConsiderForwardC_RobotModMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_RobotModMenu()
{
    fMaxAngleToConsiderForwardC_RobotModMenu = DEG_15_RobotModMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_RobotModMenu

// @f4 0x142a8a470
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu {
extern float DEG_15_RobotModMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu = DEG_15_RobotModMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_RobotModMenu

// @f4 0x142a8a490
namespace ns_init_Movement_Constants_fSmallAngleS_RobotModMenu {
extern float DEG_1_RobotModMenu;
extern float fSmallAngleS_RobotModMenu;

void init_Movement_Constants_fSmallAngleS_RobotModMenu()
{
    fSmallAngleS_RobotModMenu = DEG_1_RobotModMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_RobotModMenu

// @f4 0x142a8a4b0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RobotModMenu {
extern float DEG_1_RobotModMenu;
extern float fSmallAngleSpeedS_RobotModMenu;

void init_Movement_Constants_fSmallAngleSpeedS_RobotModMenu()
{
    fSmallAngleSpeedS_RobotModMenu = DEG_1_RobotModMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_RobotModMenu

// @f4 0x142a8a4d0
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

// @f4 0x142a8a510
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

// @f4 0x142a8a540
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
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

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
namespace ns_atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strCarryWeightCS;
void BSFixedStringCS_dtor(void *object);

void atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS() { BSFixedStringCS_dtor(&strCarryWeightCS); }
}   // namespace ns_atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS
