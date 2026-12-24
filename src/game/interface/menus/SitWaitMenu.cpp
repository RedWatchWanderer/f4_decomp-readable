// Functions of game/interface/menus/SitWaitMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x1412afc60
namespace ns_SitWaitMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SitWaitMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SitWaitMenu_lambda_3917b636_operator_call

// @f4 0x1412afcb0
namespace ns_SitWaitMenu_lambda_4b841932_operator_call {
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
bool SitWaitMenu_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_SitWaitMenu_lambda_4b841932_operator_call

// @f4 0x1412afee0
namespace ns_SitWaitMenu_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    unsigned char me0; // +0xe0
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern int SitWaitMenu_hFurnitureRef;
extern unsigned char SitWaitMenu_vftable_SWFToCodeFunctionHandler[];
extern unsigned char SitWaitMenu_vftable_BSInputEventUser[];
void GameMenuBase_dtor(Object*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* BSFixedString_dtor(void*);

void SitWaitMenu_dtor(Object* apArg1)
{
    apArg1->m0 = SitWaitMenu_vftable_SWFToCodeFunctionHandler;
    apArg1->m10 = SitWaitMenu_vftable_BSInputEventUser;
    SitWaitMenu_hFurnitureRef = BSUntypedPointerHandle_21_5_hNull;
    Object2* sub = (Object2*)&apArg1->me0;
    void* value9 = sub->m0;
    if (sub->m0 != 0)
    {
        void* value7 = sub->m0;
        if (sub->m10 != 0)
        {
            int value2 = sub->m10;
            void* value3 = sub->m0;
            void* cur = value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                BSFixedString_dtor(cur);
                cur = (uint8_t*)cur + 0x8;
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
        value9 = value7;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    GameMenuBase_dtor(apArg1);
}
}   // namespace ns_SitWaitMenu_dtor

// @f4 0x1412aff90
namespace ns_SitWaitMenu_OnMenuStackChanged {
void IMenu_OnMenuStackChanged();
void SitWaitMenu_UpdateSitWaitVisibility(char*);
void ControlMap_SetInputContext(char*, uint32_t, uint8_t);
extern char* BSTSingletonSDMBase_pinstanceS_ControlMap;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void SitWaitMenu_OnMenuStackChanged(char* arg0)
{
    IMenu_OnMenuStackChanged();
    uint8_t value2 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
    SitWaitMenu_UpdateSitWaitVisibility(arg0);
    uint8_t value4 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
    if (value2 != value4) {
        char* value5 = BSTSingletonSDMBase_pinstanceS_ControlMap;
        ControlMap_SetInputContext(value5, 0x12, value4);
        uint8_t value7 = *reinterpret_cast<uint8_t*>((arg0 + 0x61));
        uint32_t value8 = value7 != 0 ? 0x12 : 0x22;
        *reinterpret_cast<uint32_t*>((arg0 + 0x68)) = value8;
    }
}
}   // namespace ns_SitWaitMenu_OnMenuStackChanged

// @f4 0x1412afff0
namespace ns_SitWaitMenu_ProcessMessage {
struct InputLayer;

// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

// Message delivered to a menu.
struct UIMessage
{
    uint64_t unk00;
    FixedString menu;  // 0x08
    uint32_t type;     // 0x10
};

// The menu waiting/sitting screen.
struct SitWaitMenu
{
    uint8_t unk00[0x61];
    bool sitting;        // 0x61
    uint8_t unk62[0x6];
    uint32_t menuFlags;  // 0x68

    uint32_t ProcessMessage(UIMessage* message);
};

extern InputLayer* BSTSingletonSDMBase_pinstanceS_ControlMap;

uint32_t IMenu_ProcessMessage(SitWaitMenu* menu, UIMessage* message);
const FixedString* InterfaceStrings_QSitWaitMenu();
void SitWaitMenu_UpdateSitWaitVisibility(SitWaitMenu* menu);
void ControlMap_SetInputContext(InputLayer* layer, uint32_t context, bool enable);

// Handles a menu message: on update for this menu, refreshes the sitting state and the input context when it changed.
uint32_t SitWaitMenu::ProcessMessage(UIMessage* message)
{
    if (message->type != 0)
    {
        if (sitting)
            return IMenu_ProcessMessage(this, message);
    }
    else if (message->menu.data == InterfaceStrings_QSitWaitMenu()->data)
    {
        bool wasSitting = sitting;
        SitWaitMenu_UpdateSitWaitVisibility(this);
        if (wasSitting != sitting)
        {
            ControlMap_SetInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 0x12, sitting);
            menuFlags = sitting ? 0x12 : 0x22;
        }
    }
    return 2;
}
}   // namespace ns_SitWaitMenu_ProcessMessage

// @f4 0x1412b0080
namespace ns_SitWaitMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "StartWaiting" and 0.  src: STRING "StartWaiting"
void CallStartWaiting(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "StartWaiting", 0);
}
}   // namespace ns_SitWaitMenu_MapCodeObjectFunctions

// @f4 0x1412b00a0
namespace ns_SitWaitMenu_Call {
struct WaitMenuEvent {
    char unknown[0x30];
    uint32_t type;
};

struct WaitMenuConditions {
    char unknown0[0x1a8];
    uint32_t blocked;
    char unknown1[0x1a];
    bool firstBlocker;
    bool secondBlocker;
};

struct MenuResource;
struct MenuResourceManager;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t SitWaitMenu_hFurnitureRef;
extern WaitMenuConditions* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern MenuResourceManager* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

MenuResource* InterfaceStrings_QSitWaitMenu();
void UIMessageQueue_AddMessage(MenuResourceManager* manager, MenuResource* resource, uint32_t operation);
void SleepWaitMenu_ToggleOpenSleepWaitMenu(uint32_t* handle, bool immediate);

struct SitWaitMenu {
    char unknown[0x61];
    bool menuReady;

    void Call(const WaitMenuEvent& event);
};

void SitWaitMenu_UpdateSitWaitVisibility(SitWaitMenu* menu);

void SitWaitMenu::Call(const WaitMenuEvent& event)
{
    if (event.type != 0 || SitWaitMenu_hFurnitureRef == BSUntypedPointerHandle_21_5_hNull) {
        return;
    }
    WaitMenuConditions* conditions = BSTSingletonSDMBase_pinstanceS_PipboyManager;
    if (conditions->firstBlocker || conditions->secondBlocker || conditions->blocked) {
        return;
    }
    SitWaitMenu_UpdateSitWaitVisibility(this);
    if (menuReady) {
        MenuResourceManager* manager = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(manager, InterfaceStrings_QSitWaitMenu(), 3);
        uint32_t handle = SitWaitMenu_hFurnitureRef;
        SleepWaitMenu_ToggleOpenSleepWaitMenu(&handle, false);
    }
}
}   // namespace ns_SitWaitMenu_Call

// @f4 0x1412b02c0
namespace ns_SitWaitMenu_OnExitFurniture {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern uint32_t SitWaitMenu_hFurnitureRef;

void* InterfaceStrings_QSitWaitMenu();
void UIMessageQueue_AddMessage(void*, void*, int);

uint32_t SitWaitMenu_OnExitFurniture()
{
    if (SitWaitMenu_hFurnitureRef != BSUntypedPointerHandle_21_5_hNull) {
        void* value = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
        UIMessageQueue_AddMessage(value, InterfaceStrings_QSitWaitMenu(), 3);
        SitWaitMenu_hFurnitureRef = BSUntypedPointerHandle_21_5_hNull;
    }
    return BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_SitWaitMenu_OnExitFurniture

// @f4 0x1412b0310
namespace ns_SitWaitMenu_UpdateSitWaitVisibility {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1
};

class UI
{
public:
    bool GetMenuOpen(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& aMenuNames);
};

class UIMessageQueue
{
public:
    bool HasMessage(const BSTArray<BSFixedString, BSTArrayHeapAllocator>& aMenuNames, UI_MESSAGE_TYPE aType) const;
};

class PipboyManager
{
public:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;
    uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8;
    uint32_t unk1C0;
    uint16_t unk1C4;
    bool unk1C6;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;

class IMenu
{
public:
    virtual ~IMenu();
    void SetMenuCanBeVisible(bool abVisible);

    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8;
    uint64_t unkC0, unkC8, unkD0, unkD8;
};

class GameMenuBase : public IMenu
{
};

class SitWaitMenu : public GameMenuBase
{
public:
    BSTArray<BSFixedString, BSTArrayHeapAllocator> OverridingMenusA;

private:
    void UpdateSitWaitVisibility();
};

// src: PC_PDB_2019 0x1412b0310
void SitWaitMenu::UpdateSitWaitVisibility()
{
    bool visible = !(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->GetMenuOpen(OverridingMenusA) || BSTSingletonSDMBase_pinstanceS_UIMessageQueue->HasMessage(OverridingMenusA, UI_MESSAGE_SHOW) || BSTSingletonSDMBase_pinstanceS_PipboyManager->unk1C6);
    SetMenuCanBeVisible(visible);
}
}   // namespace ns_SitWaitMenu_UpdateSitWaitVisibility

// @f4 0x1412b0390
namespace ns_SitWaitMenu_UpdateSitWaitVisibilityAndInputContext {
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;

void SitWaitMenu_UpdateSitWaitVisibility(void* obj);
void ControlMap_SetInputContext(void* a, uint32_t b, uint8_t c);

struct Target {
    uint8_t reserved[0x61];
    uint8_t flag;
    uint8_t pad[6];
    uint32_t state;
};

// SitWaitMenu_UpdateSitWaitVisibilityAndInputContext - src: reasoned name (flag-change state update at 0x61/0x68)
void SitWaitMenu_UpdateSitWaitVisibilityAndInputContext(Target* p) {
    uint8_t oldFlag = p->flag;
    SitWaitMenu_UpdateSitWaitVisibility(p);
    uint8_t curFlag = p->flag;
    if (oldFlag != curFlag) {
        ControlMap_SetInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, 0x12, curFlag);
        p->state = p->flag ? 0x12 : 0x22;
    }
}
}   // namespace ns_SitWaitMenu_UpdateSitWaitVisibilityAndInputContext

// @f4 0x1412b0400
namespace ns_SitWaitMenu_lambda_2b934b1a_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool SitWaitMenu_lambda_2b934b1a_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_SitWaitMenu_lambda_2b934b1a_operator_call

// @f4 0x1412b0480
namespace ns_SitWaitMenu_lambda_84fa61b1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool SitWaitMenu_lambda_84fa61b1_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SitWaitMenu_lambda_84fa61b1_operator_call

// @f4 0x1412b0500
namespace ns_SitWaitMenu_lambda_2f416492_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool SitWaitMenu_lambda_2f416492_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SitWaitMenu_lambda_2f416492_operator_call

// @f4 0x1412b0580
namespace ns_SitWaitMenu_lambda_d9ff2aa7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool SitWaitMenu_lambda_d9ff2aa7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SitWaitMenu_lambda_d9ff2aa7_operator_call

// @f4 0x1412b0600
namespace ns_SitWaitMenu_lambda_3720a9e0_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool SitWaitMenu_lambda_3720a9e0_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_SitWaitMenu_lambda_3720a9e0_operator_call

// @f4 0x1412b0690
namespace ns_SitWaitMenu_lambda_111a945d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SitWaitMenu_lambda_111a945d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_111a945d_operator_call

// @f4 0x1412b06b0
namespace ns_SitWaitMenu_lambda_111a945d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool SitWaitMenu_lambda_111a945d_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_111a945d_helper_func_cdecl

// @f4 0x1412b0700
namespace ns_SitWaitMenu_lambda_943e8778_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool SitWaitMenu_lambda_943e8778_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_943e8778_operator_call

// @f4 0x1412b0750
namespace ns_SitWaitMenu_lambda_943e8778_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SitWaitMenu_lambda_943e8778_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_SitWaitMenu_lambda_943e8778_helper_func_cdecl

// @f4 0x1412b07b0
namespace ns_SitWaitMenu_lambda_b71f9a50_operator_call {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* owner, RefTarget* target);

bool SitWaitMenu_lambda_b71f9a50_operator_call(void* unused, RefTarget** targetRef)
{
    RefTarget* target = *targetRef;
    char* owner = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_b71f9a50_operator_call

// @f4 0x1412b0800
namespace ns_SitWaitMenu_lambda_b71f9a50_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SitWaitMenu_lambda_b71f9a50_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_SitWaitMenu_lambda_b71f9a50_helper_func_cdecl

// @f4 0x1412b0860
namespace ns_SitWaitMenu_lambda_b50bfb76_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool SitWaitMenu_lambda_b50bfb76_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_b50bfb76_operator_call

// @f4 0x1412b0880
namespace ns_SitWaitMenu_lambda_b50bfb76_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool SitWaitMenu_lambda_b50bfb76_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, entry);
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_b50bfb76_helper_func_cdecl

// @f4 0x1412b08b0
namespace ns_SitWaitMenu_lambda_b0b87be1_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool SitWaitMenu_lambda_b0b87be1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_b0b87be1_operator_call

// @f4 0x1412b08d0
namespace ns_SitWaitMenu_lambda_b0b87be1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool SitWaitMenu_lambda_b0b87be1_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, entry);
    return true;
}
}   // namespace ns_SitWaitMenu_lambda_b0b87be1_helper_func_cdecl

// @f4 0x1412b0900
namespace ns_TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the SitWaitMenu creator with the UI, creating the UI on first use.  src: STRING "SitWaitMenu"
Registration* TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "SitWaitMenu", TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_ctor

// @f4 0x1412b0970
namespace ns_SitWaitMenu_scalar_deleting_dtor {
extern "C" void SitWaitMenu_dtor(void *obj);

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
    void *SitWaitMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::SitWaitMenu_scalar_deleting_dtor(unsigned int flag)
{
    SitWaitMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_SitWaitMenu_scalar_deleting_dtor

// @f4 0x1412b09b0
namespace ns_TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_CreateMenu {
struct SitWaitMenu;
struct MenuCreationContext;
struct ScaleformHeap;

struct HeapDispatch
{
    void (*otherOperations[10])();
    void* (*allocate)(ScaleformHeap* heap, size_t bytes, uint32_t alignment);
};

struct ScaleformHeap
{
    const HeapDispatch* dispatch;
};

extern __declspec(thread) int32_t etMemContextS;
extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

SitWaitMenu* SitWaitMenu_ctor(void* storage, const MenuCreationContext* context);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

SitWaitMenu* TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_CreateMenu(const MenuCreationContext* context)
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    ScaleformHeap* heap = Scaleform_Memory_pGlobalHeap;
    void* storage = heap->dispatch->allocate(heap, 0xf8, 0);
    if (storage)
    {
        SitWaitMenu* menu = SitWaitMenu_ctor(storage, context);
        scope.Leave();
        return menu;
    }
    scope.Leave();
    return 0;
}
}   // namespace ns_TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_CreateMenu

// @f4 0x142aceaf0
namespace ns_init_SitWaitMenu_hFurnitureRef {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int SitWaitMenu_hFurnitureRef;

void init_SitWaitMenu_hFurnitureRef()
{
	SitWaitMenu_hFurnitureRef = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_SitWaitMenu_hFurnitureRef

// @f4 0x142aceb00
namespace ns_init_DEG_15_SitWaitMenu {
extern float DEG_1_SitWaitMenu;
extern float real_41700000;
extern float DEG_15_SitWaitMenu;

void init_DEG_15_SitWaitMenu()
{
	DEG_15_SitWaitMenu = real_41700000 * DEG_1_SitWaitMenu;
}
}   // namespace ns_init_DEG_15_SitWaitMenu

// @f4 0x142aceb20
namespace ns_init_DEG_1_SitWaitMenu {
extern float DEG_TO_RAD_SitWaitMenu;
extern float DEG_1_SitWaitMenu;

void init_DEG_1_SitWaitMenu()
{
    DEG_1_SitWaitMenu = DEG_TO_RAD_SitWaitMenu;
}
}   // namespace ns_init_DEG_1_SitWaitMenu

// @f4 0x142aceb40
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SitWaitMenu {
extern unsigned char EmptyIdentifierSC_SitWaitMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SitWaitMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SitWaitMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_SitWaitMenu

// @f4 0x142aceb50
namespace ns_init_bhkConvert_fBS2HkScaleSC_SitWaitMenu {
extern float fHk2BSScaleSC_SitWaitMenu;
extern float fBS2HkScaleSC_SitWaitMenu;

float init_bhkConvert_fBS2HkScaleSC_SitWaitMenu()
{
    fBS2HkScaleSC_SitWaitMenu = 1.0f / fHk2BSScaleSC_SitWaitMenu;
    return 1.0f / fHk2BSScaleSC_SitWaitMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SitWaitMenu

// @f4 0x142aceb70
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SitWaitMenu {
extern float DEG_15_SitWaitMenu;
extern float fMaxAngleToConsiderForwardC_SitWaitMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SitWaitMenu()
{
    fMaxAngleToConsiderForwardC_SitWaitMenu = DEG_15_SitWaitMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SitWaitMenu

// @f4 0x142aceb90
namespace ns_init_Movement_Constants_fSmallAngleS_SitWaitMenu {
extern float DEG_1_SitWaitMenu;
extern float fSmallAngleS_SitWaitMenu;

void init_Movement_Constants_fSmallAngleS_SitWaitMenu()
{
    fSmallAngleS_SitWaitMenu = DEG_1_SitWaitMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SitWaitMenu

// @f4 0x142acebb0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SitWaitMenu {
extern float DEG_1_SitWaitMenu;
extern float fSmallAngleSpeedS_SitWaitMenu;

void init_Movement_Constants_fSmallAngleSpeedS_SitWaitMenu()
{
    fSmallAngleSpeedS_SitWaitMenu = DEG_1_SitWaitMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SitWaitMenu

// @f4 0x142acebd0
namespace ns_init_g_SitWaitMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_CreateMenu();

uint64_t init_g_SitWaitMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "SitWaitMenu", (void*)&TMenuFactory_SitWaitMenu_g_pSitWaitMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_SitWaitMenuFactory

// @f4 0x142acec10
namespace ns_init_bhkConvert_vBS2HkScaleSC_SitWaitMenu {
extern float fBS2HkScaleSC_SitWaitMenu;
extern float vBS2HkScaleSC_SitWaitMenu;
extern float vBS2HkScaleSC_m128_f32_1_SitWaitMenu;
extern float vBS2HkScaleSC_m128_f32_2_SitWaitMenu;

void init_bhkConvert_vBS2HkScaleSC_SitWaitMenu()
{
	vBS2HkScaleSC_SitWaitMenu = fBS2HkScaleSC_SitWaitMenu;
	vBS2HkScaleSC_m128_f32_1_SitWaitMenu = fBS2HkScaleSC_SitWaitMenu;
	vBS2HkScaleSC_m128_f32_2_SitWaitMenu = fBS2HkScaleSC_SitWaitMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SitWaitMenu

// @f4 0x142acec40
namespace ns_init_bhkConvert_vHk2BSScaleSC_SitWaitMenu {
extern float fHk2BSScaleSC_SitWaitMenu;
extern float vHk2BSScaleSC_SitWaitMenu;
extern float vHk2BSScaleSC_m128_f32_1_SitWaitMenu;
extern float vHk2BSScaleSC_m128_f32_2_SitWaitMenu;

void init_bhkConvert_vHk2BSScaleSC_SitWaitMenu()
{
	vHk2BSScaleSC_SitWaitMenu = fHk2BSScaleSC_SitWaitMenu;
	vHk2BSScaleSC_m128_f32_1_SitWaitMenu = fHk2BSScaleSC_SitWaitMenu;
	vHk2BSScaleSC_m128_f32_2_SitWaitMenu = fHk2BSScaleSC_SitWaitMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SitWaitMenu

// @f4 0x142bf52c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SitWaitMenu {
// src: RTTI BSHandleRefObject (reference count in the low 10 bits)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCountAndHandle;
};

// One slot of the handle table: the referenced object and its handle bits.
struct HandleTableEntry {
    BSHandleRefObject* object;
    uint64_t handleBits;
};

extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];   // the handle table

// src: reasoned name (exit-time destructor: releases every handle table slot, last to first)
void DestroyHandleTable()
{
    int remaining = 0x200000 - 1;
    HandleTableEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    do {
        --entry;
        BSHandleRefObject* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCountAndHandle) & 0x3FF) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SitWaitMenu
