// Functions of game/interface/menus/StartMenuBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "enums/HUDColorTypes.h"
#include "enums/Scaleform_GFx_Movie_ScaleModeType.h"

// @f4 0x140bbd520  game/interface/menus/StartMenuBase.cpp:103
// Main menu set-up: loads the "MainMenu" movie, reads its data version, sizes the black loading
// clip on 16:9 screens, binds every child clip and text field, then calls the movie's InitMenu.
// src: strings "MainMenu", "root1.Menu_mc", "InitMenu" in the executable

// A Scaleform value as the menu code uses it (facts only: field offsets and the managed flag).
struct Value {
    Value() : pObjectInterface(0), Type(0) {}
    Value(double v) : pObjectInterface(0), Type(5) { mValue.number = v; }

    bool IsDisplayObject() const { return (Type & 0x8f) == 0xa; }
    bool IsManaged() const { return (bool)((Type >> 6) & 1); }

    void* pObjectInterface;
    uint32_t Type;
    union {
        double number;
        uint32_t uintValue;
        void* object;
    } mValue;
    void* DataAux;
};

// Scaleform object interface calls (this = the value's object interface).
bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* iface, void* data, const char* name, Value* out, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* iface, void* data, const char* name, const Value* value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* iface, void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* iface, Value* value, void* data);

static inline bool GetMember(Value* obj, const char* name, Value* out)
{
    return Scaleform_GFx_Value_ObjectInterface_GetMember(obj->pObjectInterface, obj->mValue.object, name, out, obj->IsDisplayObject());
}

static inline bool SetMember(Value* obj, const char* name, const Value& value)
{
    return Scaleform_GFx_Value_ObjectInterface_SetMember(obj->pObjectInterface, obj->mValue.object, name, &value, obj->IsDisplayObject());
}

static inline void ReleaseValue(Value* v)
{
    if (v->IsManaged())
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(v->pObjectInterface, v, v->mValue.object);
}

static inline void SetNumber(Value* obj, const char* name, double number)
{
    Value value(number);
    SetMember(obj, name, value);
    ReleaseValue(&value);
}

struct MenuClipArray : BSTArrayHeapAllocator, BSTArrayBase {
    void PushBack(void* clip)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, 8);
        new ((void**)data + index) void*(clip);
    }
};

extern void* BSTSingletonSDMBase_pinstanceS_BSScaleformManager;
extern uint32_t StartMenuBase_DLC_DataVersion;
extern uint32_t BSGraphics_gState_uiBackBufferWidth;
extern uint32_t BSGraphics_gState_uiBackBufferHeight;

class MainMenu;

bool BSScaleformManager_LoadMovie(void* manager, MainMenu* menu, void** movie, const char* name, const char* root, int scaleMode, float depth);
void BSGFxObject_make_unique_ptr_Movie_14(void* buttonBar, void* movie, const char* root);
void StartMenuBase_SetUpPanelBackground(MainMenu* menu, void* clip);
void GameMenuBase_SetUpButtonBar(MainMenu* menu, void* buttonBar, const char* name, int count);

void BSGFxObject_make_unique_ptr_Value_13(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_36(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_15(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_48(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_46(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_35(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_41(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_47(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_40(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_39(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_43(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_17(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_12(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_33(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_11(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_18(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_20(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_57(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_27(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_28(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_16(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_23(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_29(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_45(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_14(void** out, Value* parent, const char* name);
void BSGFxObject_make_unique_ptr_Value_19(void** out, Value* parent, const char* name);

struct ButtonHintBarHolder {
    void* bar;
    uint8_t unk08[0x50];
};

class BSGFxShaderFXTarget;
class MainMenu {
public:
    virtual void Vf00();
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
    virtual void DoLoadGame();
    virtual void InitMainList();
    virtual void GetIsMenuReady();
    virtual void SaveSettings_Derived();
    virtual void SetMenuColor();

    void StartMenuBase_InitializeMovie();

    uint8_t unk08[0x18];
    Value MenuObj;        // 0x20
    void* pUIMovie;                 // 0x40
    uint8_t unk48[0x28];
    MenuClipArray ShaderFXObjectsA;           // 0x70
    ButtonHintBarHolder buttonHintBar; // 0x88
    void* pMainPanel;               // 0xe0
    void* pVersionText;             // 0xe8
    void* pMainPanelBackground;     // 0xf0
    void* pLoadPanelBackground;     // 0xf8
    void* pLoadPanelBrackets;       // 0x100
    void* pLoadPanelList;            // 0x108
    void* pLoadPanelPlayerInfo;          // 0x110
    void* pConfirmText;             // 0x118
    void* pLevelText;               // 0x120
    void* pPlaytimeText;            // 0x128
    void* pLocationText;            // 0x130
    void* pLevelMeter;              // 0x138
    void* pModsLoadedText;          // 0x140
    void* pSettingsCategoryList;           // 0x148
    void* pSettingsList;             // 0x150
    void* pDLCList;                // 0x158
    void* pLoadingIcon;                 // 0x160
    void* pColorReference;          // 0x168
    void* pSplashScreenText;        // 0x170
    void* pControlsPanel;           // 0x178
    void* pHelpPanelBackground;               // 0x180
    void* pHelpListBackground;     // 0x188
    void* pGamerTagPanel;                // 0x190
    void* pGamerTagText;            // 0x198
    void* pGamerTagIcon;               // 0x1a0
    void* pBethesdaLogo;            // 0x1a8
    void* pCharacterSelectList;     // 0x1b0
    void* pRemapPrompt;             // 0x1b8
    void* pSettingGuideText;               // 0x1c0
    void* pBlackBackground;            // 0x1c8
    void* pModManager;              // 0x1d0
    void* pDLCImageSizer;           // 0x1d8
    void* pDLCPanelBrackets;        // 0x1e0
    void* pLoginObj;             // 0x1e8
    void* pMotD;         // 0x1f0
};

void MainMenu::StartMenuBase_InitializeMovie()
{
    if (!BSScaleformManager_LoadMovie(BSTSingletonSDMBase_pinstanceS_BSScaleformManager, this, &pUIMovie, "MainMenu", "root1.Menu_mc", Scaleform::GFx::Movie_ScaleModeType::SM_ShowAll, 0.0f))
        return;

    Value dataVersionVal;
    bool gotVersion = GetMember(&MenuObj, "dataVersion", &dataVersionVal);
    StartMenuBase_DLC_DataVersion = gotVersion ? dataVersionVal.mValue.uintValue : StartMenuBase_DLC_DataVersion;

    float aspect = (float)BSGraphics_gState_uiBackBufferWidth / (float)BSGraphics_gState_uiBackBufferHeight;
    if (fabsf(1.6f - aspect) <= 0.0001f) {
        Value blackBackground;
        if (GetMember(&MenuObj, "BlackLoading_mc", &blackBackground)) {
            SetNumber(&blackBackground, "height", 802.0);
            SetNumber(&blackBackground, "y", -40.0);
        }
        ReleaseValue(&blackBackground);
    }

    BSGFxObject_make_unique_ptr_Movie_14(&buttonHintBar, pUIMovie, "root1.Menu_mc");

    BSGFxObject_make_unique_ptr_Value_13(&pMainPanel, &MenuObj, "MainPanel_mc");
    ShaderFXObjectsA.PushBack(pMainPanel);
    BSGFxObject_make_unique_ptr_Value_36(&pMainPanelBackground, &MenuObj, "MainPanel_mc.MainPanelBackground_mc");
    StartMenuBase_SetUpPanelBackground(this, pMainPanelBackground);
    BSGFxObject_make_unique_ptr_Value_15(&pVersionText, &MenuObj, "VersionText_tf");
    ShaderFXObjectsA.PushBack(pVersionText);
    BSGFxObject_make_unique_ptr_Value_48(&pLoadPanelBackground, &MenuObj, "BackgroundAndBrackets_mc.LoadPanelBackground_mc");
    StartMenuBase_SetUpPanelBackground(this, pLoadPanelBackground);
    BSGFxObject_make_unique_ptr_Value_46(&pLoadPanelBrackets, &MenuObj, "BackgroundAndBrackets_mc.LoadPanelBrackets_mc");
    ShaderFXObjectsA.PushBack(pLoadPanelBrackets);
    BSGFxObject_make_unique_ptr_Value_35(&pLoadPanelList, &MenuObj, "SaveLoadHolder_mc.Panel_mc.List_mc");
    ShaderFXObjectsA.PushBack(pLoadPanelList);
    BSGFxObject_make_unique_ptr_Value_41(&pLoadPanelPlayerInfo, &MenuObj, "SaveLoadHolder_mc.Panel_mc.PlayerInfo_tf");
    ShaderFXObjectsA.PushBack(pLoadPanelPlayerInfo);
    BSGFxObject_make_unique_ptr_Value_47(&pConfirmText, &MenuObj, "ConfirmPanel_mc.Text_mc.TextPulse_mc.textField");
    ShaderFXObjectsA.PushBack(pConfirmText);
    BSGFxObject_make_unique_ptr_Value_40(&pLevelText, &MenuObj, "SaveLoadHolder_mc.Panel_mc.LevelText_tf");
    ShaderFXObjectsA.PushBack(pLevelText);
    BSGFxObject_make_unique_ptr_Value_39(&pPlaytimeText, &MenuObj, "SaveLoadHolder_mc.Panel_mc.SaveTime_tf");
    ShaderFXObjectsA.PushBack(pPlaytimeText);
    BSGFxObject_make_unique_ptr_Value_43(&pLocationText, &MenuObj, "SaveLoadHolder_mc.Panel_mc.LocationText_tf");
    ShaderFXObjectsA.PushBack(pLocationText);
    BSGFxObject_make_unique_ptr_Value_41(&pLevelMeter, &MenuObj, "SaveLoadHolder_mc.Panel_mc.LevelMeter_mc");
    ShaderFXObjectsA.PushBack(pLevelMeter);
    if (StartMenuBase_DLC_DataVersion >= 7) {
        BSGFxObject_make_unique_ptr_Value_41(&pModsLoadedText, &MenuObj, "SaveLoadHolder_mc.Panel_mc.ModsLoaded_tf");
        ShaderFXObjectsA.PushBack(pModsLoadedText);
    }
    BSGFxObject_make_unique_ptr_Value_17(&pSettingsCategoryList, &MenuObj, "SettingsPanel_mc");
    ShaderFXObjectsA.PushBack(pSettingsCategoryList);
    if (StartMenuBase_DLC_DataVersion >= 2) {
        BSGFxObject_make_unique_ptr_Value_12(&pDLCList, &MenuObj, "DLCPanel_mc");
        ShaderFXObjectsA.PushBack(pDLCList);
    }
    BSGFxObject_make_unique_ptr_Value_33(&pSettingsList, &MenuObj, "OptionsPanel_mc.Fader_mc.List_mc");
    ShaderFXObjectsA.PushBack(pSettingsList);
    BSGFxObject_make_unique_ptr_Value_11(&pLoadingIcon, &MenuObj, "Spinner_mc");
    ShaderFXObjectsA.PushBack(pLoadingIcon);
    BSGFxObject_make_unique_ptr_Value_18(&pColorReference, &MenuObj, "ColorReference_mc");
    ShaderFXObjectsA.PushBack(pColorReference);
    BSGFxObject_make_unique_ptr_Value_20(&pSplashScreenText, &MenuObj, "SplashScreenText_tf");
    ShaderFXObjectsA.PushBack(pSplashScreenText);
    BSGFxObject_make_unique_ptr_Value_17(&pControlsPanel, &MenuObj, "ControlsPanel_mc");
    ShaderFXObjectsA.PushBack(pControlsPanel);
    BSGFxObject_make_unique_ptr_Value_57(&pHelpPanelBackground, &MenuObj, "BackgroundAndBracketsHelpTopic_mc.HelpPanelBackground_mc");
    StartMenuBase_SetUpPanelBackground(this, pHelpPanelBackground);
    BSGFxObject_make_unique_ptr_Value_27(&pHelpListBackground, &MenuObj, "HelpPanel_mc.background_mc");
    StartMenuBase_SetUpPanelBackground(this, pHelpListBackground);
    BSGFxObject_make_unique_ptr_Value_12(&pGamerTagPanel, &MenuObj, "GamerTag_mc");
    ShaderFXObjectsA.PushBack(pGamerTagPanel);
    BSGFxObject_make_unique_ptr_Value_28(&pGamerTagText, &MenuObj, "GamerTag_mc.GamerTagText_tf");
    ShaderFXObjectsA.PushBack(pGamerTagText);
    BSGFxObject_make_unique_ptr_Value_13(&pGamerTagIcon, &MenuObj, "GamerIcon_mc");
    ShaderFXObjectsA.PushBack(pGamerTagIcon);
    BSGFxObject_make_unique_ptr_Value_16(&pBethesdaLogo, &MenuObj, "BethesdaLogo_mc");
    ShaderFXObjectsA.PushBack(pBethesdaLogo);
    BSGFxObject_make_unique_ptr_Value_23(&pCharacterSelectList, &MenuObj, "CharacterSelectList_mc");
    ShaderFXObjectsA.PushBack(pCharacterSelectList);
    BSGFxObject_make_unique_ptr_Value_15(&pRemapPrompt, &MenuObj, "RemapPrompt_mc");
    ShaderFXObjectsA.PushBack(pRemapPrompt);
    BSGFxObject_make_unique_ptr_Value_29(&pSettingGuideText, &MenuObj, "OptionsPanel_mc.GuideText_tf");
    ShaderFXObjectsA.PushBack(pSettingGuideText);
    BSGFxObject_make_unique_ptr_Value_16(&pBlackBackground, &MenuObj, "BlackLoading_mc");
    ShaderFXObjectsA.PushBack(pBlackBackground);
    if (StartMenuBase_DLC_DataVersion >= 4) {
        BSGFxObject_make_unique_ptr_Value_17(&pDLCImageSizer, &MenuObj, "DLCImageSizer_mc");
        ShaderFXObjectsA.PushBack(pDLCImageSizer);
        BSGFxObject_make_unique_ptr_Value_45(&pDLCPanelBrackets, &MenuObj, "BackgroundAndBrackets_mc.DLCPanelBrackets_mc");
        ShaderFXObjectsA.PushBack(pDLCPanelBrackets);
    }
    if (StartMenuBase_DLC_DataVersion >= 3) {
        BSGFxObject_make_unique_ptr_Value_14(&pModManager, &MenuObj, "ModManager_mc");
        ShaderFXObjectsA.PushBack(pModManager);
    }
    BSGFxObject_make_unique_ptr_Value_15(&pLoginObj, &MenuObj, "LoginHolder_mc");
    ShaderFXObjectsA.PushBack(pLoginObj);
    BSGFxObject_make_unique_ptr_Value_19(&pMotD, &MenuObj, "MessageOfTheDay_mc");
    ShaderFXObjectsA.PushBack(pMotD);

    GameMenuBase_SetUpButtonBar(this, buttonHintBar.bar, "ButtonHintBar_mc", PLAYER_SET_COLOR);
    SetMenuColor();
    Scaleform_GFx_Value_ObjectInterface_Invoke(MenuObj.pObjectInterface, MenuObj.mValue.object, 0, "InitMenu", 0, 0, MenuObj.IsDisplayObject());
    ReleaseValue(&dataVersionVal);
}
