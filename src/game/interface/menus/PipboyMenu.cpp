// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <utility>
#include <string.h>
#include "Setting.h"
#include <intrin.h>

// @f4 0x140b92f20
namespace ns_lambda_3917b636_operator_call_PipboyMenu {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_PipboyMenu(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_PipboyMenu

// @f4 0x140b92f70
namespace ns_lambda_4b841932_operator_call_PipboyMenu {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_PipboyMenu(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_PipboyMenu

// @f4 0x140b92fc0
namespace ns_lambda_2c66d7b2_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_2c66d7b2_operator_call: notify the optional object, then report success.
int lambda_2c66d7b2_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_lambda_2c66d7b2_operator_call

// @f4 0x140b92ff0
namespace ns_lambda_2c66d7b2_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_2c66d7b2_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_2c66d7b2_helper_func_cdecl

// @f4 0x140b93020
namespace ns_PipboyMenu_ctor {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object2
{
    void* m0;
    unsigned int m8;
};

struct PipboyMenu
{
    void* __restrict m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x8];
    unsigned char m20;
    uint8_t pad21[0x1f];
    unsigned char m40;
    uint8_t pad41[0x17];
    unsigned int m58;
    uint8_t pad5c[0x8];
    unsigned char m64;
    uint8_t pad65[0xb];
    unsigned char m70;
    char pad71[0x7];
    unsigned int m78;
    uint8_t pad7c[0xc];
    void* m88;
    uint8_t pad90[0x50];
    void* me0;
    void* me8;
    unsigned char mf0;
    uint8_t padf1[0x1f];
    unsigned char m110;
    uint8_t pad111[0x1f];
    unsigned char m130;
    bool pad131[0x17];
    unsigned char m148;
    uint8_t pad149[0x17];
    unsigned char m160;
    uint8_t pad161[0x17];
    unsigned char m178;
    uint8_t pad179[0x17];
    unsigned char m190;
    uint8_t pad191[0x17];
    unsigned char m1a8;
    uint8_t pad1a9[0x17];
    unsigned char m1c0;
    uint8_t pad1c1[0x5f];
    unsigned char m220;
    uint8_t pad221[0x1f];
    uint8_t m240;
    uint8_t pad241[0x17];
    unsigned int m258;
    bool m25c;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object6
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object7
{
    uint8_t pad0[76];
    float m4c;
};

struct Object8
{
    uint8_t pad0[0x738];
    unsigned char m738;
};

struct StackObj50
{
    float m0;
    float m4;
    float m8;
    float mc;
};

struct StackObj60
{
    void* m0;
    void* m8;
};

extern Object5* BSTSingletonSDMBase_pinstanceS_26;
extern Object6* BSTSingletonSDMBase_pinstanceS_111;
extern Object7* BSTSingletonSDMBase_pinstanceS_254;
extern Object8* pPlayer_2;
extern float fGamepadCursorSpeedPipboy_G_uValue_str;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char PipboyMenu_vftable[];
extern unsigned char PipboyMenu_vftable_2[];
extern unsigned char PipboyMenu_vftable_3[];
extern unsigned char PipboyMenu_vftable_4[];
extern void* BSTSingletonSDMBase_pinstanceS_6;
extern void* volatile BSTSingletonSDMBase_pinstanceS_40;
extern void* BSTSingletonSDMBase_pinstanceS_52;
extern void* BSTSingletonSDMBase_pinstanceS_76;
extern void* BSTSingletonSDMBase_pinstanceS_84;
extern void* BSTSingletonSDMBase_pinstanceS_116;
extern "C" bool TESObjectREFR_GetInterior(void*);
void* BSTEventSource_MenuOpenCloseEvent_RegisterSink(void*, void*);
void* HUDMode_QPipboy();
void* SendHUDMessage_PushHudMode(void*);
void* BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(void*, void*);
void GameMenuBase_ctor(void*);
void* GameMenuBase_SetUpButtonBar(void*, void*, const char*, int);
void* PipboyLogMenu_ctor(void*, Object2*, void*);
void* PipboyMapMenu_ctor(void*, Object2*, void*);
void* PipboyInventoryMenu_ctor(void*, Object2*, void*);
void* BSTArray_ForEach_lambda_08aa2a5f(void*, void*);
void* BSTEventSource_IdleInputEvent_RegisterSink(void*, void*);
void* PipboyPerksMenu_ctor(void*, Object2*, void*);
void* PipboyQuestMenu_ctor(void*, Object2*, void*);
void* PipboyRadioMenu_ctor(void*, Object2*, void*);
void* PipboyPlayerInfoMenu_ctor(void*, Object2*, void*);
void* PipboySpecialMenu_ctor(void*, Object2*, void*);
void* PipboyStatsMenu_ctor(void*, Object2*, void*);
void* PipboyWorkshopMenu_ctor(void*, Object2*, void*);
void* PipboyDataManager_RegisterSink(void*, void*, int);
void* PipboyManager_AddMenuToPipboy(void*, void*, void*, void*);
int PlayerCharacter_GetDifficultyLevel(void*) throw();
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* ControlMap_PushInputContext(void*, int);
unsigned char BSInputDeviceManager_QUsingGamepad(void*);
void* BSScaleformManager_LoadMovie(void*, void*, void*, const char*, const char*, int, float);

void* PipboyMenu_ctor(PipboyMenu* apThis, void* unusedArg2)
{
    StackObj50 tmp3;
    StackObj50 tmp2;
    void* tmp5;
    GameMenuBase_ctor(apThis);
    apThis->m0 = PipboyMenu_vftable;
    apThis->m10 = PipboyMenu_vftable_2;
    apThis->me0 = PipboyMenu_vftable_3;
    apThis->me8 = PipboyMenu_vftable_4;
    Object2* sub = (Object2*)&apThis->mf0;
    memset(sub, 0, 12);
    PipboyStatsMenu_ctor(&apThis->m110, sub, &apThis->m20);
    PipboySpecialMenu_ctor(&apThis->m130, sub, &apThis->m20);
    PipboyPerksMenu_ctor(&apThis->m148, sub, &apThis->m20);
    PipboyInventoryMenu_ctor(&apThis->m160, sub, &apThis->m20);
    PipboyQuestMenu_ctor(&apThis->m178, sub, &apThis->m20);
    PipboyWorkshopMenu_ctor(&apThis->m190, sub, &apThis->m20);
    PipboyLogMenu_ctor(&apThis->m1a8, sub, &apThis->m20);
    PipboyMapMenu_ctor(&apThis->m1c0, sub, &apThis->m20);
    PipboyRadioMenu_ctor(&apThis->m220, sub, &apThis->m20);
    PipboyPlayerInfoMenu_ctor(&apThis->m240, sub, &apThis->m20);
    apThis->m58 |= 0xa0a101;
    apThis->m258 = 0;
    apThis->m25c = 0;
    if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_116) != 0)
    {
        apThis->m58 |= 0x10000;
    }
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_84, 1);
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_84, 2);
    ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_84, 3);
    BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_52, apThis, &apThis->m40, "PipboyMenu", "root1.Menu_mc", 1, 0.0f);
    BSGFxObject_make_unique_ptr_BSGFxShaderFXTarget_Scaleform_GFx_Value(&apThis->m88, &apThis->m20);
    {
      __declspec(align(8)) Object3* sub2 = (Object3*)&apThis->m70;
      unsigned int value20 = apThis->m78;
      StackObj60 tmp;
      void* value21;
      value21 = apThis->m88;
      (&tmp.m0)[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
      tmp.m8 = sub2;
      uint32_t result18 = BSTArrayBase_AddUninitialized(&sub2->m10, &tmp, value20, 8);
      void** p = (void**)sub2->m0 + result18;
      if (p != 0)
      {
          *p = value21;
      }
    }
    GameMenuBase_SetUpButtonBar(apThis, apThis->m88, "ButtonHintBar_mc", 2);
    apThis->m64 = 8;
    SendHUDMessage_PushHudMode((HUDMode_QPipboy()));
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_6, 0);
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_26->m18, &apThis->me0);
    BSTEventSource_IdleInputEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_111->m20, &apThis->me8);
    BSTSingletonSDMBase_pinstanceS_254->m4c = fGamepadCursorSpeedPipboy_G_uValue_str;
    tmp3.m0 = 0.0375f;
    tmp3.m4 = 0.9625f;
    tmp3.m8 = 0.0f;
    tmp3.mc = 1.0f;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 1.0f;
    tmp2.m8 = 0.15f;
    tmp2.mc = 0.85f;
    PipboyManager_AddMenuToPipboy(BSTSingletonSDMBase_pinstanceS_76, apThis, &tmp3, &tmp2);
    PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, &apThis->m240, 9);
    apThis->m25c = !TESObjectREFR_GetInterior(pPlayer_2) && PlayerCharacter_GetDifficultyLevel(pPlayer_2) != 6;
    uint32_t tmp4;
    tmp4 = 0;
    tmp5 = &tmp4;
    BSTArray_ForEach_lambda_08aa2a5f(&pPlayer_2->m738, &tmp5);
    return apThis;
}
}   // namespace ns_PipboyMenu_ctor

// @f4 0x140b933b0
namespace ns_PipboyMenu_dtor {
struct PipboyMenu;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct PipboyMenu
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0xc8];
    void* me0; // +0xe0
    void* me8; // +0xe8
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x1f];
    void* m110; // +0x110
    uint8_t pad118[0x18];
    void* m130; // +0x130
    uint8_t pad138[0x10];
    void* m148; // +0x148
    uint8_t pad150[0x10];
    void* m160; // +0x160
    uint8_t pad168[0x10];
    void* m178; // +0x178
    uint8_t pad180[0x10];
    void* m190; // +0x190
    uint8_t pad198[0x10];
    void* m1a8; // +0x1a8
    uint8_t pad1b0[0x10];
    unsigned char m1c0; // +0x1c0
    uint8_t pad1c1[0x5f];
    void* m220; // +0x220
    uint8_t pad228[0x18];
    void* m240; // +0x240
    uint8_t pad248[0x11];
    unsigned char m259; // +0x259
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object4
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

struct Object5
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_111;
extern Object3* BSTSingletonSDMBase_pinstanceS_26;
extern Object4* BSTSingletonSDMBase_pinstanceS_76;
extern unsigned char BSTEventSink_MenuOpenCloseEvent_vftable[];
extern unsigned char BSTEventSink_PipboyValueChangedEvent_vftable[];
extern unsigned char BSTEventSink_IdleInputEvent_vftable[];
extern unsigned char PipboyMenu_vftable[];
extern unsigned char PipboyMenu_vftable_2[];
extern unsigned char PipboyMenu_vftable_3[];
extern unsigned char PipboyMenu_vftable_4[];
extern void* BSTSingletonSDMBase_pinstanceS_6;
extern void* BSTSingletonSDMBase_pinstanceS_84;
extern void* BSTSingletonSDMBase_pinstanceS_254;
void* BSTEventSource_MenuOpenCloseEvent_UnregisterSink(void*, void*);
void* HUDMode_QPipboy();
void* SendHUDMessage_PopHudMode(void*);
void GameMenuBase_dtor(void*);
void* PipboyMapMenu_dtor(void*);
void* PipboyMenu_RemoveAllDataListeners(void*);
void* BSTEventSource_IdleInputEvent_UnregisterSink(void*, void*);
void* PipboyStatsMenu_StopPerkSound(void*);
void* PlayerCamera_SetAllowAutoVanityMode(void*, unsigned char);
void* Inventory3DManager_ClearModel(void*);
void* ControlMap_PopInputContext(void*, int);
void* Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void*, Object5*, void*);
void* MenuCursor_UnregisterCursor(void*);
void* MenuCursor_RestoreDefaultGamepadCursorSpeed(void*);

void PipboyMenu_dtor(PipboyMenu* apThis)
{
    apThis->m0 = PipboyMenu_vftable;
    apThis->m10 = PipboyMenu_vftable_2;
    apThis->me0 = PipboyMenu_vftable_3;
    apThis->me8 = PipboyMenu_vftable_4;
    PipboyMenu_RemoveAllDataListeners(apThis);
    PipboyStatsMenu_StopPerkSound(&apThis->m110);
    if (BSTSingletonSDMBase_pinstanceS_254 != 0)
    {
        MenuCursor_RestoreDefaultGamepadCursorSpeed(BSTSingletonSDMBase_pinstanceS_254);
        if (apThis->m259 != 0)
        {
            ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_84, 5);
            MenuCursor_UnregisterCursor(BSTSingletonSDMBase_pinstanceS_254);
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_111 != 0)
    {
        BSTEventSource_IdleInputEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_111->m20, &apThis->me8);
    }
    BSTEventSource_MenuOpenCloseEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_26->m18, &apThis->me0);
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_6, 1);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_84, 0x17);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_84, 1);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_84, 2);
    ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_84, 3);
    void* result13 = HUDMode_QPipboy();
    SendHUDMessage_PopHudMode(result13);
    PipboyMenu_RemoveAllDataListeners(apThis);
    if (BSTSingletonSDMBase_pinstanceS_76 != 0)
    {
        Inventory3DManager_ClearModel(&BSTSingletonSDMBase_pinstanceS_76->m40);
    }
    apThis->m240 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m220 = BSTEventSink_PipboyValueChangedEvent_vftable;
    PipboyMapMenu_dtor(&apThis->m1c0);
    apThis->m1a8 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m190 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m178 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m160 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m148 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m130 = BSTEventSink_PipboyValueChangedEvent_vftable;
    apThis->m110 = BSTEventSink_PipboyValueChangedEvent_vftable;
    Object5* sub = (Object5*)&apThis->mf0;
    if ((((uint8_t)(sub->m8 >> 6) & 1)) != 0)
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(sub->m0, sub, sub->m10);
        sub->m0 = 0;
    }
    sub->m8 = 0;
    apThis->me8 = BSTEventSink_IdleInputEvent_vftable;
    apThis->me0 = BSTEventSink_MenuOpenCloseEvent_vftable;
    GameMenuBase_dtor(apThis);
}
}   // namespace ns_PipboyMenu_dtor

// @f4 0x140b93c10
namespace ns_PipboyMenu_PreDisplay {
class BSFixedString;

// src: modding community (UI: the menu manager; GetMenuOpen is UI::GetMenuOpen)
class UI {
public:
    bool GetMenuOpen(const BSFixedString& menu);
};

extern UI* BSTSingletonSDMBase_pinstanceS_26;  // the UI singleton (modding community: UI::GetSingleton)

// src: reasoned layout from this function: the Pipboy manager (flags at +0x1C6, +0x1C7, a count at +0x1A8)
struct PipboyStateView {
    uint8_t unk000[0x40];
    uint8_t unk040[0x168];   // 40
    uint32_t unk1A8;         // 1A8
    uint8_t unk1AC[0x1a];
    bool unk1C6;             // 1C6
    bool unk1C7;             // 1C7
};

// src: RTTI (.?AVPipboyMenu@@); fields from this function
struct PipboyMenuView {
    uint8_t unk000[0x1c0];
    uint8_t unk1C0[8];       // 1C0
};

extern PipboyStateView* BSTSingletonSDMBase_pinstanceS_76;    // the Pipboy manager
const BSFixedString& InterfaceStrings_QExamineMenu();     // the Pipboy menu's name
void Inventory3DManager_Display(void* value);          // a Pipboy manager update
void PipboyMapMenu_InitMapTextures(void* value);          // the menu's update

// src: RTTI (slot 5 of PipboyMenu's vtable); the function's name is not known. Unless the Pipboy menu is open with
// the manager idle (both flags clear and no count), updates the manager's +0x40 member and the menu's +0x1C0 member.
void PipboyMenu_PreDisplay(PipboyMenuView* menu)
{
    UI* ui = BSTSingletonSDMBase_pinstanceS_26;
    bool open = ui->GetMenuOpen(InterfaceStrings_QExamineMenu());
    PipboyStateView* state = BSTSingletonSDMBase_pinstanceS_76;
    if (!open || state->unk1C6 || state->unk1C7 || state->unk1A8) {
        Inventory3DManager_Display(state->unk040);
        PipboyMapMenu_InitMapTextures(menu->unk1C0);
    }
}
}   // namespace ns_PipboyMenu_PreDisplay

// @f4 0x140b93c80
namespace ns_PipboyMenu_AdvanceMovie {
// A 2D point.  src: PC_PDB_2019 (class name)
class NiPoint2 {
public:
    NiPoint2(float x, float y) : x(x), y(y) {}
    float x;
    float y;
};

// Shows a 3D item in a menu.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void RotateModel(const NiPoint2& rotation);
};

// The Pip-Boy's manager.  src: PC_PDB_2019 (class name); layout src: reasoned (the item viewer at +40)
class PipboyManager {
public:
    uint8_t pad00[0x40];
    Inventory3DManager inv3DModelManager;   // +40
};
// The Pip-Boy manager.  src: PC_PDB_2019 (PipboyManager* pinstanceS)
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;

// How fast the Pip-Boy turns an item, per second.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> fPipboyItemRotateSpeed;
// The time the last frame took, in seconds.  src: reasoned
extern float appTimer_fDelta;

// The Pip-Boy's map page.  src: PC_PDB_2019 (class name)
class PipboyMapMenu {
public:
    // src: PC_PDB_2019 (bound name)
    void CheckForMapTexturesLoaded();
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual void ProcessMessage(void* message);
    // src: PC_PDB_2019 (bound name)
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    uint8_t pad08[0x1b8];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The Pip-Boy.  src: PC_PDB_2019 (class name and layout)
class PipboyMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

    PipboyMapMenu MapMenuObj;     // +1C0
};

// Advances the Pip-Boy: turns the shown item by its speed for this frame, checks the map's textures, advances the
// movie.
// src: PC_PDB_2019 0x140b93c80
void PipboyMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    NiPoint2 rotation(fPipboyItemRotateSpeed.uValue.f * appTimer_fDelta, 0.0f);
    BSTSingletonSDMBase_pinstanceS_76->inv3DModelManager.RotateModel(rotation);
    MapMenuObj.CheckForMapTexturesLoaded();
    IMenu::AdvanceMovie(afTimeDelta, auiTime);
}
}   // namespace ns_PipboyMenu_AdvanceMovie

// @f4 0x140b93d00
namespace ns_PipboyMenu_CanAdvanceMovie {
uint8_t JobListManager_CheckState(uint32_t);
uint8_t IMenu_CanAdvanceMovie();

bool PipboyMenu_CanAdvanceMovie()
{
    if (IMenu_CanAdvanceMovie() != 0) {
        if (JobListManager_CheckState(1) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_PipboyMenu_CanAdvanceMovie

// @f4 0x140b93d30
namespace ns_PipboyMenu_MapCodeObjectFunctions {
class SWFToCodeFunctionHandler {
public:
    void MapCodeMethodToASFunction(const char* name, unsigned id);
};

class PipboyMenu : public SWFToCodeFunctionHandler {
public:
    void MapCodeObjectFunctions();
};

void PipboyMenu::MapCodeObjectFunctions()
{
    MapCodeMethodToASFunction("PlaySound", 0);
    MapCodeMethodToASFunction("PlaySmallTransition", 1);
    MapCodeMethodToASFunction("PopulatePipboyInfoObj", 2);
    MapCodeMethodToASFunction("onNewPage", 3);
    MapCodeMethodToASFunction("onNewTab", 4);
    MapCodeMethodToASFunction("toggleMovementToDirectional", 40);
    MapCodeMethodToASFunction("UseStimpak", 5);
    MapCodeMethodToASFunction("UseRadaway", 6);
    MapCodeMethodToASFunction("ShowPerksMenu", 7);
    MapCodeMethodToASFunction("PlayPerkSound", 8);
    MapCodeMethodToASFunction("StopPerkSound", 9);
    MapCodeMethodToASFunction("onPerksTabOpen", 10);
    MapCodeMethodToASFunction("onPerksTabClose", 11);
    MapCodeMethodToASFunction("SelectItem", 12);
    MapCodeMethodToASFunction("onInvItemSelection", 13);
    MapCodeMethodToASFunction("updateItem3D", 14);
    MapCodeMethodToASFunction("SetQuickkey", 15);
    MapCodeMethodToASFunction("ItemDrop", 16);
    MapCodeMethodToASFunction("SortItemList", 17);
    MapCodeMethodToASFunction("ExamineItem", 18);
    MapCodeMethodToASFunction("onComponentViewToggle", 19);
    MapCodeMethodToASFunction("ToggleComponentFavorite", 20);
    MapCodeMethodToASFunction("onShowHotKeys", 39);
    MapCodeMethodToASFunction("onQuestSelection", 22);
    MapCodeMethodToASFunction("SetQuestActive", 21);
    MapCodeMethodToASFunction("ShowQuestOnMap", 23);
    MapCodeMethodToASFunction("ShowWorkshopOnMap", 24);
    MapCodeMethodToASFunction("RegisterMap", 25);
    MapCodeMethodToASFunction("UnregisterMap", 26);
    MapCodeMethodToASFunction("FastTravel", 29);
    MapCodeMethodToASFunction("HasSetPlayerMarkerRequest", 32);
    MapCodeMethodToASFunction("SetPlayerMarker", 33);
    MapCodeMethodToASFunction("ClearPlayerMarker", 34);
    MapCodeMethodToASFunction("onSwitchBetweenWorldLocalMap", 35);
    MapCodeMethodToASFunction("CenterMarkerRequest", 36);
    MapCodeMethodToASFunction("onModalOpen", 37);
    MapCodeMethodToASFunction("CheckHardcoreModeFastTravel", 30);
    MapCodeMethodToASFunction("RefreshMapMarkers", 31);
    MapCodeMethodToASFunction("ToggleRadioStationActiveStatus", 38);
}
}   // namespace ns_PipboyMenu_MapCodeObjectFunctions

// @f4 0x140b94e10
namespace ns_PipboyMenu_RefreshMapMarkers {
struct Local18;
struct Type;

struct Local18
{
	void* p0;
};

struct Member738_Type
{
	char data[0x8];
};

struct Type
{
	char pad00[0x738];
	Member738_Type k738;
};

extern Type* pPlayer_2;
void BSTArray_ForEach_lambda_08aa2a5f(void*, void*);

void PipboyMenu_RefreshMapMarkers(void*, unsigned int auiArg1)
{
	Local18 kLocal18;
	kLocal18.p0 = &auiArg1;
	BSTArray_ForEach_lambda_08aa2a5f(&pPlayer_2->k738, &kLocal18);
}
}   // namespace ns_PipboyMenu_RefreshMapMarkers

// @f4 0x140b94e50
namespace ns_PipboyMenu_ShouldHandleEvent {
bool JobListManager_CheckState(uint32_t mode);

struct MenuState {
    uint8_t unk00[0x1a8];
    uint32_t pendingCount;
    uint8_t unk1ac[0x1a];
    bool busy;
    bool locked;
};

extern MenuState* BSTSingletonSDMBase_pinstanceS_76;

struct MenuOwner {
    bool PipboyMenu_ShouldHandleEvent();

    uint8_t unk00[0x248];
    uint8_t openCount;
};

// True when no menu blocks the action.
bool MenuOwner::PipboyMenu_ShouldHandleEvent() {
    return !JobListManager_CheckState(1) && !(openCount > 0) && !BSTSingletonSDMBase_pinstanceS_76->busy && !BSTSingletonSDMBase_pinstanceS_76->locked && !BSTSingletonSDMBase_pinstanceS_76->pendingCount;
}
}   // namespace ns_PipboyMenu_ShouldHandleEvent

// @f4 0x140b96070
namespace ns_PipboyMenu_UpdateSitWaitVisibility {
extern "C" void* BSTSingletonSDMBase_pinstanceS_76;
extern "C" bool PipboyManager_QPipboyActive(void* self);
extern "C" void IMenu_SetMenuCanBeVisible(void* self, bool flag);

struct Cls {
    uint8_t unk00[0x25B];
    uint8_t unk25B;
};

extern "C" void PipboyMenu_UpdateSitWaitVisibility(Cls* self)
{
    if (self->unk25B == 0) {
        if (PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_76)) {
            IMenu_SetMenuCanBeVisible(self, true);
            return;
        }
    }
    IMenu_SetMenuCanBeVisible(self, false);
}
}   // namespace ns_PipboyMenu_UpdateSitWaitVisibility

// @f4 0x140b960c0
namespace ns_PipboyMenu_SetShowingModalMessage {
void PipboyMenu_RefreshCursor(char*);
void PipboyManager_TriggerScreenEffect(char*, uint32_t);
extern char* BSTSingletonSDMBase_pinstanceS_76;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_SetShowingModalMessage(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x25A)) = arg1;
    PipboyMenu_RefreshCursor(arg0);
    char* value2 = BSTSingletonSDMBase_pinstanceS_76;
    PipboyManager_TriggerScreenEffect(value2, 3);
}
}   // namespace ns_PipboyMenu_SetShowingModalMessage

// @f4 0x140b960f0
namespace ns_ProcessTutorialEvent {
struct PageEventEntry {
    unsigned short key;
    const char* eventName;
    PageEventEntry* next;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned* hash, unsigned key, unsigned seed);

struct OverwriteExisting {};

struct PageEventMap {
    unsigned reserved;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    PageEventEntry* end;
    void* allocator;
    PageEventEntry* entries;

    bool BSTScatterTableKernel_SetAt_PipboyMenu(PageEventEntry*, unsigned, const unsigned short&, const char* const&, const OverwriteExisting&);
    void BSTScatterTableBase_Rehash_PipboyMenu();

    unsigned size() const { return capacity - freeCount; }

    void insert(const unsigned short& key, const char* const& name)
    {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        const unsigned bucketHash = hash;
        OverwriteExisting overwrite;
        while (!BSTScatterTableKernel_SetAt_PipboyMenu(entries, bucketHash, key, name, overwrite))
            BSTScatterTableBase_Rehash_PipboyMenu();
    }

    bool find(unsigned short key, const char*& result) const
    {
        unsigned hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        PageEventEntry* match = 0;
        if (entries) {
            PageEventEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        const bool found = match != 0;
        if (found)
            result = match->eventName;
        return found;
    }
};

struct EventString {
    const char* data;
};
struct PageEvent {
    EventString name;
    void* sender;
};
struct PageEventSource {};
struct MenuManager {
    unsigned char menuState[0x120];
    PageEventSource pageEvents;
};
extern PageEventMap PipboyTutorialEventMap_at_8;
extern unsigned CurrPage;
extern unsigned StoredTabs[];
extern MenuManager* BSTSingletonSDMBase_pinstanceS_26;
extern EventString* BSFixedString_ctor_char(EventString*, const char*);
extern void BSFixedString_ctor_BSFixedString(EventString*, const EventString*);
extern void BSFixedString_dtor(EventString*);
extern void BSTEventSource_TutorialEvent_Notify(PageEventSource*, const PageEvent*);

void ProcessTutorialEvent_u_int(unsigned tab)
{
    if (!PipboyTutorialEventMap_at_8.size()) {
        PipboyTutorialEventMap_at_8.insert(0x000, "OnEnterPipBoyStatusPage");
        PipboyTutorialEventMap_at_8.insert(0x100, "OnEnterPipBoyInvWeaponsPage");
        PipboyTutorialEventMap_at_8.insert(0x101, "OnEnterPipBoyInvApparelPage");
        PipboyTutorialEventMap_at_8.insert(0x102, "OnEnterPipBoyInvAidPage");
        PipboyTutorialEventMap_at_8.insert(0x200, "OnEnterPipBoyDataQuestPage");
        PipboyTutorialEventMap_at_8.insert(0x300, "OnEnterPipBoyMapPage");
        PipboyTutorialEventMap_at_8.insert(0x400, "OnEnterPipBoyRadioPage");
        PipboyTutorialEventMap_at_8.insert(0x0ff, "OnExitPipBoyStatTab");
        PipboyTutorialEventMap_at_8.insert(0x1ff, "OnExitPipBoyInvTab");
        PipboyTutorialEventMap_at_8.insert(0x2ff, "OnExitPipBoyDataTab");
        PipboyTutorialEventMap_at_8.insert(0x3ff, "OnExitPipBoyMapTab");
        PipboyTutorialEventMap_at_8.insert(0x4ff, "OnExitPipBoyRadioTab");
    }
    const char* eventName = 0;
    {
        EventString name;
        PageEvent event;
        EventString* acquired;
        if (tab < 5) {
            if (!PipboyTutorialEventMap_at_8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(tab) << 8) | 0xff),
                    eventName))
                return;
            acquired = BSFixedString_ctor_char(&name, eventName);
        } else {
            const unsigned active = CurrPage;
            if (!PipboyTutorialEventMap_at_8.find(
                    static_cast<unsigned short>((static_cast<unsigned char>(active) << 8) |
                                                static_cast<unsigned char>(StoredTabs[active])),
                    eventName))
                return;
            acquired = BSFixedString_ctor_char(&name, eventName);
        }
        BSFixedString_ctor_BSFixedString(&event.name, acquired);
        event.sender = 0;
        BSTEventSource_TutorialEvent_Notify(&BSTSingletonSDMBase_pinstanceS_26->pageEvents, &event);
        BSFixedString_dtor(&event.name);
        BSFixedString_dtor(&name);
    }
}
}   // namespace ns_ProcessTutorialEvent

// @f4 0x140b96960
namespace ns_nsPipboyMenu_ResetPipboyState {
extern "C" void* BSTSingletonSDMBase_pinstanceS_40;
extern "C" uint32_t CurrPage;
extern "C" uint64_t StoredTabs;
extern "C" uint64_t StoredTabs_2;
extern "C" uint32_t StoredTabs_4;
extern "C" void PipboyDataManager_Clear(void* self);
extern "C" void PipboyDataManager_Populate(void* self, uint8_t flag);
extern "C" void PipboyInventoryMenu_ClearStoredSelections();

extern "C" void nsPipboyMenu_ResetPipboyState(uint8_t flag)
{
    PipboyDataManager_Clear(BSTSingletonSDMBase_pinstanceS_40);
    PipboyDataManager_Populate(BSTSingletonSDMBase_pinstanceS_40, flag);
    CurrPage = 0;
    StoredTabs = 0;
    StoredTabs_2 = 0;
    StoredTabs_4 = 0;
    PipboyInventoryMenu_ClearStoredSelections();
}
}   // namespace ns_nsPipboyMenu_ResetPipboyState

// @f4 0x140b96af0
namespace ns_lambda_08aa2a5f_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESObjectREFR_GetMapMarkerData(void*);
void* TravelMarkerStateChange_NotifyOfChange(void*, void*, int, int);

int lambda_08aa2a5f_operator_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(apArg2, &tmp);
    void* value8 = tmp;
    if (tmp != 0)
    {
        Object3* value2 = (Object3*)tmp;
        void* result2 = TESObjectREFR_GetMapMarkerData(tmp);
        if (result2 != 0)
        {
            TravelMarkerStateChange_NotifyOfChange(apArg2, result2, apArg1->m0->m0, 0);
        }
        Object4* sub = (Object4*)&value2->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value8 = value2;
    }
    return 1;
}
}   // namespace ns_lambda_08aa2a5f_operator_call

// @f4 0x140b96b90
namespace ns_lambda_dc7ed4b8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_dc7ed4b8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_dc7ed4b8_operator_call

// @f4 0x140b96c10
namespace ns_lambda_fc69a33e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fc69a33e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_fc69a33e_operator_call

// @f4 0x140b96c90
namespace ns_lambda_84c130cc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_84c130cc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_84c130cc_operator_call

// @f4 0x140b96d10
namespace ns_lambda_00bb7fc2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_00bb7fc2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_00bb7fc2_operator_call

// @f4 0x140b96d90
namespace ns_lambda_74acd47f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
void BSResource_Streamer_RescheduleEntry_TES(void* apList, void* apObject, unsigned int auiValue);

bool lambda_74acd47f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES(BSTSingletonSDMBase_pinstanceS_16 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_74acd47f_operator_call

// @f4 0x140b96e20
namespace ns_lambda_adf36b61_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adf36b61_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_adf36b61_operator_call

// @f4 0x140b96e70
namespace ns_lambda_adf36b61_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_adf36b61_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_adf36b61_helper_func_cdecl

// @f4 0x140b96ef0
namespace ns_lambda_ee9bf4be_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_ee9bf4be_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_ee9bf4be_operator_call

// @f4 0x140b96f10
namespace ns_lambda_ee9bf4be_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_ee9bf4be_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, sink);
    return true;
}
}   // namespace ns_lambda_ee9bf4be_helper_func_cdecl

// @f4 0x140b96f40
namespace ns_lambda_75c29e4f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_75c29e4f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_75c29e4f_operator_call

// @f4 0x140b96f90
namespace ns_lambda_75c29e4f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_75c29e4f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_75c29e4f_helper_func_cdecl

// @f4 0x140b96ff0
namespace ns_lambda_11da5daa_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_11da5daa_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_11da5daa_operator_call
