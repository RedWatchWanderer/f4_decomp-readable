// Functions of game/interface/menus/LoadingMenu in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1412965f0
namespace ns_LoadingMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool LoadingMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LoadingMenu_lambda_3917b636_operator_call

// @f4 0x141296660
namespace ns_LoadingMenu_lambda_4b841932_operator_call {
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
bool LoadingMenu_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_LoadingMenu_lambda_4b841932_operator_call

// @f4 0x141296f60
namespace ns_LoadingMenu_ProcessMessage {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, unsigned __int64 argCount,
            bool isDisplayObject);
    };
    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* result, const Value* args, unsigned __int64 argCount)
    {
        return pObjectInterface->Invoke(pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Hide = 3,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_Handled = 0,
    kMessageResult_Ignore = 1,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

class BGSLocation;

// What the loading menu is told about the load.  src: reasoned (an event name, the location loaded, whether it is
// an interior)
class LoadingMenuData : public IUIMessageData {
public:
    BSFixedString eventName;      // +18
    BGSLocation* location;        // +20
    bool interior;                // +28
};

// The names of the game's menus and UI events.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound names)
    const BSFixedString& QLoadingMenu();
    const BSFixedString& QLoadingMenuNewLocation();
}

// The game's helpers for menus.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void KillScreenEffects();
}

// The game's input contexts.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum INPUT_CONTEXT_ID {
        kContext_MainGameplay = 0,
    };
}

// Maps input to user events.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound names)
    void PushInputContext(UserEvents::INPUT_CONTEXT_ID context);
    bool PopInputContext(UserEvents::INPUT_CONTEXT_ID context);
};
// The control map.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

// The loading menu was closed before it showed, and it shows its minimal form.  src: reasoned
extern bool LoadingMenu_bLoadingToNewGame_S;
extern bool LoadingMenu_bSetToSpinnerOnly_S;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0xa0];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

class BGSLocation;
class TESLoadScreen;

// The loading screen.  src: PC_PDB_2019 (class name and layout)
class LoadingMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    // src: PC_PDB_2019 (bound names)
    void PopulateLoadScreens();
    void SendLoadingText();

public:
    BGSLocation* pLoadLocation;          // +E0
    TESLoadScreen* pArtScreen;           // +E8
    uint8_t padF0[0xa8];
    unsigned int uiNumNonDefaultScreens; // +198
    uint8_t pad19C[0xd4];
    bool bLoadingIntoInterior;           // +270
    uint8_t pad271[7];
    bool bLoadScreenShown;               // +278
};

// Handles a message to the loading menu: opening it (screen effects off, its state reset, the gameplay input contexts
// removed), closing it, and the update that names the location being loaded and fills the loading screens.
// src: PC_PDB_2019 0x141296f60
UI_MESSAGE_RESULTS LoadingMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = kMessageResult_Handled;
    switch (arMessage.eType) {
    case kMessage_Show:
        UIUtils::KillScreenEffects();
        if (LoadingMenu_bLoadingToNewGame_S) {
            LoadingMenu_bLoadingToNewGame_S = false;
            return kMessageResult_Ignore;
        }
        pLoadLocation = 0;
        bLoadingIntoInterior = false;
        uiNumNonDefaultScreens = 0;
        pArtScreen = 0;
        while (BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(UserEvents::kContext_MainGameplay)) {
        }
    case kMessage_Update:
        if (!menuObj.IsUndefined() && arMessage.Menu == InterfaceStrings::QLoadingMenu()) {
            if (arMessage.QData()) {
                LoadingMenuData* data = static_cast<LoadingMenuData*>(arMessage.QData());
                if (data->eventName == InterfaceStrings::QLoadingMenuNewLocation() && !pLoadLocation && !LoadingMenu_bLoadingToNewGame_S
                    && !bLoadScreenShown) {
                    pLoadLocation = data->location;
                    bLoadingIntoInterior = data->interior;
                }
                if (!bLoadScreenShown) {
                    PopulateLoadScreens();
                    SendLoadingText();
                }
                bLoadScreenShown = true;
            } else if (!LoadingMenu_bSetToSpinnerOnly_S) {
                menuObj.Invoke("SetMinimalMode");
            }
        }
        break;
    case kMessage_Hide:
        BSTSingletonSDMBase_pinstanceS_ControlMap->PushInputContext(UserEvents::kContext_MainGameplay);
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_LoadingMenu_ProcessMessage

// @f4 0x141297120
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_LoadingMenu_AdvanceMovie {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" {
struct tagPOINT { long x; long y; };
__declspec(dllimport) int __stdcall GetCursorPos(tagPOINT *);
__declspec(dllimport) short __stdcall GetAsyncKeyState(int);
}

namespace BSStringPool { class Entry; }
class BSFixedStringCS {
public:
    unsigned int QLength() const;
    const char *QString() const;
    BSStringPool::Entry *pData;
};

class NiPoint2 {
public:
    NiPoint2(float fX, float fY) { x = fX; y = fY; }
    float x;
    float y;
};

class TESModel : public BaseFormComponent {
public:
    virtual ~TESModel();
    virtual const char *GetModel() const;
    char modelState[0x28];
};

class BGSTransform : public TESForm {
public:
    struct TransformData {
        NiPoint3 Position;
        NiPoint3 Rotation;
        float fScale;
        float MinZoom;
        float MaxZoom;
    };
    TransformData Data;
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

class TESBoundObject;
class TESLoadScreen : public TESForm {
public:
    struct LoadNIFData {
        TESBoundObject *pLoadNIF;
        short sRotationMin;
        short sRotationMax;
        TESModel Model;
        BGSTransform *pTransform;
        float fMinZoom;
        float fMaxZoom;
    };

    const TESModel *GetLoadNIF() const;

    const BGSTransform *GetTransform() const { return pLoadNIFData ? pLoadNIFData->pTransform : 0; }
    float GetMinZoom() const { return pLoadNIFData ? pLoadNIFData->fMinZoom : -1.0f; }
    float GetMaxZoom() const { return pLoadNIFData ? pLoadNIFData->fMaxZoom : 1.0f; }
    const TESModel *GetModelOverride() const { return pLoadNIFData ? &pLoadNIFData->Model : 0; }
    float GetMinRotation() const { return pLoadNIFData ? (float)pLoadNIFData->sRotationMin : -180.0f; }
    float GetMaxRotation() const { return pLoadNIFData ? (float)pLoadNIFData->sRotationMax : 180.0f; }
    bool GetAllowRotation() const { return !((iFormFlags >> 15) & 1); }

    void *Conditions;
    LoadNIFData *pLoadNIFData;
};

class IMenu {
public:
    virtual ~IMenu();
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);
    char menuState[0xd8];
};
class GameMenuBase : public IMenu {
public:
    virtual ~GameMenuBase();
};

class BGSLocation;
class LoadingMenu : public GameMenuBase {
public:
    virtual void AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime);

protected:
    void InitModel();
    void SetForegroundModel(const TESModel *, float, NiPoint3, NiPoint3, const char *, float, float);
    void RotateModel(float afDelta);
    void UpdateSounds(unsigned __int64 aTime, bool aAutoRotating);
    void AdjustZoom(float aDelta);
    void AdjustPan(const NiPoint2 &arDelta);
    void ToggleHoloMode();

    BGSLocation *pLoadLocation;             // 0xe0
    TESLoadScreen *pArtScreen;              // 0xe8
    char loadState[0xb0];                   // 0xf0
    float fModelMinAggregateRotation;       // 0x1a0
    float fModelMaxAggregateRotation;       // 0x1a4
    float fFrameTimeDelta;                  // 0x1a8
    float CurrentZoom;                      // 0x1ac
    float MinZoom;                          // 0x1b0
    float MaxZoom;                          // 0x1b4
    char panState[0x58];                    // 0x1b8
    unsigned __int64 LastAdvanceMovieTime;  // 0x210
    unsigned __int64 LastUserInteractTime;  // 0x218
    char soundState[0x4c];                  // 0x220
    unsigned int NumFrames;                 // 0x26c
    bool bLoadingIntoInterior;              // 0x270
    bool bMenuAdded;
    bool LeftButtonDown;
    bool RightButtonDown;
    bool AllowRotation;                     // 0x274
    bool AutoRotate;
    bool AutoRotateInvert;
    bool HoloMode;
    bool bLoadScreenShown;                  // 0x278
    bool LeftStickReady;
    bool RightStickReady;
    bool LeftStickWasPreviouslyActive;
    bool RightStickWasPreviouslyActive;     // 0x27c
    bool ModelRequested;
    bool PCKeysDebounced;                   // 0x27e
};

extern bool ImageSpaceEffectModMenu_UsePowerArmorColor;
extern Setting fLoadingModel_DefaultSpinRate;   // auto rotate speed
extern Setting uLoadingModel_DelayBeforeAutoSpin;   // idle time before auto rotate
extern Setting fLoadingModel_MouseToRotateSpeed;   // mouse rotate speed
extern Setting fLoadingModel_MouseToZoomSpeed;   // mouse zoom speed
extern Setting fLoadingModel_KeyToPanSpeed;   // key pan speed
extern tagPOINT prevCursorPos;  // last cursor position
extern bool vatsButtonWasPressed;      // holo key was down
extern BSFixedStringCS nsLoadingMenu_strForwardPCKey, nsLoadingMenu_strBackPCKey, nsLoadingMenu_strStrafeLeftPCKey, nsLoadingMenu_strStrafeRightPCKey, nsLoadingMenu_strVATSPCKey;

// src: PC_PDB_2019 0x141297120
void LoadingMenu::AdvanceMovie(float afTimeDelta, unsigned __int64 auiTime)
{
    InitModel();
    fFrameTimeDelta = afTimeDelta;
    ImageSpaceEffectModMenu_UsePowerArmorColor = false;
    if (pArtScreen) {
        const BGSTransform *transform = pArtScreen->GetTransform();
        NiPoint3 rotation = transform ? transform->Data.Rotation : NiPoint3_ZERO;
        NiPoint3 translation = transform ? transform->Data.Position : NiPoint3_ZERO;
        float scale = transform ? transform->Data.fScale : 1.0f;
        MinZoom = pArtScreen->GetMinZoom();
        MaxZoom = pArtScreen->GetMaxZoom();
        const char *model = pArtScreen->GetModelOverride() ? pArtScreen->GetModelOverride()->GetModel() : "";
        SetForegroundModel(pArtScreen->GetLoadNIF(), scale, rotation, translation, model,
                           pArtScreen->GetMinRotation(), pArtScreen->GetMaxRotation());
        AllowRotation = pArtScreen->GetAllowRotation();
        fModelMinAggregateRotation = pArtScreen->GetMinRotation();
        fModelMaxAggregateRotation = pArtScreen->GetMaxRotation();
        pArtScreen = 0;
    }
    if (AllowRotation && AutoRotate) {
        RotateModel(-(fLoadingModel_DefaultSpinRate.uValue.f * afTimeDelta * (AutoRotateInvert ? -1.0f : 1.0f)));
    } else if (auiTime - LastUserInteractTime > uLoadingModel_DelayBeforeAutoSpin.uValue.u) {
        AutoRotate = true;
    }
    LastAdvanceMovieTime = auiTime;
    UpdateSounds(auiTime, AutoRotate);
    GameMenuBase::AdvanceMovie(afTimeDelta, auiTime);
    if (NumFrames++ == 1) {
        LeftStickReady = !LeftStickWasPreviouslyActive;
        RightStickReady = !RightStickWasPreviouslyActive;
    }
    tagPOINT cursorPos;
    GetCursorPos(&cursorPos);
    if (prevCursorPos.x != cursorPos.x || prevCursorPos.y != cursorPos.y) {
        if (GetAsyncKeyState(1)) {
            RotateModel(-((float)(cursorPos.x - prevCursorPos.x) * afTimeDelta * fLoadingModel_MouseToRotateSpeed.uValue.f));
            LastUserInteractTime = auiTime;
            int zoomDelta = cursorPos.y - prevCursorPos.y;
            AutoRotate = false;
            AdjustZoom((float)zoomDelta * afTimeDelta * fLoadingModel_MouseToZoomSpeed.uValue.f);
        }
        prevCursorPos = cursorPos;
    }
    bool keyDown = false;
    if (!PCKeysDebounced && nsLoadingMenu_strForwardPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strForwardPCKey.QString())) {
        AdjustPan(NiPoint2(0.0f, fLoadingModel_KeyToPanSpeed.uValue.f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strBackPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strBackPCKey.QString())) {
        AdjustPan(NiPoint2(0.0f, -fLoadingModel_KeyToPanSpeed.uValue.f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strStrafeLeftPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strStrafeLeftPCKey.QString())) {
        AdjustPan(NiPoint2(-fLoadingModel_KeyToPanSpeed.uValue.f, 0.0f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strStrafeRightPCKey.QLength() && GetAsyncKeyState(*nsLoadingMenu_strStrafeRightPCKey.QString())) {
        AdjustPan(NiPoint2(fLoadingModel_KeyToPanSpeed.uValue.f, 0.0f));
        keyDown = true;
    }
    if (!PCKeysDebounced && nsLoadingMenu_strVATSPCKey.QLength()) {
        keyDown = GetAsyncKeyState(*nsLoadingMenu_strVATSPCKey.QString()) != 0;
        if (vatsButtonWasPressed && !keyDown)
            ToggleHoloMode();
        vatsButtonWasPressed = keyDown;
    } else if (!keyDown) {
        PCKeysDebounced = false;
    }
}
}   // namespace ns_LoadingMenu_AdvanceMovie
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x141297750
namespace ns_LoadingMenu_ShouldHandleEvent {
extern "C" {
    extern uint8_t LoadingMenu_bInitForegroundModel;
    extern uint8_t LoadingMenu_bTestingLoadingMenu_S;
}

extern "C" uint8_t LoadingMenu_ShouldHandleEvent()
{
    if (LoadingMenu_bInitForegroundModel != 0 || LoadingMenu_bTestingLoadingMenu_S != 0)
    {
        return 1;
    }

    return 0;
}
}   // namespace ns_LoadingMenu_ShouldHandleEvent

// @f4 0x141297ae0
namespace ns_LoadingMenu_MapCodeObjectFunctions {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void* target, const char* name, int argument);

// Calls SWFToCodeFunctionHandler_MapCodeMethodToASFunction on target with the name "requestLoadingText" and 0.  src: STRING "requestLoadingText"
void CallRequestLoadingText(void* target)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(target, "requestLoadingText", 0);
}
}   // namespace ns_LoadingMenu_MapCodeObjectFunctions

// @f4 0x141297b00
namespace ns_LoadingMenu_Call {
struct LoadingMenu_Call_Item
{
    uint8_t unk00[0x30];
    int32_t count; // 0x30
};

// Reasoned: handles the item only while its count is 0.
struct LoadingMenu_Call_Owner
{
    void LoadingMenu_SendLoadingText(LoadingMenu_Call_Item* item);
    void LoadingMenu_Call(LoadingMenu_Call_Item* item);
};

void LoadingMenu_Call_Owner::LoadingMenu_Call(LoadingMenu_Call_Item* item)
{
    if (item->count == 0)
        LoadingMenu_SendLoadingText(item);
}
}   // namespace ns_LoadingMenu_Call

// @f4 0x141297b20
namespace ns_LoadingMenu_IsValidLoadScreen {
struct LoadingMenu_IsValidLoadScreen_Settings
{
    uint8_t unk00[0x25];
    bool    enabled; // 0x25
};

extern LoadingMenu_IsValidLoadScreen_Settings* appMain;

struct LoadingMenu_IsValidLoadScreen_Form
{
    bool IsFlag() const { return flag ? true : false; }
    uint8_t  unk00[0x10];
    uint32_t unkLow : 10;
    uint32_t flag   : 1;
    uint32_t unkHigh : 21;
};

bool TESLoadScreen_CanDisplay(LoadingMenu_IsValidLoadScreen_Form* form);

// Reasoned: the form's flag (bit 10 at 0x10) when enabled, else the general check.
struct LoadingMenu_IsValidLoadScreen_Object
{
    bool LoadingMenu_IsValidLoadScreen(LoadingMenu_IsValidLoadScreen_Form* form) const;
};

bool LoadingMenu_IsValidLoadScreen_Object::LoadingMenu_IsValidLoadScreen(LoadingMenu_IsValidLoadScreen_Form* form) const
{
    if (appMain->enabled)
        return form->IsFlag();
    return TESLoadScreen_CanDisplay(form);
}
}   // namespace ns_LoadingMenu_IsValidLoadScreen

// @f4 0x141297b50
namespace ns_LoadingMenu_StartTestingLoadingMenu {
void TES_ShowLoadingMenu(char*, char*, uint32_t, uint32_t);
void Main_Run_WindowsMessageLoop(char*);
void TES_HideLoadingMenu(char*, uint32_t, uint32_t, float, uint8_t);
extern char* appMain;
extern char* tes_2;
extern char* pPlayer_2;
extern float real_bf800000;
extern uint8_t LoadingMenu_bTestingLoadingMenu_S;
extern void* imp_Sleep;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void LoadingMenu_StartTestingLoadingMenu()
{
    char* value1 = pPlayer_2;
    char* value2 = tes_2;
    LoadingMenu_bTestingLoadingMenu_S = 1;
    char* value3 = *reinterpret_cast<char**>((value1 + 0xCC8));
    TES_ShowLoadingMenu(value2, value3, 0, 0);
    uint8_t value5 = LoadingMenu_bTestingLoadingMenu_S;
    if (value5 != 0) {
        for (;;) {
            char* value6 = appMain;
            Main_Run_WindowsMessageLoop(value6);
            reinterpret_cast<void (*)(uint32_t)>(imp_Sleep)(0x32);
            uint8_t value9 = LoadingMenu_bTestingLoadingMenu_S;
            if (value9 == 0) {
                break;
            }
            continue;
        }
    }
    char* value10 = tes_2;
    float value11 = real_bf800000;
    TES_HideLoadingMenu(value10, 0, 0, value11, 0x0);
}
}   // namespace ns_LoadingMenu_StartTestingLoadingMenu

// @f4 0x141297be0
namespace ns_LoadingMenu_Render {
class NiCamera;
struct NiPoint4 {
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};
struct NiColor {
  float r, g, b;
  NiColor &operator=(const NiColor &c) {
    r = c.r;
    g = c.g;
    b = c.b;
    return *this;
  }
};
namespace BSGraphics {
struct FogStateType {
  NiPoint4 rangeData;
  NiColor nearLowColor;
  float power;
  NiColor nearHighColor;
  float clamp;
  NiColor farLowColor;
  float highDensityScale;
  NiColor farHighColor;
  float padding;
  NiPoint4 highLowRangeData;
};
class State {
public:
  unsigned frameData[5];
  FogStateType FogState;
  char screenData[0x34];
  unsigned TaaState;
  void SetCameraData(NiCamera const *, bool, float, float);
  void UpdateTemporalData();
};
class Renderer {
public:
  void SetClearColor(float, float, float, float);
  void Flush();
  void ResetState();
};
enum SetRenderTargetMode { Default = 0 };
class RenderTargetManager {
public:
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode);
  void SetCurrentViewportForceToRenderTargetDimensions();
  void SetCurrentViewportDefault();
};
} // namespace BSGraphics
namespace Interface3D {
class Renderer {
public:
  char renderData[0x56];
  bool bDefRenderMainScreen, EnableAO;
  char cameraData[0x158];
  NiCamera *spCamera_NativeAspect;
  void Enable(bool);
  void Disable();
};
} // namespace Interface3D
class BackgroundScreenModel {
public:
  Interface3D::Renderer *GetRenderer();
};
class UI {
public:
  void ScreenSpace_SetRenderTarget();
  void BeginRender();
  void EndRender();
  void ScreenSpace_RenderMenus();
};
class BSScaleformRenderer {
public:
  char rendererData[0x390];
  bool bInitialized;
  void Initialize();
};
struct BSScaleformManager {
  char managerData[0x18];
  BSScaleformRenderer *renderer;
};
struct ShadowSceneNode {
  char sceneData[0x2f8];
  float fWorldWetnessLevel;
};
class Main {
public:
  void DrawWorld_And_UI(bool);
};
class ImageSpaceManager;
class ImageSpaceEffectParam;
struct LightRoot {
  struct Methods {
    void *nodeMethods[45];
    void (*setHidden)(LightRoot *, bool);
  } *methods;
};
namespace BSDFCompositeShaderEnvmapAccumulator {
void CopyPendingTexturesToArray();
}
class VatsEffectControl {
public:
  static void RenderQueriesAndMask(NiCamera *);
};
extern void Interface3D_Renderer_RenderPreAA(unsigned);
extern void Interface3D_Renderer_RenderPostAA(unsigned);
extern void ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager *, int, int, int,
                          ImageSpaceEffectParam *);
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::State BSGraphics_gState;
extern BSScaleformManager *BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern Main *appMain;
extern ShadowSceneNode *BSShaderManager_St;
extern bool LoadingMenu_bSetToSpinnerOnly_S, bDefRenderLoadingMenu_uValue_str;
extern unsigned VatsEffectControl_Targets_iSize;
extern unsigned char BSShaderManager_St_cSceneGraph;
extern bool ImageSpaceEffectModMenu_LoadingMenu, ImageSpaceEffectModMenu_bHighlightAll;
extern BackgroundScreenModel *BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern LightRoot *LoadingMenu_spModel;
extern ImageSpaceManager *ImageSpaceManager_pInstance;

class LoadingMenu {
public:
  static void Render();
};

// src: PC_PDB_2019 0x141297be0
void LoadingMenu::Render() {
  if (BSShaderManager_St)
    BSShaderManager_St->fWorldWetnessLevel = 0.0f;
  if (!BSTSingletonSDMBase_pinstanceS_BSScaleformManager->renderer->bInitialized) {
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 0, BSGraphics::Default);
    BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->ScreenSpace_SetRenderTarget();
    BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
    BSTSingletonSDMBase_pinstanceS_BSScaleformManager->renderer->Initialize();
    return;
  }
  BSGraphics::FogStateType fst;
  memset(&fst, 0, sizeof(fst));
  fst.rangeData.x = 1.0e9f;
  fst.rangeData.y = 1.0e9f;
  fst.rangeData.z = 0.0f;
  fst.rangeData.w = 1.0f;
  fst.highLowRangeData.x = fst.highLowRangeData.y = fst.highLowRangeData.z =
      fst.highLowRangeData.w = 0.0f;
  BSGraphics_gState.FogState = fst;
  BSDFCompositeShaderEnvmapAccumulator::CopyPendingTexturesToArray();
  if (LoadingMenu_bSetToSpinnerOnly_S) {
    appMain->DrawWorld_And_UI(true);
    return;
  }
  BSGraphics_gRenderer.SetClearColor(0, 0, 0, 1);
  BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 2, BSGraphics::Default);
  BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
  BSGraphics_gRenderer.Flush();
  BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->BeginRender();
  Interface3D::Renderer *renderer = BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel->GetRenderer();
  if (renderer) {
    BSGraphics_gRenderer.ResetState();
    renderer->bDefRenderMainScreen = bDefRenderLoadingMenu_uValue_str;
    renderer->EnableAO = VatsEffectControl_Targets_iSize <= 0;
    if (VatsEffectControl_Targets_iSize > 0) {
      BSShaderManager_St_cSceneGraph = 4;
      BSGraphics_gState.SetCameraData(renderer->spCamera_NativeAspect, false, 0, 1);
      BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
      BSGraphics_gRenderer.Flush();
      VatsEffectControl::RenderQueriesAndMask(renderer->spCamera_NativeAspect);
    }
    BSGraphics_gState.UpdateTemporalData();
    renderer->Enable(false);
    if (LoadingMenu_spModel && VatsEffectControl_Targets_iSize > 0) {
      LoadingMenu_spModel->methods->setHidden(LoadingMenu_spModel, true);
      Interface3D_Renderer_RenderPreAA(37);
      LoadingMenu_spModel->methods->setHidden(LoadingMenu_spModel, false);
    }
    Interface3D_Renderer_RenderPreAA(2);
    renderer->Disable();
    renderer->bDefRenderMainScreen = false;
    renderer->EnableAO = false;
  }
  bool temporalAA = BSGraphics_gState.TaaState == 1;
  if (VatsEffectControl_Targets_iSize > 0) {
    ImageSpaceEffectModMenu_LoadingMenu = true;
    ImageSpaceEffectModMenu_bHighlightAll = true;
    ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, 68, 26, 2, 0);
    if (temporalAA) {
      ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, 15, 2, 1, 0);
      ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, 18, 1, 0, 0);
    } else {
      ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, 15, 2, 0, 0);
    }
    ImageSpaceEffectModMenu_LoadingMenu = false;
  } else {
    if (temporalAA) {
      ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, 15, 2, 1, 0);
      ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, 18, 1, 0, 0);
    } else {
      ImageSpaceManager_RenderEffect_ImageSpaceEffectEnum(ImageSpaceManager_pInstance, 15, 2, 0, 0);
    }
  }
  BSGraphics_gRenderer.SetClearColor(0, 0, 0, 1);
  BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 32, BSGraphics::Default);
  BSGraphics_gRenderer.Flush();
  Interface3D_Renderer_RenderPostAA(0);
  BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->ScreenSpace_RenderMenus();
  BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->EndRender();
}
}   // namespace ns_LoadingMenu_Render

// @f4 0x141298030
namespace ns_LoadingMenu_InitLighting {
struct Scene;
struct MenuInterface;
struct SceneNode;

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

struct NiColor {
    float red, green, blue;
    NiColor(float r, float g, float b) : red(r), green(g), blue(b) {}
};

extern bool LoadingMenu_bInitForegroundModel;
extern MenuInterface* BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel;
extern SceneNode* LoadingMenu_spModel;
extern NiPoint3 NiPoint3_ZERO;  // Common target for all three spotlights.

Scene* BackgroundScreenModel_GetRenderer(MenuInterface* menus);
void Interface3D_Renderer_MainScreen_AddSpotLight(Scene* scene, NiPoint3 position, NiPoint3 target, SceneNode* parent,
                   float fieldOfView, NiColor diffuse, float radius, float dimmer, bool enabled);

extern float fLoadingMenuSceneLightX_uValue_str;  // fLoadingMenuSceneLightX
extern float fLoadingMenuSceneLightY_uValue_str;  // fLoadingMenuSceneLightY
extern float fLoadingMenuSceneLightZ_uValue_str;  // fLoadingMenuSceneLightZ
extern float fLoadingMenuSceneLightDiffuseColorR_uValue_str;  // fLoadingMenuSceneLightDiffuseColorR
extern float fLoadingMenuSceneLightDiffuseColorG_uValue_str;  // fLoadingMenuSceneLightDiffuseColorG
extern float fLoadingMenuSceneLightDiffuseColorB_uValue_str;  // fLoadingMenuSceneLightDiffuseColorB
extern float fLoadingMenuSceneLightRadius_uValue_str;  // fLoadingMenuSceneLightRadius
extern float fLoadingMenuSceneLightDimmerValue_uValue_str;  // fLoadingMenuSceneLightDimmerValue
extern float fLoadingMenuSceneLightSpotFOV_uValue_str;  // fLoadingMenuSceneLightSpotFOV
extern float fLoadingMenuSceneLight2X_uValue_str;  // fLoadingMenuSceneLight2X
extern float fLoadingMenuSceneLight2Y_uValue_str;  // fLoadingMenuSceneLight2Y
extern float fLoadingMenuSceneLight2Z_uValue_str;  // fLoadingMenuSceneLight2Z
extern float fLoadingMenuSceneLight2DiffuseColorR_uValue_str;  // fLoadingMenuSceneLight2DiffuseColorR
extern float fLoadingMenuSceneLight2DiffuseColorG_uValue_str;  // fLoadingMenuSceneLight2DiffuseColorG
extern float fLoadingMenuSceneLight2DiffuseColorB_uValue_str;  // fLoadingMenuSceneLight2DiffuseColorB
extern float fLoadingMenuSceneLight2DimmerValue_uValue_str;  // fLoadingMenuSceneLight2DimmerValue
extern float fLoadingMenuSceneLight2SpotFOV_uValue_str;  // fLoadingMenuSceneLight2SpotFOV
extern float fLoadingMenuSceneLight3X_uValue_str;  // fLoadingMenuSceneLight3X
extern float fLoadingMenuSceneLight3Y_uValue_str;  // fLoadingMenuSceneLight3Y
extern float fLoadingMenuSceneLight3Z_uValue_str;  // fLoadingMenuSceneLight3Z
extern float fLoadingMenuSceneLight3DiffuseColorR_uValue_str;  // fLoadingMenuSceneLight3DiffuseColorR
extern float fLoadingMenuSceneLight3DiffuseColorG_uValue_str;  // fLoadingMenuSceneLight3DiffuseColorG
extern float fLoadingMenuSceneLight3DiffuseColorB_uValue_str;  // fLoadingMenuSceneLight3DiffuseColorB
extern float fLoadingMenuSceneLight3DimmerValue_uValue_str;  // fLoadingMenuSceneLight3DimmerValue
extern float fLoadingMenuSceneLight3SpotFOV_uValue_str;  // fLoadingMenuSceneLight3SpotFOV

// src: fLoadingMenuSceneLight settings supply the position and diffuse color for each of three lights.
// All three lights use the first light radius setting.
void ConfigureLoadingMenuLights()
{
    if (!LoadingMenu_bInitForegroundModel)
        return;

    Interface3D_Renderer_MainScreen_AddSpotLight(BackgroundScreenModel_GetRenderer(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel),
                  NiPoint3(fLoadingMenuSceneLightX_uValue_str, fLoadingMenuSceneLightY_uValue_str, fLoadingMenuSceneLightZ_uValue_str),
                  NiPoint3_ZERO, LoadingMenu_spModel,
                  fLoadingMenuSceneLightSpotFOV_uValue_str, NiColor(fLoadingMenuSceneLightDiffuseColorR_uValue_str, fLoadingMenuSceneLightDiffuseColorG_uValue_str, fLoadingMenuSceneLightDiffuseColorB_uValue_str),
                  fLoadingMenuSceneLightRadius_uValue_str, fLoadingMenuSceneLightDimmerValue_uValue_str, true);
    Interface3D_Renderer_MainScreen_AddSpotLight(BackgroundScreenModel_GetRenderer(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel),
                  NiPoint3(fLoadingMenuSceneLight2X_uValue_str, fLoadingMenuSceneLight2Y_uValue_str, fLoadingMenuSceneLight2Z_uValue_str),
                  NiPoint3_ZERO, LoadingMenu_spModel,
                  fLoadingMenuSceneLight2SpotFOV_uValue_str, NiColor(fLoadingMenuSceneLight2DiffuseColorR_uValue_str, fLoadingMenuSceneLight2DiffuseColorG_uValue_str, fLoadingMenuSceneLight2DiffuseColorB_uValue_str),
                  fLoadingMenuSceneLightRadius_uValue_str, fLoadingMenuSceneLight2DimmerValue_uValue_str, true);
    Interface3D_Renderer_MainScreen_AddSpotLight(BackgroundScreenModel_GetRenderer(BSTSingletonSDMBase_pinstanceS_BackgroundScreenModel),
                  NiPoint3(fLoadingMenuSceneLight3X_uValue_str, fLoadingMenuSceneLight3Y_uValue_str, fLoadingMenuSceneLight3Z_uValue_str),
                  NiPoint3_ZERO, LoadingMenu_spModel,
                  fLoadingMenuSceneLight3SpotFOV_uValue_str, NiColor(fLoadingMenuSceneLight3DiffuseColorR_uValue_str, fLoadingMenuSceneLight3DiffuseColorG_uValue_str, fLoadingMenuSceneLight3DiffuseColorB_uValue_str),
                  fLoadingMenuSceneLightRadius_uValue_str, fLoadingMenuSceneLight3DimmerValue_uValue_str, true);
}
}   // namespace ns_LoadingMenu_InitLighting

// @f4 0x1412982d0
namespace ns_LoadingMenu_InitializeSounds {
class BSSoundHandle {
public:
    uint64_t handle;
};

class BSISoundDescriptor {
public:
    struct ExtraResolutionData;
};

class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle& handle, const char* name, float volume, unsigned int flags,
                              BSISoundDescriptor::ExtraResolutionData* extra);
};

extern "C" BSAudioManager* BSAudioManager_QInstance();

class LoadingMenu {
protected:
    void InitializeSounds();
};

// src: PC_PDB_2019 0x1412982d0
void LoadingMenu::InitializeSounds() {
    BSSoundHandle* rotationLoop = reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x238);
    BSSoundHandle* zoomLoop = reinterpret_cast<BSSoundHandle*>(reinterpret_cast<char*>(this) + 0x240);
    BSAudioManager_QInstance()->GetSoundHandleByName(*rotationLoop, "UILoadScreenRotateHorizontalLP", 0.0f, 0, nullptr);
    BSAudioManager_QInstance()->GetSoundHandleByName(*zoomLoop, "UILoadScreenZoomLP", 0.0f, 0, nullptr);
}
}   // namespace ns_LoadingMenu_InitializeSounds

// @f4 0x141298350
namespace ns_LoadingMenu_UpdateSounds {
extern uint32_t uLoadingModel_DelayBeforeSoundLoopEnds_uValue_str;
extern uint8_t bLoadingModel_PlaySoundLoopDuringAutoSpin_uValue_str;
uint64_t BSSoundHandle_IsValid(uint64_t);
void BSSoundHandle_Play(uint64_t);
void BSSoundHandle_Stop(uint64_t);

void LoadingMenu_UpdateSounds(int64_t argument1,int64_t argument2,char argument3)

{
  char value1;

  value1 = (char)(BSSoundHandle_IsValid((uint64_t)(argument1 + 0x238)));
  if (value1 != '\0') {
    if (((argument3 == '\0') || (bLoadingModel_PlaySoundLoopDuringAutoSpin_uValue_str != '\0')) &&
       ((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x228)) < (uint64_t)uLoadingModel_DelayBeforeSoundLoopEnds_uValue_str)) {
      BSSoundHandle_Play((uint64_t)(argument1 + 0x238));
    }
    else {
      BSSoundHandle_Stop((uint64_t)(argument1 + 0x238));
    }
  }
  value1 = (char)(BSSoundHandle_IsValid((uint64_t)(argument1 + 0x240)));
  if (value1 != '\0') {
    if (((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x230)) < (uint64_t)uLoadingModel_DelayBeforeSoundLoopEnds_uValue_str) ||
       ((uint64_t)(argument2 - *(int64_t *)(argument1 + 0x220)) < (uint64_t)uLoadingModel_DelayBeforeSoundLoopEnds_uValue_str)) {
      BSSoundHandle_Play((uint64_t)(argument1 + 0x240));
    }
    else {
      BSSoundHandle_Stop((uint64_t)(argument1 + 0x240));
    }
  }
  return;
}
}   // namespace ns_LoadingMenu_UpdateSounds

// @f4 0x141298430
namespace ns_LoadingMenu_ReleaseSounds {
struct Object;

struct Member238_Object
{
	char data[0x8];
};

struct Member240_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x238];
	Member238_Object k238;
	Member240_Object k240;
};

unsigned char BSSoundHandle_IsValid(void*);
void BSSoundHandle_Stop(void*);
void BSSoundHandle_Release(void*, unsigned char);

void LoadingMenu_ReleaseSounds(Object* apThis)
{
	unsigned char r0 = BSSoundHandle_IsValid(&apThis->k238);
	if ((unsigned char)r0)
	{
	BSSoundHandle_Stop(&apThis->k238);
	BSSoundHandle_Release(&apThis->k238, 1);
	}
	unsigned char r3 = BSSoundHandle_IsValid(&apThis->k240);
	if ((unsigned char)r3)
	{
	BSSoundHandle_Stop(&apThis->k240);
	BSSoundHandle_Release(&apThis->k240, 1);
	}
}
}   // namespace ns_LoadingMenu_ReleaseSounds

// @f4 0x1412984b0
namespace ns_LoadingMenu_SetForegroundModel {
class QueuedFile;
class BGSModelMaterialSwap;
struct NodeWrapper;

namespace BSResource {
    enum ErrorCode { ERR_NONE };
}

class BSFixedString {
public:
    const char* QString() const;
    const char* data;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopy);
    virtual void CopyComponent2(BaseFormComponent* apCopy);
    virtual void CopyComponent3(BaseFormComponent* apCopy);
    virtual void CopyComponent4(BaseFormComponent* apCopy);
    virtual void CopyComponent5(BaseFormComponent* apCopy);
    virtual void CopyComponent6(BaseFormComponent* apCopy);
    virtual const BGSModelMaterialSwap* GetMaterialSwap() const;
};

class TESModel : public BaseFormComponent {
public:
    void QueueChildData(QueuedFile* apFile, unsigned int auiPriority) const;
    BSFixedString cModel;
};

namespace BSModelDB {
    struct DBTraits {
        struct ArgsType {
            void* pExtra;
            unsigned char bFlagA : 1;
            unsigned char bFlagB : 1;
            unsigned char bFlagC : 1;
            unsigned char bFlagD : 1;
            unsigned char bFlagE : 1;
            unsigned char bFlagF : 1;
        };
    };
}

class NiNode;

template <class T> class NiPointer {};

namespace BSResource {
    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    template <class T, class Args> class Entry {};

    template <class E, class DB> class RHandleType {
        void* pEntry;
    };
}

namespace BSModelDB {
    typedef BSResource::RHandleType<
        BSResource::Entry<NiPointer<NiNode>,
            typename BSResource::EntryDBTraits<DBTraits, BSResource::EntryDB<DBTraits> >::CArgs>,
        BSResource::EntryDB<DBTraits> > ModelHandle;

    BSResource::ErrorCode Request(const char* apName, ModelHandle& arHandle, const DBTraits::ArgsType& arArgs, unsigned int auiPriority);
}
void NodeWrapper_SetValue(NodeWrapper* apWrapper, void* apValue);
void ThreadFlag_Set(unsigned char aucFlag);

class GameMenuBase {
public:
    virtual ~GameMenuBase();
    char base[0xd8];
};

extern "C" __declspec(thread) unsigned int ModelLoader_uiTextureLoadLevel;
extern "C" uint8_t LoadingMenu_bInitForegroundModel;

class LoadingMenu : public GameMenuBase {
public:
    void* pLoadLocation;
    void* pArtScreen;
    NodeWrapper* Upgrader[2];
    char pad100[0x18];
    BSModelDB::ModelHandle hForegroundModel;
    char pad11c[0x128];
    const BGSModelMaterialSwap* pModelMaterialSwap;
    NiPoint3 ModelInitialRotation;
    NiPoint3 ModelTranslationOffset;
    float ModelScale;
    char pad26c[0x11];
    bool ModelRequested;

protected:
    void SetForegroundModel(const TESModel* apNIFModel, float afScale, NiPoint3 akInitialRotation, NiPoint3 akTranslationOffset, const char*, float, float);
};

// src: PC_PDB_2019 0x1412984b0
void LoadingMenu::SetForegroundModel(const TESModel* apNIFModel, float afScale, NiPoint3 akInitialRotation, NiPoint3 akTranslationOffset, const char*, float, float)
{
    NodeWrapper_SetValue((NodeWrapper*)&Upgrader, 0);
    if (apNIFModel) {
        BSModelDB::DBTraits::ArgsType args;
        memset(&args, 0, 8);
        args.bFlagA = 1; args.bFlagB = 0; args.bFlagC = 1;
        args.bFlagD = 1; args.bFlagE = 1; args.bFlagF = 1;

        unsigned int uiPriority = ModelLoader_uiTextureLoadLevel;
        apNIFModel->QueueChildData(0, uiPriority);
        ThreadFlag_Set(0);
        pModelMaterialSwap = apNIFModel->GetMaterialSwap();
        ModelScale = afScale;
        ModelInitialRotation = akInitialRotation;
        ModelTranslationOffset = akTranslationOffset;
        BSModelDB::Request(apNIFModel->cModel.QString(), hForegroundModel, args, 0);
        ModelRequested = true;
        LoadingMenu_bInitForegroundModel = 1;
        ThreadFlag_Set(1);
    }
}
}   // namespace ns_LoadingMenu_SetForegroundModel

// @f4 0x14129a140
namespace ns_LoadingMenu_lambda_bb8dd456_operator_call {
extern const float real_3727c5ac;
extern float fLoadingModel_MinScreenThresholdX_uValue_str;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct Source
{
    char pad00[0x1b8];
    volatile float offset;
};

struct Inner
{
    char pad00[0x1b0];
    void* camera;
};

struct Holder
{
    Inner* inner;
};

void NiCamera_WorldPtToScreenPtNoClip(void* camera, const NiPoint3* point, float* outX, float* outY, float tolerance);

struct LoadingProbe
{
    NiPoint3* position;
    Source* source;
    Holder* holder;

    int LoadingMenu_lambda_bb8dd456_operator_call(float a2);
};

int LoadingProbe::LoadingMenu_lambda_bb8dd456_operator_call(float a2)
{
    float offset = a2 + source->offset;
    float extentY = position->y;
    float extentX = offset + position->x;
    float extentZ = position->z;

    NiPoint3 extentTest;
    extentTest.y = extentY;
    extentTest.x = extentX;
    extentTest.z = extentZ;

    float screenX = 0.0f;
    float screenY = 0.0f;

    NiCamera_WorldPtToScreenPtNoClip(holder->inner->camera, &extentTest, &screenX, &screenY, real_3727c5ac);

    if (!(screenX >= fLoadingModel_MinScreenThresholdX_uValue_str))
        return -1;
    return screenX > fLoadingModel_MinScreenThresholdX_uValue_str;
}
}   // namespace ns_LoadingMenu_lambda_bb8dd456_operator_call

// @f4 0x14129a3a0
namespace ns_LoadingMenu_lambda_8039c3bc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool LoadingMenu_lambda_8039c3bc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LoadingMenu_lambda_8039c3bc_operator_call

// @f4 0x14129a420
namespace ns_LoadingMenu_lambda_2ba19e67_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool LoadingMenu_lambda_2ba19e67_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LoadingMenu_lambda_2ba19e67_operator_call

// @f4 0x14129a4a0
namespace ns_LoadingMenu_lambda_dcf53a69_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_Streamer_RescheduleEntry_NiTexture(void*, void*, int);

bool LoadingMenu_lambda_dcf53a69_operator_call(int* p1, void** p2)
{
    void* v = *p2;
    if (v) {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, v, *p1);
    }
    return false;
}
}   // namespace ns_LoadingMenu_lambda_dcf53a69_operator_call

// @f4 0x14129a520
namespace ns_LoadingMenu_lambda_45f6a9a2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool LoadingMenu_lambda_45f6a9a2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LoadingMenu_lambda_45f6a9a2_operator_call

// @f4 0x14129a5a0
namespace ns_LoadingMenu_lambda_e3efac60_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool LoadingMenu_lambda_e3efac60_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_LoadingMenu_lambda_e3efac60_operator_call

// @f4 0x14129a630
namespace ns_LoadingMenu_lambda_fb00cc7d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool LoadingMenu_lambda_fb00cc7d_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_LoadingMenu_lambda_fb00cc7d_operator_call

// @f4 0x14129a650
namespace ns_LoadingMenu_lambda_fb00cc7d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool LoadingMenu_lambda_fb00cc7d_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_LoadingMenu_lambda_fb00cc7d_helper_func_cdecl

// @f4 0x14129a680
namespace ns_LoadingMenu_lambda_3b5c02a5_operator_call {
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
bool LoadingMenu_lambda_3b5c02a5_operator_call(void* context, Entry** item)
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
}   // namespace ns_LoadingMenu_lambda_3b5c02a5_operator_call

// @f4 0x14129a6d0
namespace ns_LoadingMenu_lambda_3b5c02a5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LoadingMenu_lambda_3b5c02a5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_LoadingMenu_lambda_3b5c02a5_helper_func_cdecl

// @f4 0x14129a730
namespace ns_LoadingMenu_lambda_33ab9c54_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool LoadingMenu_lambda_33ab9c54_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_LoadingMenu_lambda_33ab9c54_operator_call

// @f4 0x14129a750
namespace ns_LoadingMenu_lambda_33ab9c54_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool LoadingMenu_lambda_33ab9c54_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, entry);
    return true;
}
}   // namespace ns_LoadingMenu_lambda_33ab9c54_helper_func_cdecl

// @f4 0x14129a780
namespace ns_LoadingMenu_lambda_90fcb259_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool LoadingMenu_lambda_90fcb259_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_LoadingMenu_lambda_90fcb259_operator_call

// @f4 0x14129a7a0
namespace ns_LoadingMenu_lambda_90fcb259_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool LoadingMenu_lambda_90fcb259_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, entry);
    return true;
}
}   // namespace ns_LoadingMenu_lambda_90fcb259_helper_func_cdecl

// @f4 0x14129a7f0
namespace ns_LoadingMenu_lambda_a61e22a4_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LoadingMenu_lambda_a61e22a4_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_LoadingMenu_lambda_a61e22a4_operator_call

// @f4 0x14129a840
namespace ns_LoadingMenu_lambda_a61e22a4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool LoadingMenu_lambda_a61e22a4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_LoadingMenu_lambda_a61e22a4_helper_func_cdecl

// @f4 0x14129a8a0
namespace ns_ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator {
class ScrapHeap;
class TESLoadScreen;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESLoadScreen* ItemPtr;
extern bool TESLoadScreen_IsDefaultLoadScreen(TESLoadScreen const *self);
namespace {
class LoadScreenSortFunc {
public:
    int operator()(const ItemPtr& item, const ItemPtr& pivot) const {
        if (TESLoadScreen_IsDefaultLoadScreen(item) && !TESLoadScreen_IsDefaultLoadScreen(pivot))
            return 1;
        if (!TESLoadScreen_IsDefaultLoadScreen(item) && TESLoadScreen_IsDefaultLoadScreen(pivot))
            return -1;
        return 0;
    }
};
}

template <>
// src: PC_PDB_2019 0x14129a8a0
unsigned ArrayPartitionRecursive<ItemPtr, LoadScreenSortFunc, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, const LoadScreenSortFunc& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator

// @f4 0x14129a9d0
namespace ns_ArrayPartitionRecursive_TESLoadScreen {
class TESLoadScreen;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESLoadScreen* ItemPtr;
extern bool TESLoadScreen_IsDefaultLoadScreen(TESLoadScreen const *self);
namespace {
class LoadScreenSortFunc {
public:
    int operator()(const ItemPtr& item, const ItemPtr& pivot) const {
        if (TESLoadScreen_IsDefaultLoadScreen(item) && !TESLoadScreen_IsDefaultLoadScreen(pivot))
            return 1;
        if (!TESLoadScreen_IsDefaultLoadScreen(item) && TESLoadScreen_IsDefaultLoadScreen(pivot))
            return -1;
        return 0;
    }
};
}

template <>
// src: PC_PDB_2019 0x14129a9d0
unsigned ArrayPartitionRecursive<ItemPtr, LoadScreenSortFunc, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const LoadScreenSortFunc& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_TESLoadScreen

// @f4 0x14129ab00
namespace ns_ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator

// @f4 0x14129ab90
namespace ns_ArrayQuickSortRecursive_TESLoadScreen {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_TESLoadScreen(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_TESLoadScreen(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_TESLoadScreen(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_TESLoadScreen(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESLoadScreen

// @f4 0x14129b220
namespace ns_Find_TESLoadScreen {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESLoadScreen(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESLoadScreen

// @f4 0x14129b270
namespace ns_TESDataHandler_ForEachFormOfType_CollectGoodLoadingScreensFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int CollectGoodLoadingScreensFunctor_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_CollectGoodLoadingScreensFunctor(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && CollectGoodLoadingScreensFunctor_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_CollectGoodLoadingScreensFunctor

// @f4 0x14129b2e0
namespace ns_QuickSort_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator(list, context, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_TESLoadScreen_LoadScreenSortFunc_BSScrapArrayAllocator

// @f4 0x14129b360
namespace ns_QuickSort_TESLoadScreen_LoadScreenSortFunc_BSTArrayHeapAllocator {
struct SortContext;

// Array sorted in place by index range.
struct SortArray
{
    uint8_t pad00[0x10];
    uint32_t size;  // 0x10
};

uint32_t ArrayPartitionRecursive_TESLoadScreen(SortArray* array, SortContext* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_TESLoadScreen(SortArray* array, SortContext* context, uint32_t low, uint32_t high);

// Sorts the whole array: one quick sort step, then the halves through the recursive routine.
void QuickSort_TESLoadScreen_LoadScreenSortFunc_BSTArrayHeapAllocator(SortArray* array, SortContext* context)
{
    uint32_t size = array->size;
    if (size > 1)
    {
        uint32_t low = 0;
        uint32_t high = size - 1;
        if (low < high)
        {
            uint32_t pivot = ArrayPartitionRecursive_TESLoadScreen(array, context, low, high);
            if (pivot)
                ArrayQuickSortRecursive_TESLoadScreen(array, context, low, pivot - 1);
            if (pivot < array->size - 1)
                ArrayQuickSortRecursive_TESLoadScreen(array, context, pivot + 1, high);
        }
    }
}
}   // namespace ns_QuickSort_TESLoadScreen_LoadScreenSortFunc_BSTArrayHeapAllocator

// @f4 0x14129b3e0
namespace ns_RemoveFirstEqual_TESLoadScreen {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESLoadScreen(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESLoadScreen

// @f4 0x14129b480
namespace ns_RemoveFirstEqual_TESLoadScreen_BSTArrayHeapAllocator_TESLoadScreen {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESLoadScreen_BSTArrayHeapAllocator_TESLoadScreen(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESLoadScreen_BSTArrayHeapAllocator_TESLoadScreen

// @f4 0x14129b520
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_b09249c7 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int LoadingMenu_lambda_b09249c7_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_b09249c7(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->AsLeaf()) {
            result = LoadingMenu_lambda_b09249c7_operator_call(visitor, leaf);
        } else if (Node* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_b09249c7(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_b09249c7

// @f4 0x14129b5e0
namespace ns_BSScrapArray_TESLoadScreen_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_TESLoadScreen_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_TESLoadScreen_ctor

// @f4 0x14129b610
namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_TESLoadScreen_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_ctor

// @f4 0x14129b640
namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_TESLoadScreen_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_TESLoadScreen_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_ctor

// @f4 0x14129b660
namespace ns_TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_ctor {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern UIPool BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_CreateMenu(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the LoadingMenu creator with the UI, creating the UI on first use.  src: STRING "LoadingMenu"
Registration* TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_ctor(Registration* registration, Argument* argument)
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "LoadingMenu", TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_CreateMenu, argument);
    return registration;
}
}   // namespace ns_TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_ctor

// @f4 0x14129b6e0
namespace ns_BSScrapArray_TESLoadScreen_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_TESLoadScreen_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_TESLoadScreen_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_TESLoadScreen_dtor

// @f4 0x14129b710
namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESLoadScreen_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESLoadScreen_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_dtor

// @f4 0x14129b740
namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_dtor {
struct TESLoadScreen;  // TESLoadScreen
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESLoadScreen_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESLoadScreenPtrArray::BSTArray_TESLoadScreen_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_dtor

// @f4 0x14129b7c0
namespace ns_CollectGoodLoadingScreensFunctor_operator_call {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char appMain[];
unsigned char TESLoadScreen_CanDisplay(__int64);
unsigned char TESLoadScreen_IsDefaultLoadScreen(__int64);
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);

int CollectGoodLoadingScreensFunctor_operator_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned char v1009;
    __int64 v1010;
    __int64 v1023;
    unsigned char v1028;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;
    unsigned int v1044;
    unsigned int v1049;
    __int64 v1058;
    __int64 v1059;
    __int64 v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;

    unsigned int v1065;
    __int64 v1066;
    unsigned int v1067;
    unsigned int v1072;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    unsigned int v1087;
    __int64 v1088;
    unsigned int v1089;
    unsigned int v1094;
    __int64 v1104;
    __int64 v1105;
    __int64 v1106;
    unsigned int v1107;
    __int64 t13;
    __int64 t22;
    __int64 t29;
    v1004 = (__int64)((__int64)(*(__int64*)appMain));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a0));
    if ((unsigned char)*(unsigned char*)((char*)(v1004) + 37) != (unsigned char)0) {
        v1007 = (unsigned int)(*(int*)((char*)((__int64)(a1)) + 16));
        v1008 = (unsigned int)(v1007 >> (unsigned char)10);
        v1009 = (unsigned char)((unsigned char)(v1008) & (unsigned char)1);
    } else {
        v1010 = (__int64)((__int64)(a1));
        v1009 = (unsigned char)TESLoadScreen_CanDisplay((__int64)(v1010));
    }
    __int64 v1064;
    if (v1009 != (unsigned char)0) {
        v1023 = (__int64)(v1005);
        v1028 = (unsigned char)TESLoadScreen_IsDefaultLoadScreen((__int64)(v1023));
        if (v1028 == (unsigned char)0) {
            v1037 = (__int64)(*(__int64*)((char*)(v1006) + 8));
            *(int*)((char*)(v1037)) += (int)1;
            v1038 = (__int64)(*(__int64*)((char*)(v1005) + 40));
            if (v1038 == (__int64)0) goto LocalL;
            if ((__int64)*(__int64*)((char*)(v1038)) == (__int64)0) goto LocalL;
            v1039 = (__int64)(*(__int64*)((char*)(v1006) + 16));
            v1040 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
            v1041 = (__int64)((__int64)&lframe);
            v1042 = (unsigned int)(*(int*)((char*)(v1039) + 16));
            v1043 = (__int64)(v1039 + (__int64)24);
            v1044 = (unsigned int)((int)8);
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1040);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1039);
            v1049 = (int)BSTArrayBase_AddUninitialized((__int64)(v1043), (__int64)(v1041), (int)((int)(v1042)), (int)((int)(v1044)));
            if (v1049 != (unsigned int)(-1)) {
                v1058 = (unsigned int)(v1049);
                v1059 = (__int64)(*(__int64*)((char*)(v1039) + 8));
                t13 = (__int64)(v1058 << (int)3);
                v1060 = (__int64)(v1059 + t13);
                if (v1060 != (__int64)0) {
                    *(__int64*)((char*)(v1060)) = (__int64)(v1005);
                }
            }
            *(int*)((char*)(v1006) + 32) += (int)1;
            goto LocalL;
        }
        v1061 = (__int64)(*(__int64*)((char*)(v1005) + 40));
        if (v1061 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1061)) != (__int64)0) {
                v1062 = (__int64)(*(__int64*)((char*)(v1006) + 16));
                v1063 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
                v1064 = (__int64)((__int64)&lframe);
                v1065 = (unsigned int)(*(int*)((char*)(v1062) + 16));
                v1066 = (__int64)(v1062 + (__int64)24);
                v1067 = (unsigned int)((int)8);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1063);
                *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1062);
                v1072 = (int)BSTArrayBase_AddUninitialized((__int64)(v1066), (__int64)(v1064), (int)((int)(v1065)), (int)((int)(v1067)));
                if (v1072 != (unsigned int)(-1)) {
                    v1081 = (unsigned int)(v1072);
                    v1082 = (__int64)(*(__int64*)((char*)(v1062) + 8));
                    t22 = (__int64)(v1081 << (int)3);
                    v1083 = (__int64)(v1082 + t22);
                    if (v1083 != (__int64)0) {
                        *(__int64*)((char*)(v1083)) = (__int64)(v1005);
                    }
                }
            }
        }
        LocalL:;
        v1084 = (__int64)(*(__int64*)((char*)(v1006) + 24));
        v1085 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
        v1086 = (__int64)((__int64)&lframe);
        v1087 = (unsigned int)(*(int*)((char*)(v1084) + 8));
        v1088 = (__int64)(v1084 + (__int64)16);
        v1089 = (unsigned int)((int)8);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1085);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1084);
        v1094 = (int)BSTArrayBase_AddUninitialized((__int64)(v1088), (__int64)(v1086), (int)((int)(v1087)), (int)((int)(v1089)));
        if (v1094 != (unsigned int)(-1)) {
            v1104 = (unsigned int)(v1094);
            v1105 = (__int64)(*(__int64*)((char*)(v1084)));
            t29 = (__int64)(v1104 << (int)3);
            v1106 = (__int64)(v1105 + t29);
            v1107 = (unsigned int)((int)1);
            if (v1106 == (__int64)0) {
              ;
      return (int)((int)(v1107));
            }
            *(__int64*)((char*)(v1106)) = (__int64)(v1005);
            return (int)((int)(v1107));
        }
    }
    v1107 = (unsigned int)((int)1);
    ;
    return (int)((int)(v1107));
}
}   // namespace ns_CollectGoodLoadingScreensFunctor_operator_call

// @f4 0x14129b930
namespace ns_LoadScreenSortFunc_operator_call {
extern "C" bool TESLoadScreen_IsDefaultLoadScreen(void* self);

extern "C" int LoadScreenSortFunc_operator_call(void* self, void** a, void** b)
{
    if (TESLoadScreen_IsDefaultLoadScreen(*a)) {
        if (!TESLoadScreen_IsDefaultLoadScreen(*b)) {
            return 1;
        }
    }
    if (!TESLoadScreen_IsDefaultLoadScreen(*a)) {
        if (TESLoadScreen_IsDefaultLoadScreen(*b)) {
            return -1;
        }
    }
    return 0;
}
}   // namespace ns_LoadScreenSortFunc_operator_call

// @f4 0x14129b9b0
namespace ns_LoadingMenu_scalar_deleting_dtor {
extern "C" void LoadingMenu_dtor(void *obj);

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
    void *LoadingMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::LoadingMenu_scalar_deleting_dtor(unsigned int flag)
{
    LoadingMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_LoadingMenu_scalar_deleting_dtor

// @f4 0x14129b9f0
namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESLoadScreen_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_Add

// @f4 0x14129ba50
namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Add

// @f4 0x14129bab0
namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_AddUninitialized {
struct TESLoadScreen;  // TESLoadScreen
class ScrapHeap;

// BSTArray<TESLoadScreen*, BSScrapArrayAllocator>
struct TESLoadScreenPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESLoadScreenPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESLoadScreen*));
}
}   // namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14129baf0
namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_AddUninitialized {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESLoadScreenPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESLoadScreen*));
}
}   // namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14129bb30
namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESLoadScreen_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESLoadScreen_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESLoadScreen_BSScrapArrayAllocator_Clear

// @f4 0x14129bb60
namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Clear {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESLoadScreenPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Clear

// @f4 0x14129bc90
namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_MoveItems {
struct TESLoadScreen;  // TESLoadScreen

// BSTArray<TESLoadScreen*, BSTArrayHeapAllocator>
struct TESLoadScreenPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESLoadScreenPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(TESLoadScreen*));
}
}   // namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_MoveItems

// @f4 0x14129bd70
namespace ns_UserEvents_QVATS {
extern int UserEvents_QVATS_local_static_guard;
extern unsigned char UserEvents_QVATS_VATSStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QVATS_VATSStr();

void* UserEvents_QVATS()
{
    if ((UserEvents_QVATS_local_static_guard & 1) == 0)
    {
        UserEvents_QVATS_local_static_guard = UserEvents_QVATS_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QVATS_VATSStr, "VATS");
        atexit_atonexit(atexit_UserEvents_QVATS_VATSStr);
    }
    return UserEvents_QVATS_VATSStr;
}
}   // namespace ns_UserEvents_QVATS

// @f4 0x14129bdd0
namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Remove {
void BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_TESLoadScreen_BSTArrayHeapAllocator_Remove

// @f4 0x142acb660
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadingMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadingMenu();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadingMenu() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadingMenu);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadingMenu

// @f4 0x142acb690
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LoadingMenu {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LoadingMenu()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_LoadingMenu

// @f4 0x142acb6a0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_LoadingMenu {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_LoadingMenu

// @f4 0x142acb6f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu

// @f4 0x142acb700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu

// @f4 0x142acb710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu

// @f4 0x142acb720
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu

// @f4 0x142acb730
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu

// @f4 0x142acb740
namespace ns_init_LoadingMenu_spModel {
void atexit_LoadingMenu_spModel();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LoadingMenu_spModel()
{
    atexit_atonexit(atexit_LoadingMenu_spModel);
}
}   // namespace ns_init_LoadingMenu_spModel

// @f4 0x142acb750
namespace ns_init_DEG_15_LoadingMenu {
extern float DEG_1_LoadingMenu;
extern float real_41700000;
extern float DEG_15_LoadingMenu;

void init_DEG_15_LoadingMenu()
{
	DEG_15_LoadingMenu = real_41700000 * DEG_1_LoadingMenu;
}
}   // namespace ns_init_DEG_15_LoadingMenu

// @f4 0x142acb770
namespace ns_init_DEG_1_LoadingMenu {
extern float DEG_TO_RAD_LoadingMenu;
extern float DEG_1_LoadingMenu;

void init_DEG_1_LoadingMenu()
{
    DEG_1_LoadingMenu = DEG_TO_RAD_LoadingMenu;
}
}   // namespace ns_init_DEG_1_LoadingMenu

// @f4 0x142acb790
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LoadingMenu {
extern unsigned char EmptyIdentifierSC_LoadingMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_LoadingMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_LoadingMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_LoadingMenu

// @f4 0x142acb7a0
namespace ns_init_LoadingMenuZoomTargetName {
class BSFixedString;

extern BSFixedString LoadingMenuZoomTargetName;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_LoadingMenuZoomTargetName();
extern int atexit_atonexit(void (*cleanup)());

void init_LoadingMenuZoomTargetName()
{
    BSFixedString_ctor_char(&LoadingMenuZoomTargetName, "LoadingMenuZoomTarget");
    atexit_atonexit(atexit_LoadingMenuZoomTargetName);
}
}   // namespace ns_init_LoadingMenuZoomTargetName

// @f4 0x142acb8f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_LoadingMenu {
extern float fHk2BSScaleSC_LoadingMenu;
extern float fBS2HkScaleSC_LoadingMenu;

float init_bhkConvert_fBS2HkScaleSC_LoadingMenu()
{
    fBS2HkScaleSC_LoadingMenu = 1.0f / fHk2BSScaleSC_LoadingMenu;
    return 1.0f / fHk2BSScaleSC_LoadingMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_LoadingMenu

// @f4 0x142accb70
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LoadingMenu {
extern float DEG_15_LoadingMenu;
extern float fMaxAngleToConsiderForwardC_LoadingMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_LoadingMenu()
{
    fMaxAngleToConsiderForwardC_LoadingMenu = DEG_15_LoadingMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_LoadingMenu

// @f4 0x142accb90
namespace ns_init_Movement_Constants_fSmallAngleS_LoadingMenu {
extern float DEG_1_LoadingMenu;
extern float fSmallAngleS_LoadingMenu;

void init_Movement_Constants_fSmallAngleS_LoadingMenu()
{
    fSmallAngleS_LoadingMenu = DEG_1_LoadingMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_LoadingMenu

// @f4 0x142accbb0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LoadingMenu {
extern float DEG_1_LoadingMenu;
extern float fSmallAngleSpeedS_LoadingMenu;

void init_Movement_Constants_fSmallAngleSpeedS_LoadingMenu()
{
    fSmallAngleSpeedS_LoadingMenu = DEG_1_LoadingMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_LoadingMenu

// @f4 0x142accbd0
namespace ns_init_g_LoadingMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_CreateMenu();

uint64_t init_g_LoadingMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "LoadingMenu", (void*)&TMenuFactory_LoadingMenu_g_pLoadingMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_LoadingMenuFactory

// @f4 0x142acccd0
namespace ns_init_nsLoadingMenu_strBackPCKey {
struct FixedString;

extern FixedString nsLoadingMenu_strBackPCKey;
extern void atexit_nsLoadingMenu_strBackPCKey();

FixedString* BSFixedStringCS_ctor(FixedString* destination);
int atexit_atonexit(void (*cleanup)());

int init_nsLoadingMenu_strBackPCKey()
{
    BSFixedStringCS_ctor(&nsLoadingMenu_strBackPCKey);
    return atexit_atonexit(atexit_nsLoadingMenu_strBackPCKey);
}
}   // namespace ns_init_nsLoadingMenu_strBackPCKey

// @f4 0x142acccf0
namespace ns_init_nsLoadingMenu_strForwardPCKey {
extern unsigned char nsLoadingMenu_strForwardPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_nsLoadingMenu_strForwardPCKey();

void init_nsLoadingMenu_strForwardPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strForwardPCKey);
    atexit_atonexit(atexit_nsLoadingMenu_strForwardPCKey);
}
}   // namespace ns_init_nsLoadingMenu_strForwardPCKey

// @f4 0x142accd10
namespace ns_init_nsLoadingMenu_strStrafeLeftPCKey {
extern unsigned char nsLoadingMenu_strStrafeLeftPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_nsLoadingMenu_strStrafeLeftPCKey();

void init_nsLoadingMenu_strStrafeLeftPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strStrafeLeftPCKey);
    atexit_atonexit(atexit_nsLoadingMenu_strStrafeLeftPCKey);
}
}   // namespace ns_init_nsLoadingMenu_strStrafeLeftPCKey

// @f4 0x142accd30
namespace ns_init_nsLoadingMenu_strStrafeRightPCKey {
extern unsigned char nsLoadingMenu_strStrafeRightPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_nsLoadingMenu_strStrafeRightPCKey();

void init_nsLoadingMenu_strStrafeRightPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strStrafeRightPCKey);
    atexit_atonexit(atexit_nsLoadingMenu_strStrafeRightPCKey);
}
}   // namespace ns_init_nsLoadingMenu_strStrafeRightPCKey

// @f4 0x142accd50
namespace ns_init_nsLoadingMenu_strVATSPCKey {
extern unsigned char nsLoadingMenu_strVATSPCKey[];
void BSFixedStringCS_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_nsLoadingMenu_strVATSPCKey();

void init_nsLoadingMenu_strVATSPCKey()
{
    BSFixedStringCS_ctor(nsLoadingMenu_strVATSPCKey);
    atexit_atonexit(atexit_nsLoadingMenu_strVATSPCKey);
}
}   // namespace ns_init_nsLoadingMenu_strVATSPCKey

// @f4 0x142acce30
namespace ns_init_bhkConvert_vBS2HkScaleSC_LoadingMenu {
extern float fBS2HkScaleSC_LoadingMenu;
extern float vBS2HkScaleSC_LoadingMenu;
extern float vBS2HkScaleSC_m128_f32_1_LoadingMenu;
extern float vBS2HkScaleSC_m128_f32_2_LoadingMenu;

void init_bhkConvert_vBS2HkScaleSC_LoadingMenu()
{
	vBS2HkScaleSC_LoadingMenu = fBS2HkScaleSC_LoadingMenu;
	vBS2HkScaleSC_m128_f32_1_LoadingMenu = fBS2HkScaleSC_LoadingMenu;
	vBS2HkScaleSC_m128_f32_2_LoadingMenu = fBS2HkScaleSC_LoadingMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_LoadingMenu

// @f4 0x142acce60
namespace ns_init_bhkConvert_vHk2BSScaleSC_LoadingMenu {
extern float fHk2BSScaleSC_LoadingMenu;
extern float vHk2BSScaleSC_LoadingMenu;
extern float vHk2BSScaleSC_m128_f32_1_LoadingMenu;
extern float vHk2BSScaleSC_m128_f32_2_LoadingMenu;

void init_bhkConvert_vHk2BSScaleSC_LoadingMenu()
{
	vHk2BSScaleSC_LoadingMenu = fHk2BSScaleSC_LoadingMenu;
	vHk2BSScaleSC_m128_f32_1_LoadingMenu = fHk2BSScaleSC_LoadingMenu;
	vHk2BSScaleSC_m128_f32_2_LoadingMenu = fHk2BSScaleSC_LoadingMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_LoadingMenu

// @f4 0x142bf3310
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadingMenu {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadingMenu

// @f4 0x142bf3370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_LoadingMenu

// @f4 0x142bf3380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_LoadingMenu

// @f4 0x142bf3390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_LoadingMenu

// @f4 0x142bf33a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_LoadingMenu

// @f4 0x142bf33b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_LoadingMenu

// @f4 0x142bf33c0
namespace ns_atexit_LoadingMenu_spModel {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* LoadingMenu_spModel;

void atexit_LoadingMenu_spModel()
{
    RefObject* object = LoadingMenu_spModel;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_LoadingMenu_spModel

// @f4 0x142bf33e0
namespace ns_atexit_LoadingMenuZoomTargetName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadingMenuZoomTargetName;
void BSFixedString_dtor(void *object);

void atexit_LoadingMenuZoomTargetName() { BSFixedString_dtor(&LoadingMenuZoomTargetName); }
}   // namespace ns_atexit_LoadingMenuZoomTargetName

// @f4 0x142bf33f0
namespace ns_atexit_UserEvents_QVATS_VATSStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QVATS_VATSStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QVATS_VATSStr() { BSFixedString_dtor(&UserEvents_QVATS_VATSStr); }
}   // namespace ns_atexit_UserEvents_QVATS_VATSStr

// @f4 0x142bf3fc0
namespace ns_atexit_nsLoadingMenu_strBackPCKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strBackPCKey;
void BSFixedStringCS_dtor(void *object);

void atexit_nsLoadingMenu_strBackPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strBackPCKey); }
}   // namespace ns_atexit_nsLoadingMenu_strBackPCKey

// @f4 0x142bf3fd0
namespace ns_atexit_nsLoadingMenu_strForwardPCKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strForwardPCKey;
void BSFixedStringCS_dtor(void *object);

void atexit_nsLoadingMenu_strForwardPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strForwardPCKey); }
}   // namespace ns_atexit_nsLoadingMenu_strForwardPCKey

// @f4 0x142bf3fe0
namespace ns_atexit_nsLoadingMenu_strStrafeLeftPCKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strStrafeLeftPCKey;
void BSFixedStringCS_dtor(void *object);

void atexit_nsLoadingMenu_strStrafeLeftPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strStrafeLeftPCKey); }
}   // namespace ns_atexit_nsLoadingMenu_strStrafeLeftPCKey

// @f4 0x142bf3ff0
namespace ns_atexit_nsLoadingMenu_strStrafeRightPCKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strStrafeRightPCKey;
void BSFixedStringCS_dtor(void *object);

void atexit_nsLoadingMenu_strStrafeRightPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strStrafeRightPCKey); }
}   // namespace ns_atexit_nsLoadingMenu_strStrafeRightPCKey

// @f4 0x142bf4000
namespace ns_atexit_nsLoadingMenu_strVATSPCKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsLoadingMenu_strVATSPCKey;
void BSFixedStringCS_dtor(void *object);

void atexit_nsLoadingMenu_strVATSPCKey() { BSFixedStringCS_dtor(&nsLoadingMenu_strVATSPCKey); }
}   // namespace ns_atexit_nsLoadingMenu_strVATSPCKey
