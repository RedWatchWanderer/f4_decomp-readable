// Functions of game/interface/menus/MainMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <functional>
#include "Setting.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x14129ff30
namespace ns_MainMenu_ctor {
// Supporting layout and member names: src: PDB 1.10.155
class UIMessage;
struct MenuOpenCloseEvent;
struct NiTexture;
struct UI;
struct BackgroundScreenModel;
struct MoviePlayer;
struct MemoryManager;

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface;
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTC_Managed = 0x40,
        VTC_TypeMask = 0x8f
    };
    union ValueUnion {
        bool BValue;
        void* pData;
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(bool value);
    Value(const Value& rhs);
    ~Value();
    Value& operator=(const Value& rhs);
    void Invoke(const char* name, const Value* args = nullptr, size_t count = 0) const;
    bool IsManaged() const { return (Type & VTC_Managed) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

using Scaleform::GFx::Value;

struct DynamicString {
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct FixedString260 {
    char pMemberString[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct VideoList : BSTArrayHeapAllocator, BSTArrayBase {
    VideoList();
    ~VideoList();
};

namespace BSTextureDB {
struct NameContext {
    char cBuff[260];
    const char* pName;
    explicit NameContext(const char* name);
    ~NameContext();
};
}

struct PlaybackSettings {
    unsigned PreferredAudioTrack;
    const char* pFilename;
    const char* pSuffix;
    unsigned char Options;
    enum {
        PRELOAD = 4,
        MUTE_GAME_AUDIO = 16,
        PAUSE_GAME_MUSIC = 32
    };
};

struct BSSystemUtility {
    unsigned char state[0xe4];
    bool UserEngaged;
};

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    uint32_t DecRefCount()
    {
        uint32_t newRefCount = static_cast<uint32_t>(_InterlockedDecrement(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
        return newRefCount;
    }
};

struct NiTexture : NiRefObject {};

struct TexturePtr {
    NiTexture* m_pObject;
    TexturePtr() : m_pObject(nullptr) {}
    ~TexturePtr()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
};

struct BSScaleformExternalTexture {
    NiTexture* spGamebryoTexture;
    unsigned uiRenderTarget;
    const void* TexturePath;
};

struct StartMenuBase {
    StartMenuBase();

    const void* swfHandlerTable;
    unsigned swfRefCount;
    const void* inputEventUserTable;
    bool inputEventEnabled;
    Value MenuObj;
    void* pUIMovie;
    const void* CustomRendererName;
    const void* MenuName;
    unsigned uiMenuFlags;
    unsigned AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    unsigned char ucDepthPriority;
    unsigned eInputContext;
    unsigned char menuState[0x1bc];
};

template <class Event>
struct BSTEventSink {
    const void* eventTable;
};

template <class Event>
struct BSTEventSource {
    const void* eventQueue;
};

struct UI {
    unsigned char inputReceiver[0x18];
    BSTEventSource<MenuOpenCloseEvent> openCloseEvents;
};

struct DLCSet {
    unsigned char tablePolicy[12];
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    const void* pTerminator;
    unsigned char allocatorPolicy[8];
    void* pTable;

    void Initialize(const void* terminator)
    {
        uiLastFree = uiFree = uiSize = 0;
        pTable = nullptr;
        pTerminator = terminator;
    }
};

class MainMenu : public StartMenuBase, public BSTEventSink<MenuOpenCloseEvent> {
public:
    explicit MainMenu(const UIMessage&);
    enum {
        MMEC_NO_EXIT = 0,
        kDisablePauseMenu = 0x80,
        kUpdateUsesCursor = 0x400,
        ICI_MAINMENU = 0x18,
        kDLCCount = 7
    };
    unsigned eMainMenuExitCondition;
    DLCSet OwnedDLC;
    uint64_t CreationTime;
    int iQueuedLoadIndex;
    bool bChoseContinue;
    bool bQueueStartNewGame;
    bool bQueueContinueGame;
    bool bCreditScreen;
    bool UserEngaged;
    bool bMainBinkShown;
    bool bAllowSkip;
    bool DebounceMainListPress;
    bool NativeConsolePanelIsOpen;
    bool ShouldDebounceMainListPress;
    BSScaleformExternalTexture GamerIconTexture;
    BSScaleformExternalTexture DLCImageTextures[kDLCCount * 2];
};

extern "C" {
extern const char string_2[];
extern const char string_64[];
extern const char string_722[];
extern const unsigned char MainMenu_vftable[];
extern const unsigned char MainMenu_vftable_2[];
extern const unsigned char MainMenu_vftable_3[];
extern const char string_1033[];
extern const char string_1035[];
extern const char string_1036[];
extern const char string_1037[];
extern const char* const BSSysInfoSystemUtility_LanguageStringsA[];
extern unsigned char BSTScatterTableKernel_deadbeef_12[];
extern const char* sLanguage_uValue_str;
extern const char* sStreamInstallVideoPlayList_uValue_str;
extern const char* BGSMoviePlayer_sIntroSequence_uValue_str;
extern float BGSMoviePlayer_fChancesToPlayAlternateIntro_uValue_str;
extern bool LoginFunctions_bUpdateCreationClubAvailability;
extern bool LoginFunctions_bCreationClubAvailable;
extern bool nsMainMenu_bInitialLoad;
extern bool MainMenu_bShowIntroBink;
extern const char* sMainMenuMusic_uValue_str;
extern unsigned short uMainMenuMusicAttnmB_uValue_str;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern BackgroundScreenModel* BSTSingletonSDMBase_pinstanceS_119;
extern unsigned StartMenuBase_DLC_DataVersion;
extern bool nsMainMenu_MenuReadyForInput;
extern unsigned short nsMainMenu_MainMusicAttenuation;
extern bool MainMenu_bNewGameSelected;
extern bool MainMenu_bLoadFromMainMenu;
extern FixedString260 nsMainMenu_strMainMenuMusicFilename;
extern Value LoginFunctions_ManagerObj;
extern MoviePlayer* pMoviePlayer_2;

void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(FixedString260*, const char*);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(FixedString260*, const char*, uint32_t);
int BSsprintf_char_u_int64_char(char*, size_t, const char*, ...);
void BSStringT_char_1_DynamicMemoryManagementPol_Set(DynamicString*, const char*, uint32_t);
void BSTEventSource_MenuOpenCloseEvent_RegisterSink(BSTEventSource<MenuOpenCloseEvent>*, BSTEventSink<MenuOpenCloseEvent>*);
void BackgroundScreenModel_Show(BackgroundScreenModel*, bool, bool);
void BSTArray_dtor_CreationClubMenu(VideoList*);
void StartMenuBase_InitializeMovie(StartMenuBase*);
void MainMenu_ShowEngagementPrompt(MainMenu*);
void MainMenu_ShowMenu(MainMenu*);
void BSStringUtilities_Split(const char*, const char*, VideoList&, bool);
BSSystemUtility* BSSystemUtility_QInstance();
void MemoryManager_Deallocate(MemoryManager*, void*, bool);
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
unsigned BSRandom_UnsignedInt_u_int(unsigned);
float BSRandom_Float0To1();
int BSTextureDB_Demand(const char*, TexturePtr&, bool, bool, unsigned, bool, bool, bool);
bool Scaleform_GFx_Value_ObjectInterface_Invoke(Value::ObjectInterface*, void*, Value*, const char*, const Value*, size_t, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value::ObjectInterface*, Value*, void*);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface*, Value*, void*);
void BSScaleformExternalTexture_ctor(BSScaleformExternalTexture*);
void BSScaleformExternalTexture_SetTexture(BSScaleformExternalTexture*, NiTexture*);
PlaybackSettings* Movie_PlaybackSettings_Create(PlaybackSettings*, const char*, unsigned char, const char*, unsigned);
void MoviePlayer_PlayBackground(MoviePlayer*, const PlaybackSettings&);
void BSSysInfoSystemUtility_QInstance();
int BSSysInfoSystemUtility_GetLanguage(const char*);
unsigned BSSysInfoSystemUtility_GetEFIGSLanguage(int);
}

inline Value::Value(bool value) : pObjectInterface(nullptr), Type(VT_Boolean)
{
    mValue.BValue = value;
}

inline Value::Value(const Value& rhs) : pObjectInterface(nullptr), Type(rhs.Type), mValue(rhs.mValue), DataAux(rhs.DataAux)
{
    if (rhs.IsManaged()) {
        pObjectInterface = rhs.pObjectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.pData);
    }
}

inline Value::~Value()
{
    if (IsManaged()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = nullptr;
    }
    Type = VT_Undefined;
}

inline Value& Value::operator=(const Value& rhs)
{
    if (this != &rhs) {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = nullptr;
        }
        Type = rhs.Type;
        mValue = rhs.mValue;
        DataAux = rhs.DataAux;
        if (rhs.IsManaged()) {
            pObjectInterface = rhs.pObjectInterface;
            Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(pObjectInterface, this, mValue.pData);
        }
    }
    return *this;
}

inline void Value::Invoke(const char* name, const Value* args, size_t count) const
{
    Scaleform_GFx_Value_ObjectInterface_Invoke(pObjectInterface, mValue.pData, nullptr, name, args, count,
        (Type & VTC_TypeMask) == VT_DisplayObject);
}

inline VideoList::VideoList()
{
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
}

inline VideoList::~VideoList()
{
    BSTArray_dtor_CreationClubMenu(this);
}

// src: PC_PDB_2019 0x14129ff30
MainMenu::MainMenu(const UIMessage&)
{
    eMainMenuExitCondition = MMEC_NO_EXIT;
    swfHandlerTable = MainMenu_vftable;
    inputEventUserTable = MainMenu_vftable_2;
    BSTEventSink<MenuOpenCloseEvent>* sink = this;
    sink->eventTable = MainMenu_vftable_3;
    OwnedDLC.Initialize(BSTScatterTableKernel_deadbeef_12);
    CreationTime = 0;
    iQueuedLoadIndex = -1;
    bChoseContinue = false;
    bQueueStartNewGame = false;
    bQueueContinueGame = false;
    bCreditScreen = false;
    UserEngaged = false;
    bMainBinkShown = false;
    bAllowSkip = false;
    DebounceMainListPress = false;
    NativeConsolePanelIsOpen = false;
    ShouldDebounceMainListPress = true;
    BSScaleformExternalTexture* gamerIcon = &GamerIconTexture;
    BSScaleformExternalTexture_ctor(gamerIcon);
    BSScaleformExternalTexture* banner = DLCImageTextures;
    for (int remaining = kDLCCount * 2 - 1; remaining >= 0; --remaining)
        BSScaleformExternalTexture_ctor(banner++);

    MainMenu_bNewGameSelected = false;
    MainMenu_bLoadFromMainMenu = true;
    nsMainMenu_MenuReadyForInput = false;
    BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&nsMainMenu_strMainMenuMusicFilename, sMainMenuMusic_uValue_str, 0);
    nsMainMenu_MainMusicAttenuation = uMainMenuMusicAttnmB_uValue_str;
    uiMenuFlags |= kDisablePauseMenu;
    ucDepthPriority = 14;
    eInputContext = ICI_MAINMENU;
    if (!nsMainMenu_bInitialLoad)
        uiMenuFlags |= kUpdateUsesCursor;
    bAllowSkip = !(nsMainMenu_bInitialLoad && MainMenu_bShowIntroBink && nsMainMenu_bInitialLoad);
    StartMenuBase_InitializeMovie(this);

    Value& menu = MenuObj;
    LoginFunctions_ManagerObj = menu;
    Value args[2];
    args[0] = Value(false);
    args[1] = Value(false);
    LoginFunctions_ManagerObj.Invoke(string_1033, args, 2);
    LoginFunctions_bUpdateCreationClubAvailability = true;
    LoginFunctions_bCreationClubAvailable = true;
    if (BSSystemUtility_QInstance()->UserEngaged)
        MainMenu_ShowMenu(this);
    else if (!nsMainMenu_bInitialLoad)
        MainMenu_ShowEngagementPrompt(this);
    else
        menu.Invoke(string_1035);

    if (MainMenu_bShowIntroBink && nsMainMenu_bInitialLoad) {
        DynamicString videoToPlay;
        videoToPlay.pString = nullptr;
        videoToPlay.sLen = 0;
        videoToPlay.sMaxLen = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&videoToPlay, BGSMoviePlayer_sIntroSequence_uValue_str, 0);
        const float alternateIntroChance = BGSMoviePlayer_fChancesToPlayAlternateIntro_uValue_str;
        if (!(BSRandom_Float0To1() >= alternateIntroChance)) {
            VideoList alternateVideoA;
            BSStringUtilities_Split(sStreamInstallVideoPlayList_uValue_str, string_722, alternateVideoA, false);
            if (alternateVideoA.size) {
                size_t index = BSRandom_UnsignedInt_u_int(alternateVideoA.size);
                const char* path = "";
                const DynamicString* pick = reinterpret_cast<const DynamicString*>(
                    static_cast<const char*>(alternateVideoA.data) + index * sizeof(DynamicString));
                if (pick->pString)
                    path = pick->pString;
                BSStringT_char_1_DynamicMemoryManagementPol_Set(&videoToPlay, path, 0);
            }
        }

        char* videoPath = videoToPlay.pString;
        const uint16_t storedLength = videoToPlay.sLen;
        unsigned length = storedLength == static_cast<uint16_t>(-1)
            ? static_cast<unsigned>(strlen(videoPath))
            : storedLength;
        if (length) {
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            int language = BSSysInfoSystemUtility_GetLanguage(sLanguage_uValue_str);
            FixedString260 suffix;
            suffix.pString = nullptr;
            suffix.sLen = 0;
            suffix.sMaxLen = 0;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&suffix, string_64, 0);
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(&suffix, BSSysInfoSystemUtility_LanguageStringsA[language]);
            BSSystemUtility_QInstance();
            BSSysInfoSystemUtility_QInstance();
            const char* languageSuffix = suffix.pString ? suffix.pString : "";
            const char* filename = videoPath ? videoPath : string_2;
            unsigned audioTrack = BSSysInfoSystemUtility_GetEFIGSLanguage(language);
            PlaybackSettings defaults;
            PlaybackSettings settings = *Movie_PlaybackSettings_Create(&defaults, filename,
                PlaybackSettings::PAUSE_GAME_MUSIC | PlaybackSettings::MUTE_GAME_AUDIO, languageSuffix, audioTrack);
            settings.Options |= PlaybackSettings::PRELOAD;
            MoviePlayer_PlayBackground(pMoviePlayer_2, settings);
        }
        MainMenu_bShowIntroBink = false;
        if (videoPath) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, videoPath, false);
        }
    }

    BackgroundScreenModel_Show(BSTSingletonSDMBase_pinstanceS_119, true, false);
    BSScaleformExternalTexture_SetTexture(gamerIcon, nullptr);
    if (StartMenuBase_DLC_DataVersion >= 4) {
        TexturePtr sptexture;
        for (unsigned index = 0; index < kDLCCount * 2; ++index) {
            char filename[260];
            unsigned dlc = index % kDLCCount + 1;
            BSsprintf_char_u_int64_char(filename, sizeof(filename), string_1037, dlc,
                index > dlc ? string_1036 : "");
            BSTextureDB::NameContext ctx(filename);
            if (BSTextureDB_Demand(ctx.pName, sptexture, true, false, 0, false, false, true) == 0)
                BSScaleformExternalTexture_SetTexture(&DLCImageTextures[index], sptexture.m_pObject);
        }
    }
    BSTEventSource_MenuOpenCloseEvent_RegisterSink(&BSTSingletonSDMBase_pinstanceS_26->openCloseEvents, sink);
}
}   // namespace ns_MainMenu_ctor

// @f4 0x1412a07e0
namespace ns_MainMenu_ProcessMessage {
extern __declspec(thread) uint32_t etMemContextS_2;

class BSFixedString {
public:
    bool operator==(const BSFixedString& rhs) const { return data == rhs.data; }

    void* data;
};

enum UI_MESSAGE_TYPE {
    kUpdate = 0,
    kShow = 1,
    kReshow = 2,
    kHide = 3,
    kForceHide = 4,
    kScaleformEvent = 5,
    kUserEvent = 6,
    kInventoryUpdate = 7,
    kUserProfileChange = 8,
    kMUStatusChange = 9,
    kResumeCaching = 10
};

enum UI_MESSAGE_RESULTS {
    kHandled = 0,
    kIgnore = 1,
    kPassOn = 2
};

class IUIMessageData {
public:
    virtual ~IUIMessageData();

    BSFixedString unk08;
};

class BSUIMessageData : public IUIMessageData {
public:
    static void SendUIStringMessage(const BSFixedString& arMenuName, UI_MESSAGE_TYPE aType, const BSFixedString& arString);

    void* unk10;
    void* unk18;
    BSFixedString fsData;
    bool bData;
};

class UIMessage {
public:
    virtual ~UIMessage();
    virtual const BSUIMessageData* QDataConst() const;
    virtual BSUIMessageData* QData();

    BSFixedString Menu;
    UI_MESSAGE_TYPE eType;
};

namespace InterfaceStrings {
const BSFixedString& QClosingAllMenus();
const BSFixedString& QCreationClubMenu();
const BSFixedString& QMainMenu();
const BSFixedString& QRefreshMenu();
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsBool() const { return (Type & 0x8F) == 2; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }
    bool GetBool() const { return mValue.BValue; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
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

class BSISoundCategory;

class BSSoundCategoryHandle {
public:
    BSSoundCategoryHandle(BSISoundCategory* apCategory);
    void Pause(bool abPause, uint16_t aiFadeMS);

    BSISoundCategory* pCategory;
};

class BSSoundHandle {
public:
    bool FadeOutAndRelease(uint16_t aiMilliseconds);

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint32_t eState;
};

class BGSSoundCategory_BGSAudio_QMasterSoundCategory {
public:
    char unk00[0x30];
    char category[8];

    BSISoundCategory* AsCategory() { return reinterpret_cast<BSISoundCategory*>(category); }
};

BGSSoundCategory_BGSAudio_QMasterSoundCategory* BGSAudio_QMasterSoundCategory();

class BackgroundScreenModel {
public:
    void Hide();
};

class UISaveLoadManager {
public:
    void ResetSaveList();
};

class BGSSaveLoadManager {
public:
    void QueueBuildSaveGameList(void (*apCallback)(bool));
};

class UIMessageQueue {
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aType);
};

struct NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback {
    NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback(const void* apVtbl) : pVtbl(apVtbl) { pImpl = this; }
    NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback(const NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback& arOther);

    const void* pVtbl;
    void* unk08[2];
    void* pImpl;
};

extern const void* const std_Func_impl_vftable_58[];

class BSSystemUtility {
public:
    static BSSystemUtility& QInstance();
    bool GetUserSignedIn() const;
    void AuthenticateUser();
    void BSSystemUtility_SetNoUserWarningCallback_(NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback aCallback);
    void DisplayNoUserWarningDialog();

    char unk00[0xa8];
    void (*pBasicAuthCallback)(int);
    char unkB0[0xe4 - 0xb0];
    bool bUserSignedIn;
};

class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility& QInstance();
    void ValidateUserAsync(void (*apCallback)(unsigned __int64));
};

void MainMenu_UserValidatedCB(unsigned __int64 auiFreeSpace);
void lambda_c9ce6a58_helper_func_cdecl(bool abSuccess);
void AppResourceCaching_Resume();

class DynamicMemoryManagementPol;
template <class T, class Allocator>
class BSTArray;
template <class CharT, int N, class Policy>
class BSStringT;

namespace BSPlatform {

enum BNetResult {};

class BSBethesdaPlatform {
public:
    virtual ~BSBethesdaPlatform();

    void Initialize(bool abEditor, int aiUnk);
    unsigned __int64 GetBlacklistAsync(std::function<void(BNetResult, unsigned __int64, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>&)> aCallback);
    void HandleFirstPartyUserSignedIn();
    void HandleFirstPartyUserSignedOut();

    char cSingleton;
    bool bEnablePlatform;
    bool bInitialized;
};

}

namespace LoginFunctions {
void BeginLogin();
void OnLoginFinished();
void BasicAuthCallback(int aiResult);
}

class Main {
public:
    static bool CheckForExit();
    static void DoBeforeNewOrLoad();
};

struct MainState {
    char unk00[0x24];
    bool bQuitGame;
    bool unk25;
    bool bResetGame;
};

struct InputState {
    char unk00[0xc5];
    bool unkC5;
    bool unkC6;
};

namespace SendHUDMessage {
void ShowHUD();
}

extern "C" const char string_709[];
extern "C" const char string_706[];
extern "C" const char string_707[];
extern "C" const char string_721[];
extern BackgroundScreenModel* BSTSingletonSDMBase_pinstanceS_119;
extern UISaveLoadManager* BSTSingletonSDMBase_pinstanceS_83;
extern BGSSaveLoadManager* pSaveLoadManager_2;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;
extern MainState* appMain_2;
extern InputState* tes_2;
extern uint16_t uMainMenuMusicFadeTimeMS_uValue_str;
extern BSSoundHandle nsMainMenu_hMainMenuMusicHandle;
extern bool bAutoSkipMainMenuLogin_uValue_str;
extern bool LoginFunctions_bHasOpenedLogin;
extern bool nsMainMenu_MenuReadyForInput;
extern BSFixedString MainMenu_UserSignEventFS;
extern BSFixedString MainMenu_RefreshUserNameAndIconFS;
extern BSFixedString MainMenu_ValidateUserFinishedFS;
extern BSFixedString MainMenu_LoadSaveListFinishedFS;

class __declspec(novtable) SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

    uint64_t unk08;
};

class __declspec(novtable) BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    uint64_t unk18;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual void Unk01();
    virtual void Unk02();
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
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
    virtual void OnMenuInit();

    Scaleform::GFx::Value uiMovie;
    char unk40[0x230 - 0x40];
};

class StartMenuBase : public IMenu {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    static void InitialGetBlacklistCallback(BSPlatform::BNetResult aResult, unsigned __int64 auiRequestID, const BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator>& arBlacklist);

protected:
    bool ShouldUpdateModManager();
    void AttemptCloseModManager();
    bool HasModPluginOrderChanged();
};

class MainMenu : public StartMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    void ShowLoading(bool abShow);

protected:
    void ShowGamerTagAndIcon(bool abShow);

private:
    void ShowMenu();
    void ShowEngagementPrompt();

public:
    uint32_t eMainMenuExitCondition;
    char unk234[0x274 - 0x234];
    bool bChoseContinue;
    bool bQueueStartNewGame;
    bool bQueueContinueGame;
    bool bCreditScreen;
    bool UserEngaged;
    bool bMainBinkShown;
    bool bAllowSkip;
    bool DebounceMainListPress;
    bool NativeConsolePanelIsOpen;
};

struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t aContext) : uiOld(etMemContextS_2) { etMemContextS_2 = aContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiOld; }
    uint32_t uiOld;
};

// src: PC_PDB_2019 0x1412a07e0
UI_MESSAGE_RESULTS MainMenu::ProcessMessage(UIMessage& arMessage)
{
    MemoryContextScope context(0x42);
    UI_MESSAGE_RESULTS result = StartMenuBase::ProcessMessage(arMessage);
    switch (arMessage.eType) {
    case kShow:
        bCreditScreen = false;
        break;
    case kHide: {
        ShowGamerTagAndIcon(false);
        uint16_t fadeTime = uMainMenuMusicFadeTimeMS_uValue_str;
        nsMainMenu_hMainMenuMusicHandle.FadeOutAndRelease(fadeTime);
        if (eMainMenuExitCondition == 1) {
            BGSSoundCategory_BGSAudio_QMasterSoundCategory* master = BGSAudio_QMasterSoundCategory();
            if (master) {
                BSSoundCategoryHandle catHndl(master->AsCategory());
                catHndl.Pause(false, fadeTime + 1000);
            }
        }
        if (arMessage.QData() && arMessage.QData()->fsData == InterfaceStrings::QClosingAllMenus())
            BSTSingletonSDMBase_pinstanceS_119->Hide();
        InputState* input = tes_2;
        bool inputBusy = input && (input->unkC5 || input->unkC6);
        bool exiting = appMain_2->bQuitGame || Main::CheckForExit() || appMain_2->bResetGame;
        if (eMainMenuExitCondition == 0 && !inputBusy && !exiting) {
            Main::DoBeforeNewOrLoad();
            SendHUDMessage::ShowHUD();
        }
        break;
    }
    case kUpdate:
        if (bCreditScreen == true) {
            bCreditScreen = false;
            ShowMenu();
            BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(), kUserEvent, MainMenu_RefreshUserNameAndIconFS);
        }
        if (arMessage.QData() && arMessage.QData()->bData) {
            if (arMessage.QData()->fsData == InterfaceStrings::QRefreshMenu()) {
                uiMovie.Invoke(string_709);
                eMainMenuExitCondition = 0;
                nsMainMenu_MenuReadyForInput = true;
                if (bChoseContinue) {
                    BSTSingletonSDMBase_pinstanceS_83->ResetSaveList();
                    bChoseContinue = false;
                    pSaveLoadManager_2->QueueBuildSaveGameList(lambda_c9ce6a58_helper_func_cdecl);
                    ShowLoading(false);
                }
            } else {
                result = kPassOn;
            }
        }
        break;
    case kScaleformEvent:
        if (BSSystemUtility::QInstance().bUserSignedIn && !NativeConsolePanelIsOpen) {
            Scaleform::GFx::Value ignoreInput;
            uiMovie.GetMember(string_706, &ignoreInput);
            if (ignoreInput.IsBool() && ignoreInput.GetBool())
                result = kHandled;
            else
                result = IMenu::ProcessMessage(arMessage);
        }
        break;
    case kUserEvent:
        if (arMessage.QData()) {
            BSUIMessageData* data = arMessage.QData();
            if (data->fsData == MainMenu_UserSignEventFS) {
                bool unchanged = !HasModPluginOrderChanged();
                if (ShouldUpdateModManager())
                    AttemptCloseModManager();
                if (unchanged)
                    BSSystemUtility::QInstance().BSSystemUtility_SetNoUserWarningCallback_(NoUserWarningCallback_BSSystemUtility_SetNoUserWarningCallback(std_Func_impl_vftable_58));
                if (data->bData) {
                    BSSaveDataSystemUtility::QInstance().ValidateUserAsync(MainMenu_UserValidatedCB);
                } else {
                    BSTSingletonSDMBase_pinstanceS_256->HandleFirstPartyUserSignedOut();
                    if (BSSystemUtility::QInstance().bUserSignedIn) {
                        BSSystemUtility::QInstance().DisplayNoUserWarningDialog();
                        UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
                        queue->AddMessage(InterfaceStrings::QCreationClubMenu(), kHide);
                    }
                }
            } else if (data->fsData == MainMenu_ValidateUserFinishedFS) {
                if (!BSTSingletonSDMBase_pinstanceS_256->bInitialized)
                    BSTSingletonSDMBase_pinstanceS_256->Initialize(false, 0);
                BSTSingletonSDMBase_pinstanceS_256->GetBlacklistAsync(StartMenuBase::InitialGetBlacklistCallback);
                if (data->bData) {
                    BSTSingletonSDMBase_pinstanceS_256->HandleFirstPartyUserSignedIn();
                } else if (BSSystemUtility::QInstance().bUserSignedIn) {
                    nsMainMenu_MenuReadyForInput = true;
                    if (!bAutoSkipMainMenuLogin_uValue_str && !LoginFunctions_bHasOpenedLogin) {
                        LoginFunctions::BeginLogin();
                    } else {
                        BSSystemUtility::QInstance().pBasicAuthCallback = LoginFunctions::BasicAuthCallback;
                        BSSystemUtility::QInstance().AuthenticateUser();
                        LoginFunctions::OnLoginFinished();
                    }
                } else {
                    uiMovie.Invoke(string_707);
                    ShowEngagementPrompt();
                }
            } else if (data->fsData == MainMenu_LoadSaveListFinishedFS) {
                uiMovie.Invoke(string_721);
                OnMenuInit();
                nsMainMenu_MenuReadyForInput = true;
                if (!bAutoSkipMainMenuLogin_uValue_str && !LoginFunctions_bHasOpenedLogin) {
                    LoginFunctions::BeginLogin();
                } else {
                    BSSystemUtility::QInstance().pBasicAuthCallback = LoginFunctions::BasicAuthCallback;
                    BSSystemUtility::QInstance().AuthenticateUser();
                    LoginFunctions::OnLoginFinished();
                }
            } else if (data->fsData == MainMenu_RefreshUserNameAndIconFS) {
                ShowGamerTagAndIcon(BSSystemUtility::QInstance().GetUserSignedIn());
            }
        }
        break;
    case kResumeCaching:
        AppResourceCaching_Resume();
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_MainMenu_ProcessMessage

// @f4 0x1412a1020
namespace ns_MainMenu_Call {
struct MovieInterface { void* methods; void* movie; };
struct MovieValue;
void Scaleform_GFx_Value_ObjectInterface_SetMember(MovieInterface*, void*, const char*, const MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(MovieInterface*, MovieValue*, void*);
void Scaleform_GFx_Value_ObjectInterface_Invoke(MovieInterface*, void*, MovieValue*, const char*, const MovieValue*, size_t, bool);
void Scaleform_GFx_Value_ObjectInterface_RemoveElements(MovieInterface*, void*, uint32_t, int32_t);
void Scaleform_GFx_Value_ObjectInterface_PushBack(MovieInterface*, void*, const MovieValue*);
void Scaleform_GFx_Value_ObjectInterface_GetElement(MovieInterface*, void*, uint32_t, MovieValue*);
void Scaleform_GFx_Value_ObjectInterface_SetElement(MovieInterface*, void*, uint32_t, const MovieValue*);
struct MovieValue {
    MovieInterface* objectInterface;
    enum Type { Undefined, Boolean = 2, Int = 3, UInt = 4, Number = 5, String = 6, Array = 9, Display = 10, Mask = 0x8f } type;
    union { uint32_t integer; double floating; void* object; bool boolean; const char* text; const char** managedText; } data;
    void* movieState;
    MovieValue() : objectInterface(0), type(Undefined) {}
    explicit MovieValue(bool v) : objectInterface(0), type(Boolean) { data.boolean = v; }
    explicit MovieValue(const char* v) : objectInterface(0), type(String) { data.text = v; }
    ~MovieValue() { Clear(); }
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
    Type GetType() const { return static_cast<Type>(type & Mask); }
    const char* GetString() const { return IsManaged() ? *data.managedText : data.text; }
    void Set(const char* name, const MovieValue& value) {
        Scaleform_GFx_Value_ObjectInterface_SetMember(objectInterface, data.object, name, &value, (type & Mask) == Display);
    }
    void Invoke(const char* name, MovieValue* result, const MovieValue* args, size_t count) {
        Scaleform_GFx_Value_ObjectInterface_Invoke(objectInterface, data.object, result, name, args, count, (type & Mask) == Display);
    }
    void RemoveElements(uint32_t index, int32_t count) { Scaleform_GFx_Value_ObjectInterface_RemoveElements(objectInterface, data.object, index, count); }
    void PushBack(const MovieValue& value) { Scaleform_GFx_Value_ObjectInterface_PushBack(objectInterface, data.object, &value); }
    void GetElement(uint32_t index, MovieValue* value) { Scaleform_GFx_Value_ObjectInterface_GetElement(objectInterface, data.object, index, value); }
    void SetElement(uint32_t index, const MovieValue& value) { Scaleform_GFx_Value_ObjectInterface_SetElement(objectInterface, data.object, index, &value); }
};

struct CallParams {
    MovieValue* result;
    void* movie;
    MovieValue* self;
    MovieValue* argsWithSelf;
    MovieValue* args;
    uint32_t argCount;
    void* userData;
};

struct MainMenu {
    void* methods;
    uint8_t pad08[0x18];
    MovieValue menuObject;
    void* movie;
    uint8_t pad48[0x10];
    uint32_t flags;
    uint8_t pad5c[0x214];
    uint32_t selectedIndex;
    uint8_t pad274;
    bool b275;
    bool b276;
    bool b277;
    uint8_t pad278;
    bool b279;
    uint8_t pad27a;
    bool b27b;
};

void* AllocateDefaultAlignedBytes(size_t size);

struct RefCounted {
    uint32_t refCount;
    RefCounted() : refCount(0) {}
};
struct MessageCallback : RefCounted {
    virtual void Run(uint32_t button) = 0;
    static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
};
namespace nsMainMenu {
struct DLCChanged_ConfirmResetCallback : MessageCallback {
    MainMenu* menu;
    DLCChanged_ConfirmResetCallback(MainMenu* m) : menu(m) {}
    virtual void Run(uint32_t button);
};
}

struct LoginRequest {
    const char* text;
    void (*callback)();
    void* unk10;
    void* unk18;
    uint32_t size;
    uint32_t id;
    bool unk28;
    bool flag;
    LoginRequest() : text(0), callback(0), unk10(0), unk18(0), size(0x40), id(0), unk28(false), flag(false) {}
};
struct RequestSink {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void Send(LoginRequest* request);
};

extern __declspec(thread) uint32_t etMemContextS_2;
struct ContextScope {
    explicit ContextScope(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    ~ContextScope() { etMemContextS_2 = old; }
    uint32_t old;
};
extern void* BSTSingletonSDMBase_pinstanceS_83;
extern void* sMenuNewGameSoundFile_uValue_str;
extern uint32_t uMenuPreESMAttenmB_uValue_str;
extern bool LoadingMenu_bLoadingToNewGame_S;
extern void* pMoviePlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_35;
extern bool MainMenu_AddonsMenuOpen;
extern void* BSTSingletonSDMBase_pinstanceS_17;
extern void* BSTSingletonSDMBase_pinstanceS_39;
extern "C" const char string_2[];
extern uint16_t uMainMenuMusicFadeTimeMS_uValue_str;
extern void* nsMainMenu_hMainMenuMusicHandle;
extern void* sMainMenuMusic_uValue_str;
extern void* nsMainMenu_strMainMenuMusicFilename;
extern bool nsMainMenu_MusicCategoryApplied;
extern uint16_t uMainMenuMusicAttnmB_uValue_str;
extern uint16_t nsMainMenu_MainMusicAttenuation;
extern void* BSTSingletonSDMBase_pinstanceS_256;
extern void* LoginFunctions_LoginObj;
extern void* BSTSingletonSDMBase_pinstanceS_84;
extern void* BSTSingletonSDMBase_pinstanceS_116;

void StartMenuBase_Call(MainMenu*, CallParams*);
void MainMenu_CreateContinueConfirmation();
void UISaveLoadManager_PerformSaveValidityChecks(void*, void (*)(), int);
void MainMenu_NotifyMenuOfNewGame(MainMenu*);
void MainMenu_ShowLoading(MainMenu*, bool);
void UIUtils_PlayMenuSound_PreESM(void*, uint32_t);
void AppResourceCaching_Pause();
void StartMenuBase_OnSaveLoadPress(MainMenu*, MovieValue*, uint8_t, bool);
void StartMenuBase_QuitToDesktop(MainMenu*);
void IMenu_RefreshPlatform(MainMenu*);
void MoviePlayer_StopCurrentMovie(void*);
void* InterfaceStrings_QCreditsMenu();
void UIMessageQueue_AddMessage(void*, void*, int);
const char* BSGameDataSystemUtility_GetDLCMasterFile(uint32_t);
void Scaleform_GFx_Movie_CreateObject(void*, MovieValue*, void*, void*, int);
void* BSSystemUtility_QInstance();
bool BSSystemUtility_GetAdditionalContentIsInstalled(void*, uint32_t);
bool BSSystemUtility_GetAdditionalContentIsDownloaded(void*, uint32_t);
bool BSSystemUtility_GetAdditionalContentIsAvailable(void*, uint32_t);
void BSSystemUtility_DisplayMarketplaceDialog(void*, uint32_t);
void* TESDataHandler_GetListFile(void*, const char*);
void MessageMenuManager_CreateYesNoMessage(void*, const char*, const char*, MessageCallback*, int, bool, bool);
void MainMenu_EnableModManagerMusic(MainMenu*, bool);
void BSSoundHandle_FadeOutAndRelease(void*, uint16_t);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void*, void*, int);
void BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(void*, int);
void LoginFunctions_InitLoginObject(MovieValue*, MovieValue*);
bool Scaleform_GFx_Value_operator_eq(MovieValue*, void*);
void LoginFunctions_AttemptLogin(const char*, const char*);
void LoginFunctions_EnterEulaScreen();
void ControlMap_SetTextEntryMode(void*, bool);
void LoginFunctions_VirtualKeyboardDone();
RequestSink* BSInputDeviceManager_QVkeyboard(void*);
void LoginFunctions_CreateQuickAccount(MovieValue*, bool, bool);
void LoginFunctions_AcceptLegalDocument(uint32_t);

void MainMenu_Call(MainMenu* menu, CallParams* params) {
    ContextScope scope(0x44);
    StartMenuBase_Call(menu, params);
    switch (static_cast<int32_t>(reinterpret_cast<intptr_t>(params->userData))) {
    case 0:
        if (menu->b27b)
            menu->b27b = false;
        else
            UISaveLoadManager_PerformSaveValidityChecks(BSTSingletonSDMBase_pinstanceS_83, MainMenu_CreateContinueConfirmation, 0);
        break;
    case 1:
        MainMenu_NotifyMenuOfNewGame(menu);
        break;
    case 2:
        menu->b276 = true;
        MainMenu_ShowLoading(menu, true);
        break;
    case 3:
        UIUtils_PlayMenuSound_PreESM(sMenuNewGameSoundFile_uValue_str, uMenuPreESMAttenmB_uValue_str);
        LoadingMenu_bLoadingToNewGame_S = true;
        MainMenu_ShowLoading(menu, true);
        AppResourceCaching_Pause();
        menu->b275 = true;
        break;
    case 5:
        if (params->argCount == 2 && params->args[0].GetType() == MovieValue::Array && params->args[1].GetType() == MovieValue::UInt)
            StartMenuBase_OnSaveLoadPress(menu, &params->args[0], static_cast<uint8_t>(params->args[1].data.integer), true);
        break;
    case 8:
        if (params->argCount == 2 && params->args[0].GetType() == MovieValue::Array && params->args[1].GetType() == MovieValue::UInt)
            StartMenuBase_OnSaveLoadPress(menu, &params->args[0], static_cast<uint8_t>(params->args[1].data.integer), false);
        break;
    case 11:
        if (params->argCount == 1 && params->args[0].GetType() == MovieValue::Int) {
            MainMenu_ShowLoading(menu, true);
            menu->selectedIndex = params->args[0].data.integer;
        }
        break;
    case 15:
        StartMenuBase_QuitToDesktop(menu);
        break;
    case 33:
        menu->flags |= 0x400;
        IMenu_RefreshPlatform(menu);
        if (!menu->b279)
            MoviePlayer_StopCurrentMovie(pMoviePlayer_2);
        break;
    case 53: {
        menu->b277 = true;
        menu->menuObject.Invoke("SetToCredits", 0, 0, 0);
        void* queue = BSTSingletonSDMBase_pinstanceS_35;
        UIMessageQueue_AddMessage(queue, InterfaceStrings_QCreditsMenu(), 1);
        break;
    }
    case 10:
    case 57:
    {
        MovieValue* result = params->result;
        if (result->IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(result->objectInterface, result, result->data.object);
            result->objectInterface = 0;
        }
        result->type = MovieValue::Boolean;
        result->data.boolean = true;
        break;
    }
    case 58:
        if (params->argCount == 2 && params->args[0].GetType() == MovieValue::Array) {
            MainMenu_AddonsMenuOpen = true;
            int32_t index = params->args[1].data.integer;
            if (index == -1) {
                params->args[0].RemoveElements(0, -1);
                MovieValue entry;
                for (uint32_t i = 0; i < 7; ++i) {
                    const char* name = BSGameDataSystemUtility_GetDLCMasterFile(i);
                    Scaleform_GFx_Movie_CreateObject(menu->movie, &entry, 0, 0, 0);
                    entry.Set("text", MovieValue(name));
                    bool installed = BSSystemUtility_GetAdditionalContentIsInstalled(BSSystemUtility_QInstance(), i + 1) || BSSystemUtility_GetAdditionalContentIsDownloaded(BSSystemUtility_QInstance(), i + 1);
                    entry.Set("installed", MovieValue(installed));
                    entry.Set("available", MovieValue(BSSystemUtility_GetAdditionalContentIsAvailable(BSSystemUtility_QInstance(), i + 1)));
                    entry.Set("disabled", MovieValue(!installed));
                    params->args[0].PushBack(entry);
                }
            } else {
                MovieValue entry;
                params->args[0].GetElement(index, &entry);
                bool installed = BSSystemUtility_GetAdditionalContentIsInstalled(BSSystemUtility_QInstance(), index + 1) || BSSystemUtility_GetAdditionalContentIsDownloaded(BSSystemUtility_QInstance(), index + 1);
                entry.Set("installed", MovieValue(installed));
                entry.Set("available", MovieValue(BSSystemUtility_GetAdditionalContentIsAvailable(BSSystemUtility_QInstance(), index + 1)));
                entry.Set("disabled", MovieValue(!installed));
                params->args[0].SetElement(index, entry);
            }
        }
        break;
    case 61: {
        MainMenu_AddonsMenuOpen = false;
        bool changed = false;
        uint32_t i = 0;
        while (!changed) {
            if (i >= 7)
                break;
            bool known = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_17, BSGameDataSystemUtility_GetDLCMasterFile(i)) != 0;
            ++i;
            if (BSSystemUtility_GetAdditionalContentIsInstalled(BSSystemUtility_QInstance(), i))
                changed = !known ? true : changed;
        }        if (changed) {
            MessageMenuManager_CreateYesNoMessage(BSTSingletonSDMBase_pinstanceS_39, string_2, "$ChangedDLC_ConfirmReset",
                          new nsMainMenu::DLCChanged_ConfirmResetCallback(menu), 0x14, false, false);
        }
        break;
    }    case 59:
        if (params->argCount == 1) {
            uint32_t index = params->args[0].data.integer;
            BSSystemUtility_DisplayMarketplaceDialog(BSSystemUtility_QInstance(), index + 1);
        }
        break;
    case 39:
        MainMenu_EnableModManagerMusic(menu, true);
        break;
    case 40:
        BSSoundHandle_FadeOutAndRelease(&nsMainMenu_hMainMenuMusicHandle, uMainMenuMusicFadeTimeMS_uValue_str);
        nsMainMenu_MusicCategoryApplied = false;
        BSStringT_char_260_FixedLengthMemoryManagementPol_Set(&nsMainMenu_strMainMenuMusicFilename, sMainMenuMusic_uValue_str, 0);
        nsMainMenu_MainMusicAttenuation = uMainMenuMusicAttnmB_uValue_str;
        BSPlatform_BSBethesdaPlatform_SubmitBizIntClientTrackingEvent(BSTSingletonSDMBase_pinstanceS_256, 0);
        break;
    case 62:
        LoginFunctions_InitLoginObject(&params->args[0], &params->args[1]);
        break;
    case 46:
        if (Scaleform_GFx_Value_operator_eq(&params->args[2], &LoginFunctions_LoginObj))
            LoginFunctions_AttemptLogin(params->args[0].GetString(), params->args[1].GetString());
        break;
    case 47:
        if (Scaleform_GFx_Value_operator_eq(&params->args[0], &LoginFunctions_LoginObj))
            LoginFunctions_EnterEulaScreen();
        break;
    case 48:
        if (Scaleform_GFx_Value_operator_eq(&params->args[params->argCount - 1], &LoginFunctions_LoginObj)) {
            ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_84, true);
            uint32_t count = params->argCount;
            LoginRequest request;
            if (count >= 1 && params->args[0].GetType() == MovieValue::String)
                request.text = params->args[0].GetString();
            if (count >= 2 && params->args[1].GetType() == MovieValue::Boolean)
                request.flag = params->args[1].data.boolean;
            request.size = 0x40;
            request.callback = LoginFunctions_VirtualKeyboardDone;
            request.id = 0x15e;
            BSInputDeviceManager_QVkeyboard(BSTSingletonSDMBase_pinstanceS_116)->Send(&request);
        }
        break;
    case 49:
        if (Scaleform_GFx_Value_operator_eq(&params->args[0], &LoginFunctions_LoginObj))
            ControlMap_SetTextEntryMode(BSTSingletonSDMBase_pinstanceS_84, false);
        break;
    case 50:
        if (Scaleform_GFx_Value_operator_eq(&params->args[3], &LoginFunctions_LoginObj))
            LoginFunctions_CreateQuickAccount(&params->args[0], params->args[1].data.boolean, params->args[2].data.boolean);
        break;
    case 51:
        if (Scaleform_GFx_Value_operator_eq(&params->args[1], &LoginFunctions_LoginObj))
            LoginFunctions_AcceptLegalDocument(params->args[0].data.integer);
        break;
    }
}
}   // namespace ns_MainMenu_Call

// @f4 0x1412a1f20
namespace ns_MainMenu_ShowLoading {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The thread's memory context.  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;
// Files the thread's allocations under one memory context while it exists.  src: reasoned
struct ScopedMemoryContext {
    explicit ScopedMemoryContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

// Set while the main menu waits for something.  src: reasoned
extern bool nsMainMenu_MenuReadyForInput;

// The name of the movie function ("SetToLoading").  src: reasoned
extern const char string_1042[];

// The main menu.  src: RTTI
class MainMenu {
public:
    // MainMenu::ShowLoading  // src: modding community (Buffout 4 PDB)
    void ShowLoading(bool loading);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Shows or hides the loading state of the menu movie.
void MainMenu::ShowLoading(bool loading)
{
    nsMainMenu_MenuReadyForInput = false;
    ScopedMemoryContext context(0x44);
    Scaleform::GFx::Value arg(loading);
    menuObj.Invoke(string_1042, 0, &arg, 1);
}
}   // namespace ns_MainMenu_ShowLoading

// @f4 0x1412a1fe0
namespace ns_MainMenu_NotifyMenuOfNewGame {
namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
                // src: PC_PDB_2019
                bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t numArgs,
                            bool isDisplayObject);
            };

            enum {
                kString = 6,
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value(const char* text) : objectInterface(0), type(kString) { value.string = text; }
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            Value& operator=(const char* text)
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                value.string = text;
                type = kString;
                return *this;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool Invoke(const char* name, Value* result, const Value* args, uint64_t numArgs)
            {
                return objectInterface->Invoke(value.data, result, name, args, numArgs, IsDisplayObject());
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                const char* string;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// src: PC_PDB_2019
enum DifficultyLevel {
    kDifficulty_VeryEasy,
    kDifficulty_Easy,
    kDifficulty_Normal,
    kDifficulty_Hard,
    kDifficulty_VeryHard,
    kDifficulty_Survival,
    kDifficulty_TrueSurvival  // src: modding community
};

// src: PC_PDB_2019
class TESDataHandler {
public:
    // src: PC_PDB_2019 0x140117d00
    bool CheckModsLoaded(bool everModded);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern uint32_t StartMenuBase_DLC_DataVersion;

// src: PC_PDB_2019
class StartMenuBase {
public:
    virtual ~StartMenuBase();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Scaleform::GFx::Value menuObj;

protected:
    // src: PC_PDB_2019 0x140bbd1e0
    DifficultyLevel GetMenuDifficultyLevel();
};

// src: PC_PDB_2019
class MainMenu : public StartMenuBase {
protected:
    void NotifyMenuOfNewGame();
};

// Asks the menu to confirm starting a new game, warning about survival difficulty and loaded mods.
// src: PC_PDB_2019 0x1412a1fe0
void MainMenu::NotifyMenuOfNewGame()
{
    if (StartMenuBase_DLC_DataVersion >= 1) {
        Scaleform::GFx::Value message(GetMenuDifficultyLevel() == kDifficulty_TrueSurvival ? "$ConfirmNew_HC"
                                                                                           : "$ConfirmNew");
        if (BSTSingletonSDMBase_pinstanceS_17 && BSTSingletonSDMBase_pinstanceS_17->CheckModsLoaded(false)) {
            message = GetMenuDifficultyLevel() == kDifficulty_TrueSurvival ? "$ConfirmNew_HC_Mods" : "$ConfirmNew_Mods";
        }
        menuObj.Invoke("ConfirmNewGame", 0, &message, 1);
    } else {
        menuObj.Invoke("ConfirmNewGame", 0, 0, 0);
    }
}
}   // namespace ns_MainMenu_NotifyMenuOfNewGame

// @f4 0x1412a2150
namespace ns_MainMenu_InitMainList {
namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* object, Value* result, const char* method, const Value* args,
                    size_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* object);
    };

    Value() : objectInterface(nullptr), type(VT_Undefined) {}

    void SetBoolean(bool boolean)
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Boolean;
        data.boolean = boolean;
    }

    ~Value()
    {
        if (IsManagedValue()) {
            objectInterface->ObjectRelease(this, data.object);
            objectInterface = nullptr;
        }
        type = VT_Undefined;
    }

    bool Invoke(const char* method, Value* result, const Value* args, size_t argCount) const
    {
        return objectInterface->Invoke(data.object, result, method, args, argCount, IsDisplayObject());
    }

    bool IsUndefined() const { return GetType() == VT_Undefined; }

private:
    enum ValueType : unsigned int {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_DisplayObject = 10,
        VTF_TypeMask = 0x8f
    };

    ValueType GetType() const { return static_cast<ValueType>(type & VTF_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (static_cast<unsigned char>(type >> 6) & 1) != 0; }

    ObjectInterface* objectInterface;
    ValueType type;
    union {
        bool boolean;
        void* object;
    } data;
    size_t dataAux;
};
}
}

enum MEM_CONTEXT { kMenuMemory = 0x42 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();

private:
    unsigned int refCount;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

private:
    bool inputEnabled;
};

class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    Scaleform::GFx::Value menuObj;
};

extern unsigned int StartMenuBase_DLC_DataVersion;

class MainMenu : public IMenu {
protected:
    virtual void InitMainList();
};

// src: PC_PDB_2019 0x1412a2150
void MainMenu::InitMainList()
{
    AutoMemContext context(kMenuMemory);
    typedef Scaleform::GFx::Value Value;
    Value args[4];
    args[0].SetBoolean(true);
    args[1].SetBoolean(StartMenuBase_DLC_DataVersion >= 2);
    args[2].SetBoolean(true);
    args[3].SetBoolean(false);
    if (!menuObj.IsUndefined())
        menuObj.Invoke("InitList", nullptr, args, sizeof(args) / sizeof(args[0]));
}
}   // namespace ns_MainMenu_InitMainList

// @f4 0x1412a2b20
namespace ns_MainMenu_ShowMenu {
namespace BSPlatform
{
    enum BNetResult
    {
    };

    struct BSExternalServerStatusInfo;
}

typedef std::function<void (BSPlatform::BNetResult, uint64_t, const char*)> BNetMessageCallback;
typedef std::function<void (BSPlatform::BNetResult, uint64_t, const BSPlatform::BSExternalServerStatusInfo&)> BNetServerStatusCallback;

extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern void* BSTSingletonSDMBase_pinstanceS_256;
extern bool nsMainMenu_MenuReadyForInput;

void LoginFunctions_MessageOfTheDayCallback(BSPlatform::BNetResult result, uint64_t id, const char* message);
void LoginFunctions_BnetServerStatusCallback(BSPlatform::BNetResult result, uint64_t id, const BSPlatform::BSExternalServerStatusInfo& info);
void BSPlatform_BSBethesdaPlatform_GetMOTDAsync(void* manager, BNetMessageCallback callback);
void BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(void* manager, BNetServerStatusCallback callback);
void Scaleform_GFx_Value_ObjectInterface_Invoke(void* a, void* b, void* c, const char* name, void* d, void* e, bool flag);

class State
{
public:
    void MainMenu_ShowMenu();

    char pad00[0x20];
    void* owner;        // 0x20
    uint32_t flags;     // 0x28
    void* data;         // 0x30
};

void State::MainMenu_ShowMenu()
{
    uint32_t savedContext = etMemContextS_2;
    etMemContextS_2 = 0x44;
    nsMainMenu_MenuReadyForInput = true;
    BSPlatform_BSBethesdaPlatform_GetMOTDAsync(BSTSingletonSDMBase_pinstanceS_256, BNetMessageCallback(LoginFunctions_MessageOfTheDayCallback));
    BSPlatform_BSBethesdaPlatform_GetExternalServerStatusAsync(BSTSingletonSDMBase_pinstanceS_256, BNetServerStatusCallback(LoginFunctions_BnetServerStatusCallback));
    Scaleform_GFx_Value_ObjectInterface_Invoke(owner, data, 0, "ReturnToMainState", 0, 0, (flags & 0x8f) == 0xa);
    etMemContextS_2 = savedContext;
}
}   // namespace ns_MainMenu_ShowMenu

// @f4 0x1412a2c10
namespace ns_MainMenu_InvokeSetAllowSkip {
extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory context

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    enum ValueTypeControl
    {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface
    {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectAddRef(Value* val, void* pobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    union ValueUnion
    {
        int IValue;
        unsigned UValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }

    bool Invoke(const char* pmethodName, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, pmethodName, pargs, nargs, IsDisplayObject());
    }

    const Value& operator=(const Value& src)
    {
        if (this != &src)
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue())
                AcquireManagedValue(src);
        }
        return *this;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

// src: PC_PDB_2019 (class MainMenu, 1000 bytes); only what is used here is declared
class MainMenu
{
public:
    char cPad00[0x20];
    Scaleform::GFx::Value menuObj;   // 0x20 (IMenu::menuObj)

private:
    void InvokeSetAllowSkip(bool aSkip, bool aSplash);
};

// src: PC_PDB_2019 0x1412a2c10
void MainMenu::InvokeSetAllowSkip(bool aSkip, bool aSplash)
{
    MemoryContextScope kContext(0x44);
    Scaleform::GFx::Value args[2];
    args[0] = aSkip;
    args[1] = aSplash;
    menuObj.Invoke("SetAllowSkip", 0, args, 2);
}
}   // namespace ns_MainMenu_InvokeSetAllowSkip

// @f4 0x1412a3140
#pragma push_macro("SF_INLINE")
namespace ns_LoginFunctions_SteamAuthLoginCallback {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};
    // What the Bethesda.net servers say about themselves.  src: PC_PDB_2019 (struct name)
    struct BSExternalServerStatusInfo;

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        uint64_t LoginSteamAsync(unsigned char* ticket, uint64_t size, std::function<void (BNetResult, uint64_t)> callback);
        uint64_t GetMOTDAsync(std::function<void (BNetResult, uint64_t, const char*)> callback);
        uint64_t GetExternalServerStatusAsync(
            std::function<void (BNetResult, uint64_t, const BSExternalServerStatusInfo&)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;
// An empty message.  src: reasoned (points at an empty string)
extern const char* sBNetDeveloperUsername_uValue_str;

// The main menu's login functions.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // The movie objects that get the login answers, and whether a login is waiting.  src: reasoned
    extern Scaleform::GFx::Value LoginFunctions_ManagerObj;
    extern Scaleform::GFx::Value LoginFunctions_LoginObj;
    extern bool LoginFunctions_bLoginNeedsLink;

    // src: PC_PDB_2019 (bound names)
    void LinkedLoginCallback(BSPlatform::BNetResult result, uint64_t handle);
    void MessageOfTheDayCallback(BSPlatform::BNetResult result, uint64_t handle, const char* message);
    void BnetServerStatusCallback(BSPlatform::BNetResult result, uint64_t handle,
                                  const BSPlatform::BSExternalServerStatusInfo& info);
    void SteamAuthLoginCallback(int result);
}

// Logs in to Bethesda.net with the user's Steam ticket, or shows the login screen when there is no ticket; then asks
// for the message of the day and the server status.  src: PC_PDB_2019 0x1412a3140
void LoginFunctions::SteamAuthLoginCallback(int result)
{
    unsigned char* ticket;
    uint64_t ticketSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(ticket, ticketSize);
    if (ticket && *ticket) {
        if (BSTSingletonSDMBase_pinstanceS_256->LoginSteamAsync(ticket, ticketSize, LinkedLoginCallback) == (uint64_t)-1) {
            LoginFunctions_ManagerObj.Invoke("OnLoginSuccess", 0, 0, 0);
        }
    } else {
        LoginFunctions_bLoginNeedsLink = false;
        Scaleform::GFx::Value message(sBNetDeveloperUsername_uValue_str);
        LoginFunctions_LoginObj.Invoke("ShowLoginScreen", 0, &message, 1);
    }
    BSTSingletonSDMBase_pinstanceS_256->GetMOTDAsync(MessageOfTheDayCallback);
    BSTSingletonSDMBase_pinstanceS_256->GetExternalServerStatusAsync(BnetServerStatusCallback);
}
}   // namespace ns_LoginFunctions_SteamAuthLoginCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x1412a3700
#pragma push_macro("SF_INLINE")
namespace ns_LoginFunctions_PopulateEULA {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform

// The game's helpers for Scaleform values.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* GetString() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes; the id,
    // title and text the menu reads)
    class BSLegalDocument {
    public:
        int id;               // +00
        BSString title;       // +08
        uint64_t pad18[4];
        const char* text;     // +38
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
    };
}
// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The login screens' functions.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // The login movie, the legal documents and the EULA state.  src: reasoned
    extern Scaleform::GFx::Value LoginFunctions_LoginObj;
    extern BSTArray<BSPlatform::BSLegalDocument> LoginFunctions_LegalDocsA;
    extern float LoginFunctions_fEULATimeStamp;
    extern bool LoginFunctions_bAutoAcceptEula;
    extern bool LoginFunctions_bIsDownloadingEULA;

    // src: PC_PDB_2019 (bound names)
    void EnterEulaScreen();
    void PopulateEULA();
}

// Fills the EULA pages with the legal documents, then shows the new-account page (when the user came from it) or
// the EULA screen.  src: PC_PDB_2019 0x1412a3700
void LoginFunctions::PopulateEULA()
{
    LoginFunctions_fEULATimeStamp = 0.0f;
    LoginFunctions_bIsDownloadingEULA = false;
    Scaleform::GFx::Value pages;
    LoginFunctions_LoginObj.GetMember("EULAPagesA", &pages);
    pages.RemoveElements(0);
    for (BSTArray<BSPlatform::BSLegalDocument>::iterator it = LoginFunctions_LegalDocsA.begin(), end = LoginFunctions_LegalDocsA.end();
         it != end; ++it) {
        Scaleform::GFx::Value page;
        Scaleform::GFx::Value text;
        LoginFunctions_LoginObj.pObjectInterface->pMovieRoot->CreateObject(&page, 0, 0, 0);
        UIUtils::CreateManagedString(*LoginFunctions_LoginObj.pObjectInterface->pMovieRoot, &text, it->text ? it->text : "");
        page.SetMember("text", text);
        UIUtils::CreateManagedString(*LoginFunctions_LoginObj.pObjectInterface->pMovieRoot, &text, it->title.GetString());
        page.SetMember("title", text);
        page.SetMember("id", Scaleform::GFx::Value(it->id));
        pages.PushBack(page);
    }
    if (LoginFunctions_bAutoAcceptEula) {
        LoginFunctions_LoginObj.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        EnterEulaScreen();
    }
}
}   // namespace ns_LoginFunctions_PopulateEULA
#pragma pop_macro("SF_INLINE")

// @f4 0x1412a4190
#pragma push_macro("SF_INLINE")
namespace ns_LoginFunctions_InitLoginObject {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The main menu's login functions.  src: PC_PDB_2019 (namespace name)
namespace LoginFunctions {
    // The movie object of the login screen.  src: reasoned
    extern Scaleform::GFx::Value LoginFunctions_LoginObj;

    // src: PC_PDB_2019 (bound name)
    void InitLoginObject(Scaleform::GFx::Value& armanagerObj, Scaleform::GFx::Value& arloginObj);
}

// Keeps the login screen's movie object and tells it to show Skip instead of Cancel.  src: PC_PDB_2019 0x1412a4190
void LoginFunctions::InitLoginObject(Scaleform::GFx::Value& armanagerObj, Scaleform::GFx::Value& arloginObj)
{
    LoginFunctions_LoginObj = arloginObj;
    LoginFunctions_LoginObj.SetMember("UseSkipInsteadOfCancel", Scaleform::GFx::Value(true));
}
}   // namespace ns_LoginFunctions_InitLoginObject
#pragma pop_macro("SF_INLINE")

// @f4 0x1412a4290
namespace ns_LoginFunctions_ShowSpinnerText {
// LoginFunctions_ShowSpinnerText: calls ShowSpinner on the interface object held in LoginFunctions_LoginObj with the given text, when that value
// is neither undefined nor null. Scaleform::GFx::Value after CommonLibF4 (GFx_Player.h: layout, types, the inline
// constructor, destructor and Invoke); the object interface's out-of-line Invoke and ObjectRelease are placeholders;
// private stand-ins until include/ has them.

namespace Scaleform
{
    namespace GFx
    {
        // src: CommonLibF4 GFx_Player.h
        class Value
        {
        public:
            enum ValueType
            {
                kUndefined,
                kNull,
                kBoolean,
                kInt,
                kUInt,
                kNumber,
                kString,
                kStringW,
                kObject,
                kArray,
                kDisplayObject,
                kClosure,

                kManagedBit = 1 << 6,
                kConvertBit = 1 << 7,
                kTypeMask = kConvertBit | 0x0F
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);   // Invoke
                void ObjectRelease(Value* value, void* object);   // ObjectRelease
            };

            Value(const char* text) : _objectInterface(0), _type(kString) { _value.string = text; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                _type = kUndefined;
            }

            int GetType() const { return _type & kTypeMask; }
            bool IsUndefined() const { return GetType() == kUndefined; }
            bool IsNull() const { return GetType() == kNull; }
            bool IsDisplayObject() const { return GetType() == kDisplayObject; }
            bool IsManagedValue() const { return (_type & kManagedBit) != 0; }
            void ReleaseManagedValue() { _objectInterface->ObjectRelease(this, _value.data); }

            bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs)
            {
                return _objectInterface->Invoke(_value.data, result, name, args, numArgs, IsDisplayObject());
            }

            union ValueUnion
            {
                const char* string;
                void* data;
            };

            ObjectInterface* _objectInterface;
            int _type;
            ValueUnion _value;
        };
    }
}

extern Scaleform::GFx::Value LoginFunctions_LoginObj;   // the interface object

void LoginFunctions_ShowSpinnerText(const char* text)
{
    if (!LoginFunctions_LoginObj.IsUndefined() && !LoginFunctions_LoginObj.IsNull())
    {
        Scaleform::GFx::Value argument(text);
        LoginFunctions_LoginObj.Invoke("ShowSpinner", 0, &argument, 1);
    }
}
}   // namespace ns_LoginFunctions_ShowSpinnerText

// @f4 0x1412a45e0
namespace ns_LoginFunctions_BnetServerStatusCallback {
// src: PC_PDB_2019 0x1412a45e0

namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueType {
        VT_Undefined = 0x00,
        VT_Boolean = 0x02,
        VT_Object = 0x08,
        VT_DisplayObject = 0x0a,
        VT_Closure = 0x0b,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    union ValueUnion {
        bool BValue;
        double NValue;
        void* pData;
    };

    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs,
                    bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type)
    {
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const { return GetType() >= VT_Object && GetType() <= VT_Closure; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool Invoke(const char* name, Value* presult, const Value* pargs, unsigned __int64 nargs)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

private:
    void AcquireManagedValue(const Value& src);
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

public:
    ObjectInterface* pObjectInterface;   // +0x00
    ValueType Type;                      // +0x08
    ValueUnion mValue;                   // +0x10
    unsigned __int64 DataAux;            // +0x18
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {

enum BNetResult {
    BNET_OK = 0
};

struct BSExternalServerStatusInfo {
    enum Status {
        STATUS_UP = 0
    };

    Status eCreationClubStatus;   // +0x00
    Status eModsStatus;           // +0x04
};

}  // namespace BSPlatform

extern Scaleform::GFx::Value LoginFunctions_ManagerObj;

namespace LoginFunctions {

void BnetServerStatusCallback(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestId,
                              const BSPlatform::BSExternalServerStatusInfo& arStatusInfo)
{
    if (aeResult == BSPlatform::BNET_OK && LoginFunctions_ManagerObj.IsObject()) {
        Scaleform::GFx::Value args[2];
        args[0] = Scaleform::GFx::Value(arStatusInfo.eCreationClubStatus ==
                                        BSPlatform::BSExternalServerStatusInfo::STATUS_UP);
        args[1] = Scaleform::GFx::Value(arStatusInfo.eModsStatus == BSPlatform::BSExternalServerStatusInfo::STATUS_UP);
        LoginFunctions_ManagerObj.Invoke("UpdateBnetStatus", 0, args, 2);
    }
}

}  // namespace LoginFunctions
}   // namespace ns_LoginFunctions_BnetServerStatusCallback

// @f4 0x1412a47a0
namespace ns_lambda_a83b60c3_operator_call {
namespace BSPlatform {
    enum BNetResult {
        kBNetSuccess = 0
    };

    class BSBethesdaPlatform {
    public:
        BNetResult Logout();
    };
}

namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
        void ObjectRelease(Value* pval, void* pdata);
    };

    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_String = 6,
        VT_DisplayObject = 10,
        VT_TypeMask = 0x8F,
        VT_ManagedBit = 0x40
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        const char* pString;
        void* pData;
    } mValue;
    size_t DataAux;

    Value(const char* ps) : pObjectInterface(0), Type(VT_String) {
        mValue.pString = ps;
    }

    ~Value() {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
        }
    }

    bool IsManagedValue() const {
        return ((Type >> 6) & 1) != 0;
    }

    bool IsDefined() const {
        return (Type & VT_TypeMask) > VT_Null;
    }

    bool IsDisplayObject() const {
        return (Type & VT_TypeMask) == VT_DisplayObject;
    }

    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
};

}
}

class BSSystemUtility {
public:
    virtual ~BSSystemUtility();
    virtual void GetAuthID(const char** appAuthID, size_t* apSize) = 0;

    static BSSystemUtility& QInstance();
    void AuthenticateUser();

    uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20;
    uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60;
    uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80;
    uint64_t unk88; uint64_t unk90; uint64_t unk98; uint64_t unkA0;
    void (*pAuthCallback)(int);
};

namespace LoginFunctions {
    bool AttemptLogin(const char* apUser, const char* apPass);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aeResult);
    void SteamAuthLoginCallback(int aiCode);
}

struct AuthEntry {
    int32_t id;
    int32_t unk04;
    uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
};

template <class T>
struct SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

extern SimpleArray<AuthEntry> LoginFunctions_LegalDocsA;
extern SimpleArray<bool> LoginFunctions_DocsAcceptedA;
extern bool LoginFunctions_bDoUnamePassLoginAfterEula;
extern const char* LoginFunctions_strLastUsername;
extern const char* LoginFunctions_strLastPassword;
extern const char string_2[];
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;
extern Scaleform::GFx::Value LoginFunctions_LoginObj;
extern Scaleform::GFx::Value LoginFunctions_ManagerObj;

struct LoginCallbackLambda {
    int32_t authId;

    void operator()(BSPlatform::BNetResult aeResult, void* apFormal) const;
};

// src: PC_PDB_2019 0x1412a47a0
void LoginCallbackLambda::operator()(BSPlatform::BNetResult aeResult, void* apFormal) const {
    (void)apFormal;
    if (aeResult == BSPlatform::kBNetSuccess) {
        bool allMatched = true;
        for (uint32_t i = 0; i < LoginFunctions_LegalDocsA.size; ++i) {
            if (authId == LoginFunctions_LegalDocsA[i].id) {
                LoginFunctions_DocsAcceptedA[i] = true;
            }
        }

        for (uint32_t i = 0; i < LoginFunctions_DocsAcceptedA.size; ++i) {
            if (!allMatched) {
                return;
            }
            allMatched = LoginFunctions_DocsAcceptedA[i];
        }

        if (!allMatched) {
            return;
        }

        const char* strAuthID;
        size_t AuthIDSize;
        BSSystemUtility::QInstance().GetAuthID(&strAuthID, &AuthIDSize);
        if (!strAuthID || !*strAuthID) {
            LoginFunctions_ManagerObj.Invoke("OnLoginSuccess", 0, 0, 0);
            return;
        }

        if (LoginFunctions_bDoUnamePassLoginAfterEula) {
            const char* user = LoginFunctions_strLastUsername ? LoginFunctions_strLastUsername : string_2;
            const char* pass = LoginFunctions_strLastPassword ? LoginFunctions_strLastPassword : string_2;
            LoginFunctions::AttemptLogin(user, pass);
            return;
        }

        BSTSingletonSDMBase_pinstanceS_256->Logout();
        if (LoginFunctions_LoginObj.IsDefined()) {
            Scaleform::GFx::Value arg("$Logging you in...");
            LoginFunctions_LoginObj.Invoke("ShowSpinner", 0, &arg, 1);
        }

        BSSystemUtility::QInstance().pAuthCallback = &LoginFunctions::SteamAuthLoginCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    } else {
        LoginFunctions::ReturnToLoginAfterFailure(aeResult);
    }
}
}   // namespace ns_lambda_a83b60c3_operator_call

// @f4 0x1412a4a10
namespace ns_lambda_6d435926_operator_call {
// src: PDB 1.10.155 0x1412a4a10 (function name, parameters and locals; class, struct, enumeration, enumerator, member,
// method and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace LoginFunctions
{
    // src: PC_PDB_2019 0x1412a32e0
    void SteamAuthLinkCallback(int);
}

// src: PC_PDB_2019 0x1414813f0, 0x14292c700, 0x14292c470
class BSSystemUtility
{
public:
    virtual ~BSSystemUtility();
    static BSSystemUtility& QInstance();
    void AuthenticateUser();

    unsigned char unknown008[0xA0];
    void (*pUserAuthNotificationCallback)(int);
};

namespace BSPlatform
{
    // src: PDB 1.10.155 (enum BNetResult: the enumerators the code uses)
    enum BNetResult
    {
        BNET_SUCCESS = 0,
        BNET_UNACCEPTED_LEGAL_DOCUMENT = 0x6e,
        BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN = 0x78
    };

    // src: PDB 1.10.155 (class BSBethesdaPlatform)
    class BSBethesdaPlatform
    {
    public:
        // BSBethesdaPlatform::GetBNetResultString (src: PDB 1.10.155): the shared map has no name at this address.
        static const char* GetBNetResultString(BNetResult aeResult);
    };
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PC_PDB_2019 0x1420b1d20, 0x1420b9c80, 0x1420b9c30, 0x140a01aa0; src: PDB 1.10.155 (class Value)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_String = 0x06,
                VT_DisplayObject = 0x0a
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(const char* apString) : pObjectInterface(0), Type(VT_String) { mValue.pString = apString; }
            Value(const Value& arSource)
                : pObjectInterface(0), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
            {
                if (arSource.IsManagedValue())
                    AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            const Value& operator=(const Value& arSource)
            {
                if (this != &arSource)
                {
                    if (IsManagedValue())
                        ReleaseManagedValue();
                    Type = arSource.Type;
                    mValue = arSource.mValue;
                    DataAux = arSource.DataAux;
                    if (arSource.IsManagedValue())
                        AcquireManagedValue(arSource);
                }
                return *this;
            }

            ValueType GetType() const { return static_cast<ValueType>(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

            bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };
    }
}

extern Scaleform::GFx::Value LoginFunctions_LoginObj;
extern bool LoginFunctions_bAutoAcceptEula;
extern bool LoginFunctions_bNeedEula;
extern const char* sBNetDeveloperUsername_uValue_str;

// The lambda of this function, written out as the closure the compiler generates (its capture and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside LoginFunctions::CreateQuickAccount: its capture and its call operator)
class lambda_6d4359260f667c5c02878b9918893e31
{
public:
    void operator()(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) const;

    Scaleform::GFx::Value astrEmailAddress;
};

// src: PDB 1.10.155 0x1412a4a10 (the lambda's call operator)
void lambda_6d4359260f667c5c02878b9918893e31::operator()(BSPlatform::BNetResult aeResult, unsigned __int64 aRequestID) const
{
    if (aeResult == BSPlatform::BNET_SUCCESS)
    {
        BSSystemUtility::QInstance().pUserAuthNotificationCallback = &LoginFunctions::SteamAuthLinkCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    }
    else if (aeResult == BSPlatform::BNET_BEAM_EMAIL_ADDRESS_ALREADY_TAKEN)
    {
        LoginFunctions_bAutoAcceptEula = false;
        LoginFunctions_LoginObj.Invoke("HideSpinner", 0, 0, 0);
        Scaleform::GFx::Value arg;
        arg = sBNetDeveloperUsername_uValue_str;
        LoginFunctions_LoginObj.Invoke("ShowLoginScreen", 0, &arg, 1);
    }
    else if (aeResult == BSPlatform::BNET_UNACCEPTED_LEGAL_DOCUMENT)
    {
        LoginFunctions_bNeedEula = true;
        BSSystemUtility::QInstance().pUserAuthNotificationCallback = &LoginFunctions::SteamAuthLinkCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
    }
    else
    {
        LoginFunctions_LoginObj.Invoke("HideSpinner", 0, 0, 0);
        Scaleform::GFx::Value args[2];
        args[0] = astrEmailAddress;
        args[1] = Scaleform::GFx::Value(BSPlatform::BSBethesdaPlatform::GetBNetResultString(aeResult));
        LoginFunctions_LoginObj.Invoke("ShowNewAccountPage", 0, args, 2);
    }
}
}   // namespace ns_lambda_6d435926_operator_call

// @f4 0x1412a6680
namespace ns_std_Func_impl_dtor_MainMenu {
extern uint8_t std_Func_impl_vftable_57[];
extern uint8_t std_Func_base_vftable_15[];

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40
            };

            class ObjectInterface
            {
            public:
                void ObjectRelease(Value* apVal, void* apData);
            };

            ObjectInterface* pObjectInterface;
            uint32_t Type;
            uint32_t uiPad;
            void* mValue;

            bool IsManagedValue() const
            {
                return (Type & VTC_ManagedBit) != 0;
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue);
                pObjectInterface = 0;
            }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = 0;
            }
        };
    }
}

struct BNetCallbackFuncBase
{
    void* pVtable;

    ~BNetCallbackFuncBase()
    {
        pVtable = std_Func_base_vftable_15;
    }
};

// src: PC_PDB_2019 0x1412a6680
struct MainMenuBNetCallbackFuncImpl : public BNetCallbackFuncBase
{
    Scaleform::GFx::Value m_callbackValue;

    ~MainMenuBNetCallbackFuncImpl();
};

// src: PC_PDB_2019 0x1412a6680
MainMenuBNetCallbackFuncImpl::~MainMenuBNetCallbackFuncImpl()
{
    pVtable = std_Func_impl_vftable_57;
}
}   // namespace ns_std_Func_impl_dtor_MainMenu

// @f4 0x1412a6bc0
namespace ns_TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class MainMenu : public IMenu {
public:
    // MainMenu::MainMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    MainMenu* MainMenu_ctor(UIMessage& message);
};

// src: reasoned (the other menus' factories use g_p<Menu>Name)
extern char* g_pMainMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a MainMenu.  src: reasoned (the TMenuFactory shape; it constructs a MainMenu)
template <>
IMenu* TMenuFactory<MainMenu, &g_pMainMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x3E8);  // sizeof(MainMenu)
    if (memory) {
        return static_cast<MainMenu*>(memory)->MainMenu_ctor(message);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_MainMenu_g_pMainMenuNameA_CreateMenu

// @f4 0x142acdd60
namespace ns_init_bAutoSkipMainMenuLogin {
// src: PC_PDB_2019 0x142acdd60: bAutoSkipMainMenuLogin. One definition, two functions: its dynamic initializer 0x142acdd60 and its atexit
// destructor 0x142bf4a10.
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);
}   // namespace ns_init_bAutoSkipMainMenuLogin

// @f4 0x142acddc0
namespace ns_init_bPlayMainMenuMusic {
// src: PC_PDB_2019 0x142acddc0: bPlayMainMenuMusic. One definition, two functions: its dynamic initializer 0x142acddc0 and its atexit
// destructor 0x142bf4a50.
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);
}   // namespace ns_init_bPlayMainMenuMusic

// @f4 0x142acde20
namespace ns_init_bShowCrewOnMainMenu {
// src: PC_PDB_2019 0x142acde20: bShowCrewOnMainMenu. One definition, two functions: its dynamic initializer 0x142acde20 and its atexit
// destructor 0x142bf4a90.
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
}   // namespace ns_init_bShowCrewOnMainMenu

// @f4 0x142acde80
namespace ns_init_bTEMPEnableMainMenuBink {
// src: PC_PDB_2019 0x142acde80: bTEMPEnableMainMenuBink. One definition, two functions: its dynamic initializer 0x142acde80 and its atexit
// destructor 0x142bf4ad0.
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);
}   // namespace ns_init_bTEMPEnableMainMenuBink

// @f4 0x142acdfa0
namespace ns_init_sBNetDeveloperEmail {
// src: PC_PDB_2019 0x142acdfa0: sBNetDeveloperEmail. One definition, two functions: its dynamic initializer 0x142acdfa0 and its atexit
// destructor 0x142bf4b10.
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
}   // namespace ns_init_sBNetDeveloperEmail

// @f4 0x142ace000
namespace ns_init_sCharGenQuest_G {
// src: PC_PDB_2019 0x142ace000: sCharGenQuest_G. One definition, two functions: its dynamic initializer 0x142ace000 and its atexit
// destructor 0x142bf4b50.
SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");
}   // namespace ns_init_sCharGenQuest_G

// @f4 0x142ace060
namespace ns_init_sGamerIconTextureName {
// src: PC_PDB_2019 0x142ace060: sGamerIconTextureName. One definition, two functions: its dynamic initializer 0x142ace060 and its atexit
// destructor 0x142bf4b90.
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
}   // namespace ns_init_sGamerIconTextureName

// @f4 0x142ace0c0
namespace ns_init_sMainMenuMusic {
// src: PC_PDB_2019 0x142ace0c0: sMainMenuMusic. One definition, two functions: its dynamic initializer 0x142ace0c0 and its atexit
// destructor 0x142bf4bd0.
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");
}   // namespace ns_init_sMainMenuMusic

// @f4 0x142ace120
namespace ns_init_sMenuNewGameSoundFile {
// src: PC_PDB_2019 0x142ace120: sMenuNewGameSoundFile. One definition, two functions: its dynamic initializer 0x142ace120 and its atexit
// destructor 0x142bf4c10.
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
}   // namespace ns_init_sMenuNewGameSoundFile

// @f4 0x142ace180
namespace ns_init_sMenuStartSoundFile {
// src: PC_PDB_2019 0x142ace180: sMenuStartSoundFile. One definition, two functions: its dynamic initializer 0x142ace180 and its atexit
// destructor 0x142bf4c50.
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");
}   // namespace ns_init_sMenuStartSoundFile

// @f4 0x142ace230
namespace ns_init_uMainMenuDelayBeforeAllowSkip {
// src: PC_PDB_2019 0x142ace230: uMainMenuDelayBeforeAllowSkip. One definition, two functions: its dynamic initializer 0x142ace230 and its atexit
// destructor 0x142bf4e20.
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
}   // namespace ns_init_uMainMenuDelayBeforeAllowSkip

// @f4 0x142ace290
namespace ns_init_uMainMenuMusicAttnmB {
// src: PC_PDB_2019 0x142ace290: uMainMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace290 and its atexit
// destructor 0x142bf4e60.
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);
}   // namespace ns_init_uMainMenuMusicAttnmB

// @f4 0x142ace2f0
namespace ns_init_uMainMenuMusicFadeTimeMS {
// src: PC_PDB_2019 0x142ace2f0: uMainMenuMusicFadeTimeMS. One definition, two functions: its dynamic initializer 0x142ace2f0 and its atexit
// destructor 0x142bf4ea0.
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
}   // namespace ns_init_uMainMenuMusicFadeTimeMS

// @f4 0x142ace350
namespace ns_init_uModMenuMusicAttnmB {
// src: PC_PDB_2019 0x142ace350: uModMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace350 and its atexit
// destructor 0x142bf4ee0.
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
}   // namespace ns_init_uModMenuMusicAttnmB

// @f4 0x142bf4a10
namespace ns_atexit_bAutoSkipMainMenuLogin {
// src: PC_PDB_2019 0x142acdd60: bAutoSkipMainMenuLogin. One definition, two functions: its dynamic initializer 0x142acdd60 and its atexit
// destructor 0x142bf4a10.
SettingT<INISettingCollection> bAutoSkipMainMenuLogin("bAutoSkipMainMenuLogin:Bethesda.net", true);
}   // namespace ns_atexit_bAutoSkipMainMenuLogin

// @f4 0x142bf4a50
namespace ns_atexit_bPlayMainMenuMusic {
// src: PC_PDB_2019 0x142acddc0: bPlayMainMenuMusic. One definition, two functions: its dynamic initializer 0x142acddc0 and its atexit
// destructor 0x142bf4a50.
SettingT<INISettingCollection> bPlayMainMenuMusic("bPlayMainMenuMusic:General", true);
}   // namespace ns_atexit_bPlayMainMenuMusic

// @f4 0x142bf4a90
namespace ns_atexit_bShowCrewOnMainMenu {
// src: PC_PDB_2019 0x142acde20: bShowCrewOnMainMenu. One definition, two functions: its dynamic initializer 0x142acde20 and its atexit
// destructor 0x142bf4a90.
SettingT<INISettingCollection> bShowCrewOnMainMenu("bShowCrewOnMainMenu", true);
}   // namespace ns_atexit_bShowCrewOnMainMenu

// @f4 0x142bf4ad0
namespace ns_atexit_bTEMPEnableMainMenuBink {
// src: PC_PDB_2019 0x142acde80: bTEMPEnableMainMenuBink. One definition, two functions: its dynamic initializer 0x142acde80 and its atexit
// destructor 0x142bf4ad0.
SettingT<INISettingCollection> bTEMPEnableMainMenuBink("bEnableMainMenuBink:General", true);
}   // namespace ns_atexit_bTEMPEnableMainMenuBink

// @f4 0x142bf4b10
namespace ns_atexit_sBNetDeveloperEmail {
// src: PC_PDB_2019 0x142acdfa0: sBNetDeveloperEmail. One definition, two functions: its dynamic initializer 0x142acdfa0 and its atexit
// destructor 0x142bf4b10.
SettingT<INISettingCollection> sBNetDeveloperEmail("sDeveloperEmail:Bethesda.net", "");
}   // namespace ns_atexit_sBNetDeveloperEmail

// @f4 0x142bf4b50
namespace ns_atexit_sCharGenQuest_G {
// src: PC_PDB_2019 0x142ace000: sCharGenQuest_G. One definition, two functions: its dynamic initializer 0x142ace000 and its atexit
// destructor 0x142bf4b50.
SettingT<INISettingCollection> sCharGenQuest_G("sCharGenQuest:General", "0001ED86");
}   // namespace ns_atexit_sCharGenQuest_G

// @f4 0x142bf4b90
namespace ns_atexit_sGamerIconTextureName {
// src: PC_PDB_2019 0x142ace060: sGamerIconTextureName. One definition, two functions: its dynamic initializer 0x142ace060 and its atexit
// destructor 0x142bf4b90.
SettingT<INISettingCollection> sGamerIconTextureName("sGamerIconTextureName:General", "BGSUserIcon");
}   // namespace ns_atexit_sGamerIconTextureName

// @f4 0x142bf4bd0
namespace ns_atexit_sMainMenuMusic {
// src: PC_PDB_2019 0x142ace0c0: sMainMenuMusic. One definition, two functions: its dynamic initializer 0x142ace0c0 and its atexit
// destructor 0x142bf4bd0.
SettingT<INISettingCollection> sMainMenuMusic("sMainMenuMusic:General", "\\Data\\Music\\Special\\MUS_MainTheme.xwm");
}   // namespace ns_atexit_sMainMenuMusic

// @f4 0x142bf4c10
namespace ns_atexit_sMenuNewGameSoundFile {
// src: PC_PDB_2019 0x142ace120: sMenuNewGameSoundFile. One definition, two functions: its dynamic initializer 0x142ace120 and its atexit
// destructor 0x142bf4c10.
SettingT<INISettingCollection> sMenuNewGameSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_NewGame_01.wav");
}   // namespace ns_atexit_sMenuNewGameSoundFile

// @f4 0x142bf4c50
namespace ns_atexit_sMenuStartSoundFile {
// src: PC_PDB_2019 0x142ace180: sMenuStartSoundFile. One definition, two functions: its dynamic initializer 0x142ace180 and its atexit
// destructor 0x142bf4c50.
SettingT<INISettingCollection> sMenuStartSoundFile("sMenuNewGameSoundFile:General", "Sound\\FX\\UI\\UI_Start_01.wav");
}   // namespace ns_atexit_sMenuStartSoundFile

// @f4 0x142bf4e20
namespace ns_atexit_uMainMenuDelayBeforeAllowSkip {
// src: PC_PDB_2019 0x142ace230: uMainMenuDelayBeforeAllowSkip. One definition, two functions: its dynamic initializer 0x142ace230 and its atexit
// destructor 0x142bf4e20.
SettingT<INISettingCollection> uMainMenuDelayBeforeAllowSkip("uMainMenuDelayBeforeAllowSkip:General", 5000u);
}   // namespace ns_atexit_uMainMenuDelayBeforeAllowSkip

// @f4 0x142bf4e60
namespace ns_atexit_uMainMenuMusicAttnmB {
// src: PC_PDB_2019 0x142ace290: uMainMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace290 and its atexit
// destructor 0x142bf4e60.
SettingT<INISettingCollection> uMainMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 300u);
}   // namespace ns_atexit_uMainMenuMusicAttnmB

// @f4 0x142bf4ea0
namespace ns_atexit_uMainMenuMusicFadeTimeMS {
// src: PC_PDB_2019 0x142ace2f0: uMainMenuMusicFadeTimeMS. One definition, two functions: its dynamic initializer 0x142ace2f0 and its atexit
// destructor 0x142bf4ea0.
SettingT<INISettingCollection> uMainMenuMusicFadeTimeMS("uMainMenuMusicFadeTimeMS:General", 1500u);
}   // namespace ns_atexit_uMainMenuMusicFadeTimeMS

// @f4 0x142bf4ee0
namespace ns_atexit_uModMenuMusicAttnmB {
// src: PC_PDB_2019 0x142ace350: uModMenuMusicAttnmB. One definition, two functions: its dynamic initializer 0x142ace350 and its atexit
// destructor 0x142bf4ee0.
SettingT<INISettingCollection> uModMenuMusicAttnmB("uMainMenuMusicAttnmB:General", 2000u);
}   // namespace ns_atexit_uModMenuMusicAttnmB
