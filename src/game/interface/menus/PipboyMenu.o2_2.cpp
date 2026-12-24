// Functions of game/interface/menus/PipboyMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"

// @f4 0x140b95210
namespace ns_PipboyMenu_HandleEvent_ThumbstickEvent {
// src: PC_PDB_2019 (event hierarchy and thumbstick fields)
enum DIRECTION_VAL
{
    DIRECTION_NONE = 0
};

class InputEvent
{
public:
    virtual ~InputEvent();

    void* inputDevice;
    InputEvent* next;
    uint64_t eventData18;
    uint32_t eventData20;
    mutable uint32_t handled;
};

class IDEvent : public InputEvent
{
public:
    const char* userEvent;
    uint32_t idCode;
    uint32_t eventData34;
};

class ThumbstickEvent : public IDEvent
{
public:
    enum THUMBSTICK_ID
    {
        kLeftStick = 11,
        kRightStick = 12
    };

    float fXValue;
    float fYValue;
    DIRECTION_VAL ePrevDir;
    DIRECTION_VAL eCurrDir;

    DIRECTION_VAL GetDirection() const throw()
    {
        return ePrevDir == DIRECTION_NONE && eCurrDir != DIRECTION_NONE
                   ? eCurrDir
                   : DIRECTION_NONE;
    }
};

// src: PC_PDB_2019 (input callback names)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* event);
    virtual void OnKinectEvent(const class KinectEvent* event);
    virtual void OnDeviceConnectEvent(const class DeviceConnectEvent* event);
    virtual void OnThumbstickEvent(const ThumbstickEvent* event);
};

class BSInputDeviceManager;

// src: reasoned name (gamepad availability is queried before examining an item)
class BSGamepadDevice
{
public:
    virtual ~BSGamepadDevice();
    virtual void Initialize();
    virtual void Poll(float timeDelta);
    virtual void Release();
    virtual void GetButtonNameFromID();
    virtual void GetButtonIDFromName();
    virtual void GetKeyCodeFromID();
    virtual void Reset();
    virtual void DeviceSlot08();
    virtual void DeviceSlot09();
    virtual void DeviceSlot10();
    virtual bool IsEnabled() const;
};

BSGamepadDevice* BSInputDeviceManager_QGamepad(BSInputDeviceManager* manager);

// src: RTTI (event-sink and input-user bases)
class PipboyAnimationSink
{
public:
    virtual ~PipboyAnimationSink();
};

class PipboyManager : public PipboyAnimationSink, public BSInputEventUser
{
public:
    // The intervening manager state has not been identified.
    uint64_t state010;
    uint64_t state018;
    uint64_t state020;
    uint64_t state028;
    uint64_t state030;
    uint64_t state038;
    uint64_t state040;
    uint64_t state048;
    uint64_t state050;
    uint64_t state058;
    uint64_t state060;
    uint64_t state068;
    uint64_t state070;
    uint64_t state078;
    uint64_t state080;
    uint64_t state088;
    uint64_t state090;
    uint64_t state098;
    uint64_t state0A0;
    uint64_t state0A8;
    uint64_t state0B0;
    uint64_t state0B8;
    uint64_t state0C0;
    uint64_t state0C8;
    uint64_t state0D0;
    uint64_t state0D8;
    uint64_t state0E0;
    uint64_t state0E8;
    uint64_t state0F0;
    uint64_t state0F8;
    uint64_t state100;
    uint64_t state108;
    uint64_t state110;
    uint64_t state118;
    uint64_t state120;
    uint64_t state128;
    uint64_t state130;
    uint64_t state138;
    uint64_t state140;
    uint64_t state148;
    uint64_t state150;
    uint64_t state158;
    uint64_t state160;
    uint64_t state168;
    uint64_t state170;
    uint64_t state178;
    uint64_t state180;
    uint64_t state188;
    uint64_t state190;
    uint64_t state198;
    uint64_t state1A0;
    uint32_t examineMode;
};

namespace Scaleform
{
namespace GFx
{
// src: PC_PDB_2019 (class and called members)
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Int = 4,
        VT_DisplayObject = 10,
        VTF_Managed = 0x40,
        VTF_TypeMask = 0x8F
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* object, Value* result, const char* name, const Value* args,
                    uint64_t argCount, bool isDisplayObject) throw(); // Q14: The call needs no cleanup frame.
        void ObjectRelease(Value* value, void* object) throw(); // Q14: The call needs no cleanup frame.
    };

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union
    {
        void* pObject;
        int IValue;
    } Data;
    uintptr_t DataAux;

    Value() throw() : pObjectInterface(0), Type(VT_Undefined) {}

    void SetInt(int value) throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
        Type = VT_Int;
        Data.IValue = value;
    }

    ~Value() throw()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, Data.pObject);
    }

    bool IsManagedValue() const throw()
    {
        return (Type & VTF_Managed) != 0;
    }

    bool IsDisplayObject() const
    {
        return (Type & VTF_TypeMask) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount) const throw()
    {
        return pObjectInterface->Invoke(Data.pObject, result, name, args, argCount,
                                        IsDisplayObject());
    }
};
}
}

// src: RTTI (submenu classes) and PC_PDB_2019 (member names and layout)
class PipboySubMenu
{
public:
    virtual ~PipboySubMenu();
    Scaleform::GFx::Value* menuObj;
    Scaleform::GFx::Value* dataObj;
};

class PipboyStatsMenu : public PipboySubMenu
{
    void* statsState;
};

class PipboySpecialMenu : public PipboySubMenu {};
class PipboyPerksMenu : public PipboySubMenu {};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    bool ExamineCurrentItem(int itemIndex);
};

class PipboyQuestMenu : public PipboySubMenu {};
class PipboyWorkshopMenu : public PipboySubMenu {};
class PipboyLogMenu : public PipboySubMenu {};

class PipboyMapMenu : public PipboySubMenu
{
public:
    void OnLeftStickInput(float x, float y);
    void OnRightStickInput(float x, float y);
};

// src: RTTI (menu function handler)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();
    uint32_t refCount;
    Scaleform::GFx::Value menuObj;
};

// src: PC_PDB_2019 (size of the menu base)
class GameMenuBase : public SWFToCodeFunctionHandler
{
    // The intervening menu state has not been identified.
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint64_t state60;
    uint64_t state68;
    uint64_t state70;
    uint64_t state78;
    uint64_t state80;
    uint64_t state88;
    uint64_t state90;
    uint64_t state98;
    uint64_t stateA0;
    uint64_t stateA8;
    uint64_t stateB0;
    uint64_t stateB8;
    uint64_t stateC0;
    uint64_t stateC8;
    };

struct MenuOpenCloseEvent;
struct IdleInputEvent;

// src: PC_PDB_2019 (event-sink bases)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class PipboyMenu : public GameMenuBase,
                   public BSTEventSink<MenuOpenCloseEvent>,
                   public BSTEventSink<IdleInputEvent>
{
public:
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    Scaleform::GFx::Value DataObj;
    PipboyStatsMenu StatsMenuObj;
    PipboySpecialMenu SpecialMenuObj;
    PipboyPerksMenu PerksMenuObj;
    PipboyInventoryMenu InventoryMenuObj;
    PipboyQuestMenu QuestMenuObj;
    PipboyWorkshopMenu WorkshopMenuObj;
    PipboyLogMenu LogMenuObj;
    PipboyMapMenu MapMenuObj;
};

enum MEM_CONTEXT
{
    kPipboyMenuMemContext = 0x44
};

extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

// src: PC_PDB_2019 (memory-context scope)
class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) throw() : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~AutoMemContext() throw()
    {
        etMemContextS_2 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;
extern unsigned CurrPage;
extern bool bleftDebounce;
extern const float fPipboyDeadZone_uValue_str;
extern const __m128 xmm_7fffffff7fffffff7fffffff7fffffff;

// src: reasoned name (clear the sign bit of the thumbstick axis)
static inline float StickMagnitude(float position)
{
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(position), xmm_7fffffff7fffffff7fffffff7fffffff));
}

enum
{
    kInventoryPage = 1,
    kMapPage = 3,
    kEventHandled = 2
};

// src: PC_PDB_2019 0x140b95210
void PipboyMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    if (apEvent->idCode == ThumbstickEvent::kRightStick &&
        CurrPage == kInventoryPage && BSTSingletonSDMBase_pinstanceS_76->examineMode == 0 &&
        BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_116) && BSInputDeviceManager_QGamepad(BSTSingletonSDMBase_pinstanceS_116)->IsEnabled())
    {
        InventoryMenuObj.ExamineCurrentItem(-1);
    }

    if (BSTSingletonSDMBase_pinstanceS_76->ShouldHandleEvent(apEvent))
    {
        BSTSingletonSDMBase_pinstanceS_76->OnThumbstickEvent(apEvent);
        apEvent->handled = kEventHandled;
        return;
    }

    if (apEvent->idCode == ThumbstickEvent::kLeftStick)
    {
        if (CurrPage == kMapPage)
        {
            MapMenuObj.OnLeftStickInput(apEvent->fXValue, apEvent->fYValue);
        }
        else if (!bleftDebounce && StickMagnitude(apEvent->fXValue) > fPipboyDeadZone_uValue_str)
        {
            AutoMemContext context(kPipboyMenuMemContext);
            menuObj.Invoke(!(apEvent->fXValue >= 0.0f) ? "gotoPrevTab" : "gotoNextTab", 0, 0, 0);
            bleftDebounce = true;
        }

        if (StickMagnitude(apEvent->fXValue) >= fPipboyDeadZone_uValue_str)
        {
            apEvent->handled = kEventHandled;
            return;
        }

        apEvent->handled = kEventHandled;
        bleftDebounce = false;
        return;
    }
    else
    {
        if (CurrPage == kMapPage)
            MapMenuObj.OnRightStickInput(apEvent->fXValue, apEvent->fYValue);

        if (apEvent->ePrevDir == DIRECTION_NONE && apEvent->eCurrDir != DIRECTION_NONE &&
            menuObj.IsDisplayObject())
        {
            AutoMemContext context(kPipboyMenuMemContext);
            Scaleform::GFx::Value directionVal;
            directionVal.SetInt(apEvent->GetDirection());
            menuObj.Invoke("onRightThumbstickInput", 0, &directionVal, 1);
        }
    }

    apEvent->handled = kEventHandled;
}
}   // namespace ns_PipboyMenu_HandleEvent_ThumbstickEvent

// @f4 0x140b954e0
namespace ns_PipboyMenu_HandleEvent_MouseMoveEvent {
extern "C" void* BSTSingletonSDMBase_pinstanceS_76;

struct Vtbl {
    void* unk00;
    bool (*fn08)(void*);
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void (*fn30)(void*, void*);
};

extern "C" void PipboyMenu_HandleEvent(void* self, void* arg)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_76);
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(obj + 8);
    if (!vtbl->fn08(obj + 8)) {
        return;
    }
    uint8_t* obj2 = reinterpret_cast<uint8_t*>(BSTSingletonSDMBase_pinstanceS_76);
    Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(obj2 + 8);
    vtbl2->fn30(obj2 + 8, arg);
}
}   // namespace ns_PipboyMenu_HandleEvent_MouseMoveEvent

// @f4 0x140b95530
namespace ns_PipboyMenu_OnButtonEventRelease {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
char* InterfaceStrings_QPipboyMenu();
void UIMessageQueue_AddMessage(char*, char*, uint32_t);
extern char atexit_UserEvents_QCancel_CancelStr[];
extern char atexit_UserEvents_QPipboy_PipboyStr[];
extern char* BSTSingletonSDMBase_pinstanceS_35;
extern char* UserEvents_QCancel_CancelStr;
extern char* UserEvents_QPipboy_PipboyStr;
extern uint32_t UserEvents_QCancel_local_static_guard;
extern uint32_t UserEvents_QPipboy_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PipboyMenu_OnButtonEventRelease(char* arg0, char* arg1)
{
    uint32_t value1 = UserEvents_QCancel_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QCancel_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QCancel_CancelStr, "Cancel");
        atexit_atonexit(atexit_UserEvents_QCancel_CancelStr);
    }
    char* value6 = UserEvents_QCancel_CancelStr;
    char* value7 = *reinterpret_cast<char**>(arg1);
    if (value7 != value6) {
        uint32_t value8 = UserEvents_QPipboy_local_static_guard;
        if ((value8 & 1) == 0) {
            uint32_t value9 = value8 | 1;
            UserEvents_QPipboy_local_static_guard = value9;
            BSFixedString_ctor_char(&UserEvents_QPipboy_PipboyStr, "Pipboy");
            atexit_atonexit(atexit_UserEvents_QPipboy_PipboyStr);
        }
        char* value13 = UserEvents_QPipboy_PipboyStr;
        char* value14 = *reinterpret_cast<char**>(arg1);
        if (value14 != value13) {
            return false;
        }
        char* value15 = BSTSingletonSDMBase_pinstanceS_35;
        char* result16 = InterfaceStrings_QPipboyMenu();
        UIMessageQueue_AddMessage(value15, result16, 3);
        return true;
    }
    char* value18 = BSTSingletonSDMBase_pinstanceS_35;
    char* result19 = InterfaceStrings_QPipboyMenu();
    UIMessageQueue_AddMessage(value18, result19, 3);
    return true;
}
}   // namespace ns_PipboyMenu_OnButtonEventRelease

// @f4 0x140b955f0
namespace ns_PipboyMenu_ProcessEvent_IdleInputEvent_BSTEventSource_IdleInputEvent {
extern void* BSTSingletonSDMBase_pinstanceS_85;
void PlayerControls_DoAction(void* dispatcher, int command, int argument);

class PipboyMenu  // src: RTTI
{
public:
    int ProcessEvent(const bool& state);
};

int PipboyMenu::ProcessEvent(const bool& state)
{
    if (state) {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_85, 53, 2);
    } else {
        PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_85, 70, 2);
    }
    return 0;
}
}   // namespace ns_PipboyMenu_ProcessEvent_IdleInputEvent_BSTEventSource_IdleInputEvent

// @f4 0x140b95620
namespace ns_PipboyMenu_ProcessEvent_MenuOpenCloseEvent_BSTEventSource_MenuOpenCloseEvent {
// src: PC_PDB_2019 0x140b95620
// Real name: PipboyMenu::ProcessEvent

extern "C" void PipboyInventoryMenu_DisableItem3D(void*);
extern "C" bool PipboyManager_QPipboyActive(void*);
extern "C" void Inventory3DManager_EnableRendering(void*, void*);
extern "C" void Inventory3DManager_DisableRendering(void*, void*);
extern "C" void* BSFixedString_ctor_char(void*, const char*);
extern "C" void* InterfaceStrings_QBookMenu();
extern "C" void* InterfaceStrings_QConsole();
extern "C" void* InterfaceStrings_QExamineMenu();
extern "C" void* InterfaceStrings_QLevelUpMenu();
extern "C" void* InterfaceStrings_QPipboyHolotapeMenu();
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void IMenu_SetMenuCanBeVisible(void*, bool);
extern "C" int atexit(void (*)());

template <class T> class BSTEventSource;
enum BSEventNotifyControl { kContinue = 0 };
class MenuOpenCloseEvent { public: BSFixedString MenuName; bool bOpening; };
template <class T> class BSTEventSource { public: char pad[88]; };
class PipboyMenu {
public:
    virtual BSEventNotifyControl ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>*);
    unsigned char pad[608];
};

// The menu base this event sink is embedded in, seen from PipboyMenu::this - 0xe0.
struct MenuBaseView {
    unsigned char pad0[0x258];
    unsigned char DisableInputCounter;        // +0x258
    unsigned char pad1[2];
    bool bPipboyHiddenByAnotherMenu;          // +0x25b
};

// The player-facing part of the menu object, from the PipboyMenu pointer.
struct PipboyMenuView {
    unsigned char pad0[0x17b];
    bool bPipboyHidden;                       // +0x17b
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_76;               // PipboyManager* pinstanceS
extern "C" BSFixedString strExamineMenuDisable_PipboyMenu;       // BSFixedString strExamineMenuDisable
extern "C" unsigned int S20_PipboyMenu;        // init guard
extern "C" char string_715[];              // "ExamineMenuDisable"
extern "C" void atexit_PipboyMenu_ProcessEvent_strExamineMenuDisable();              // exit-time destructor

BSEventNotifyControl PipboyMenu::ProcessEvent(MenuOpenCloseEvent const& arEvent, BSTEventSource<MenuOpenCloseEvent>* /*formal*/) {
    void* const pEvent = (void*)&arEvent;
    void* r8 = *(void**)InterfaceStrings_QBookMenu();
    if (*(void**)pEvent != r8) {
        r8 = *(void**)InterfaceStrings_QConsole();
        if (*(void**)pEvent != r8) {
            void* rcx = *(void**)InterfaceStrings_QExamineMenu();
            if (*(void**)pEvent != rcx) {
                rcx = *(void**)InterfaceStrings_QLevelUpMenu();
                if (*(void**)pEvent != rcx) {
                    rcx = *(void**)InterfaceStrings_QPipboyHolotapeMenu();
                    if (*(void**)pEvent != rcx) {
                        rcx = *(void**)InterfaceStrings_QTerminalMenu();
                        if (*(void**)pEvent != rcx) return kContinue;
                    }
                }
            }
        }
    }
    MenuBaseView* const pMenu = (MenuBaseView*)((char*)this - 0xe0);
    PipboyMenuView* const pView = (PipboyMenuView*)this;
    if (arEvent.bOpening)
        pMenu->DisableInputCounter++;
    else if (pMenu->DisableInputCounter)
        pMenu->DisableInputCounter--;

    if (*(void**)pEvent != *(void**)InterfaceStrings_QExamineMenu() &&
        *(void**)pEvent != *(void**)InterfaceStrings_QPipboyHolotapeMenu())
        return kContinue;

    if (!(S20_PipboyMenu & 1)) {
        S20_PipboyMenu |= 1;
        BSFixedString_ctor_char(&strExamineMenuDisable_PipboyMenu, string_715);
        atexit(&atexit_PipboyMenu_ProcessEvent_strExamineMenuDisable);
    }

    if (arEvent.bOpening && *(void**)pEvent == *(void**)InterfaceStrings_QPipboyHolotapeMenu()) {
        Inventory3DManager_DisableRendering((char*)BSTSingletonSDMBase_pinstanceS_76 + 0x40, &strExamineMenuDisable_PipboyMenu);
        PipboyInventoryMenu_DisableItem3D((char*)this + 0x80);
        pView->bPipboyHidden = 1;
        IMenu_SetMenuCanBeVisible(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_76));
    } else if (!arEvent.bOpening) {
        Inventory3DManager_EnableRendering((char*)BSTSingletonSDMBase_pinstanceS_76 + 0x40, &strExamineMenuDisable_PipboyMenu);
        pView->bPipboyHidden = 0;
        IMenu_SetMenuCanBeVisible(pMenu, !pMenu->bPipboyHiddenByAnotherMenu && PipboyManager_QPipboyActive(BSTSingletonSDMBase_pinstanceS_76));
    }
    return kContinue;
}
}   // namespace ns_PipboyMenu_ProcessEvent_MenuOpenCloseEvent_BSTEventSource_MenuOpenCloseEvent

// @f4 0x140b957c0
namespace ns_PipboyMenu_UpdateStoredPipboyPage {
void BSFixedString_ctor_char(char**, const char*);
void atexit_atonexit(char*);
char* UserEvents_QQuickData();
char* UserEvents_QQuickMap(char*);
char* UserEvents_QQuickRadio(char*);
extern char atexit_UserEvents_QQuickInventory_QuickInventoryStr[];
extern char atexit_UserEvents_QQuickStats_QuickStatsStr[];
extern char* UserEvents_QQuickInventory_QuickInventoryStr;
extern char* UserEvents_QQuickStats_QuickStatsStr;
extern uint32_t CurrPage;
extern uint32_t UserEvents_QQuickInventory_local_static_guard;
extern uint32_t UserEvents_QQuickStats_local_static_guard;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_UpdateStoredPipboyPage(char* arg0)
{
    uint32_t value1 = UserEvents_QQuickStats_local_static_guard;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        UserEvents_QQuickStats_local_static_guard = value2;
        BSFixedString_ctor_char(&UserEvents_QQuickStats_QuickStatsStr, "QuickStats");
        atexit_atonexit(atexit_UserEvents_QQuickStats_QuickStatsStr);
    }
    char* value6 = UserEvents_QQuickStats_QuickStatsStr;
    char* value7 = *reinterpret_cast<char**>(arg0);
    if (value7 == value6) {
        CurrPage = 0;
        return;
    }
    uint32_t value8 = UserEvents_QQuickInventory_local_static_guard;
    if ((value8 & 1) == 0) {
        uint32_t value9 = value8 | 1;
        UserEvents_QQuickInventory_local_static_guard = value9;
        BSFixedString_ctor_char(&UserEvents_QQuickInventory_QuickInventoryStr, "QuickInventory");
        atexit_atonexit(atexit_UserEvents_QQuickInventory_QuickInventoryStr);
    }
    char* value13 = UserEvents_QQuickInventory_QuickInventoryStr;
    char* value14 = *reinterpret_cast<char**>(arg0);
    if (value14 == value13) {
        CurrPage = 1;
        return;
    }
    char* result15 = UserEvents_QQuickData();
    char* value16 = *reinterpret_cast<char**>(result15);
    char* value17 = *reinterpret_cast<char**>(arg0);
    if (value17 == value16) {
        CurrPage = 2;
        return;
    }
    char* result18 = UserEvents_QQuickMap(value16);
    char* value19 = *reinterpret_cast<char**>(result18);
    char* value20 = *reinterpret_cast<char**>(arg0);
    if (value20 == value19) {
        CurrPage = 3;
        return;
    }
    char* result21 = UserEvents_QQuickRadio(value19);
    uint32_t value22 = CurrPage;
    char* value23 = *reinterpret_cast<char**>(result21);
    char* value24 = *reinterpret_cast<char**>(arg0);
    uint32_t value25 = value24 == value23 ? 4 : value22;
    CurrPage = value25;
}
}   // namespace ns_PipboyMenu_UpdateStoredPipboyPage

// @f4 0x140b958d0
namespace ns_PipboyMenu_RefreshCursor {
namespace UserEvents
{
    enum INPUT_CONTEXT_ID { kContextPipboy = 5 };
}

class ControlMap
{
public:
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
};

class UI
{
public:
    void RefreshCursor();
};

class MenuCursor
{
public:
    void CenterCursor();
};

class BSInputDeviceManager;
bool BSInputDeviceManager_QUsingGamepad(BSInputDeviceManager* self);

extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern ControlMap* BSTSingletonSDMBase_pinstanceS_84;
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;
extern MenuCursor* BSTSingletonSDMBase_pinstanceS_254;
extern unsigned CurrPage;

class GameMenuBase
{
public:
    char pad00[0x58];
    unsigned int uiMenuFlags;           // 0x58
};

class PipboyMenu : public GameMenuBase
{
public:
    void RefreshCursor();

    char pad5c[0x259 - 0x5c];
    bool PipboyCursorEnabled;           // 0x259
    bool ShowingModalMessage;           // 0x25a
};

// src: PC_PDB_2019 0x140b958d0
void PipboyMenu::RefreshCursor()
{
    bool bShowCursor = false;
    if (CurrPage == 3 && !ShowingModalMessage)
        bShowCursor = true;
    if (!BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_116))
        bShowCursor = true;

    if (bShowCursor != PipboyCursorEnabled)
    {
        PipboyCursorEnabled = bShowCursor;
        if (bShowCursor)
        {
            if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_116))
                BSTSingletonSDMBase_pinstanceS_84->PushInputContext(UserEvents::kContextPipboy);
            uiMenuFlags |= 4;
        }
        else
        {
            uiMenuFlags &= ~4u;
            if (BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_116))
                BSTSingletonSDMBase_pinstanceS_84->PopInputContext(UserEvents::kContextPipboy);
        }
        BSTSingletonSDMBase_pinstanceS_26->RefreshCursor();
        if (PipboyCursorEnabled && BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_116))
            BSTSingletonSDMBase_pinstanceS_254->CenterCursor();
    }
}
}   // namespace ns_PipboyMenu_RefreshCursor

// @f4 0x140b959f0
namespace ns_PipboyMenu_ShouldProcessInput {
struct GlobalState {
    uint8_t unk000[0x1a8];
    int unk1a8;
    uint8_t unk1ac[0x1c6 - 0x1ac];
    uint8_t flag1c6;
    uint8_t flag1c7;
};

struct ObjectState {
    uint8_t unk000[0x258];
    uint8_t field258;
};

extern GlobalState* BSTSingletonSDMBase_pinstanceS_76;

bool PipboyMenu_ShouldProcessInput(ObjectState* obj)
{
    if (obj->field258 > 0)
        goto fail;

    {
        GlobalState* g = BSTSingletonSDMBase_pinstanceS_76;
        if (g->flag1c6 != 0)
            goto fail;
        if (g->flag1c7 != 0)
            goto fail;
        if (g->unk1a8 != 0)
            goto fail;
    }

    return true;

fail:
    return false;
}
}   // namespace ns_PipboyMenu_ShouldProcessInput

// @f4 0x140b95a30
namespace ns_PipboyMenu_UpdatePipboyData {
void PipboyMenu_RefreshCursor(char*);
void Scaleform_GFx_Value_ObjectInterface_Invoke(char*, char*, uint32_t, const char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PipboyMenu_UpdatePipboyData(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x110));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x110)))[2]((arg0 + 0x110));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x130));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x130)))[2]((arg0 + 0x130));
    char* value5 = *reinterpret_cast<char**>((arg0 + 0x148));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x148)))[2]((arg0 + 0x148));
    char* value7 = *reinterpret_cast<char**>((arg0 + 0x160));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x160)))[2]((arg0 + 0x160));
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x178));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x178)))[2]((arg0 + 0x178));
    char* value11 = *reinterpret_cast<char**>((arg0 + 0x190));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x190)))[2]((arg0 + 0x190));
    char* value13 = *reinterpret_cast<char**>((arg0 + 0x1A8));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x1A8)))[2]((arg0 + 0x1A8));
    char* value15 = *reinterpret_cast<char**>((arg0 + 0x1C0));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x1C0)))[2]((arg0 + 0x1C0));
    char* value17 = *reinterpret_cast<char**>((arg0 + 0x220));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x220)))[2]((arg0 + 0x220));
    char* value19 = *reinterpret_cast<char**>((arg0 + 0x240));
    (*reinterpret_cast<void (***)(char*)>((arg0 + 0x240)))[2]((arg0 + 0x240));
    PipboyMenu_RefreshCursor(arg0);
    uint32_t value22 = *reinterpret_cast<uint32_t*>((arg0 + 0x28));
    char* value23 = *reinterpret_cast<char**>((arg0 + 0x30));
    char* value24 = *reinterpret_cast<char**>((arg0 + 0x20));
    uint32_t value25 = value22 & 0x8f;
    bool value26 = value25 == 0xA;
    Scaleform_GFx_Value_ObjectInterface_Invoke(value24, value23, 0, "InvalidateData", 0, 0, value26);
}
}   // namespace ns_PipboyMenu_UpdatePipboyData

// @f4 0x140b95b10
namespace ns_PipboyMenu_OnLeavePage {
// Leaves a Pip-Boy page: notifies the page change, then releases the data bindings of that page's sub-menus.

// src: PC_PDB_2019 (class name)
class PipboySubMenu {
public:
    virtual ~PipboySubMenu();

    uint64_t unk08;
    uint64_t unk10;
};

// src: PC_PDB_2019 (class name)
class PipboyStatsMenu : public PipboySubMenu {
public:
    uint64_t unk18;
};

// src: PC_PDB_2019 (class name)
class PipboySpecialMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyPerksMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyInventoryMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyQuestMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyWorkshopMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyLogMenu : public PipboySubMenu {
};

// src: PC_PDB_2019 (class name)
class PipboyMapMenu : public PipboySubMenu {
public:
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// src: PC_PDB_2019 (class name)
class PipboyRadioMenu : public PipboySubMenu {
public:
    // src: PC_PDB_2019 0x140b9b250
    void ToggleRadioMode();

    // Set while the radio page shows the alternate mode.  src: reasoned name
    bool radioModeActive;
};

// src: PC_PDB_2019 (class name)
class PipboyDataManager;

// Releases the data bindings registered for a sub-menu of the given page slot.
void PipboyDataManager_UnregisterSink(PipboyDataManager* manager, PipboySubMenu* menu, uint32_t slot);

// Sends the page-change event for the given page.
void ProcessTutorialEvent_u_int(uint32_t page);

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;

// src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 0x14128c6e0
    void ClearModel();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint8_t unkE8;
};

// src: PC_PDB_2019 (class name)
class PipboyManager {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Inventory3DManager inventory3DManager;
};

extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;

// src: PC_PDB_2019 (class name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name)
    enum INPUT_CONTEXT_ID {
    };
}

// src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 0x141b28690
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};

extern ControlMap* BSTSingletonSDMBase_pinstanceS_84;

// src: PC_PDB_2019 (class name)
class PipboyMenu {
private:
    void OnLeavePage(uint32_t page);

public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    PipboyStatsMenu statsMenu;
    PipboySpecialMenu specialMenu;
    PipboyPerksMenu perksMenu;
    PipboyInventoryMenu inventoryMenu;
    PipboyQuestMenu questMenu;
    PipboyWorkshopMenu workshopMenu;
    PipboyLogMenu logMenu;
    PipboyMapMenu mapMenu;
    PipboyRadioMenu radioMenu;
};

// src: PC_PDB_2019 0x140b95b10
void PipboyMenu::OnLeavePage(uint32_t page)
{
    ProcessTutorialEvent_u_int(page);
    switch (page) {
    case 0:
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &statsMenu, 0);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &specialMenu, 1);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &perksMenu, 2);
        BSTSingletonSDMBase_pinstanceS_84->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(0x17));
        break;
    case 1:
        ++BSTSingletonSDMBase_pinstanceS_76->inventory3DManager.unkE8;
        BSTSingletonSDMBase_pinstanceS_76->inventory3DManager.ClearModel();
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &inventoryMenu, 3);
        break;
    case 2:
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &questMenu, 4);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &workshopMenu, 5);
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &logMenu, 6);
        break;
    case 3:
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &mapMenu, 7);
        break;
    case 4:
        if (radioMenu.radioModeActive) {
            radioMenu.ToggleRadioMode();
        }
        PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &radioMenu, 8);
        break;
    }
}
}   // namespace ns_PipboyMenu_OnLeavePage

// @f4 0x140b95ca0
namespace ns_PipboyMenu_OnEnterPage {
// Stand-in for the menu base classes (GameMenuBase and two event sinks), 0xf0 bytes.
struct PipboyMenuBases
{
    void* vtbl;  // +0x00
    uint64_t unk08;  // +0x08
    uint64_t unk10;  // +0x10
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    uint64_t unk30;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t unk40;  // +0x40
    uint64_t unk48;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    uint64_t unk60;  // +0x60
    uint64_t unk68;  // +0x68
    uint64_t unk70;  // +0x70
    uint64_t unk78;  // +0x78
    uint64_t unk80;  // +0x80
    uint64_t unk88;  // +0x88
    uint64_t unk90;  // +0x90
    uint64_t unk98;  // +0x98
    uint64_t unka0;  // +0xa0
    uint64_t unka8;  // +0xa8
    uint64_t unkb0;  // +0xb0
    uint64_t unkb8;  // +0xb8
    uint64_t unkc0;  // +0xc0
    uint64_t unkc8;  // +0xc8
    uint64_t unkd0;  // +0xd0
    uint64_t unkd8;  // +0xd8
    uint64_t unke0;  // +0xe0
    uint64_t unke8;  // +0xe8
};

namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;  // +0x00
    uint32_t Type;  // +0x08
    void* pData;  // +0x10
    void* DataAux;  // +0x18
};
} }

// Common shape of the page objects: vtable, then two pointers.
class PipboySubMenu
{
public:
    void* vtbl;  // +0x00
    void* unk08;  // +0x08
    void* unk10;  // +0x10
};

class PipboyStatsMenu : public PipboySubMenu
{
public:
    void* unk18;  // +0x18
};

class PipboySpecialMenu : public PipboySubMenu
{
};

class PipboyPerksMenu : public PipboySubMenu
{
};

class PipboyInventoryMenu : public PipboySubMenu
{
};

class PipboyQuestMenu : public PipboySubMenu
{
};

class PipboyWorkshopMenu : public PipboySubMenu
{
};

class PipboyLogMenu : public PipboySubMenu
{
};

class PipboyPlayerInfoMenu : public PipboySubMenu
{
};

class PipboyMapMenu : public PipboySubMenu
{
public:
    uint64_t unk18;  // +0x18
    uint64_t unk20;  // +0x20
    uint64_t unk28;  // +0x28
    uint64_t unk30;  // +0x30
    uint64_t unk38;  // +0x38
    uint64_t unk40;  // +0x40
    uint64_t unk48;  // +0x48
    uint64_t unk50;  // +0x50
    uint64_t unk58;  // +0x58
    bool CheckFastTravel(unsigned int aiIndex);
};

class PipboyRadioMenu : public PipboySubMenu
{
public:
    bool unk18;  // +0x18
    void ToggleRadioMode();
};

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_PIPBOY_STATS = 0x7e,
    DEFAULT_OBJECT_PIPBOY_INVENTORY = 0x7f,
    DEFAULT_OBJECT_PIPBOY_DATA = 0x80,
    DEFAULT_OBJECT_PIPBOY_MAP = 0x81
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_0 = 0,
        ACTIONPRIORITY_1 = 1,
        ACTIONPRIORITY_2 = 2
    };
};

class PlayerControls
{
public:
    bool DoAction(DEFAULT_OBJECT aeAction, ActionInput::ACTIONPRIORITY aePriority);
};

class PipboyManager
{
public:
    void* vtbl;  // +0x000

    uint64_t unk008;  // +0x008
    uint64_t unk010;  // +0x010
    uint64_t unk018;  // +0x018
    uint64_t unk020;  // +0x020
    uint64_t unk028;  // +0x028
    uint64_t unk030;  // +0x030
    uint64_t unk038;  // +0x038
    uint64_t unk040;  // +0x040
    uint64_t unk048;  // +0x048
    uint64_t unk050;  // +0x050
    uint64_t unk058;  // +0x058
    uint64_t unk060;  // +0x060
    uint64_t unk068;  // +0x068
    uint64_t unk070;  // +0x070
    uint64_t unk078;  // +0x078
    uint64_t unk080;  // +0x080
    uint64_t unk088;  // +0x088
    uint64_t unk090;  // +0x090
    uint64_t unk098;  // +0x098
    uint64_t unk0a0;  // +0x0a0
    uint64_t unk0a8;  // +0x0a8
    uint64_t unk0b0;  // +0x0b0
    uint64_t unk0b8;  // +0x0b8
    uint64_t unk0c0;  // +0x0c0
    uint64_t unk0c8;  // +0x0c8
    uint64_t unk0d0;  // +0x0d0
    uint64_t unk0d8;  // +0x0d8
    uint64_t unk0e0;  // +0x0e0
    uint64_t unk0e8;  // +0x0e8
    uint64_t unk0f0;  // +0x0f0
    uint64_t unk0f8;  // +0x0f8
    uint64_t unk100;  // +0x100
    uint64_t unk108;  // +0x108
    uint64_t unk110;  // +0x110
    uint64_t unk118;  // +0x118
    uint64_t unk120;  // +0x120
    uint8_t unk128;  // +0x128
};

class PipboyDataManager;

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_85;
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_76;

// PipboyDataManager::UnregisterSink(rSink, aeGroup)
void PipboyDataManager_RegisterSink(PipboyDataManager* apManager, PipboySubMenu& rSink, unsigned int aeGroup);
// anonymous-namespace ProcessTutorialEvent(auiPageLeft)
void ProcessTutorialEvent_u_int(unsigned int auiPageLeft);

class PipboyMenu : public PipboyMenuBases
{
public:
    Scaleform::GFx::Value DataObj;  // +0xf0
    PipboyStatsMenu StatsMenuObj;  // +0x110
    PipboySpecialMenu SpecialMenuObj;  // +0x130
    PipboyPerksMenu PerksMenuObj;  // +0x148
    PipboyInventoryMenu InventoryMenuObj;  // +0x160
    PipboyQuestMenu QuestMenuObj;  // +0x178
    PipboyWorkshopMenu WorkshopMenuObj;  // +0x190
    PipboyLogMenu LogMenuObj;  // +0x1a8
    PipboyMapMenu MapMenuObj;  // +0x1c0
    PipboyRadioMenu RadioMenuObj;  // +0x220
    PipboyPlayerInfoMenu PlayerInfoMenuObj;  // +0x240
    uint8_t DisableInputCounter;  // +0x258
    bool PipboyCursorEnabled;  // +0x259
    bool ShowingModalMessage;  // +0x25a
    bool bPipboyHiddenByAnotherMenu;  // +0x25b
    bool PerformFastTravelCheck;  // +0x25c

private:
    void OnEnterPage(unsigned int aPage);
};

// src: PC_PDB_2019 0x140b95ca0
void PipboyMenu::OnEnterPage(unsigned int aPage)
{
    ProcessTutorialEvent_u_int(5);
    switch (aPage)
    {
    case 0:
        BSTSingletonSDMBase_pinstanceS_85->DoAction(DEFAULT_OBJECT_PIPBOY_STATS, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, StatsMenuObj, 0);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, SpecialMenuObj, 1);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, PerksMenuObj, 2);
        break;
    case 1:
        BSTSingletonSDMBase_pinstanceS_85->DoAction(DEFAULT_OBJECT_PIPBOY_INVENTORY, ActionInput::ACTIONPRIORITY_2);
        if (BSTSingletonSDMBase_pinstanceS_76->unk128)
        {
            --BSTSingletonSDMBase_pinstanceS_76->unk128;
        }
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, InventoryMenuObj, 3);
        break;
    case 2:
        BSTSingletonSDMBase_pinstanceS_85->DoAction(DEFAULT_OBJECT_PIPBOY_DATA, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, QuestMenuObj, 4);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, WorkshopMenuObj, 5);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, LogMenuObj, 6);
        break;
    case 3:
        BSTSingletonSDMBase_pinstanceS_85->DoAction(DEFAULT_OBJECT_PIPBOY_MAP, ActionInput::ACTIONPRIORITY_2);
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, MapMenuObj, 7);
        if (PerformFastTravelCheck)
        {
            MapMenuObj.CheckFastTravel((unsigned int)-1);
            PerformFastTravelCheck = false;
        }
        break;
    case 4:
        if (!RadioMenuObj.unk18)
        {
            RadioMenuObj.ToggleRadioMode();
        }
        PipboyDataManager_RegisterSink(BSTSingletonSDMBase_pinstanceS_40, RadioMenuObj, 8);
        break;
    }
}
}   // namespace ns_PipboyMenu_OnEnterPage

// @f4 0x140b95e70
namespace ns_PipboyMenu_DoInitAnimation {
extern uint32_t CurrPage;
extern void* BSTSingletonSDMBase_pinstanceS_85;

void PlayerControls_DoAction(void* object, uint32_t value, uint32_t count);

void PipboyMenu_DoInitAnimation()
{
    uint32_t value;

    switch (CurrPage)
    {
    case 0:
        value = 0x7e;
        break;
    case 1:
        value = 0x7f;
        break;
    case 2:
        value = 0x80;
        break;
    case 3:
        value = 0x81;
        break;
    case 4:
        value = 0x85;
        break;
    default:
        return;
    }

    PlayerControls_DoAction(BSTSingletonSDMBase_pinstanceS_85, value, 2);
}
}   // namespace ns_PipboyMenu_DoInitAnimation

// @f4 0x140b95f60
namespace ns_PipboyMenu_RemoveAllDataListeners {
// The manager the slots are registered with (a global pointer); PipboyDataManager_UnregisterSink hands a slot to its list for an index
// below 11.
struct SlotManager;

extern SlotManager* BSTSingletonSDMBase_pinstanceS_40;

// A registered slot of three pointers.
struct Slot
{
	void* m_first;   // 00
	void* m_second;  // 08
	void* m_third;   // 10
};

void PipboyDataManager_UnregisterSink(SlotManager* a_manager, Slot* a_slot, int a_index);

// An object with ten slots: indices 0 to 6 at +0x110 to +0x1c0, index 8 at +0x220 and 9 at +0x240.
struct SlotOwner
{
	uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;  // 000-03F
	uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;  // 040-07F
	uint64_t unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8;  // 080-0BF
	uint64_t unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8;  // 0C0-0FF
	uint64_t unk100, unk108;                                                  // 100-10F
	Slot     m_slot0;   // 110
	uint64_t unk128;    // 128
	Slot     m_slot1;   // 130
	Slot     m_slot2;   // 148
	Slot     m_slot3;   // 160
	Slot     m_slot4;   // 178
	Slot     m_slot5;   // 190
	Slot     m_slot6;   // 1A8
	Slot     m_slot7;   // 1C0
	uint64_t unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200, unk208, unk210, unk218;  // 1D8-21F
	Slot     m_slot8;   // 220
	uint64_t unk238;    // 238
	Slot     m_slot9;   // 240

	void PipboyMenu_RemoveAllDataListeners();
};

// Registers the ten slots with the manager, 8 before 7.
void SlotOwner::PipboyMenu_RemoveAllDataListeners()
{
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot0, 0);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot1, 1);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot2, 2);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot3, 3);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot4, 4);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot5, 5);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot6, 6);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot8, 8);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot7, 7);
	PipboyDataManager_UnregisterSink(BSTSingletonSDMBase_pinstanceS_40, &m_slot9, 9);
}
}   // namespace ns_PipboyMenu_RemoveAllDataListeners
