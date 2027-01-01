// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <new>
#include "types/BSInputDeviceManager.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "enums/UserEvents.h"
#include "types/ActionInput.h"
#include "enums/PipboyManager_LOWER_REASON.h"
#include "enums/PipboyManager_PipboyScreenEffectTriggerType.h"

// @f4 0x140b94080  game/interface/menus/PipboyMenu.cpp:392
namespace ns_PipboyMenu_Call {
// PipboyMenu_Call: PipboyMenu, virtual slot 1 (src: RTTI). The movie's call handler:
// one case per registered callback id.

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    void* pData;
};

struct TutorialEvent {
    TutorialEvent(const BSFixedString& text) : EventName(text), pAssocMsg(0) {}
    BSFixedString EventName;
    void* pAssocMsg;
};

struct MovieInterface;
struct Value;
void Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const Value*, bool) throw();
bool Scaleform_GFx_Value_ObjectInterface_Invoke(MovieInterface*, void*, Value*, const char*, const Value*, size_t, bool) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface*, Value*, void*) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(MovieInterface*, Value*, void*) throw();

struct Value {
    MovieInterface* pObjectInterface;
    enum Type { Undefined, Boolean = 2, Int = 3, UInt = 4, Number = 5, String = 6, Array = 9, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; int32_t sinteger; double floating; void* object; bool boolean; const char* text; const char** managedText; } mValue;
    void* DataAux;
    Value() : pObjectInterface(0), type(Undefined) {}
    explicit Value(uint32_t value) : pObjectInterface(0), type(UInt) { mValue.integer = value; }
    Value(const Value& src) : pObjectInterface(0), type(src.type), mValue(src.mValue), DataAux(src.DataAux) {
        if (src.IsManaged()) {
            pObjectInterface = src.pObjectInterface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.object);
        }
    }
    ~Value() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.object);
            pObjectInterface = 0;
        }
        type = Undefined;
    }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.object);
            pObjectInterface = 0;
        }
        type = Undefined;
    }
    Type GetType() const { return static_cast<Type>(type & Mask); }
    bool IsString() const { return (type & Mask) == String; }
    const char* GetString() const {
        if (IsManaged())
            return *mValue.managedText;
        return mValue.text;
    }
    void SetBoolean(bool v) {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.object);
            pObjectInterface = 0;
        }
        type = Boolean;
        mValue.boolean = v;
    }
    void Set(const char* name, const Value& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.object, name, &value, (type & Mask) == Display);
    }
    bool Invoke(const char* name, Value* result, const Value* args, size_t count) {
        return Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.object, result, name, args, count, (type & Mask) == Display);
    }
};

struct Params {
    Value* pRetVal;
    void* pMovie;
    Value* pThis;
    Value* pArgsWithThisRef;
    Value* pArgs;
    uint32_t ArgCount;
    uint32_t unk2C;
    int32_t userData;
};

struct PipboyStatsMenu { uint8_t unk00[0x50]; };
struct PipboyInventoryMenu { uint8_t unk00[0x18]; };
struct PipboyQuestMenu { uint8_t unk00[0x48]; };
struct PipboyMapMenu { uint8_t unk00[0x50]; };
struct PipboyRadioMenu { uint8_t unk00[0x3a]; };

struct PipboyMenu {
    void* vtable;
    uint8_t unk08[0x18];
    Value MenuObj;
    uint8_t unk40[0xb0];
    Value DataObj;
    PipboyStatsMenu quest;
    PipboyInventoryMenu inventory;
    PipboyQuestMenu radio;
    PipboyMapMenu map;
    uint32_t MapMenuObj_CenteredQuestMarkerID;
    uint32_t MapMenuObj_CenteredMapMarkerID;
    uint64_t unk218;
    PipboyRadioMenu workshop;
    bool ShowingModalMessage;
};

struct MarkerHandle {
    MarkerHandle() {}
    uint32_t iBits;
};

struct MapData {
    MarkerHandle PipboyMapData_GetTravelLocationRefr(uint32_t index) throw();
};

struct PipDataManager { uint8_t unk00[0x7f0]; MapData map; };

struct PipboyManager {
    uint8_t unk00[0x1a8];
    uint32_t eLoweringReason;
    float RadioController;
    uint8_t unk1B0[8];
    MarkerHandle FastTravelLocation;
};

struct Interface {
    uint8_t unk00[0x120];
    uint8_t eventSource[0xe0];
    uint32_t unk200;
};

struct ItemSelection {
    ItemSelection() {}
    uint64_t unk[4];
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern uint32_t CurrPage;
extern uint32_t StoredTabs[5];
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
extern PipDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
extern void* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
extern Interface* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void UIUtils_PlayPipboySound(const char* sound) throw();
void UIUtils_PlayMenuSound_char(const char* sound) throw();
void PipboyManager_TriggerScreenEffect(PipboyManager* manager, uint32_t value) throw();
void PipboyManager_LowerPipboy(PipboyManager* manager, uint32_t value) throw();
void Scaleform_GFx_Value_operator_assign(Value* dst, const Value* src) throw();
void PipboyInventoryMenu_UpdatePageFilter(PipboyInventoryMenu* page) throw();
void PipboyInventoryMenu_UpdateStoredSelections(PipboyInventoryMenu* page) throw();
void PipboyMenu_OnLeavePage(PipboyMenu* menu, uint32_t page) throw();
void PipboyMenu_OnEnterPage(PipboyMenu* menu, uint32_t page) throw();
void PipboyMenu_UpdatePipboyData(PipboyMenu* menu) throw();
void PlayerControls_DoAction(void* a, uint32_t b, uint32_t c) throw();
void PipboyInventoryMenu_OnNewTab(PipboyInventoryMenu* page, uint32_t tab) throw();
void ProcessTutorialEvent(uint32_t a) throw();
void PipboyStatsMenu_UseStimpak(PipboyStatsMenu* page) throw();
void PipboyStatsMenu_UseRadaway(PipboyStatsMenu* page) throw();
void PipboyStatsMenu_StopPerkSound(PipboyStatsMenu* page) throw();
void PipboyStatsMenu_PlayPerkSound(PipboyStatsMenu* page, uint32_t a) throw();
void ControlMap_PushInputContext(void* a, uint32_t b) throw();
void ControlMap_PopInputContext(void* a, uint32_t b) throw();
void PipboyInventoryMenu_OnSelectItem(PipboyInventoryMenu* page, int32_t a) throw();
void PipboyInventoryMenu_UpdateSelectionData(PipboyInventoryMenu* page, int32_t a, Value* b, Value* c, Value* d) throw();
void PipboyInventoryMenu_UpdateItem3D(PipboyInventoryMenu* page, int32_t a) throw();
void PipboyInventoryMenu_SetQuickkey(PipboyInventoryMenu* page, int32_t a, uint32_t b) throw();
void PipboyInventoryMenu_DropCurrentItem(PipboyInventoryMenu* page, int32_t a, uint32_t b) throw();
ItemSelection Scaleform_GFx_Value_ctor_HUDCompassMarker(const Value* a) throw();
void PipboyInventoryMenu_ToggleNextValidSort(PipboyInventoryMenu* page, const ItemSelection& a) throw();
void PipboyInventoryMenu_ExamineCurrentItem(PipboyInventoryMenu* page, int32_t a) throw();
void PipboyInventoryMenu_DisableItem3D(PipboyInventoryMenu* page) throw();
void PipboyInventoryMenu_EnableItem3D(PipboyInventoryMenu* page) throw();
void PipboyInventoryMenu_ToggleComponentFavorite(uint32_t a) throw();
void PipboyQuestMenu_ToggleQuestActiveStatus(PipboyQuestMenu* page, Value* a) throw();
void PipboyQuestMenu_PopulateObjectivesData(PipboyQuestMenu* page, Value* a, Value* b, Value* c) throw();
void PipboyMenu_SetMapTab(PipboyMenu* menu, bool a) throw();
void PipboyMapMenu_SetMapPageObj(PipboyMapMenu* page, Value* a) throw();
void PipboyMapMenu_ClearMapPageObj(PipboyMapMenu* page) throw();
bool nsPipboyMenu_CheckHardcoreFastTravel(uint32_t a) throw();
void PipboyMenu_RefreshMapMarkers(PipboyMenu* menu, uint32_t a) throw();
bool PipboyMapMenu_CheckFastTravel(PipboyMapMenu* page, uint32_t a) throw();
void* InterfaceStrings_QPipboyMenu() throw();
void UIMessageQueue_AddMessage(void* queue, void* name, uint32_t type) throw();
void PipboyMapMenu_CheckPlayerMarker(PipboyMapMenu* page) throw();
void PipboyMapMenu_SetPlayerMarker(PipboyMapMenu* page, float x, float y) throw();
void PipboyMapMenu_ClearPlayerMarker(PipboyMapMenu* page) throw();
void PipboyMapMenu_GetCenterMarker(PipboyMapMenu* page, bool a) throw();
void PipboyMenu_RefreshCursor(PipboyMenu* menu) throw();
bool RadioManager_QPlayerRadioEnabled() throw();
float RadioManager_QCurrentPlayerFreq() throw();
void RadioManager_EnablePlayerRadio(bool a, bool b) throw();
static inline bool IsCurrentRate(double rate) { return RadioManager_QCurrentPlayerFreq() == (float)rate; }
void PipboyRadioMenu_ToggleRadioMode(PipboyRadioMenu* page) throw();
void BSTEventSource_TutorialEvent_Notify(void* source, TutorialEvent* event) throw();

void PipboyMenu_Call(PipboyMenu* menu, Params* params)
{
    switch (params->userData) {
    case 0:
        if (params->ArgCount == 1 && params->pArgs->IsString())
            UIUtils_PlayPipboySound(params->pArgs->GetString());
        break;

    case 1:
        PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_SMALL_TRANSITION);
        UIUtils_PlayMenuSound_char("UIMenuPopUpGeneric");
        break;

    case 2:
        if (params->ArgCount == 1) {
            Value* data = &menu->DataObj;
            Scaleform_GFx_Value_operator_assign(data, params->pArgs);
            data->Set("CurrentPage", Value(CurrPage));
            data->Set("CurrentTab", Value(StoredTabs[CurrPage]));
            PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_PIPBOY_OPEN);
            PipboyInventoryMenu_UpdatePageFilter(&menu->inventory);
            PipboyInventoryMenu_UpdateStoredSelections(&menu->inventory);
            PipboyMenu_OnEnterPage(menu, CurrPage);
            PipboyMenu_UpdatePipboyData(menu);
        }
        break;

    case 3:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::UInt) {
                if (CurrPage != arg->mValue.integer) {
                    PipboyMenu_OnLeavePage(menu, CurrPage);
                    if (CurrPage < params->pArgs->mValue.integer)
                        UIUtils_PlayPipboySound("UIPipBoyRotaryVerticalDown");
                    else
                        UIUtils_PlayPipboySound("UIPipBoyRotaryVerticalUp");
                    PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_CATEGORY_CHANGE);
                    CurrPage = params->pArgs->mValue.integer;
                    menu->DataObj.Set("CurrentPage", Value(params->pArgs->mValue.integer));
                    menu->DataObj.Set("CurrentTab", Value(StoredTabs[CurrPage]));
                    PipboyMenu_OnEnterPage(menu, CurrPage);
                    PipboyMenu_UpdatePipboyData(menu);
                }
            }
        }
        break;

    case 4:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::UInt) {
                const char* sound;
                if (StoredTabs[CurrPage] < arg->mValue.integer) {
                    PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_PIPBOY_TAB, ActionInput::AP_TRY);
                    sound = "UIPipBoyRotaryHorizontalRight";
                } else {
                    PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_PlayerControls, DO_ACTION_PIPBOY_TAB_PREVIOUS, ActionInput::AP_TRY);
                    sound = "UIPipBoyRotaryHorizontalLeft";
                }
                UIUtils_PlayPipboySound(sound);
                PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_TAB_CHANGE);
                StoredTabs[CurrPage] = params->pArgs->mValue.integer;
                menu->DataObj.Set("CurrentTab", Value(params->pArgs->mValue.integer));
                switch (CurrPage) {
                case 1:
                    PipboyInventoryMenu_OnNewTab(&menu->inventory, StoredTabs[1]);
                    break;
                }
                ProcessTutorialEvent(5);
                PipboyMenu_UpdatePipboyData(menu);
            }
        }
        break;

    case 5:
        PipboyStatsMenu_UseStimpak(&menu->quest);
        break;

    case 6:
        PipboyStatsMenu_UseRadaway(&menu->quest);
        break;

    case 7:
        PipboyManager_LowerPipboy(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_LOWER_REASON::LR_PERK_GRID);
        PipboyStatsMenu_StopPerkSound(&menu->quest);
        UIUtils_PlayMenuSound_char("UIMenuOK");
        break;

    case 8:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::UInt) {
                if (BSTSingletonSDMBase_pinstanceS_PipboyManager->eLoweringReason == 0)
                    PipboyStatsMenu_PlayPerkSound(&menu->quest, arg->mValue.integer);
            }
        }
        break;

    case 9:
        PipboyStatsMenu_StopPerkSound(&menu->quest);
        break;

    case 10:
        ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_LEVELUPMENU_PREVNEXT);
        break;

    case 11:
        ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, UserEvents::ICI_LEVELUPMENU_PREVNEXT);
        break;

    case 12:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Int)
                PipboyInventoryMenu_OnSelectItem(&menu->inventory, arg->mValue.sinteger);
        }
        break;

    case 13:
        if (params->ArgCount == 4) {
            Value* arg = params->pArgs;
            if (arg[0].GetType() == Value::Int && arg[1].GetType() == Value::Array && arg[2].GetType() == Value::Array)
                PipboyInventoryMenu_UpdateSelectionData(&menu->inventory, arg[0].mValue.sinteger, &arg[1], &arg[2], &arg[3]);
        }
        break;

    case 14:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Int)
                PipboyInventoryMenu_UpdateItem3D(&menu->inventory, arg->mValue.sinteger);
        }
        break;

    case 15:
        if (params->ArgCount == 2) {
            Value* arg = params->pArgs;
            if (arg[0].GetType() == Value::Int && arg[1].GetType() == Value::UInt)
                PipboyInventoryMenu_SetQuickkey(&menu->inventory, arg[0].mValue.sinteger, arg[1].mValue.integer);
        }
        break;

    case 16:
        if (params->ArgCount == 2) {
            Value* arg = params->pArgs;
            if (arg[0].GetType() == Value::Int && arg[1].GetType() == Value::UInt)
                PipboyInventoryMenu_DropCurrentItem(&menu->inventory, arg[0].mValue.sinteger, arg[1].mValue.integer);
        }
        break;

    case 17:
        if (params->ArgCount == 1)
            PipboyInventoryMenu_ToggleNextValidSort(&menu->inventory, Scaleform_GFx_Value_ctor_HUDCompassMarker(params->pArgs));
        break;

    case 18:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Int)
                PipboyInventoryMenu_ExamineCurrentItem(&menu->inventory, arg->mValue.sinteger);
        }
        break;

    case 19:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Boolean) {
                if (arg->mValue.boolean)
                    PipboyInventoryMenu_DisableItem3D(&menu->inventory);
                else
                    PipboyInventoryMenu_EnableItem3D(&menu->inventory);
                PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_SMALL_TRANSITION);
            }
        }
        break;

    case 20:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::UInt)
                PipboyInventoryMenu_ToggleComponentFavorite(arg->mValue.integer);
        }
        break;

    case 21:
        if (params->ArgCount == 1)
            PipboyQuestMenu_ToggleQuestActiveStatus(&menu->radio, params->pArgs);
        break;

    case 22:
        if (params->ArgCount == 3) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Array)
                PipboyQuestMenu_PopulateObjectivesData(&menu->radio, &arg[0], &arg[1], &arg[2]);
        }
        break;

    case 23:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::UInt) {
                menu->MapMenuObj_CenteredQuestMarkerID = arg->mValue.integer;
                PipboyMenu_SetMapTab(menu, true);
                Value page(3u);
                menu->MenuObj.Invoke("TryToSetPage", 0, &page, 1);
            }
        }
        break;

    case 24:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::UInt) {
                menu->MapMenuObj_CenteredMapMarkerID = arg->mValue.integer;
                PipboyMenu_SetMapTab(menu, true);
                Value page(3u);
                menu->MenuObj.Invoke("TryToSetPage", 0, &page, 1);
            }
        }
        break;

    case 25:
        if (params->ArgCount == 1)
            PipboyMapMenu_SetMapPageObj(&menu->map, params->pArgs);
        break;

    case 26:
        PipboyMapMenu_ClearMapPageObj(&menu->map);
        break;

    case 30:
        params->pRetVal->SetBoolean(nsPipboyMenu_CheckHardcoreFastTravel(params->pArgs->mValue.integer));
        break;

    case 31:
        PipboyMenu_RefreshMapMarkers(menu, params->pArgs->mValue.integer);
        break;

    case 29:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::UInt) {
                if (PipboyMapMenu_CheckFastTravel(&menu->map, arg->mValue.integer)) {
                    MarkerHandle fastTravelLoc = BSTSingletonSDMBase_pinstanceS_PipboyDataManager->map.PipboyMapData_GetTravelLocationRefr(params->pArgs->mValue.integer);
                    BSTSingletonSDMBase_pinstanceS_PipboyManager->FastTravelLocation = fastTravelLoc;
                    void* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
                    UIMessageQueue_AddMessage(queue, InterfaceStrings_QPipboyMenu(), UIMT_HIDE);
                }
            }
        }
        break;

    case 32:
        PipboyMapMenu_CheckPlayerMarker(&menu->map);
        break;

    case 33:
        if (params->ArgCount == 2) {
            Value* arg = params->pArgs;
            if (arg[0].GetType() == Value::Number && arg[1].GetType() == Value::Number) {
                PipboyMapMenu_SetPlayerMarker(&menu->map, (float)arg[0].mValue.floating, (float)arg[1].mValue.floating);
                PipboyMenu_UpdatePipboyData(menu);
            }
        }
        break;

    case 34:
        PipboyMapMenu_ClearPlayerMarker(&menu->map);
        PipboyMenu_UpdatePipboyData(menu);
        break;

    case 35:
        PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_MAP_CHANGE);
        PipboyMenu_SetMapTab(menu, StoredTabs[3] == 1);
        PipboyMenu_UpdatePipboyData(menu);
        break;

    case 36:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Boolean)
                PipboyMapMenu_GetCenterMarker(&menu->map, arg->mValue.boolean);
        }
        break;

    case 37:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Boolean) {
                menu->ShowingModalMessage = arg->mValue.boolean;
                PipboyMenu_RefreshCursor(menu);
                PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_SMALL_TRANSITION);
            }
        }
        break;

    case 38:
        if (params->ArgCount == 1) {
            Value value(params->pArgs[0]);
            if (RadioManager_QPlayerRadioEnabled() && IsCurrentRate(value.mValue.floating)) {
                PipboyRadioMenu_ToggleRadioMode(&menu->workshop);
                RadioManager_EnablePlayerRadio(false, true);
            } else {
                RadioManager_EnablePlayerRadio(true, true);
                BSTSingletonSDMBase_pinstanceS_PipboyManager->RadioController = (float)value.mValue.floating;
            }
        }
        break;

    case 39:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Boolean) {
                if (arg->mValue.boolean) {
                    menu->ShowingModalMessage = true;
                    PipboyMenu_RefreshCursor(menu);
                    PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_SMALL_TRANSITION);
                    UIUtils_PlayPipboySound("UIPipBoyFavoriteMenuUp");
                    BSTEventSource_TutorialEvent_Notify(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->eventSource, &TutorialEvent(BSFixedString("OnEnterPipBoyFavorites")));
                } else {
                    menu->ShowingModalMessage = false;
                    PipboyMenu_RefreshCursor(menu);
                    PipboyManager_TriggerScreenEffect(BSTSingletonSDMBase_pinstanceS_PipboyManager, PipboyManager_PipboyScreenEffectTriggerType::PSETT_SMALL_TRANSITION);
                    UIUtils_PlayPipboySound("UIPipBoyFavoriteMenuDown");
                    BSTEventSource_TutorialEvent_Notify(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->eventSource, &TutorialEvent(BSFixedString("OnExitPipBoyFavorites")));
                }
            }
        }
        break;

    case 40:
        if (params->ArgCount == 1) {
            Value* arg = params->pArgs;
            if (arg->GetType() == Value::Boolean) {
                if (arg->mValue.boolean) {
                    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk200++;
                } else if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk200 != 0) {
                    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk200--;
                }
            }
        }
        break;
    }
}
}   // namespace ns_PipboyMenu_Call

// @f4 0x140b94eb0  game/interface/menus/PipboyMenu.cpp:1268
namespace ns_PipboyMenu_HandleEvent_ButtonEvent {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    BSFixedString(const BSFixedString& arString) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& arString) throw();
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

enum INPUT_DEVICE
{
    INPUT_DEVICE_NONE = -1,
    INPUT_DEVICE_KEYBOARD = 0,
    INPUT_DEVICE_MOUSE = 1,
    INPUT_DEVICE_GAMEPAD = 2
};

enum INPUT_EVENT_TYPE
{
    INPUT_EVENT_TYPE_BUTTON = 0,
    INPUT_EVENT_TYPE_NONE = 7
};

enum HANDLED_RESULT
{
    HANDLED_RESULT_UNHANDLED = 0,
    HANDLED_RESULT_CONTINUE = 1,
    HANDLED_RESULT_STOP = 2
};

// src: PC_PDB_2019 (InputEvent)
class InputEvent
{
public:
    InputEvent() : eDevice(INPUT_DEVICE_NONE), _DeviceID(0), eEventType(INPUT_EVENT_TYPE_NONE), pNext(0), uiTimeCode(0xFFFFFFFF), eHandled(HANDLED_RESULT_UNHANDLED) {}
    virtual ~InputEvent() {}
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    INPUT_DEVICE eDevice;
    int _DeviceID;
    INPUT_EVENT_TYPE eEventType;
    InputEvent* pNext;
    unsigned int uiTimeCode;
    mutable HANDLED_RESULT eHandled;
};

// src: PC_PDB_2019 (IDEvent)
class IDEvent : public InputEvent
{
public:
    IDEvent() : strUserEvent(BSShaderDataEmptyPath()), iIDCode(-1), bDisabled(false) {}

    BSFixedString strUserEvent;
    int iIDCode;
    bool bDisabled;
};

// src: PC_PDB_2019 (ButtonEvent)
class ButtonEvent : public IDEvent
{
public:
    ButtonEvent() : fValue(0.0f), fHeldDownSecs(0.0f) { eEventType = INPUT_EVENT_TYPE_BUTTON; }

    void Init(INPUT_DEVICE aeDevice, int aiDeviceID, int aiIDCode, float afValue, float afHeldDownSecs) throw();
    bool QJustPressed() const { return fValue != 0.0f && fHeldDownSecs == 0.0f; }
    bool QReleased() const { return fValue == 0.0f && fHeldDownSecs >= 0.0f; }

    float fValue;
    float fHeldDownSecs;
};

namespace UserEvents
{
const BSFixedString& QL3() throw();
const BSFixedString& QZoomOut();
} // namespace UserEvents

// src: PC_PDB_2019 (BSInputEventUser)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void HandleEvent(const ButtonEvent* apEvent);

    bool bInputEventHandlingEnabled;
};

// src: PC_PDB_2019 (IMenu)
class IMenu : public BSInputEventUser
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent) throw();
};

// IMenu::ShouldHandleEvent(const ButtonEvent*): its symbol spells ButtonEvent as a struct.
bool IMenu_ShouldHandleEvent(IMenu* apMenu, const ButtonEvent* apEvent);

// src: PC_PDB_2019 (GameMenuBase)
class GameMenuBase : public IMenu
{
};

// src: PC_PDB_2019 (PipboyMenu)
class PipboyMenu : public GameMenuBase
{
public:
    virtual void HandleEvent(const ButtonEvent* apEvent);
};

// src: PC_PDB_2019 (BSInputEventReceiver)
class PipboyManagerSink
{
public:
    virtual ~PipboyManagerSink();
};

// src: PC_PDB_2019 (PipboyManager)
class PipboyManager : public PipboyManagerSink, public BSInputEventUser
{
public:
    void StartExamineMode();
    void StopExamineMode();
};

// src: PC_PDB_2019 (BSInputEnableLayer)
class BSInputEnableLayer
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    unsigned int DecRef();

    unsigned int uiLayerID;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    __forceinline void Release()
    {
        T* pOld = 0;
        if (pPtr)
        {
            pOld = pPtr;
            pPtr = 0;
        }
        if (pOld && pOld->DecRef() == 0)
            MemoryManager::Instance().Deallocate(pOld, false);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace UserEvents
{
enum SENDER_ID
{
    SENDER_ID_NONE = 0,
    SENDER_ID_MENU = 1,
    SENDER_ID_PIPBOY = 2
};
} // namespace UserEvents

// src: PC_PDB_2019 (BSInputEnableManager)
class BSInputEnableManager
{
    friend class PipboyMenu;

public:
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& arspLayer, const char* apDebugName);

private:
    void EnableOtherEvent(unsigned int auiLayerID, unsigned int auiFlags, bool abEnable, UserEvents::SENDER_ID aeSender);
};

// src: PC_PDB_2019 (BSPCGamepadDeviceHandler)
class BSPCGamepadDeviceHandler
{
public:
    virtual ~BSPCGamepadDeviceHandler();
    virtual void Poll();
    virtual void Shutdown();
    virtual void IsConnected();
    virtual void Slot20();
    virtual void ClearInputState();
    virtual void SetVibration();
    virtual void SetDirectionRepeatRates();
    virtual void RestoreDirectionRepeatRates();
    virtual void SetDeviceLight();
    virtual void ResetDeviceLight();
    virtual bool IsRemoteController() const;
};


// BSInputDeviceManager: the gamepad handler getter.
BSPCGamepadDeviceHandler* BSInputDeviceManager_QGamepad(BSInputDeviceManager* apManager);

extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern BSTSmartPointer<BSInputEnableLayer> spInputLayer_2;

// The function-local strings "Select" and "ZoomIn", their guards and their atexit destructors.
extern BSFixedString UserEvents_QSelect_SelectStr;
extern unsigned int UserEvents_QSelect_local_static_guard;
void atexit_UserEvents_QSelect_SelectStr();
extern BSFixedString UserEvents_QZoomIn_ZoomInStr;
extern unsigned int UserEvents_QZoomIn_local_static_guard;
void atexit_UserEvents_QZoomIn_ZoomInStr();

// src: PC_PDB_2019 0x140b94eb0
void PipboyMenu::HandleEvent(const ButtonEvent* apEvent)
{
    bool bIsRemoteControl = BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) && BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager)->IsRemoteController();
    if (!(UserEvents_QSelect_local_static_guard & 1))
    {
        UserEvents_QSelect_local_static_guard |= 1;
        new (&UserEvents_QSelect_SelectStr) BSFixedString("Select");
        atexit(atexit_UserEvents_QSelect_SelectStr);
    }
    if (apEvent->QUserEvent() == UserEvents_QSelect_SelectStr)
    {
        if (apEvent->QJustPressed() && !bIsRemoteControl)
        {
            BSTSingletonSDMBase_pinstanceS_PipboyManager->StartExamineMode();
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->AllocateNewLayer(spInputLayer_2, "Pipboy Examine Mode Input Layer");
            BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->EnableOtherEvent(spInputLayer_2->uiLayerID, 0x200, false, UserEvents::SENDER_ID_PIPBOY);
        }
        else if (apEvent->QReleased())
        {
            if (bIsRemoteControl)
            {
                ButtonEvent tempEvent;
                tempEvent.Init(INPUT_DEVICE_GAMEPAD, 0, 0, 0.0f, 0.0f);
                tempEvent.strUserEvent = UserEvents::QL3();
                IMenu::HandleEvent(&tempEvent);
            }
            else
            {
                BSTSingletonSDMBase_pinstanceS_PipboyManager->StopExamineMode();
                spInputLayer_2.Release();
            }
        }
        apEvent->eHandled = HANDLED_RESULT_STOP;
    }
    if (BSTSingletonSDMBase_pinstanceS_PipboyManager->ShouldHandleEvent(apEvent))
        BSTSingletonSDMBase_pinstanceS_PipboyManager->HandleEvent(apEvent);
    if (IMenu_ShouldHandleEvent(this, apEvent))
        IMenu::HandleEvent(apEvent);
    if (apEvent->eHandled != HANDLED_RESULT_STOP)
    {
        if (!(UserEvents_QZoomIn_local_static_guard & 1))
        {
            UserEvents_QZoomIn_local_static_guard |= 1;
            new (&UserEvents_QZoomIn_ZoomInStr) BSFixedString("ZoomIn");
            atexit(atexit_UserEvents_QZoomIn_ZoomInStr);
        }
        if (apEvent->QUserEvent() == UserEvents_QZoomIn_ZoomInStr || apEvent->QUserEvent() == UserEvents::QZoomOut())
            apEvent->eHandled = HANDLED_RESULT_STOP;
    }
}
}   // namespace ns_PipboyMenu_HandleEvent_ButtonEvent
