// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x140d360a0
namespace ns_Main_StartUp {
// Game start-up: sets up COM, the ini files, the managers and the main window.

extern "C" __declspec(dllimport) long __stdcall CoInitialize(void* reserved);
extern "C" __declspec(dllimport) void* __stdcall FindWindowA(const char* cls, const char* name);
extern "C" __declspec(dllimport) int __stdcall SetForegroundWindow(void* wnd);
extern "C" __declspec(dllimport) void* __stdcall SetUnhandledExceptionFilter(void* filter);

extern __declspec(thread) int etMemContextS_2;
void* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(void* p, int* a);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* mm, int* state);

static inline void* HeapAlloc_FUN(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct ContextSave {
    int old;
    ContextSave(int value)
    {
        old = etMemContextS_2;
        etMemContextS_2 = value;
    }
    void Restore()
    {
        etMemContextS_2 = old;
    }
};

struct IniSettingFile {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool Open(int mode);
    virtual void Close();
    virtual void v07();
    virtual void v08();
    virtual void Load();
    void LoadFrom(const char* path)
    {
        ContextSave ctx(0x63);
        if (path != fileName) {
            strcpy_s(fileName, 0x104, path);
        }
        if (Open(0)) {
            Load();
            Close();
        }
        ctx.Restore();
    }
    char fileName[0x104];
};

static inline void SendState(int value)
{
    int state = value;
    BSTEventSource_MainStatus_StageEvent_Notify(BSTSingletonImplicit_StageEventSource_QInstance(), &state);
}

static inline bool HasText(const char* s)
{
    return s && *s;
}

extern int iNumHWThreads_uValue_str;
extern const char* pAppClassName;
extern const char* pAppININame;
extern const char* pAppCustomININame;
extern const char* pAppPrefININame;
extern IniSettingFile* SettingT_INISettingCollection_pCollection;
extern IniSettingFile* SettingT_INIPrefSettingCollection_pCollection;
extern char BSUtilities_pPersonalPath[];

extern void* BSTSingletonSDMBase_pinstanceS_92;
extern char BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_93;
extern char BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
extern char cBuffer_8_Main;
extern char cBuffer_24_Main;
extern void* BSTSingletonSDMBase_pinstanceS_5;
extern void* SettingT_RegSettingCollection_pCollection;

extern bool bAutoloadDLC_uValue_str;
extern bool bInvalidateOlderFiles_uValue_str;
extern int iMaxJobThreads_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_24;
extern char BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer;
extern void* BSFadeNode_pApplicationDefinedFrustrumTest;
extern void* BSTSingletonSDMBase_pinstanceS_36;
extern char BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_71;
extern char BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_15;
extern char BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer;

struct Callback_FUN {
    void* unk00;
    void* unk08;
    void* callback;
};
extern Callback_FUN* BSTSingletonSDMBase_pinstanceS_287;
extern char BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer;
extern char Actor_MediatorCallback;
extern void* BSTSingletonSDMBase_pinstanceS_70;
extern char BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_21;
extern char BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_7;
extern char BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_57;
extern char BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_49;
extern char BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_42;
extern char BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_262;
extern void* BSTSingletonSDMBase_pinstanceS_264;
extern char BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
extern char cBuffer_8_Main_3;
extern char cBuffer_24_Main_2;
extern void* BSTSingletonSDMBase_pinstanceS_261;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_171;
extern void* BSSoundHandle_pfnAddMovingSoundCallback;
extern void* NiSearchPath_spSearchPathCreateCallback;
extern char SystemUtilityDialogIdleCallback;
extern bool bEnableFileStreamer_uValue_str;
extern int iFileLogging_uValue_str;
extern void* sBasePathS_uValue_str;
extern void* FileFinder_pFinder;
extern bool bEnableFileCaching_uValue_str;
extern void* sEssentialFileCacheList_uValue_str;
extern void* sUnessentialFileCacheList_uValue_str;
extern bool bGamePadRumble_G_uValue_str;
extern bool bGamepadEnable_G_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_20;
extern bool bEnableLayerDebugging_uValue_str;
extern char BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_84;
extern char BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer;

struct GameMain_FUN {
    char unk00[0x28];
    bool running;
    char unk29[0x40 - 0x29];
    int unk40;
    char unk44[0x1c8 - 0x44];
    void* unk1c8;
};
extern GameMain_FUN* appMain_2;
extern void* hInst;
extern int uESMPageCacheMaxPageCount_uValue_str;
extern char BSGraphics_gRenderer;
extern float fActorAlphaFadeSeconds_uValue_str;
extern float BSFadeNode_fActorAlphaFadeSeconds;
extern void* BSShaderManager_pTimerFunction;
extern void* BSShaderManager_pShaderErrorCallback;
extern bool BSShaderManager_bUseHardDriveCache;
extern bool BSShaderManager_bDisplayLODLand;
extern bool bUseHardDriveCache_uValue_str;
extern bool bDisplayLODLandINI_uValue_str;
extern void* BSShaderManager_pGarbageCollectorCallback;
extern char NoWin32FaultHandler;
extern void* BSTSingletonSDMBase_pinstanceS_266;
extern char BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer;
extern bool bDynamicObjectQueryManager_uValue_str;
extern bool bMultiThreadedAccumulation_uValue_str;
extern void* tes_2;
extern const char* sStartingCell_uValue_str;
extern const char* sStartingWorld_uValue_str;
extern const char* sStartingCellX_uValue_str;
extern const char* sStartingCellY_uValue_str;
extern void* pIOManager_2;

struct Flags940_FUN {
    char unk000[0x940];
    bool unk940;
};
extern Flags940_FUN* pPlayer_2;
extern bool bPipboyCompanionEnabled_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_283;
extern void* BSTSingletonSDMBase_pinstanceS_122;
extern bool bSkipStreamInstall_uValue_str;

struct Renderer_FUN {
    char unk00[0x51];
    bool unk51;
};
extern Renderer_FUN* pMoviePlayer_2;
extern bool Main_bGameDataLoaded;
extern float real_bf800000;
extern const char* sStartingConsoleCommand_uValue_str;
extern char lambda_ae04aed5_helper_func_cdecl;

struct Window_FUN {
    virtual void v00();
    virtual void v01();
    virtual void Setup(bool flag, void* a, void* b, int c, int d, bool e, bool f);
    virtual void v03();
    virtual void v04();
    virtual bool IsReady();
};

struct Input_FUN {
    virtual void v00();
    virtual void v01();
    virtual void Enable(bool flag);
};

struct Settings_FUN {
    char unk00[0x98];
    void* unk98;
    char unkA0[0xb0 - 0xa0];
    int unkB0;
};

struct Hook8_FUN {
    void* unk00;
    void* unk08;
};

struct Hook10_FUN {
    void* unk00;
    void* unk08;
    void* unk10;
};

void Main_PickIniFile(char* path);
void FillUserNameGlobal(const char* name);
void BSCore_InitSDM();
void BSStringPool_InitSDM();
void DeferredDeleter_Initialize();
void BSResource_InitSDM(int a);
void BSResource_RegisterGlobalPath(const char* s);
void BGSAudio_InitSDM();
void BShkbHkxDB_InitSDM();
void BSTextureDB_InitSDM();
void BGSAttachTechniques_InitSDM();
void* BGSAIOperationsMeter_ctor(void* p);
void BGSLocalizedStrings_InitSDM();
void BSTArrayHeapAllocator_ctor(void* p);
void BSTArrayBase_ctor(void* p);
void* BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
void GameMovementAgentSaveLoadCompatibility_InitSDM();
void BSRandom_Init(__int64 t);
void NiStaticDataManager_Init(int a);
void HavokSystem_Init();
Settings_FUN* BSSystemUtility_QInstance();
void BSSystemUtility_Initialize(Settings_FUN* s, void* a, void* b, void* c, bool d, bool e, void* f, void* g);
void SettingT_RegSettingCollection_InitCollection();
void SettingCollection_Setting_ReadSettingsFromFile(void* p, const char* key);
void SettingT_INISettingCollection_InitCollection();
void SettingT_INIPrefSettingCollection_InitCollection();
bool PluginsFile_SupportsBackup();
void PluginsFile_Backup(int a);
void PluginsFile_Restore(int a);
void LoadINIsFromPluginFile();
Input_FUN* BSGameDataSystemUtility_QInstance();
void BSResource_SetAllowRuntimeStreamCreation(bool a);
void TESModelDB_InitSDM();
void BSStaticTriShapeDB_InitSDM();
void BSFaceGenDB_InitSDM();
void* BSFaceGenManager_ctor(void* p);
void ScenegraphUtils_IsRigidBodyActive();
void BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM();
void* FOCollisionListener_ctor(void* p);
void* ActorEquipManager_ctor(void* p);
void TES_InitSDM();
void TESTopic_InitSDM();
void LipSynchAnimDB_InitSDM();
void BGSTerrainVisibilityDataDB_InitSDM();
void* ProcessLists_ctor(void* p);
Callback_FUN* ActorMediator_ctor(void* p);
void* AnimationObjects_ctor(void* p);
void AppResourceCaching_InitSDM();
void* BGSCreatedObjectManager_ctor(void* p);
void BGSPackageProcedureSDM_InitSDM();
void BGSPerk_Init();
void* MenuTopicManager_ctor(void* p);
void* VATS_ctor(void* p);
void VatsEffectControl_InitSDM();
void* BGSInventoryInterface_ctor(void* p);
void* Projectile_Manager_ctor(void* p);
void* BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
void* NonActorMagicCaster_Manager_ctor(void* p);
void LoadedAreaBound_InitSDM();
void BSFadeNode_AddMovingSoundCallback();
void RegisterBethesdaSceneObjectFactories();
void BSSearchPath_GetBSSearchPath();
void SystemUtilityEventNotificationCallback_BSSystemUtility_EVENT_NOTIFICATION();
Hook8_FUN* BSSaveDataSystemUtility_QInstance();
void SystemUtilitySaveDataEventCallback();
Hook10_FUN* BSMsgDialogSystemUtility_QInstance();
void BSSystemFileStreamer_Enable(bool a);
void FileFinder_ctor(void* p, void* a, int b, int c);
void FileFinder_AddPath(void* p, const char* s);
void Main_InitRenderer_BSGraphics_RendererInitReturn(void** out);
void BSTextureStreamer_InitSDM();
void Main_InitTextureUpdate();
void Main_EnableTextureUpdate();
void AppResourceCaching_Enable(bool a);
void AppResourceCaching_RegisterFileList(void* a);
void BSResource_RegisterPrefixList(const char* a, const char* b, int c);
void Main_InitStartUpArchive();
void HavokSystem_ApplyINISettings();
void Rumble_InitSDM();
void Rumble_SetRumble(bool a);
void* BSInputEnableManager_ctor(void* p, bool a);
void* ControlMap_ctor(void* p);
GameMain_FUN* Main_ctor(void* p, void* a, void* b);
void HavokSystem_HavokStackFunc();
void BSJobs_SetCallback(void (*f)());
void ThreadEntryFunc();
void BSJobs_SetThreadEntryCallback(void (*f)());
void BSJobs_InitSystem(int a, int b, int c);
void BSTextureArray_InitSDM();
void BSShaderSDM_InitSDM();
void BSCullingGroup_InitSDM();
void lambda_499c699e_helper_func_cdecl();
void BSProceduralLightningController_InitSDM(void* a, void (*f)());
void* TESPageCache_ctor(void* p, int a);
void BSGraphics_Renderer_Lock(void* p);
void ShaderTimer_int_bool();
void ShaderGarbageCollectorAdd();
void Main_InitSceneGraph(GameMain_FUN* m);
void Main_Init_UI_Systems();
void* BSThreadStagesManager_ctor(void* p, int a);
void JobListManager_Init();
void BSDynamicObjectQueryManager_InitSDM();
void BSDynamicObjectQueryManager_SetEnabled(bool a);
void BSMTAManager_InitSDM();
void BSMTAManager_SetEnabled(bool a);
void Main_SetActive(GameMain_FUN* m, bool a);
void TES_ShowLoadingMenu(void* p, void* a, void* b, bool c);
void nsButtonBarMenu_ShowMenu();
void BSGraphics_Renderer_Unlock(void* p);
void BGSMoviePlayer_Create();
void BGSSaveLoadManager_Create();
void Main_InitGameData_void();
void IOManager_LoadQueuedPriority(void* p, int a);
bool Main_InitStartCell_TESObjectCELL(void** out);
void Main_InitPlayerStart_TESObjectCELL(void* p);
void BSPlatform_BSBethesdaPlatform_InitSDM();
void BSSocket_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void PipboyCompanionService_InitSDM();
Window_FUN* BSGameStreamUtility_QInstance();
void InitGameDataThread_Start();
void MainMenu_OpenMainMenu(bool a);
void StreamingInstallMenu_OpenStreamingInstallMenu();
void TES_HideLoadingMenu(void* p, void* a, void* b, float c, bool d);
void MoviePlayer_WaitForSequenceToEnd(Renderer_FUN* r);
void NVFlex_Initialize();
void Console_ExecuteCommand();

bool Main_StartUp()
{
    etMemContextS_2 = 2;
    CoInitialize(0);
    char path[0x104];
    Main_PickIniFile(path);
    int threads = iNumHWThreads_uValue_str;
    if (threads < 4) {
        threads = 4;
    }
    iNumHWThreads_uValue_str = threads;
    void* wnd = FindWindowA(pAppClassName, 0);
    if (wnd) {
        SetForegroundWindow(wnd);
        return false;
    }
    FillUserNameGlobal(pAppClassName);
    BSCore_InitSDM();
    BSStringPool_InitSDM();
    DeferredDeleter_Initialize();
    BSResource_InitSDM(0);
    BSResource_RegisterGlobalPath("DATA");
    BGSAudio_InitSDM();
    BShkbHkxDB_InitSDM();
    BSTextureDB_InitSDM();
    BGSAttachTechniques_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_92) {
        BSTSingletonSDMBase_pinstanceS_92 = BGSAIOperationsMeter_ctor(&BSTSingletonSDMOpStaticBuffer_BGSAIOperationsMeter_QBuffer_cBuffer);
    }
    BGSLocalizedStrings_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_93) {
        BSTSingletonSDMBase_pinstanceS_93 = &BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(&cBuffer_8_Main);
        BSTArrayBase_ctor(&cBuffer_24_Main);
        BSTSingletonSDMBase_pinstanceS_93 = &BSTSingletonSDMOpStaticBuffer_BGSSceneFillerSingleton_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_5) {
        BSTSingletonSDMBase_pinstanceS_5 = BSTSingletonSDMOpStaticBuffer_BGSRangeFormationsSingleton_Create();
    }
    GameMovementAgentSaveLoadCompatibility_InitSDM();
    __time64_t now;
    BSRandom_Init(_time64(&now));
    NiStaticDataManager_Init(0);
    HavokSystem_Init();

    int saved = etMemContextS_2;
    etMemContextS_2 = 0x3b;
    BSSystemUtility_Initialize(BSSystemUtility_QInstance(), 0, 0, 0, false, false, 0, 0);
    etMemContextS_2 = saved;

    SettingT_RegSettingCollection_InitCollection();
    SettingCollection_Setting_ReadSettingsFromFile(SettingT_RegSettingCollection_pCollection, "Software\\Bethesda Softworks\\Fallout4");

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->LoadFrom(path);
    strcpy_s(path, 0x104, BSUtilities_pPersonalPath);
    strcat_s(path, 0x104, pAppCustomININame);
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->LoadFrom(path);
    strcpy_s(path, 0x104, BSUtilities_pPersonalPath);
    strcat_s(path, 0x104, pAppININame);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->LoadFrom(path);
    strcpy_s(path, 0x104, BSUtilities_pPersonalPath);
    strcat_s(path, 0x104, pAppPrefININame);
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->LoadFrom(path);

    if (PluginsFile_SupportsBackup()) {
        PluginsFile_Backup(1);
        PluginsFile_Restore(1);
    }
    LoadINIsFromPluginFile();
    BSSystemUtility_QInstance();
    BSGameDataSystemUtility_QInstance()->Enable(bAutoloadDLC_uValue_str);
    BSResource_SetAllowRuntimeStreamCreation(bInvalidateOlderFiles_uValue_str);
    int jobs = iMaxJobThreads_uValue_str;
    TESModelDB_InitSDM();
    BSStaticTriShapeDB_InitSDM();
    BSFaceGenDB_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_24) {
        BSTSingletonSDMBase_pinstanceS_24 = BSFaceGenManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSFaceGenManager_QBuffer_cBuffer);
    }
    BSFadeNode_pApplicationDefinedFrustrumTest = (void*)ScenegraphUtils_IsRigidBodyActive;
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_InitSDM();

    saved = etMemContextS_2;
    etMemContextS_2 = 0x32;
    if (!BSTSingletonSDMBase_pinstanceS_36) {
        BSTSingletonSDMBase_pinstanceS_36 = FOCollisionListener_ctor(&BSTSingletonSDMOpStaticBuffer_FOCollisionListener_QBuffer_cBuffer);
    }
    etMemContextS_2 = saved;
    if (!BSTSingletonSDMBase_pinstanceS_71) {
        BSTSingletonSDMBase_pinstanceS_71 = ActorEquipManager_ctor(&BSTSingletonSDMOpStaticBuffer_ActorEquipManager_QBuffer_cBuffer);
    }
    TES_InitSDM();
    TESTopic_InitSDM();
    LipSynchAnimDB_InitSDM();
    BGSTerrainVisibilityDataDB_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_15) {
        BSTSingletonSDMBase_pinstanceS_15 = ProcessLists_ctor(&BSTSingletonSDMOpStaticBuffer_ProcessLists_QBuffer_cBuffer);
    }
    Callback_FUN* cb = BSTSingletonSDMBase_pinstanceS_287;
    if (!cb) {
        cb = ActorMediator_ctor(&BSTSingletonSDMOpStaticBuffer_ActorMediator_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_287 = cb;
    }
    cb->callback = &Actor_MediatorCallback;
    if (!BSTSingletonSDMBase_pinstanceS_70) {
        BSTSingletonSDMBase_pinstanceS_70 = AnimationObjects_ctor(&BSTSingletonSDMOpStaticBuffer_AnimationObjects_QBuffer_cBuffer);
    }
    AppResourceCaching_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_21) {
        BSTSingletonSDMBase_pinstanceS_21 = BGSCreatedObjectManager_ctor(&BSTSingletonSDMOpStaticBuffer_BGSCreatedObjectManager_QBuffer_cBuffer);
    }
    BGSPackageProcedureSDM_InitSDM();
    BGSPerk_Init();
    if (!BSTSingletonSDMBase_pinstanceS_7) {
        BSTSingletonSDMBase_pinstanceS_7 = MenuTopicManager_ctor(&BSTSingletonSDMOpStaticBuffer_MenuTopicManager_QBuffer_cBuffer);
    }
    if (!BSTSingletonSDMBase_pinstanceS_57) {
        BSTSingletonSDMBase_pinstanceS_57 = VATS_ctor(&BSTSingletonSDMOpStaticBuffer_VATS_QBuffer_cBuffer);
    }
    VatsEffectControl_InitSDM();

    saved = etMemContextS_2;
    etMemContextS_2 = 0x5f;
    if (!BSTSingletonSDMBase_pinstanceS_49) {
        BSTSingletonSDMBase_pinstanceS_49 = BGSInventoryInterface_ctor(&BSTSingletonSDMOpStaticBuffer_BGSInventoryInterface_QBuffer_cBuffer);
    }
    etMemContextS_2 = 0x6a;
    if (!BSTSingletonSDMBase_pinstanceS_42) {
        BSTSingletonSDMBase_pinstanceS_42 = Projectile_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_Projectile_Manager_QBuffer_cBuffer);
    }
    etMemContextS_2 = saved;
    if (!BSTSingletonSDMBase_pinstanceS_262) {
        BSTSingletonSDMBase_pinstanceS_262 = BSTSingletonSDMOpStaticBuffer_Explosion_Manager_Create();
    }
    if (!BSTSingletonSDMBase_pinstanceS_264) {
        BSTSingletonSDMBase_pinstanceS_264 = &BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(&cBuffer_8_Main_3);
        BSTArrayBase_ctor(&cBuffer_24_Main_2);
        BSTSingletonSDMBase_pinstanceS_264 = &BSTSingletonSDMOpStaticBuffer_Hazard_Manager_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_261) {
        BSTSingletonSDMBase_pinstanceS_261 = NonActorMagicCaster_Manager_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_171);
    }
    LoadedAreaBound_InitSDM();
    BSSoundHandle_pfnAddMovingSoundCallback = (void*)BSFadeNode_AddMovingSoundCallback;
    RegisterBethesdaSceneObjectFactories();
    NiSearchPath_spSearchPathCreateCallback = (void*)BSSearchPath_GetBSSearchPath;
    BSSystemUtility_QInstance()->unk98 = (void*)SystemUtilityEventNotificationCallback_BSSystemUtility_EVENT_NOTIFICATION;
    BSSystemUtility_QInstance();
    BSSaveDataSystemUtility_QInstance()->unk08 = (void*)SystemUtilitySaveDataEventCallback;
    BSSystemUtility_QInstance();
    BSMsgDialogSystemUtility_QInstance()->unk10 = &SystemUtilityDialogIdleCallback;

    saved = etMemContextS_2;
    etMemContextS_2 = 9;
    BSSystemFileStreamer_Enable(bEnableFileStreamer_uValue_str);
    void* mem = HeapAlloc_FUN(0x18);
    if (mem) {
        FileFinder_ctor(mem, sBasePathS_uValue_str, iFileLogging_uValue_str, 0);
    }
    etMemContextS_2 = saved;
    if (FileFinder_pFinder) {
        FileFinder_AddPath(FileFinder_pFinder, "DATA");
    }
    void* startup;
    Main_InitRenderer_BSGraphics_RendererInitReturn(&startup);
    BSTextureStreamer_InitSDM();

    saved = etMemContextS_2;
    etMemContextS_2 = 9;
    Main_InitTextureUpdate();
    if (!bEnableFileCaching_uValue_str) {
        Main_EnableTextureUpdate();
    }
    AppResourceCaching_Enable(bEnableFileCaching_uValue_str);
    AppResourceCaching_RegisterFileList(sEssentialFileCacheList_uValue_str);
    AppResourceCaching_RegisterFileList(sUnessentialFileCacheList_uValue_str);
    etMemContextS_2 = saved;
    BSResource_RegisterPrefixList("MESHES\\DEBRIS\\", "data\\", 0);

    saved = etMemContextS_2;
    etMemContextS_2 = 9;
    Main_InitStartUpArchive();
    etMemContextS_2 = saved;
    HavokSystem_ApplyINISettings();
    Rumble_InitSDM();
    Rumble_SetRumble(bGamePadRumble_G_uValue_str && bGamepadEnable_G_uValue_str);

    saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    if (!BSTSingletonSDMBase_pinstanceS_20) {
        BSTSingletonSDMBase_pinstanceS_20 = BSInputEnableManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputEnableManager_QBuffer_cBuffer, bEnableLayerDebugging_uValue_str);
    }
    if (!BSTSingletonSDMBase_pinstanceS_84) {
        BSTSingletonSDMBase_pinstanceS_84 = ControlMap_ctor(&BSTSingletonSDMOpStaticBuffer_ControlMap_QBuffer_cBuffer);
    }
    etMemContextS_2 = 0x55;
    mem = HeapAlloc_FUN(0x268);
    if (mem) {
        appMain_2 = Main_ctor(mem, startup, hInst);
    } else {
        appMain_2 = 0;
    }
    etMemContextS_2 = saved;
    BSJobs_SetCallback(HavokSystem_HavokStackFunc);
    BSJobs_SetThreadEntryCallback(ThreadEntryFunc);
    BSJobs_InitSystem(0, 0, jobs);
    BSTextureArray_InitSDM();
    BSShaderSDM_InitSDM();
    BSCullingGroup_InitSDM();
    BSProceduralLightningController_InitSDM(&lambda_ae04aed5_helper_func_cdecl, lambda_499c699e_helper_func_cdecl);
    SendState(0);

    int value = appMain_2->unk40;
    BSSystemUtility_QInstance()->unkB0 = value;
    BSSystemUtility_QInstance();
    if (uESMPageCacheMaxPageCount_uValue_str) {
        mem = HeapAlloc_FUN(8);
        void* obj;
        if (mem) {
            obj = TESPageCache_ctor(mem, uESMPageCacheMaxPageCount_uValue_str);
        } else {
            obj = 0;
        }
        appMain_2->unk1c8 = obj;
    }
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSFadeNode_fActorAlphaFadeSeconds = fActorAlphaFadeSeconds_uValue_str;
    BSShaderManager_pTimerFunction = (void*)ShaderTimer_int_bool;
    BSShaderManager_pShaderErrorCallback = 0;
    BSShaderManager_bUseHardDriveCache = bUseHardDriveCache_uValue_str;
    BSShaderManager_bDisplayLODLand = bDisplayLODLandINI_uValue_str;
    BSShaderManager_pGarbageCollectorCallback = (void*)ShaderGarbageCollectorAdd;
    SetUnhandledExceptionFilter(&NoWin32FaultHandler);
    Main_InitSceneGraph(appMain_2);
    Main_Init_UI_Systems();

    saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    if (!BSTSingletonSDMBase_pinstanceS_266) {
        BSTSingletonSDMBase_pinstanceS_266 = BSThreadStagesManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSThreadStagesManager_QBuffer_cBuffer, 2);
    }
    etMemContextS_2 = saved;
    JobListManager_Init();
    BSDynamicObjectQueryManager_InitSDM();
    BSDynamicObjectQueryManager_SetEnabled(bDynamicObjectQueryManager_uValue_str);
    BSMTAManager_InitSDM();
    BSMTAManager_SetEnabled(bMultiThreadedAccumulation_uValue_str);
    Main_SetActive(appMain_2, true);
    TES_ShowLoadingMenu(tes_2, 0, 0, true);
    nsButtonBarMenu_ShowMenu();
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);

    saved = etMemContextS_2;
    etMemContextS_2 = 0x46;
    BGSMoviePlayer_Create();
    etMemContextS_2 = saved;
    BGSSaveLoadManager_Create();

    bool startGame = true;
    if (HasText(sStartingCell_uValue_str) || (HasText(sStartingWorld_uValue_str) && HasText(sStartingCellX_uValue_str) && HasText(sStartingCellY_uValue_str))) {
        Main_InitGameData_void();
        IOManager_LoadQueuedPriority(pIOManager_2, 5);
        SendState(2);

        if (HasText(sStartingCell_uValue_str) || (HasText(sStartingWorld_uValue_str) && HasText(sStartingCellX_uValue_str) && HasText(sStartingCellY_uValue_str))) {
            if (!pPlayer_2->unk940) {
                void* save = 0;
                startGame = Main_InitStartCell_TESObjectCELL(&save);
                if (!startGame) {
                    Main_InitPlayerStart_TESObjectCELL(save);
                }
            }
        }
    }
    BSPlatform_BSBethesdaPlatform_InitSDM();
    if (bPipboyCompanionEnabled_uValue_str) {
        BSSocket_InitSDM();
        if (bPipboyCompanionEnabled_uValue_str) {
            if (!BSTSingletonSDMBase_pinstanceS_283) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (!BSTSingletonSDMBase_pinstanceS_122) {
                PipboyCompanionService_InitSDM();
            }
        }
    }
    appMain_2->running = true;
    bool windowed = bSkipStreamInstall_uValue_str;
    BSGameStreamUtility_QInstance()->Setup(windowed, 0, 0, 0, 0, false, false);
    bool ready = BSGameStreamUtility_QInstance()->IsReady();
    pMoviePlayer_2->unk51 = ready;
    if (!Main_bGameDataLoaded && ready) {
        InitGameDataThread_Start();
    }
    if (startGame) {
        if (ready) {
            MainMenu_OpenMainMenu(true);
        } else {
            StreamingInstallMenu_OpenStreamingInstallMenu();
        }
        TES_HideLoadingMenu(tes_2, 0, 0, real_bf800000, false);
    }
    MoviePlayer_WaitForSequenceToEnd(pMoviePlayer_2);
    NVFlex_Initialize();
    if (strlen(sStartingConsoleCommand_uValue_str)) {
        Console_ExecuteCommand();
    }
    return true;
}
}   // namespace ns_Main_StartUp

// @f4 0x140d36d50
namespace ns_Main_Run {
class BSSystemMonitor { public: enum TIMER { T0 = 0 }; static void StartTimer(TIMER t); static void StopTimer(TIMER t); };
class BSShaderAccumulator { public: void ClearSunQueries(); };
class BSGeometryListCullingProcess : public BSShaderAccumulator { };
namespace DrawWorld { BSGeometryListCullingProcess* QGeometryListCullingProcess(); }
namespace TESAudio { void PauseUnpauseAllAudio(bool b, unsigned int n); }
class BSIdleInputWatcher { public: void ResetInputTime(); };
class TES { public: char unk00[0xc5]; bool bFlagA; bool bFlagB; };
class Main
{
public:
    char unk00[0x24];
    bool bQuit;
    bool bGameReset;
    char unk26[0x30 - 0x26];
    HWND hwnd;
    void Run_WindowsMessageLoop();
    void OnIdle();
    void PerformGameReset();
    static void Run();
};
extern Main* appMain_2;
extern TES* tes_2;
extern void* spcameraPath;
extern bool bAlwaysActive_uValue_str;
extern bool Main_bGameDataLoaded;
extern BSIdleInputWatcher* BSTSingletonSDMBase_pinstanceS_111;
// src: PC_PDB_2019 0x140d36d50
void Main::Run()
{
    bool paused = false;
    do
    {
        BSSystemMonitor::StartTimer(BSSystemMonitor::T0);
        appMain_2->Run_WindowsMessageLoop();
        HWND hActive = appMain_2->hwnd;
        if (GetActiveWindow() != hActive
            && !(tes_2 && (tes_2->bFlagA || tes_2->bFlagB))
            && !spcameraPath && !bAlwaysActive_uValue_str)
        {
            if (!paused)
            {
                paused = true;
                TESAudio::PauseUnpauseAllAudio(paused, 0);
                DrawWorld::QGeometryListCullingProcess()->ClearSunQueries();
            }
            Sleep(50);
        }
        else
        {
            if (paused)
            {
                paused = false;
                TESAudio::PauseUnpauseAllAudio(false, 0);
                BSTSingletonSDMBase_pinstanceS_111->ResetInputTime();
            }
            appMain_2->OnIdle();
        }
        if (appMain_2->bQuit)
            break;
        if (appMain_2->bGameReset && Main_bGameDataLoaded)
            appMain_2->PerformGameReset();
        BSSystemMonitor::StopTimer(BSSystemMonitor::T0);
    } while (true);
}
}   // namespace ns_Main_Run

// @f4 0x140d38700
namespace ns_Main_Swap {

struct FloatTriple {
    float x;
    float y;
    float z;
};

struct BSScaleformRenderer {
    uint8_t unknown00[0x390];
    uint8_t initialized;
    void Initialize();
};

struct EngineGlobals {
    uint8_t unknown00[0x18];
    BSScaleformRenderer* root;
};

struct HighActorCuller {
    uint8_t unknown00[1];
    void Run(class NiCamera* camera);
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class NiCamera;

struct Manager {
    uint8_t unknown00[0x140];
    NiPointer<NiCamera> unk140;
};

struct ProviderVtable {
    uint8_t unknown00[0x460];
    void* (*unk460)(void* provider);
};

struct Provider {
    ProviderVtable* vtable;
    uint8_t unknown08[0xc8];
    FloatTriple color;
};

extern EngineGlobals* BSTSingletonSDMBase_pinstanceS_52;
extern uint8_t BSGraphics_gRenderer;
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* BSTSingletonSDMBase_pinstanceS_24;
extern uint8_t BSGraphics_gRenderTargetManager;
extern void* BSTSingletonSDMBase_pinstanceS_37;
extern Provider* pPlayer_2;
extern NiPointer<Manager> Main_spWorldRoot;
extern void* BSTSingletonSDMBase_pinstanceS_6;
extern FloatTriple NiPoint3_ZERO_2;
extern float NiTransform_PlayerAdjust;
extern float NiTransform_PlayerAdjust_y;
extern float NiTransform_PlayerAdjust_z;
extern bool bPreCullActors_uValue_str;
extern uint32_t S48_Main;
extern HighActorCuller cullHA;
extern uint8_t atexit_Main_Swap_cullHA;
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern void* pMoviePlayer_2;
extern bool Main_bGameSystemsShouldUpdate;
extern bool bTakeScreenShots;
extern uint32_t iFrameNumber;
extern uint32_t iCameraPathTake_uValue_str;
extern uint8_t iCameraPathTake_2;
extern const char* sCameraPathDir_uValue_str;
extern uint32_t iCameraPathFPS_uValue_str;
extern float appTimer_fClamp;
extern float real_447a0000;
extern float real_3f800000;
extern uint8_t bEnableBoundingVolumeOcclusion_uValue_str;
extern uint8_t bDisplayBoundingVolumes_uValue_str;
extern uint8_t BSShaderAccumulator_bRunBoundingSphereOcclusion;
extern uint8_t BSShaderAccumulator_bResetBoundingSphereOcclusion;
extern uint8_t BSShaderAccumulator_bShowBoundingSpheres;

void BSGraphics_Renderer_Lock(void* renderer);
void BSGraphics_Renderer_Begin(void* renderer, uint32_t mode);
void BSGraphics_Renderer_Unlock(void* renderer);
void BSFaceGenManager_UpdatePendingCustomizationTextures(void* manager);
void BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
void BSGraphics_Renderer_ResetState(void* renderer);
void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(void* targets, int target, int index, int mode);
void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(void* targets, int target, int index, int depth, bool flag);
bool MenuControls_IsScreenshotQueued(void* manager);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);

void ScrapHeap_SetKeepPages(void* scrapHeap);
void HUDMenuUtils_CacheWorldToScreenMatrix(NiCamera* context);
bool PlayerCamera_QCameraEquals(void* manager, int mode);
void HighActorCuller_ctor(void* target);
void atexit_atonexit(void* target);
class Main {
public:
    void Swap();
    void DrawWorld_And_UI(bool abBackground);
protected:
    void DrawWorld_PreRender(int aiMode);
};
void BSGraphics_Renderer_SetClearColor(void* renderer, float first, float second, float third, float fourth);
void BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(void* targets);
void BSGraphics_Renderer_Flush(void* renderer);
void UI_BeginRender(void* object);
void MoviePlayer_Update(void* object);
void Interface3D_Renderer_RenderPostAA(uint32_t mode);
void UI_ScreenSpace_RenderMenus(void* object);
void UI_EndRender(void* object);
void ImageSpaceManager_Copy(uint32_t mode, uint32_t value);
void ScreenShot_TakeScreenShot(uint32_t mode, uint32_t index, uint32_t value);
bool MenuControls_IsMultiScreenshotQueued(void* manager);
void SettingHandlerMap_SettingUpdated(void* path);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void BSThreadStagesManager_SetThreadStage(uint32_t stage);
void BSSceneGraph_SetCameraScene(Manager* manager);
void BSGraphics_Renderer_End(void* renderer);

// src: PC_PDB_2019 0x140d38700
void Main::Swap()
{
    if (!BSTSingletonSDMBase_pinstanceS_52->root->initialized)
        BSTSingletonSDMBase_pinstanceS_52->root->Initialize();

    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Begin(&BSGraphics_gRenderer, 0);
    if (BSTSingletonSDMBase_pinstanceS_24)
    {
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        BSFaceGenManager_UpdatePendingCustomizationTextures(BSTSingletonSDMBase_pinstanceS_24);
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    }
    BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
    BSGraphics_Renderer_ResetState(&BSGraphics_gRenderer);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);
    uint32_t surface = 0;
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 0, surface + 3, surface, false);

    bool queued = MenuControls_IsScreenshotQueued(BSTSingletonSDMBase_pinstanceS_37);
    if (Main_bGameSystemsShouldUpdate && pPlayer_2 && pPlayer_2->vtable->unk460(pPlayer_2) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_SetKeepPages(reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer)->GetThreadScrapHeap());
        HUDMenuUtils_CacheWorldToScreenMatrix(Main_spWorldRoot->unk140);
        FloatTriple* tint = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 0) ? &pPlayer_2->color : &NiPoint3_ZERO_2;
        NiTransform_PlayerAdjust = tint->x;
        NiTransform_PlayerAdjust_y = tint->y;
        NiTransform_PlayerAdjust_z = tint->z;
        if (bPreCullActors_uValue_str)
        {
            if (!(S48_Main & 1))
            {
                S48_Main |= 1;
                HighActorCuller_ctor(&cullHA);
                atexit_atonexit(&atexit_Main_Swap_cullHA);
            }
            NiCamera* camera = Main_spWorldRoot->unk140;
            // Q14: the null-or-camera select gives the camera load a second use, which keeps the
            // scene graph pointer in its own register.
            cullHA.Run(camera ? camera : 0);
        }
        BSShaderAccumulator_bRunBoundingSphereOcclusion = bEnableBoundingVolumeOcclusion_uValue_str;
        BSShaderAccumulator_bResetBoundingSphereOcclusion = 1;
        BSShaderAccumulator_bShowBoundingSpheres = bDisplayBoundingVolumes_uValue_str;
        DrawWorld_PreRender(0);
        DrawWorld_And_UI(false);
    }
    else
    {
        BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
        BSThreadStagesManager_SetThreadStage(3);
        BSThreadStagesManager_SetThreadStage(4);
        BSThreadStagesManager_SetThreadStage(5);
        BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
        BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, real_3f800000);
        BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 0, 0);
        BSGraphics_RenderTargetManager_SetCurrentViewportForceToRenderTargetDimensions(&BSGraphics_gRenderTargetManager);
        BSGraphics_Renderer_Flush(&BSGraphics_gRenderer);
        UI_BeginRender(BSTSingletonSDMBase_pinstanceS_26);
        MoviePlayer_Update(pMoviePlayer_2);
        Interface3D_Renderer_RenderPostAA(0);
        UI_ScreenSpace_RenderMenus(BSTSingletonSDMBase_pinstanceS_26);
        UI_EndRender(BSTSingletonSDMBase_pinstanceS_26);
    }

    if (queued)
    {
        ImageSpaceManager_Copy(0, 0x3f);
        uint32_t mode = 3;
        ScreenShot_TakeScreenShot(0, mode, mode + 0x3c);
    }
    else if (MenuControls_IsMultiScreenshotQueued(BSTSingletonSDMBase_pinstanceS_37))
    {
        char path[0x104];
        bTakeScreenShots = !bTakeScreenShots;
        if (bTakeScreenShots)
        {
            ++iCameraPathTake_uValue_str;
            iFrameNumber = 0;
            SettingHandlerMap_SettingUpdated(&iCameraPathTake_2);
            FormatTextBuffer(path, sizeof(path), "%s%03d", sCameraPathDir_uValue_str, iCameraPathTake_uValue_str);
            CreateDirectoryA(path, 0);
            uint32_t interval = iCameraPathFPS_uValue_str;
            if (interval != 0)
                appTimer_fClamp = real_447a0000 / static_cast<float>(interval);
            else
                appTimer_fClamp = 0.0f;
        }
        else
        {
            appTimer_fClamp = 0.0f;
        }
    }

    BSThreadStagesManager_SetThreadStage(6);
    BSSceneGraph_SetCameraScene(Main_spWorldRoot);
    BSGraphics_Renderer_End(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    BSThreadStagesManager_SetThreadStage(7);
}
}   // namespace ns_Main_Swap

// @f4 0x140d38af0
namespace ns_Main_PostSwapProcess {
struct Object;

struct Object
{
	char pad00[0x2a];
	unsigned char u2a;
	char pad2b[0x1a5];
	unsigned char u1d0;
};

extern float appTimer_fDelta;
void EyeTrackingService_UpdateEyeTracking(float);
unsigned __int64 PendingHeadTrackQueue_Update(float);
void NonMorphFaceManagement_Update(float);

void Main_PostSwapProcess(Object* apThis)
{
	if (!apThis->u1d0)
	{
	if (!apThis->u2a)
	{
	float v0 = appTimer_fDelta;
	EyeTrackingService_UpdateEyeTracking(v0);
	unsigned __int64 r1 = PendingHeadTrackQueue_Update(v0);
	unsigned __int64 v1 = r1;
	NonMorphFaceManagement_Update(v0);
	}
	}
}
}   // namespace ns_Main_PostSwapProcess

// @f4 0x140d38de0
namespace ns_Main_ProcessWindowsMessages {
// Pumps the thread's window messages.
void Main_ProcessWindowsMessages() {
    MSG message;
    memset(&message, 0, sizeof(message));
    while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageA(&message);
    }
}
}   // namespace ns_Main_ProcessWindowsMessages

// @f4 0x140d38e60
namespace ns_Main_OnIdle {
// Main per-frame update: pauses or runs the world depending on open menus,
// then ticks input, the player, sky, audio, UI, jobs and the renderer.

extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int key);

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextScope
{
    explicit ContextScope(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    ~ContextScope() { etMemContextS_2 = old; }
    uint32_t old;
};

class ScrapHeap;
class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* heap, int* initState);
void ScrapHeap_SetKeepPages(ScrapHeap* heap);
void ScrapHeap_ClearKeepPages(ScrapHeap* heap);

static inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}

struct UI
{
    bool GetMenuOpen(void* menuName);
    uint8_t  unk000[0x1e0];
    uint32_t menuMode;           // +0x1e0
};
extern UI* BSTSingletonSDMBase_pinstanceS_26;

struct Main
{
    void OnIdle();
    uint8_t unk00[0x2a];
    bool    bFreezeTime;              // +0x2a
    bool    bFreezeNextFrame;        // +0x2b
    uint8_t unk2c[0x1a4];
    bool    bInMenuMode;          // +0x1d0
    bool    bInDialog;              // +0x1d1
};
extern Main* appMain_2;

struct Cell
{
    uint8_t  unk00[0x14];
    uint32_t formID;             // +0x14
    uint8_t  unk18[0x28];
    uint8_t  cellFlags;          // +0x40
};

struct Player
{
    void**  vtbl;
    uint8_t unk08[0xb0];
    Cell*   parentCell;          // +0xb8
    uint8_t unkC0[0x10];
    float   position[3];         // +0xd0
};
extern Player* pPlayer_2;
extern Cell* plastchecked;

struct RenderCamera
{
    uint8_t  unk00[0x184];
    uint32_t viewport[4];        // +0x184
};
struct WorldRoot
{
    void**        vtbl;
    uint8_t       unk08[0x138];
    RenderCamera* camera;        // +0x140
};
extern WorldRoot* Main_spWorldRoot;

struct IOManager
{

    uint8_t unk00[0x1430];
    volatile long queuedTaskCount;             // +0x1430
};
extern IOManager* pIOManager_2;

struct TES
{
    uint8_t unk00[0x58];
    void*   unk58;               // +0x58
};
extern TES* tes_2;

struct VATS
{
    uint8_t unk00[0x40];
    int     mode;               // +0x40
};
extern VATS* BSTSingletonSDMBase_pinstanceS_57;

struct PipboyCompanionService
{
    uint8_t  unk00[0x1ac];
    uint32_t unk1ac;             // +0x1ac
};
extern PipboyCompanionService* BSTSingletonSDMBase_pinstanceS_122;

extern float appTimer_fDelta;
extern float appTimer_fRealTimeDelta;
extern void* appTimer_uiLastTime;
extern void* Main_pObjectLOD;
extern void* BSTSingletonSDMBase_pinstanceS_286;
extern void* BSTSingletonSDMBase_pinstanceS_266;
extern void* BSTSingletonSDMBase_pinstanceS_6;
extern bool  Main_bGameDataLoaded;
extern bool  Main_bGameSystemsShouldUpdate;
extern void* BSTSingletonSDMBase_pinstanceS_31;
extern bool  bwaitingonfreezeframe;
extern bool  bFreezeFrameTargetCopied;
extern bool  LoadingMenu_bSetToSpinnerOnly_S;
extern bool  bFreezeFrameForced;
extern void* BSTSingletonExplicit_pInstanceS;
extern void* pSaveLoadManager_2;
extern bool  bEnableFileCaching_uValue_str;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_34;
extern void* BSTSingletonSDMBase_pinstanceS_79;
extern float AITimer_fTimer;
extern float AITimer_fLastTime;
extern uint32_t Main_iFrameCounter;
extern uint32_t iHeadTrackingActorUpdateCount;
extern uint32_t BSFadeNode_iFadeCounter;
extern void* BSTSingletonSDMBase_pinstanceS_19;
extern void* BSTSingletonSDMBase_pinstanceS_45;
extern void* BSTSingletonSDMBase_pinstanceS_75;
extern void* BSTSingletonSDMBase_pinstanceS_116;
extern void* BSTSingletonSDMBase_pinstanceS_172;
extern void* BSTSingletonSDMBase_pinstanceS_85;
extern void* BSTSingletonSDMBase_pinstanceS_120;
extern void* BSTSingletonSDMBase_pinstanceS_111;
extern void* BSTSingletonSDMBase_pinstanceS_15;
extern bool  BSGraphics_gState_bCompiledShaderThisFrame;
extern void* BSTSingletonSDMBase_pinstanceS_48;
extern uint32_t BSShaderManager_kFramebufferViewport;
extern uint32_t BSShaderManager_kFramebufferViewport_m_right;
extern uint32_t BSShaderManager_kFramebufferViewport_m_top;
extern uint32_t BSShaderManager_kFramebufferViewport_m_bottom;
extern void* BSTSingletonSDMBase_pinstanceS_17;
extern void* BSTSingletonSDMBase_pinstanceS_256;
extern float fMaxFocusShadowMapDistance_uValue_str;
extern float fMaxActorVegetationCollisionDistance_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_37;
extern void* BSTSingletonSDMBase_pinstanceS_254;
extern void* BSTSingletonSDMBase_pinstanceS_76;
extern float fAudioRumblePowerAttackAdj_uValue_str;
extern float fTaskQueueBudgetMS_uValue_str;
extern void* TaskQueueInterface_pInstance;
extern void* BSLightingShader_pInstance;

void Main_OnIdle_UpdateTimer(Main* main);
void NVFlex_BeginFrame(float delta);
void BSResourceReloadManager_Update(void* a, void* b);
void BSThreadStagesManager_Reset_void(void* a);
void Main_StartOfFrameUpdate(Main* main);
bool PlayerCamera_QCameraEquals(void* a, int b);
void Main_OnIdle_UpdatePlayer(Main* main);
bool PositionPlayerJob_Run();
void JobListManager_Reset();
void BSPrecomputedVisibility_MultiCellVisibilityData_Update(void* a, bool b);
void BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes(void* a);
bool Actor_IsOnFlyingMount(Player* player);
void TES_ShowLoadingMenu(TES* tes, int a, bool b, bool c);
void IOManager_LoadQueuedPriority(IOManager* a, int b);
void TES_HideLoadingMenu(TES* tes, int a, int b, float c, bool d);
bool TESObjectCELL_HasLoadedCombinedObjects(Cell* cell);
bool BSPreCulledObjects_QTempDisabled();
bool BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(void* a, uint32_t id);
void BGSDynamicPersistenceManager_DemoteQueuedActors(void* a);
void BGSSaveLoadManager_UpdateQueuedTasks(void* a);
void Main_UpdateComplexCount();
void PlayerCharacter_UpdateMainThread(Player* player);
void* InterfaceStrings_QMapMenu();
void* InterfaceStrings_QLockpickingMenu();
void* InterfaceStrings_QRaceSexMenu();
void* InterfaceStrings_QStatsMenu();
void* InterfaceStrings_QMainMenu();
void* InterfaceStrings_QLoadingMenu();
void* InterfaceStrings_QDialogueMenu();
void AppResourceCaching_Resume();
void AppResourceCaching_Pause();
void Calendar_Update(void* a, float delta);
void BGSImpactManager_CleanCollisionSoundHistory(void* a, void* b);
void JobListManager_StartThreads();
bool BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched(void* a);
void Main_LaunchVisibilityQueries(Main* main);
void Main_OnIdle_UpdateImageSpace(Main* main, bool running);
void BSShaderManager_UpdateTimers(bool menuMode);
void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
void BGSStoryEventManager_ProcessEvents(void* a);
void BGSStoryTeller_FindQuestsForEventsAndUpdate(void* a, int b);
void GameVM_Update(void* a, float b);
void GameVM_UpdateTasklets(void* a, float b);
void CombatManager_UpdateMainThread(void* a, bool b);
void Actor_UpdateMagic(Player* player, float b);
void Main_OnIdle_UpdateIOManager(Main* main);
void BSInputDeviceManager_PollInputDevices(void* a, float b);
void Console_ProcessHotkeyManagerInput();
void GameUIModel_OnIdle_PollControls(void* a);
void BSInputEventQueue_StartInputProcessing(void* a, void* b);
void GameUIModel_UpdateDataModels(void* a);
void Main_OnIdle_ScaleLOD(Main* main);
void ScreenSplatter_Update();
void ProcessLists_UpdateInterfaceTempEffects(void* a, float delta);
void DeferredDeleter_Update();
void NiObjectGarbage_Update();
void SendHUDMessage_ShowHUDMessage(const char* text, int a, bool b, bool c);
bool UpdateCurrentGridCell_PlayerOnFlyingMount_void();
void TES_UpdateCurrentGridCell(TES* tes, float* pos, bool a, int b);
void BSThreadStagesManager_SetThreadStage(int a);
void BGSDecalManager_UpdateDecals(void* a);
float PlayerCamera_GetAdjustedWorldFOV(void* a);
void BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(WorldRoot* root, float a, int b, int c, bool d);
void BSShaderManager_SetFOV(float a);
bool JobListManager_CheckState(int a);
bool Workshop_QEnabled();
void BSThreadStagesManager_WaitOnThreadStage(int a, int b);
void Main_OnIdle_MultiBoundCulling(Main* main);
void BSPlatform_BSBethesdaPlatform_Update(void* a);
void Main_OnIdle_UpdateHighActorsArraySorted(Main* main, float a);
void Main_Swap(Main* main);
void JobListManager_WaitForThreads();
void PipboyManager_Update(void* a);
void PipboyCompanionService_Update();
void UI_ProcessMessages(UI* ui);
void UI_AdvanceMenus(UI* ui);
void PipboyCompanionService_SendDataUpdate(PipboyCompanionService* a);
void Console_ExecuteQueuedCommand();
void Main_OnIdle_UpdateVegetationCollisions(Main* main);
void NVFlex_EndFrame();
void EyeTrackingService_UpdateEyeTracking(float delta);
void PendingHeadTrackQueue_Update(float delta);
void NonMorphFaceManagement_Update(float delta);
void BSMusicManager_Update();
void TESAudio_DoUpdates();
bool Actor_IsPowerAttacking(Player* player);
void BGSAudioMonitors_Update(float a);
void Main_OnIdle_UpdatePathingAndNavMesh(Main* main, int a);
void GameVM_DispatchPostRenderCalls(void* a, float b);
void Script_RunDelayedScriptActionsOnReferences();
void TaskQueueInterface_ProcessQueues(void* a, float b, int c);
void BSFaceGenNiNode_UpdateAllChildrenMorphData(void* a, bool b);
void Script_ClearOptimizations();
void ScriptLocals_ClearOptimizations();
void bhkVisualDebugger_Step() throw();
void BSLightingShader_IncrementFrameID(void* a);

// src: PC_PDB_2019 0x140d38e60
void Main::OnIdle()
{
    UI* ui;

    bInMenuMode = BSTSingletonSDMBase_pinstanceS_26->menuMode > 0;
    bool running = !bInMenuMode && !bFreezeTime;
    if (bInMenuMode)
        Main_OnIdle_UpdateTimer(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        NVFlex_BeginFrame(appTimer_fDelta);

    BSResourceReloadManager_Update(BSTSingletonSDMBase_pinstanceS_286, Main_pObjectLOD);
    BSThreadStagesManager_Reset_void(BSTSingletonSDMBase_pinstanceS_266);

    if ((GetAsyncKeyState(9) & 0x8000) && (GetAsyncKeyState(0x12) & 0x8000))
        return;

    if (bInMenuMode)
        Main_StartOfFrameUpdate(this);
    if (!bInMenuMode && bFreezeTime && PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, 3))
        Main_OnIdle_UpdatePlayer(this);

    if (Main_bGameDataLoaded)
    {
        if (PositionPlayerJob_Run())
        {
            JobListManager_Reset();
            BSPrecomputedVisibility_MultiCellVisibilityData_Update(BSTSingletonSDMBase_pinstanceS_31, true);
            BSPrecomputedVisibility_MultiCellVisibilityData_TrySwapTomes(BSTSingletonSDMBase_pinstanceS_31);
        }
        else if (!Actor_IsOnFlyingMount(pPlayer_2))
        {
            if (bwaitingonfreezeframe)
            {
                if (bFreezeFrameTargetCopied)
                {
                    LoadingMenu_bSetToSpinnerOnly_S = true;
                    TES_ShowLoadingMenu(tes_2, 0, true, true);
                    IOManager_LoadQueuedPriority(pIOManager_2, 4);
                    TES_HideLoadingMenu(tes_2, 0, 0, -1.0f, true);
                    bwaitingonfreezeframe = false;
                    bFreezeFrameForced = false;
                }
            }
            else
            {
                Cell* cell = pPlayer_2->parentCell;
                if (cell && cell != plastchecked && !(cell->cellFlags & 1))
                {
                    if (!TESObjectCELL_HasLoadedCombinedObjects(cell) || (!BSPreCulledObjects_QTempDisabled() && !BSPrecomputedVisibility_MultiCellVisibilityData_IsCellVisibilityActive(BSTSingletonSDMBase_pinstanceS_31, cell->formID)))
                    {
                        bwaitingonfreezeframe = true;
                        bFreezeFrameForced = true;
                    }
                    plastchecked = cell;
                }
            }
        }
        BGSDynamicPersistenceManager_DemoteQueuedActors(BSTSingletonExplicit_pInstanceS);
        BGSSaveLoadManager_UpdateQueuedTasks(pSaveLoadManager_2);
        Main_UpdateComplexCount();
        PlayerCharacter_UpdateMainThread(pPlayer_2);
    }

    if (bEnableFileCaching_uValue_str)
    {
        if (!bInMenuMode
            || (!(ui = BSTSingletonSDMBase_pinstanceS_26, ui->GetMenuOpen(InterfaceStrings_QMapMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_26, ui->GetMenuOpen(InterfaceStrings_QLockpickingMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_26, ui->GetMenuOpen(InterfaceStrings_QRaceSexMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_26, ui->GetMenuOpen(InterfaceStrings_QStatsMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_26, ui->GetMenuOpen(InterfaceStrings_QMainMenu()))
             && !(ui = BSTSingletonSDMBase_pinstanceS_26, ui->GetMenuOpen(InterfaceStrings_QLoadingMenu()))))
        {
            long queuedTasks = pIOManager_2->queuedTaskCount;
            if (queuedTasks == 0)
            {
                if (bInMenuMode)
                    AppResourceCaching_Resume();
                else if (tes_2->unk58
                         && !(ui = BSTSingletonSDMBase_pinstanceS_26, ui->GetMenuOpen(InterfaceStrings_QDialogueMenu())))
                    AppResourceCaching_Resume();
                else
                    AppResourceCaching_Pause();
            }
            else
                AppResourceCaching_Pause();
        }
    }

    if (running)
        BSShaderManager_St_uiTextureTransformCurrentBuffer ^= 1;

    if (!bInMenuMode && !bFreezeTime)
    {
        ((void (*)(WorldRoot*, float))Main_spWorldRoot->vtbl[69])(Main_spWorldRoot, appTimer_fDelta);
        Calendar_Update(BSTSingletonSDMBase_pinstanceS_34, appTimer_fDelta);
        BGSImpactManager_CleanCollisionSoundHistory(BSTSingletonSDMBase_pinstanceS_79, appTimer_uiLastTime);
    }

    if (running)
    {
        AITimer_fLastTime = AITimer_fTimer;
        AITimer_fTimer = AITimer_fTimer + appTimer_fDelta;
        JobListManager_StartThreads();
    }

    if (Main_bGameSystemsShouldUpdate)
    {
        if (!BSPrecomputedVisibility_MultiCellVisibilityData_GetQueryLaunched(BSTSingletonSDMBase_pinstanceS_31))
            Main_LaunchVisibilityQueries(this);
        ui = BSTSingletonSDMBase_pinstanceS_26;
        if (!ui->GetMenuOpen(InterfaceStrings_QMapMenu()))
            Main_OnIdle_UpdateImageSpace(this, !bInMenuMode && !bFreezeTime);
    }

    ++Main_iFrameCounter;
    iHeadTrackingActorUpdateCount = 0;
    if (!bInMenuMode)
        ++BSFadeNode_iFadeCounter;
    BSShaderManager_UpdateTimers(bInMenuMode);

    if (!running)
    {
        if (Main_bGameSystemsShouldUpdate)
        {
            BGSStoryEventManager_ProcessEvents(BSTSingletonImplicit_BGSStoryEventManager_QInstance());
            BGSStoryTeller_FindQuestsForEventsAndUpdate(BSTSingletonSDMBase_pinstanceS_19, 0);
            GameVM_Update(BSTSingletonSDMBase_pinstanceS_45, 0.0f);
            GameVM_UpdateTasklets(BSTSingletonSDMBase_pinstanceS_45, 0.0f);
            CombatManager_UpdateMainThread(BSTSingletonSDMBase_pinstanceS_75, true);
            Actor_UpdateMagic(pPlayer_2, 0.0f);
            Main_OnIdle_UpdateIOManager(this);
        }
        BSInputDeviceManager_PollInputDevices(BSTSingletonSDMBase_pinstanceS_116, appTimer_fRealTimeDelta);
        Console_ProcessHotkeyManagerInput();
        GameUIModel_OnIdle_PollControls(BSTSingletonSDMBase_pinstanceS_172);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_120, BSTSingletonSDMBase_pinstanceS_85);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_120, BSTSingletonSDMBase_pinstanceS_111);
        GameUIModel_UpdateDataModels(BSTSingletonSDMBase_pinstanceS_172);
    }

    if (Main_bGameSystemsShouldUpdate)
        Main_OnIdle_ScaleLOD(this);
    if (!bInMenuMode && !bFreezeTime)
        ScreenSplatter_Update();
    ProcessLists_UpdateInterfaceTempEffects(BSTSingletonSDMBase_pinstanceS_15, appTimer_fDelta);
    if (bInMenuMode)
    {
        DeferredDeleter_Update();
        NiObjectGarbage_Update();
    }
    if (BSGraphics_gState_bCompiledShaderThisFrame)
    {
        BSGraphics_gState_bCompiledShaderThisFrame = false;
        SendHUDMessage_ShowHUDMessage("Hitched from shader compile", 0, true, true);
    }
    if (!bInMenuMode && !bFreezeTime && !UpdateCurrentGridCell_PlayerOnFlyingMount_void())
        TES_UpdateCurrentGridCell(tes_2, pPlayer_2->position, true, 0);

    BSThreadStagesManager_SetThreadStage(0);
    BSThreadStagesManager_SetThreadStage(1);
    if (BSTSingletonSDMBase_pinstanceS_48)
        BGSDecalManager_UpdateDecals(BSTSingletonSDMBase_pinstanceS_48);
    BSThreadStagesManager_SetThreadStage(2);

    RenderCamera* camera = Main_spWorldRoot->camera;
    camera->viewport[0] = BSShaderManager_kFramebufferViewport;
    camera->viewport[1] = BSShaderManager_kFramebufferViewport_m_right;
    camera->viewport[2] = BSShaderManager_kFramebufferViewport_m_top;
    camera->viewport[3] = BSShaderManager_kFramebufferViewport_m_bottom;

    if (Main_bGameSystemsShouldUpdate)
    {
        float scale = PlayerCamera_GetAdjustedWorldFOV(BSTSingletonSDMBase_pinstanceS_6);
        if (BSTSingletonSDMBase_pinstanceS_57->mode != 1)
        {
            BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(Main_spWorldRoot, scale, 0, 0, true);
            BSShaderManager_SetFOV(scale);
        }
    }

    if (JobListManager_CheckState(1))
    {
        if (Workshop_QEnabled())
            BSThreadStagesManager_WaitOnThreadStage(0, 3);
        BSThreadStagesManager_WaitOnThreadStage(0, 0);
    }

    Main_OnIdle_MultiBoundCulling(this);
    if (BSTSingletonSDMBase_pinstanceS_17)
        BSPlatform_BSBethesdaPlatform_Update(BSTSingletonSDMBase_pinstanceS_256);

    Main_OnIdle_UpdateHighActorsArraySorted(this, fMaxFocusShadowMapDistance_uValue_str > fMaxActorVegetationCollisionDistance_uValue_str ? fMaxFocusShadowMapDistance_uValue_str : fMaxActorVegetationCollisionDistance_uValue_str);
    Main_Swap(this);

    bool busy = JobListManager_CheckState(0);
    JobListManager_WaitForThreads();
    ScrapHeap_SetKeepPages(GetMemoryManager()->GetThreadScrapHeap());

    if (!busy)
    {
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_120, BSTSingletonSDMBase_pinstanceS_37);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_120, BSTSingletonSDMBase_pinstanceS_254);
        BSInputEventQueue_StartInputProcessing(BSTSingletonSDMBase_pinstanceS_120, BSTSingletonSDMBase_pinstanceS_26);
        PipboyManager_Update(BSTSingletonSDMBase_pinstanceS_76);
        PipboyCompanionService_Update();
        UI_ProcessMessages(BSTSingletonSDMBase_pinstanceS_26);
        UI_AdvanceMenus(BSTSingletonSDMBase_pinstanceS_26);
    }

    if (BSTSingletonSDMBase_pinstanceS_122)
    {
        PipboyCompanionService_SendDataUpdate(BSTSingletonSDMBase_pinstanceS_122);
        BSTSingletonSDMBase_pinstanceS_122->unk1ac = 0;
    }

    if (appMain_2->bFreezeNextFrame)
    {
        appMain_2->bFreezeNextFrame = false;
        appMain_2->bFreezeTime = true;
    }

    Console_ExecuteQueuedCommand();
    Main_OnIdle_UpdateVegetationCollisions(this);

    if ((!bInMenuMode || bInDialog) && !bFreezeTime)
        NVFlex_EndFrame();

    if (!running)
    {
        if (!bInMenuMode && !bFreezeTime)
        {
            float delta = appTimer_fDelta;
            EyeTrackingService_UpdateEyeTracking(delta);
            PendingHeadTrackQueue_Update(delta);
            NonMorphFaceManagement_Update(delta);
        }
        BSMusicManager_Update();
        TESAudio_DoUpdates();
        BGSAudioMonitors_Update((pPlayer_2 && Actor_IsPowerAttacking(pPlayer_2)) ? fAudioRumblePowerAttackAdj_uValue_str : 0.0f);
        if (Main_bGameSystemsShouldUpdate)
        {
            Main_OnIdle_UpdatePathingAndNavMesh(this, 0);
            GameVM_DispatchPostRenderCalls(BSTSingletonSDMBase_pinstanceS_45, 0.0f);
        }
        Script_RunDelayedScriptActionsOnReferences();
        TaskQueueInterface_ProcessQueues(TaskQueueInterface_pInstance, fTaskQueueBudgetMS_uValue_str * 0.5f, 8);
        ui = BSTSingletonSDMBase_pinstanceS_26;
        if (ui->GetMenuOpen(InterfaceStrings_QRaceSexMenu()))
            BSFaceGenNiNode_UpdateAllChildrenMorphData(((void* (*)(Player*))pPlayer_2->vtbl[129])(pPlayer_2), true);
    }

    ScrapHeap_ClearKeepPages(GetMemoryManager()->GetThreadScrapHeap());
    Script_ClearOptimizations();
    ScriptLocals_ClearOptimizations();

    if (!bFreezeTime)
    {
        ContextScope scope(7);
        bhkVisualDebugger_Step();
    }

    BSLightingShader_IncrementFrameID(BSLightingShader_pInstance);
}
}   // namespace ns_Main_OnIdle

// @f4 0x140d3c120
namespace ns_Main_LaunchVisibilityQueries {
// Main_LaunchVisibilityQueries: 201 bytes.
// src: reasoned name (unknown; placeholder accepted, flagged Q9)

extern "C" {
float PlayerCamera_GetAdjustedWorldFOV(void* self);
unsigned char UI_UseFreezeFrameMenuBackground(void* self);
unsigned char UI_UseFreezeFrameDuringGamePause(void* self);
void BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery(void* self, void* arg);
void BSShaderManager_SetFOV(float value);
unsigned char BSPreCulledObjects_QEnabled();
void BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(void* self, float value, unsigned char flag, void* ptr, unsigned char stackFlag);

extern void* BSTSingletonSDMBase_pinstanceS_6;
extern void* BSTSingletonSDMBase_pinstanceS_57;
extern void* Main_spWorldRoot;
extern void* pPlayer_2;
extern unsigned char bPauseMenuDrawOptimization_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_26;
extern unsigned char bFreezeFrameForced;
extern unsigned char bFreezeFrameTargetCopied;
extern void* BSTSingletonSDMBase_pinstanceS_31;
}

extern "C" void Main_LaunchVisibilityQueries() {
    float value = PlayerCamera_GetAdjustedWorldFOV(BSTSingletonSDMBase_pinstanceS_6);

    if (*(int*)((char*)BSTSingletonSDMBase_pinstanceS_57 + 0x40) != 1) {
        BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(Main_spWorldRoot, value, 0, (void*)0, 1);
        BSShaderManager_SetFOV(value);
    }

    if (!BSPreCulledObjects_QEnabled()) goto done;
    {
        void* obj = pPlayer_2;
        if (!obj) goto done;
        void** vtable = *(void***)obj;
        void* result = ((void* (*)(void*))vtable[0x460 / 8])(obj);
        if (!result) goto done;

        if (bPauseMenuDrawOptimization_uValue_str == 0) goto L83;
        if (UI_UseFreezeFrameMenuBackground(BSTSingletonSDMBase_pinstanceS_26)) goto L8c;
    L83:
        if (bFreezeFrameForced == 0) goto L95;
    L8c:
        if (bFreezeFrameTargetCopied != 0) goto done;
    L95:
        if (UI_UseFreezeFrameDuringGamePause(BSTSingletonSDMBase_pinstanceS_26)) goto done;
        BSPrecomputedVisibility_MultiCellVisibilityData_LaunchQuery(BSTSingletonSDMBase_pinstanceS_31, *(void**)((char*)Main_spWorldRoot + 0x140));
    }

done:
    return;
}
}   // namespace ns_Main_LaunchVisibilityQueries

// @f4 0x140d3c1f0
namespace ns_Main_ForceFileCacheCallback {
void* BSAudioManager_QInstance();
void BSAudioManager_KillAll(void*, int, int);

void Main_ForceFileCacheCallback(uint8_t value)
{
    if (value != 0) {
        BSAudioManager_KillAll(BSAudioManager_QInstance(), 0, 1000);
    }
}
}   // namespace ns_Main_ForceFileCacheCallback

// @f4 0x140d3c220
namespace ns_Main_DoBeforeNewOrLoad {
struct DoBeforeNewOrLoadCompletedEvent
{
	uint8_t unk00;
};

template <class E>
class BSTEventSource
{
public:
	void Notify(const E& arEvent);
};

namespace BSTGlobalEvent
{
	template <class E>
	class EventSource
	{
	public:
		EventSource* BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(void* apGlobalEventSink);  // constructor
		uint64_t unk00;
		uint64_t unk08;
		BSTEventSource<E> source;  // 10
	};
}

extern bool Main_bDoneNewOrLoad;  // started flag
struct SkyHolder { uint64_t unk00; void* pRoot; };
extern SkyHolder* Main_pSky;

class TES
{
public:
	void PreloadAddonNodes();
	void PreloadDefaultModels();
	void PreloadForms();
};
extern TES* tes_2;

class ProcessLists
{
public:
	void ChangeProcessLevelTempList();
	void ProcessInitPackageLocationsQueue();
};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;

class GameVM
{
public:
	void FinalizeScriptLoad();
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_45;

class Actor
{
public:
	virtual void Unk000();
	virtual void Unk001();
	virtual void Unk002();
	virtual void Unk003();
	virtual void Unk004();
	virtual void Unk005();
	virtual void Unk006();
	virtual void Unk007();
	virtual void Unk008();
	virtual void Unk009();
	virtual void Unk00A();
	virtual void Unk00B();
	virtual void Unk00C();
	virtual void Unk00D();
	virtual void Unk00E();
	virtual void Unk00F();
	virtual void Unk010();
	virtual void Unk011();
	virtual void Unk012();
	virtual void Unk013();
	virtual void Unk014();
	virtual void Unk015();
	virtual void Unk016();
	virtual void Unk017();
	virtual void Unk018();
	virtual void Unk019();
	virtual void Unk01A();
	virtual void Unk01B();
	virtual void Unk01C();
	virtual void Unk01D();
	virtual void Unk01E();
	virtual void Unk01F();
	virtual void Unk020();
	virtual void Unk021();
	virtual void Unk022();
	virtual void Unk023();
	virtual void Unk024();
	virtual void Unk025();
	virtual void Unk026();
	virtual void Unk027();
	virtual void Unk028();
	virtual void Unk029();
	virtual void Unk02A();
	virtual void Unk02B();
	virtual void Unk02C();
	virtual void Unk02D();
	virtual void Unk02E();
	virtual void Unk02F();
	virtual void Unk030();
	virtual void Unk031();
	virtual void Unk032();
	virtual void Unk033();
	virtual void Unk034();
	virtual void Unk035();
	virtual void Unk036();
	virtual void Unk037();
	virtual void Unk038();
	virtual void Unk039();
	virtual void Unk03A();
	virtual void Unk03B();
	virtual void Unk03C();
	virtual void Unk03D();
	virtual void Unk03E();
	virtual void Unk03F();
	virtual void Unk040();
	virtual void Unk041();
	virtual void Unk042();
	virtual void Unk043();
	virtual void Unk044();
	virtual void Unk045();
	virtual void Unk046();
	virtual void Unk047();
	virtual void Unk048();
	virtual void Unk049();
	virtual void Unk04A();
	virtual void Unk04B();
	virtual void Unk04C();
	virtual void Unk04D();
	virtual void Unk04E();
	virtual void Unk04F();
	virtual void Unk050();
	virtual void Unk051();
	virtual void Unk052();
	virtual void Unk053();
	virtual void Unk054();
	virtual void Unk055();
	virtual void Unk056();
	virtual void Unk057();
	virtual void Unk058();
	virtual void Unk059();
	virtual void Unk05A();
	virtual void Unk05B();
	virtual void Unk05C();
	virtual void Unk05D();
	virtual void Unk05E();
	virtual void Unk05F();
	virtual void Unk060();
	virtual void Unk061();
	virtual void Unk062();
	virtual void Unk063();
	virtual void Unk064();
	virtual void Unk065();
	virtual void Unk066();
	virtual void Unk067();
	virtual void Unk068();
	virtual void Unk069();
	virtual void Unk06A();
	virtual void Unk06B();
	virtual void Unk06C();
	virtual void Unk06D();
	virtual void Unk06E();
	virtual void Unk06F();
	virtual void Unk070();
	virtual void Unk071();
	virtual void Unk072();
	virtual void Unk073();
	virtual void Unk074();
	virtual void Unk075();
	virtual void Unk076();
	virtual void Unk077();
	virtual void Unk078();
	virtual void Unk079();
	virtual void Unk07A();
	virtual void Unk07B();
	virtual void Unk07C();
	virtual void Unk07D();
	virtual void Unk07E();
	virtual void Unk07F();
	virtual void Unk080();
	virtual void Unk081();
	virtual void Unk082();
	virtual void Unk083();
	virtual void Unk084();
	virtual void Unk085();
	virtual void Unk086();
	virtual void Unk087();
	virtual void Unk088();
	virtual void Unk089();
	virtual void Unk08A();
	virtual void Unk08B();
	virtual void Unk08C();
	virtual void Unk08D();
	virtual void Unk08E();
	virtual void Unk08F();
	virtual void Unk090();
	virtual void Unk091();
	virtual void Unk092();
	virtual void Unk093();
	virtual void Unk094();
	virtual void Unk095();
	virtual void Unk096();
	virtual void Unk097();
	virtual void Unk098();
	virtual void Unk099();
	virtual void Unk09A();
	virtual void Unk09B();
	virtual void Unk09C();
	virtual void Unk09D();
	virtual void Unk09E();
	virtual void Unk09F();
	virtual void Unk0A0();
	virtual void Unk0A1();
	virtual void Unk0A2();
	virtual void Unk0A3();
	virtual void Unk0A4();
	virtual void Unk0A5();
	virtual void Unk0A6();
	virtual void Unk0A7();
	virtual void Unk0A8();
	virtual void Unk0A9();
	virtual void Unk0AA();
	virtual void Unk0AB();
	virtual void Unk0AC();
	virtual void Unk0AD();
	virtual void Unk0AE();
	virtual void Unk0AF();
	virtual void Unk0B0();
	virtual void Unk0B1();
	virtual void Unk0B2();
	virtual void Unk0B3();
	virtual void Unk0B4();
	virtual void Unk0B5();
	virtual void Unk0B6();
	virtual void Unk0B7();
	virtual void Unk0B8();
	virtual void Unk0B9();
	virtual void Unk0BA();
	virtual void Unk0BB();
	virtual void Unk0BC();
	virtual void Unk0BD();
	virtual void Unk0BE();
	virtual void Unk0BF();
	virtual void Unk0C0();
	virtual void Unk0C1();
	virtual void Unk0C2();
	virtual void Unk0C3();
	virtual void Unk0C4();
	virtual void Unk0C5();
	virtual void Unk0C6();
	virtual void Unk0C7();
	virtual void Unk0C8();
	virtual void Unk0C9();
	virtual void Unk0CA();
	virtual void Unk0CB();
	virtual void Unk0CC();
	virtual void Unk0CD();
	virtual void Unk0CE();
	virtual void Unk0CF();
	virtual void Unk0D0();
	virtual void Unk0D1();
	virtual void Unk0D2();
	virtual void Unk0D3();
	virtual void Unk0D4();
	virtual void Unk0D5();
	virtual void Unk0D6();
	virtual void Unk0D7();
	virtual void Unk0D8();
	virtual void Unk0D9();
	virtual void Unk0DA();
	virtual void Unk0DB();
	virtual void Unk0DC();
	virtual void Unk0DD();
	virtual void Unk0DE();
	virtual void Unk0DF();
	virtual void Unk0E0();
	virtual void Unk0E1();
	virtual void Unk0E2();
	virtual void Unk0E3();
	virtual void Unk0E4();
	virtual void Unk0E5();
	virtual void Unk0E6();
	virtual void Unk0E7();
	virtual void Unk0E8();
	virtual void Unk0E9();
	virtual void Unk0EA();
	virtual void Unk0EB();
	virtual void Unk0EC();
	virtual void Unk0ED();
	virtual void Unk0EE();
	virtual void Unk0EF();
	virtual void Unk0F0();
	virtual void Unk0F1();
	virtual void Unk0F2();
	virtual void Unk0F3();
	virtual void Unk0F4();
	virtual void Unk0F5();
	virtual void Unk0F6();
	virtual void Unk0F7();
	virtual void Unk0F8();
	virtual void Unk0F9();
	virtual void Unk0FA();
	virtual void Unk0FB();
	virtual void Unk0FC();
	virtual void Unk0FD();
	virtual void Unk0FE();
	virtual void Unk0FF();
	virtual void Unk100();
	virtual void Unk101();
	virtual void Unk102();
	virtual void Unk103();
	virtual void Unk104();
	virtual void Unk105();
	virtual void Unk106();
	virtual void Unk107();
	virtual void Unk108();
	virtual void Unk109();
	virtual void Unk10A();
	virtual void Unk10B();
	virtual void Unk10C();
	virtual void FUN_869();  // 868
	void CastPermanentMagic(bool abForce, bool abRemoveOld);
};

class PlayerCharacter : public Actor
{
public:

	void ApplyDifficultyForNewGame();
};
extern PlayerCharacter* pPlayer_2;

extern BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>* BSTSingletonSDMBase_pinstanceS_174;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_73[];
extern char* BSTSingletonSDMBase_pinstanceS_8;

void InitGameDataThread_WaitFinished();

class Main
{
public:
	static void InitSky();
	static void DoBeforeNewOrLoad();
};

// src: PC_PDB_2019 0x140d3c220
void Main::DoBeforeNewOrLoad()
{
	if (Main_bDoneNewOrLoad)
		return;
	Main_bDoneNewOrLoad = true;
	InitGameDataThread_WaitFinished();
	if (!Main_pSky || !Main_pSky->pRoot)
		InitSky();
	tes_2->PreloadAddonNodes();
	tes_2->PreloadDefaultModels();
	tes_2->PreloadForms();
	BSTSingletonSDMBase_pinstanceS_15->ChangeProcessLevelTempList();
	BSTSingletonSDMBase_pinstanceS_15->ProcessInitPackageLocationsQueue();
	BSTSingletonSDMBase_pinstanceS_45->FinalizeScriptLoad();
	pPlayer_2->CastPermanentMagic(true, true);
	pPlayer_2->FUN_869();
	pPlayer_2->ApplyDifficultyForNewGame();
	DoBeforeNewOrLoadCompletedEvent kEvent = {};
	if (!BSTSingletonSDMBase_pinstanceS_174)
		BSTSingletonSDMBase_pinstanceS_174 = reinterpret_cast<BSTGlobalEvent::EventSource<DoBeforeNewOrLoadCompletedEvent>*>(BSTSingletonSDMOpStaticBuffer_cBuffer_73)->BSTGlobalEvent_EventSource_DoBeforeNewOrLoadCompletedEvent_ctor(BSTSingletonSDMBase_pinstanceS_8 + 0x10);
	BSTSingletonSDMBase_pinstanceS_174->source.Notify(kEvent);
}
}   // namespace ns_Main_DoBeforeNewOrLoad

// @f4 0x140d3c320
namespace ns_Main_StartLoadGameData {
void InitGameDataThread_Start();

void Main_StartLoadGameData(void)
{
    InitGameDataThread_Start();
    return;
}
}   // namespace ns_Main_StartLoadGameData

// @f4 0x140d3c330
namespace ns_Main_GetCanLoad {
extern "C" void* InitGameDataThread_pInstance;
extern "C" void* imp_WaitForSingleObject;
extern "C" void BSThread_Close(void* self);

extern "C" bool Main_GetCanLoad()
{
    bool result = false;
    void* obj = InitGameDataThread_pInstance;
    if (obj != nullptr) {
        typedef uint32_t(__stdcall* WaitFn)(void*, uint32_t);
        uint32_t r = reinterpret_cast<WaitFn>(imp_WaitForSingleObject)(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x50), 0);
        if (r == 0) {
            BSThread_Close(InitGameDataThread_pInstance);
        } else {
            result = true;
        }
    }
    return !result;
}
}   // namespace ns_Main_GetCanLoad

// @f4 0x140d3c5a0
namespace ns_Main_SetActive {
struct DebugOutput {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t enabled;
};

struct DebugHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34;
    uint8_t flag35;
};

extern uint8_t bAlwaysActive_uValue_str;
extern uint8_t bPauseOnAltTab_uValue_str;
extern DebugHolder* BSTSingletonSDMBase_pinstanceS_116;
extern void* BSTSingletonSDMBase_pinstanceS_37;
extern uint64_t appTimer_2;
extern uint64_t BSTimer_uiFrequency;
extern void* BSTSingletonSDMBase_pinstanceS_85;

void BSInputDeviceManager_ClearInputState(DebugHolder* holder);
void Rumble_PauseRumble();
void MenuControls_ForceResumeGame(void* context);
void MenuControls_ForcePauseGame(void* context);
void BSTimer_Enable(uint64_t* counter);
uint64_t BSTimer_GetHighPrecisionTime(uint64_t* counter);
void BSTimer_Update_u_int(uint64_t* counter, uint64_t value);
void BSTimer_Disable(uint64_t* counter);
void PlayerControls_ForceReleaseHeldStateHandlers(void* target);
void PlayerControls_SetupHeldStatesForForceRelease(void* target);

void Main_SetActive(DebugOutput* output, uint8_t value)
{
    uint8_t enable = bAlwaysActive_uValue_str != 0 ? 1 : value;

    if (BSTSingletonSDMBase_pinstanceS_116 != 0) {
        BSTSingletonSDMBase_pinstanceS_116->flag35 = enable;
        BSInputDeviceManager_ClearInputState(BSTSingletonSDMBase_pinstanceS_116);
    }
    Rumble_PauseRumble();

    if (bPauseOnAltTab_uValue_str != 0 && IsDebuggerPresent() != 1) {
        if (enable)
            MenuControls_ForceResumeGame(BSTSingletonSDMBase_pinstanceS_37);
        else
            MenuControls_ForcePauseGame(BSTSingletonSDMBase_pinstanceS_37);
    }

    if (enable) {
        BSTimer_Enable(&appTimer_2);
        uint64_t now = BSTimer_GetHighPrecisionTime(&appTimer_2);
        uint64_t elapsed = now - appTimer_2;
        BSTimer_Update_u_int(&appTimer_2, elapsed * 1000 / BSTimer_uiFrequency);
        if (BSTSingletonSDMBase_pinstanceS_85 != 0)
            PlayerControls_ForceReleaseHeldStateHandlers(BSTSingletonSDMBase_pinstanceS_85);
    } else {
        if (BSTSingletonSDMBase_pinstanceS_85 != 0)
            PlayerControls_SetupHeldStatesForForceRelease(BSTSingletonSDMBase_pinstanceS_85);
        BSTimer_Disable(&appTimer_2);
    }

    output->enabled = enable;
}
}   // namespace ns_Main_SetActive

// @f4 0x140d3c6b0
namespace ns_Main_WorldRootCamera {
extern "C" void* Main_spWorldRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_WorldRootCamera() { return ((Obj*)Main_spWorldRoot)->m_v; }
}   // namespace ns_Main_WorldRootCamera

// @f4 0x140d3c6d0
namespace ns_Main_MenuRootCamera {
extern "C" void* Main_spMenuRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_MenuRootCamera() { return ((Obj*)Main_spMenuRoot)->m_v; }
}   // namespace ns_Main_MenuRootCamera

// @f4 0x140d3c6f0
namespace ns_Main_MenuRootCamera3D {
extern "C" void* Main_sp3DMenuRoot;
struct Obj {
    char m_pad_0[0x140];
    void* m_v;
};

void* Main_MenuRootCamera3D() { return ((Obj*)Main_sp3DMenuRoot)->m_v; }
}   // namespace ns_Main_MenuRootCamera3D

// @f4 0x140d3c710
namespace ns_Main_FreeMenuRootNode {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* Main_spMenuRoot;

void Main_FreeMenuRootNode()
{
	RefCounted* pObject = Main_spMenuRoot;
	if (pObject)
	{
		Main_spMenuRoot = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_Main_FreeMenuRootNode

// @f4 0x140d3c740
namespace ns_Main_FreeMenuRootNode3D {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

extern RefCounted* Main_sp3DMenuRoot;

void Main_FreeMenuRootNode3D()
{
	RefCounted* pObject = Main_sp3DMenuRoot;
	if (pObject)
	{
		Main_sp3DMenuRoot = 0;
		if (_InterlockedDecrement(&pObject->iRefCount) == 0)
			pObject->DeleteThis();
	}
}
}   // namespace ns_Main_FreeMenuRootNode3D

// @f4 0x140d3c770
namespace ns_Main_CreateMenuRootNode {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t a, bool b);
extern "C" void* SceneGraph_ctor(void* self, const char* name, bool a, uint32_t b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* Main_spMenuRoot;
extern "C" const char string_819[];

struct RefCounted {
    void** vtbl;
    volatile long refCount;
};

extern "C" void Main_CreateMenuRootNode()
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* obj = static_cast<void*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x170, 0x10, true));
    if (obj != nullptr) {
        obj = SceneGraph_ctor(obj, string_819, true, 0);
    }
    void* old = Main_spMenuRoot;
    if (old != obj) {
        if (obj != nullptr) {
            _InterlockedIncrement(&static_cast<RefCounted*>(obj)->refCount);
        }
        Main_spMenuRoot = obj;
        if (old != nullptr) {
            RefCounted* rc = static_cast<RefCounted*>(old);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = rc->vtbl;
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_Main_CreateMenuRootNode

// @f4 0x140d3c810
#pragma push_macro("MemoryManager_140d3c810")
#pragma push_macro("SceneGraph_140d3c810")
namespace ns_Main_CreateMenuRootNode3D {
// addr: 0x140d3c810
// src: reasoned from PC_PDB_2019 0x140d3c810

#define MemoryManager_140d3c810 MemoryManager
#define SceneGraph_140d3c810 SceneGraph

class NiCamera;

class MemoryManager_140d3c810
{
public:
    static MemoryManager_140d3c810& GetSingleton();
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager_140d3c810 MemoryManager_Instance_cbuffer;

inline MemoryManager_140d3c810& MemoryManager_140d3c810::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        long l = _InterlockedDecrement(&refCount);
        if (l == 0)
            DeleteThis();
    }
    long refCount;
};

class SceneGraph_140d3c810 : public NiRefObject
{
public:
    static void* operator new(size_t auiSize)
    {
        return MemoryManager_140d3c810::GetSingleton().Allocate(auiSize, 0x10, true);
    }
    SceneGraph_140d3c810(const char* apName, bool abCreate, NiCamera* apCamera) throw();
    uint8_t unk[0x170 - 0x10];
};

class SceneGraphPtr
{
public:
    SceneGraphPtr& operator=(SceneGraph_140d3c810* apObject)
    {
        SceneGraph_140d3c810* old = pObject;
        if (old != apObject)
        {
            if (apObject)
                apObject->IncRef();
            pObject = apObject;
            if (old)
                old->DecRef();
        }
        return *this;
    }
    SceneGraph_140d3c810* pObject;
};

extern SceneGraphPtr Main_sp3DMenuRoot;

void Main_CreateMenuRootNode3D()
{
    Main_sp3DMenuRoot = new SceneGraph_140d3c810("3DMenu", false, 0);
}
}   // namespace ns_Main_CreateMenuRootNode3D
#pragma pop_macro("MemoryManager_140d3c810")
#pragma pop_macro("SceneGraph_140d3c810")

// @f4 0x140d3c8b0
namespace ns_Main_AddLoadedComplexSceneObject {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* ComplexWatchRefsA;
extern uint32_t ComplexWatchRefsA_iAllocSize;
extern uint8_t ComplexWatchRefsA_iSize;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* pBase, void* pFunctor, uint32_t capacity, uint32_t elemSize);

struct Functor {
    void* m_o0;
    void* m_o8;
};

struct RefObj {
    uint8_t m_o0[0x28];
    long m_o28;
};

void __fastcall Main_AddLoadedComplexSceneObject(RefObj* pItem) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = &ComplexWatchRefsA;
    uint32_t idx = BSTArrayBase_AddUninitialized(&ComplexWatchRefsA_iSize, &functor, ComplexWatchRefsA_iAllocSize, 8);
    if (idx != 0xFFFFFFFF) {
        RefObj** pDst = (RefObj**)ComplexWatchRefsA + idx;
        if (pDst) {
            *pDst = pItem;
            if (pItem) {
                _InterlockedIncrement(&pItem->m_o28);
            }
        }
    }
}
}   // namespace ns_Main_AddLoadedComplexSceneObject

// @f4 0x140d3c920
namespace ns_Main_UpdateComplexCount {
// addr: 0x140d3c920
// src: public symbol name, PC_PDB_2019 0x140d3c920
// Main::UpdateComplexCount

struct WatchData
{
    uint8_t pad[0x44];
    uint8_t ucType;     // 44
};

class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void* Unk140();     // 140

    uint8_t pad08[0xb8 - 0x08];
    WatchData* pData;     // b8
    uint8_t padC0[0x10a - 0xc0];
    uint8_t ucFlag;                 // 10a
};

class NiPointer
{
public:
    TESObjectREFR* m_pObject;
};

class RefArray
{
public:
    class iterator
    {
    public:
        iterator(RefArray& arArray, uint32_t auiIndex) : pItem(arArray.uiSize == 0 ? 0 : arArray.pData + auiIndex) {}
        ~iterator() {}

        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        NiPointer* operator->() const { return pItem; }

        NiPointer* pItem;
    };

    // BSTArray::Remove
    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uint32_t auiIndex, uint32_t auiCount);

    NiPointer* pData;     // 00
    uint32_t uiCapacity;            // 08
    uint32_t uiPad0C;               // 0c
    uint32_t uiSize;                // 10
};

extern "C" RefArray ComplexWatchRefsA;
extern "C" uint32_t Main_iSceneIsComplex;

class Main_140d3c920
{
public:
    static void Main_UpdateComplexCount();
};

void Main_140d3c920::Main_UpdateComplexCount()
{
    Main_iSceneIsComplex = 0;
    RefArray::iterator iter(ComplexWatchRefsA, 0);
    while (true && iter != RefArray::iterator(ComplexWatchRefsA, ComplexWatchRefsA.uiSize))
    {
        TESObjectREFR* pRef = iter->m_pObject;
        if (pRef && (pRef->Unk140() || iter->m_pObject->ucFlag == 1) && iter->m_pObject->pData)
        {
            if (iter->m_pObject->pData->ucType == 8)
                ++Main_iSceneIsComplex;
            ++iter;
        }
        else
        {
            uint32_t uiIndex = (uint32_t)(iter.pItem - ComplexWatchRefsA.pData);
            ComplexWatchRefsA.BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uiIndex, 1);
            iter = RefArray::iterator(ComplexWatchRefsA, uiIndex);
        }
    }
}
}   // namespace ns_Main_UpdateComplexCount

// @f4 0x140d3ca30
namespace ns_Main_GetCameraRootMultiBound {
char* DrawWorld_QGeometryListCullingProcess(void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* Main_GetCameraRootMultiBound(void* arg0)
{
    char* result1 = DrawWorld_QGeometryListCullingProcess(arg0);
    char* value2 = *reinterpret_cast<char**>((result1 + 0x150));
    char* value3 = *reinterpret_cast<char**>((value2 + 0x30));
    return value3;
}
}   // namespace ns_Main_GetCameraRootMultiBound

// @f4 0x140d3ca50
namespace ns_Main_GetCameraPortalGraphEntry {
struct UnkStruct {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
    uint64_t unk150;
};

extern "C" UnkStruct* DrawWorld_QGeometryListCullingProcess();

extern "C" uint64_t Main_GetCameraPortalGraphEntry()
{
    UnkStruct* ptr = DrawWorld_QGeometryListCullingProcess();
    return ptr->unk150;
}
}   // namespace ns_Main_GetCameraPortalGraphEntry

// @f4 0x140d3ca70
namespace ns_Main_IsRoomVisible {
class NiRTTI;

extern NiRTTI BSMultiBoundRoom_ms_RTTI;
extern NiRTTI BSPortalSharedNode_ms_RTTI;

struct PortalSide {
    uint8_t pad000[0x130];
    const void* frontRoom;
    const void* backRoom;

    const void* GetFrontRoom() const { return frontRoom; }
    const void* GetBackRoom() const { return backRoom; }
};

class NiNode {
public:
    virtual ~NiNode();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI() const;

    uint8_t pad008[0x150];
    PortalSide* portal;
};

class BSCompoundFrustum;

class BSPortalGraphEntry {
    friend class Main;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apKey) const;
};

struct ShadowSceneNode {
    uint8_t pad000[0x150];
    BSPortalGraphEntry* portalGraphEntry;
};

ShadowSceneNode* DrawWorld_QGeometryListCullingProcess();

class Main {
public:
    bool IsRoomVisible(NiNode* apRoom);
};

// src: PC_PDB_2019 0x140d3ca70
bool Main::IsRoomVisible(NiNode* apRoom) {
    bool visible = true;
    if (apRoom && (apRoom->GetRTTI() == &BSMultiBoundRoom_ms_RTTI || apRoom->GetRTTI() == &BSPortalSharedNode_ms_RTTI)) {
        BSPortalGraphEntry* entry = DrawWorld_QGeometryListCullingProcess()->portalGraphEntry;
        if (entry) {
            visible = entry->GetVisibilityFromMap(apRoom) != 0;
            if (!visible && apRoom->GetRTTI() == &BSPortalSharedNode_ms_RTTI) {
                visible = entry->GetVisibilityFromMap(apRoom->portal->GetFrontRoom()) != 0 ||
                          entry->GetVisibilityFromMap(apRoom->portal->GetBackRoom()) != 0;
            }
        }
    }
    return visible;
}
}   // namespace ns_Main_IsRoomVisible

// @f4 0x140d3cb80
namespace ns_Main_SaveGame {
// Does nothing (an empty override or callback).
void Main_SaveGame()
{
}
}   // namespace ns_Main_SaveGame

// @f4 0x140d3cb90
namespace ns_Main_LoadGame {
// Does nothing (an empty override or callback).
void Main_LoadGame()
{
}
}   // namespace ns_Main_LoadGame

// @f4 0x140d3cba0
namespace ns_Main_Revert {
// Does nothing (an empty override or callback).
void Main_Revert()
{
}
}   // namespace ns_Main_Revert

// @f4 0x140d3cbb0
namespace ns_Main_ProcessEvent {
class Main;

int Main_ProcessEvent(const Main*)
{
    return 0;
}
}   // namespace ns_Main_ProcessEvent

// @f4 0x140d3cbc0
namespace ns_Main_RequestDeferredLocalMapRender {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
void Main_RequestDeferredLocalMapRender(UnknownRecord* record, int value)
{
    record->unk20 = value;
}
}   // namespace ns_Main_RequestDeferredLocalMapRender

// @f4 0x140d3cbd0
namespace ns_Main_SendUptimeEvent {
// Does nothing (an empty override or callback).
void Main_SendUptimeEvent()
{
}
}   // namespace ns_Main_SendUptimeEvent

// @f4 0x140d3ce10
namespace ns_Main_Init_UI_Systems {
struct ServiceStorage;
struct Service;

extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t BSGraphics_gState_uiScreenHeight;
extern uint32_t BSGraphics_gState_uiScreenWidth;
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_52;
Service* BSScaleformManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_284;
Service* BSGFxEventBuffer_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_78;
Service* HelpMessageManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_116;
Service* BSInputDeviceManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_37;
Service* MenuControls_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_111;
Service* BSIdleInputWatcher_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_291;
Service* UI3DSceneManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_270;
Service* UIBlurManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_119;
Service* BackgroundScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_124;
Service* FlatScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_126;
Service* HUDScreenModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_121;
Service* FavoritesManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_257;
Service* HolotapeDataManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_40;
Service* PipboyDataManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_254;
Service* MenuCursor_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_39;
Service* MessageMenuManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_172;
Service* GameUIModel_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_255;
Service* LooksMenuEventHelper_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_85;
Service* PlayerControls_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_76;
Service* PipboyManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_286;
Service* BSResourceReloadManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_83;
Service* UISaveLoadManager_ctor(ServiceStorage* storage);
extern ServiceStorage BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer;
extern Service* BSTSingletonSDMBase_pinstanceS_221;
Service* MultiActivateManager_ctor(ServiceStorage* storage);

struct CompositeService {
    uintptr_t unknown;
    uint8_t first[16];
    uint8_t second[8];
    uint32_t setting;
    uint32_t reserved;
    uint8_t last[8];
};
extern CompositeService BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
extern CompositeService* BSTSingletonSDMBase_pinstanceS_38;

struct EmptyService {
    uintptr_t unknown;
    void* entry;
    uint32_t size;
    uint32_t reserved;
    bool active;
};
extern EmptyService BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer;
extern EmptyService* BSTSingletonSDMBase_pinstanceS_54;
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(void*);
void BSScaleformFileOpener_InitSDM();
void Interface3D_Renderer_InitSDM();
void UI3DSceneManager_CreateUICamera(Service*);
void Console_InitSDM();
void MenuCursor_SetCursorBounds(Service*, unsigned, unsigned, unsigned, unsigned);

class SavedThreadContext {
public:
    explicit SavedThreadContext(uint32_t context) : previous(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    void Restore() const { etMemContextS_2 = previous; }
private:
    uint32_t previous;
};

// src: initializes singleton services backed by static storage under a temporary thread context.
void InitializeStaticServices() {
    SavedThreadContext context(0x42);
    BSScaleformFileOpener_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_52)
        BSTSingletonSDMBase_pinstanceS_52 = BSScaleformManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSScaleformManager_QBuffer_cBuffer);
    Interface3D_Renderer_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_284)
        BSTSingletonSDMBase_pinstanceS_284 = BSGFxEventBuffer_ctor(&BSTSingletonSDMOpStaticBuffer_BSGFxEventBuffer_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_78)
        BSTSingletonSDMBase_pinstanceS_78 = HelpMessageManager_ctor(&BSTSingletonSDMOpStaticBuffer_HelpMessageManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_116)
        BSTSingletonSDMBase_pinstanceS_116 = BSInputDeviceManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputDeviceManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_37)
        BSTSingletonSDMBase_pinstanceS_37 = MenuControls_ctor(&BSTSingletonSDMOpStaticBuffer_MenuControls_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_111)
        BSTSingletonSDMBase_pinstanceS_111 = BSIdleInputWatcher_ctor(&BSTSingletonSDMOpStaticBuffer_BSIdleInputWatcher_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_291)
        BSTSingletonSDMBase_pinstanceS_291 = UI3DSceneManager_ctor(&BSTSingletonSDMOpStaticBuffer_UI3DSceneManager_QBuffer_cBuffer);
    UI3DSceneManager_CreateUICamera(BSTSingletonSDMBase_pinstanceS_291);
    if (!BSTSingletonSDMBase_pinstanceS_270)
        BSTSingletonSDMBase_pinstanceS_270 = UIBlurManager_ctor(&BSTSingletonSDMOpStaticBuffer_UIBlurManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_119)
        BSTSingletonSDMBase_pinstanceS_119 = BackgroundScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_BackgroundScreenModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_124)
        BSTSingletonSDMBase_pinstanceS_124 = FlatScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_FlatScreenModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_126)
        BSTSingletonSDMBase_pinstanceS_126 = HUDScreenModel_ctor(&BSTSingletonSDMOpStaticBuffer_HUDScreenModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_121)
        BSTSingletonSDMBase_pinstanceS_121 = FavoritesManager_ctor(&BSTSingletonSDMOpStaticBuffer_FavoritesManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_257)
        BSTSingletonSDMBase_pinstanceS_257 = HolotapeDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_HolotapeDataManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_40)
        BSTSingletonSDMBase_pinstanceS_40 = PipboyDataManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyDataManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_254)
        BSTSingletonSDMBase_pinstanceS_254 = MenuCursor_ctor(&BSTSingletonSDMOpStaticBuffer_MenuCursor_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_39)
        BSTSingletonSDMBase_pinstanceS_39 = MessageMenuManager_ctor(&BSTSingletonSDMOpStaticBuffer_MessageMenuManager_QBuffer_cBuffer);
    Console_InitSDM();
    if (!BSTSingletonSDMBase_pinstanceS_172)
        BSTSingletonSDMBase_pinstanceS_172 = GameUIModel_ctor(&BSTSingletonSDMOpStaticBuffer_GameUIModel_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_255)
        BSTSingletonSDMBase_pinstanceS_255 = LooksMenuEventHelper_ctor(&BSTSingletonSDMOpStaticBuffer_LooksMenuEventHelper_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_85)
        BSTSingletonSDMBase_pinstanceS_85 = PlayerControls_ctor(&BSTSingletonSDMOpStaticBuffer_PlayerControls_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_76)
        BSTSingletonSDMBase_pinstanceS_76 = PipboyManager_ctor(&BSTSingletonSDMOpStaticBuffer_PipboyManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_286)
        BSTSingletonSDMBase_pinstanceS_286 = BSResourceReloadManager_ctor(&BSTSingletonSDMOpStaticBuffer_BSResourceReloadManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_83)
        BSTSingletonSDMBase_pinstanceS_83 = UISaveLoadManager_ctor(&BSTSingletonSDMOpStaticBuffer_UISaveLoadManager_QBuffer_cBuffer);
    if (!BSTSingletonSDMBase_pinstanceS_38) {
        BSTSingletonSDMBase_pinstanceS_38 = &BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
        BSTArrayHeapAllocator_ctor(BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.first);
        BSTArrayBase_ctor(BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.second);
        BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.setting = BSUntypedPointerHandle_21_5_hNull;
        BSTValueEventSource_HUDSubtitleDisplayEvent_ctor(BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer.last);
        BSTSingletonSDMBase_pinstanceS_38 = &BSTSingletonSDMOpStaticBuffer_SubtitleManager_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_54) {
        BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer.entry = 0;
        BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer.size = 0;
        BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer.active = false;
        BSTSingletonSDMBase_pinstanceS_54 = &BSTSingletonSDMOpStaticBuffer_ConsoleLog_QBuffer_cBuffer;
    }
    if (!BSTSingletonSDMBase_pinstanceS_221)
        BSTSingletonSDMBase_pinstanceS_221 = MultiActivateManager_ctor(&BSTSingletonSDMOpStaticBuffer_MultiActivateManager_QBuffer_cBuffer);
    MenuCursor_SetCursorBounds(BSTSingletonSDMBase_pinstanceS_254, 0, 0, BSGraphics_gState_uiScreenWidth, BSGraphics_gState_uiScreenHeight);

    context.Restore();
}
}   // namespace ns_Main_Init_UI_Systems

// @f4 0x140d3f900
namespace ns_Main_InitPlayerStart {
struct NiPoint3
{
    float x;
    float y;
    float z;
};

class TESObjectCELL
{
public:
    uint8_t pad00[0x40];
    unsigned char cCellState;
    uint8_t pad41[0x87];
    void* unkc8;
};

struct GridCell
{
    TESObjectCELL* cell;
};

struct GridCellArray
{
};

struct TES
{
    uint8_t pad00[0x18];
    GridCellArray* gridCells;
    uint8_t pad20[0x38];
    TESObjectCELL* cell;
};

struct BGSDefaultObjectManager
{
    uint8_t pad00[0x6e0];
    TESObjectCELL* defaultCell;
};

struct PLAYER_TARGET_LOC
{
    void* unk00;
    void* unk08;
    void* unk10;
    NiPoint3 pos18;
    NiPoint3 pos24;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t unk4c;
    float unk50;
    uint32_t unk54;
    uint8_t unk58;
};

struct PlayerCharacter
{
    void RequestPositionPlayer(const PLAYER_TARGET_LOC& loc);
};

struct ScopedInventoryChangeMessageContext
{
    uint8_t data[8];
};

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t uGridsToLoad_uValue_str;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern TES* tes_2;
extern PlayerCharacter* pPlayer_2;
extern void* pIOManager_2;

BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void TES_LoadInterior(TES* tes, TESObjectCELL* cell, const NiPoint3* pos);
GridCell* GridCellArray_Get(GridCellArray* array, uint32_t a, uint32_t b);
void TESObjectCELL_GetCOCPlacementInfo(TESObjectCELL* cell, NiPoint3* pos, NiPoint3* rot, bool update);
void TESObjectCELL_AddReference_TESObjectREFR_bool(TESObjectCELL* cell, PlayerCharacter* player, bool a);
void TESObjectREFR_InitScripts(PlayerCharacter* player);
bool PositionPlayerJob_Run();
void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ScopedInventoryChangeMessageContext* ctx, bool a, bool b);
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ScopedInventoryChangeMessageContext* ctx);
void IOManager_LoadQueuedPriority(void* io, int priority);

namespace
{

// src: PC_PDB_2019 0x140d3f900
void Main_InitPlayerStart(TESObjectCELL* apStartCell)
{
    ScopedInventoryChangeMessageContext scopedMessageContext;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);

    NiPoint3 pos;
    pos.x = NiPoint3_ZERO_2;
    pos.y = NiPoint3_ZERO_y;
    pos.z = NiPoint3_ZERO_z;

    NiPoint3 rot;
    rot.x = NiPoint3_ZERO_2;
    rot.y = NiPoint3_ZERO_y;
    rot.z = NiPoint3_ZERO_z;

    TESObjectCELL* startloc = apStartCell;
    if (!startloc)
    {
        TES* tes = tes_2;
        startloc = tes->cell;
        if (!startloc)
        {
            uint32_t index = uGridsToLoad_uValue_str >> 1;
            startloc = GridCellArray_Get(tes->gridCells, index, index)->cell;
            if (!startloc)
                goto interior;
        }
    }

    TESObjectCELL_GetCOCPlacementInfo(startloc, &pos, &rot, true);
    if (!startloc)
        goto interior;

    if (startloc != BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().defaultCell)
    {
        PLAYER_TARGET_LOC loc;
        loc.unk50 = 0.0f;
        loc.unk54 = 0x100;
        loc.unk58 = 1;
        loc.unk10 = nullptr;
        loc.unk00 = nullptr;
        loc.unk08 = nullptr;
        loc.unk30 = 0;
        loc.unk38 = 0;
        loc.unk40 = 0;
        loc.unk48 = BSUntypedPointerHandle_21_5_hNull;
        loc.unk4c = BSUntypedPointerHandle_21_5_hNull;
        loc.pos24.x = rot.x;
        loc.pos24.y = rot.y;
        loc.pos24.z = rot.z;
        loc.pos18.x = pos.x;
        loc.pos18.y = pos.y;
        loc.pos18.z = pos.z;

        unsigned char flags = startloc->cCellState;
        if (flags & 1)
            loc.unk00 = nullptr;
        else
            loc.unk00 = startloc->unkc8;
        if (flags & 1)
            loc.unk08 = startloc;
        else
            loc.unk08 = nullptr;

        pPlayer_2->RequestPositionPlayer(loc);
        PositionPlayerJob_Run();
        goto finish;
    }

interior:
    if (!startloc)
    {
        startloc = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().defaultCell;
        if (!startloc)
            goto finish;
    }
    if ((startloc->cCellState & 1) == 0)
        goto finish;

    TES_LoadInterior(tes_2, startloc, &pos);
    TESObjectCELL_AddReference_TESObjectREFR_bool(startloc, pPlayer_2, false);
    IOManager_LoadQueuedPriority(pIOManager_2, 5);

finish:
    TESObjectREFR_InitScripts(pPlayer_2);
    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}

}
}   // namespace ns_Main_InitPlayerStart

// @f4 0x140d3faf0
namespace ns_Main_InitCompanion {
extern uint8_t bPipboyCompanionEnabled_uValue_str;
extern void* BSTSingletonSDMBase_pinstanceS_122;
extern void* BSTSingletonSDMBase_pinstanceS_283;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();
void BSSocket_InitSDM();

void Main_InitCompanion()
{
    if (bPipboyCompanionEnabled_uValue_str != 0) {
        BSSocket_InitSDM();
        if (bPipboyCompanionEnabled_uValue_str != 0) {
            if (BSTSingletonSDMBase_pinstanceS_283 == 0) {
                BSCompanionAutodiscover_InitSDM();
            }
            if (BSTSingletonSDMBase_pinstanceS_122 == 0) {
                PipboyCompanionService_InitSDM();
                return;
            }
        }
    }
}
}   // namespace ns_Main_InitCompanion

// @f4 0x140d3fb40
namespace ns_Main_InitCompanionServices {
extern void* BSTSingletonSDMBase_pinstanceS_122;
extern void* BSTSingletonSDMBase_pinstanceS_283;

void PipboyCompanionService_InitSDM();
void BSCompanionAutodiscover_InitSDM();

void Main_InitCompanionServices()
{
    if (BSTSingletonSDMBase_pinstanceS_283 == 0) {
        BSCompanionAutodiscover_InitSDM();
    }
    if (BSTSingletonSDMBase_pinstanceS_122 == 0) {
        PipboyCompanionService_InitSDM();
    }
}
}   // namespace ns_Main_InitCompanionServices

// @f4 0x140d3fb80
namespace ns_Main_ShutdownCompanionServices {
extern void* BSTSingletonSDMBase_pinstanceS_122;
extern void* BSTSingletonSDMBase_pinstanceS_283;

void PipboyCompanionService_KillSDM();
void BSCompanionAutodiscover_KillSDM();
void BSSocket_KillSDM();

void Main_ShutdownCompanionServices()
{
    if (BSTSingletonSDMBase_pinstanceS_283 != 0) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (BSTSingletonSDMBase_pinstanceS_122 != 0) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace ns_Main_ShutdownCompanionServices

// @f4 0x140d3fbc0
namespace ns_Main_OnCompanionEnabledSettingChanged {
extern "C" void BSCompanionAutodiscover_KillSDM();
extern "C" void BSSocket_KillSDM();
extern "C" void PipboyCompanionService_KillSDM();
extern "C" void* BSTSingletonSDMBase_pinstanceS_283;
extern "C" void* BSTSingletonSDMBase_pinstanceS_122;

extern "C" void Main_OnCompanionEnabledSettingChanged(void* self)
{
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(self) + 8) != 0) {
        return;
    }
    if (BSTSingletonSDMBase_pinstanceS_283 != nullptr) {
        BSCompanionAutodiscover_KillSDM();
    }
    if (BSTSingletonSDMBase_pinstanceS_122 != nullptr) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
}
}   // namespace ns_Main_OnCompanionEnabledSettingChanged

// @f4 0x140d3fc00
namespace ns_InitTESThread_ThreadProc {
void Main_InitTES(char*, char*);
void BSThread_Exit(char*, uint32_t);
void BSGraphics_Renderer_SetContext(char*, uint32_t);
extern char BSGraphics_gRenderer[];
extern char* appMain_2;
extern char* Main_spWorldRoot;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t InitTESThread_ThreadProc(char* arg0)
{
    BSGraphics_Renderer_SetContext(BSGraphics_gRenderer, 0);
    char* value2 = Main_spWorldRoot;
    char* value3 = appMain_2;
    Main_InitTES(value3, value2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x48)) = 0x0;
    BSThread_Exit(arg0, 0);
    return 0;
}
}   // namespace ns_InitTESThread_ThreadProc

// @f4 0x140d3fc50
namespace ns_InitTESThread_WaitFinished {
extern bool RecordRawInputFlag;

struct MessagePump {
    void InitTESThread_WaitFinished();

    uint8_t unk00[0x48];
    volatile bool running;
};

// Pumps window messages while the pump is running.
void MessagePump::InitTESThread_WaitFinished() {
    while (running) {
        Sleep(0);
        MSG message;
        memset(&message, 0, sizeof(message));
        RecordRawInputFlag = false;
        while (PeekMessageA(&message, 0, 0, 0, PM_REMOVE)) {
            TranslateMessage(&message);
            DispatchMessageA(&message);
        }
        RecordRawInputFlag = true;
    }
}
}   // namespace ns_InitTESThread_WaitFinished

// @f4 0x140d3fd10
namespace ns_ShutdownModelLoaderAndIOManager {
// ShutdownModelLoaderAndIOManager  // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_14; // ModelLoader singleton instance  // src: PDB 1.10.155
extern unsigned __int64 pIOManager_2; // IOManager instance  // src: PDB 1.10.155

void ModelLoader_Shutdown(unsigned __int64); // ModelLoader::Shutdown
void IOManager_Shutdown(unsigned __int64); // IOManager::Shutdown
void IOManager_Pause(unsigned __int64); // IOManager::Pause

void ShutdownModelLoaderAndIOManager()
{
    unsigned __int64 ioManager = pIOManager_2;
    if (ioManager != 0)
    {
        IOManager_Pause(ioManager);
        ioManager = pIOManager_2;
    }

    unsigned __int64 modelLoader = BSTSingletonSDMBase_pinstanceS_14;
    if (modelLoader != 0)
    {
        ModelLoader_Shutdown(modelLoader);
        ioManager = pIOManager_2;
    }

    if (ioManager != 0)
        IOManager_Shutdown(ioManager);
}
}   // namespace ns_ShutdownModelLoaderAndIOManager

// @f4 0x140d3fd60
namespace ns_SystemUtilityEventNotificationCallback {
class Main {
public:
    char mainState[0x1d3];
    bool bSignOutPending;
};
class BSSystemUtility {
public:
    enum EVENT_NOTIFICATION { SignOut, FocusChanged, UserChanged, NativeUIOpen = 5, NativeUIClosed, Shutdown, Constrained, Unconstrained };
    char platformState[0xbc];
    bool bLostFocus;
    char userState[0xe4-0xbd];
    bool UserEngaged;
    static BSSystemUtility &QInstance();
    bool GetUserSignedIn() const;
    bool IsEngagedUserSignedOut() const { return UserEngaged && !GetUserSignedIn(); }
};
namespace InterfaceStrings {
    const BSFixedString &QMainMenu();
    const BSFixedString &QPauseMenu();
    const BSFixedString &QConsoleNativeUIMenu();
    const BSFixedString &QLoadingMenu();
}
class UI {public: bool GetMenuOpen(const BSFixedString &);};
enum UI_MESSAGE_TYPE { Open=1, Close=3, UpdateMenu=6 };
class UIMessageQueue { public: void AddMessage(const BSFixedString &,UI_MESSAGE_TYPE); };
class BSUIMessageData {
public:
    static void SendUIStringBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &,bool);
    static void SendUIBoolMessage(const BSFixedString &,UI_MESSAGE_TYPE,bool);
    static void SendUIStringMessage(const BSFixedString &,UI_MESSAGE_TYPE,const BSFixedString &);
};
class BGSSaveLoadManager {
public:
    enum QUEUED_TASK { SaveOnSignOut=1 };
    void QueueSaveLoadTask(QUEUED_TASK);
};
class MenuControls {public: void ForcePauseGame(); void ForceResumeGame();};
class IOManager { public: char ioState[0x1438]; bool bTasksPaused; void Resume(); };
class BSAudioManager { public: void Shutdown(); };
class BSAudio : public BSAudioManager {};
class BSAwardsSystemUtility {
public:
    virtual ~BSAwardsSystemUtility();
    virtual void Initialize();
    virtual void Update();
    virtual void Shutdown();
};
class BSSaveDataSystemUtility {
public:
    static BSSaveDataSystemUtility &QInstance();
    bool ValidateUser();
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSThreadStagesManager { public: ~BSThreadStagesManager(); };
class BSTaskletManager {
public:
    static BSTaskletManager &QInstance();
    virtual ~BSTaskletManager();
    virtual void Initialize();
    virtual void Shutdown();
};
class BSBatchRenderer { public: static void KillSDM(); };
class BGSMoviePlayer { public: static void Destroy(); };
namespace JobListManager { void Kill(); }
namespace HavokSystem { void Kill(); }
namespace BSResource { void UnmountGlobalLocations(); }
namespace BSPlatform { class BSBethesdaPlatform {public: void HandleAppConstrained(bool);}; }
extern void AppResourceCaching_Exit();
extern BSAudio &BSAudioManager_QInstance();
extern BSAwardsSystemUtility &BSAwardsSystemUtility_QInstance();
extern void ShutdownModelLoaderAndIOManager();
extern Main *appMain_2;
extern UI *BSTSingletonSDMBase_pinstanceS_26;
extern BGSSaveLoadManager *pSaveLoadManager_2;
extern MenuControls *BSTSingletonSDMBase_pinstanceS_37;
extern UIMessageQueue *BSTSingletonSDMBase_pinstanceS_35;
extern bool Main_bSaveDataMenuPauseActive, bPauseOnAltTab_uValue_str;
extern IOManager *pIOManager_2;
extern BSThreadStagesManager *BSTSingletonSDMBase_pinstanceS_266;
extern const BSFixedString MainMenu_UserSignEventFS,MainMenu_RefreshUserNameAndIconFS;
extern BSPlatform::BSBethesdaPlatform *BSTSingletonSDMBase_pinstanceS_256;

// src: PC_PDB_2019 0x140d3fd60
void SystemUtilityEventNotificationCallback(BSSystemUtility::EVENT_NOTIFICATION aeEventNotification) {
    switch (aeEventNotification) {
    case BSSystemUtility::SignOut: {
        appMain_2->bSignOutPending = true;
        UI *ui = BSTSingletonSDMBase_pinstanceS_26;
        if (!ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            pSaveLoadManager_2->QueueSaveLoadTask(BGSSaveLoadManager::SaveOnSignOut);
            ui = BSTSingletonSDMBase_pinstanceS_26;
            if (!ui->GetMenuOpen(InterfaceStrings::QPauseMenu()))
                BSTSingletonSDMBase_pinstanceS_37->ForcePauseGame();
        }
        break;
    }
    case BSSystemUtility::FocusChanged:
        if (BSSystemUtility::QInstance().bLostFocus) break;
    case BSSystemUtility::UserChanged: {
        UI *ui = BSTSingletonSDMBase_pinstanceS_26;
        if (ui->GetMenuOpen(InterfaceStrings::QMainMenu())) {
            BSUIMessageData::SendUIStringBoolMessage(InterfaceStrings::QMainMenu(),UpdateMenu,MainMenu_UserSignEventFS,
                                                     BSSystemUtility::QInstance().GetUserSignedIn());
        } else if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            BSUIMessageData::SendUIBoolMessage(InterfaceStrings::QPauseMenu(),UpdateMenu,false);
        }
        break;
    }
    case BSSystemUtility::NativeUIOpen:
        if (UIMessageQueue *queue=BSTSingletonSDMBase_pinstanceS_35) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Open);
        break;
    case BSSystemUtility::NativeUIClosed:
        if (!Main_bSaveDataMenuPauseActive) {
            if (UIMessageQueue *queue=BSTSingletonSDMBase_pinstanceS_35) queue->AddMessage(InterfaceStrings::QConsoleNativeUIMenu(),Close);
        }
        break;
    case BSSystemUtility::Shutdown:
        AppResourceCaching_Exit();
        BGSMoviePlayer::Destroy();
        while (pIOManager_2 && pIOManager_2->bTasksPaused) pIOManager_2->Resume();
        BSAudioManager_QInstance().Shutdown();
        BSAwardsSystemUtility_QInstance().Shutdown();
        BSSaveDataSystemUtility::QInstance().Shutdown();
        JobListManager::Kill();
        if (BSTSingletonSDMBase_pinstanceS_266) {
            BSTSingletonSDMBase_pinstanceS_266->~BSThreadStagesManager();
            BSTSingletonSDMBase_pinstanceS_266 = 0;
        }
        ShutdownModelLoaderAndIOManager();
        HavokSystem::Kill();
        BSTaskletManager::QInstance().Shutdown();
        BSBatchRenderer::KillSDM();
        BSResource::UnmountGlobalLocations();
        break;
    case BSSystemUtility::Unconstrained:
        if (BSSystemUtility::QInstance().IsEngagedUserSignedOut()) {
            UI *ui = BSTSingletonSDMBase_pinstanceS_26;
            if (!ui->GetMenuOpen(InterfaceStrings::QLoadingMenu()))
                BSSaveDataSystemUtility::QInstance().ValidateUser();
        }
        if (BSSystemUtility::QInstance().GetUserSignedIn()) {
            UI *ui = BSTSingletonSDMBase_pinstanceS_26;
            if (ui->GetMenuOpen(InterfaceStrings::QMainMenu()))
                BSUIMessageData::SendUIStringMessage(InterfaceStrings::QMainMenu(),UpdateMenu,MainMenu_RefreshUserNameAndIconFS);
            if (bPauseOnAltTab_uValue_str) BSTSingletonSDMBase_pinstanceS_37->ForceResumeGame();
            BSTSingletonSDMBase_pinstanceS_256->HandleAppConstrained(false);
        }
        break;
    case BSSystemUtility::Constrained:
        if (bPauseOnAltTab_uValue_str) BSTSingletonSDMBase_pinstanceS_37->ForcePauseGame();
        BSTSingletonSDMBase_pinstanceS_256->HandleAppConstrained(true);
        break;
    }
}
}   // namespace ns_SystemUtilityEventNotificationCallback

// @f4 0x140d52190
namespace ns_SettingT_RegSettingCollection_QCollection {
extern void* SettingT_RegSettingCollection_pCollection;
void SettingT_RegSettingCollection_InitCollection();

void* SettingT_RegSettingCollection_QCollection()
{
    SettingT_RegSettingCollection_InitCollection();
    return SettingT_RegSettingCollection_pCollection;
}
}   // namespace ns_SettingT_RegSettingCollection_QCollection

// @f4 0x140d52290
namespace ns_BSTSingletonImplicit_StageEventSource_QInstance {
// src: PC_PDB_2019 0x140d52290

extern uint32_t BSTSingletonImplicit_StageEventSource_QInstance_initBarrier;
extern uint32_t BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard;
extern uint8_t atexit_BSTSingletonImplicit_instance_Main;

namespace {
struct StageEventSource {
    union { volatile uint32_t m_src[2]; volatile uint64_t m_srcQ; };
    BSTArrayHeapAllocator m_allocator1;
    BSTArrayBase m_array1;
    BSTArrayHeapAllocator m_allocator2;
    BSTArrayBase m_array2;
    BSTArrayHeapAllocator m_allocator3;
    BSTArrayBase m_array3;
    uint32_t m_pad;
    uint8_t m_bRegistered;
};
}

extern StageEventSource BSTSingletonImplicit_StageEventSource_QInstance_instance_src;

void BSTArrayHeapAllocator_ctor(void* array);
void BSTArrayBase_ctor(void* array);
void atexit_atonexit(void* context);

uint32_t* BSTSingletonImplicit_StageEventSource_QInstance()
{
    uint32_t state = BSTSingletonImplicit_StageEventSource_QInstance_initBarrier;
    if (state != 2)
    {
        state = (uint32_t)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_StageEventSource_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            for (;;)
            {
                if (spinCount < 10000)
                {
                    ++spinCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uint32_t observed = BSTSingletonImplicit_StageEventSource_QInstance_initBarrier;
                state = observed;
                if (observed != 1)
                    break;
            }
        }
    }

    if ((BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard & 1) == 0)
    {
        uint32_t flags = BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard | 1;
        BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_src[0] = 0;
        void* alloc1 = &BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator1;
        BSTSingletonImplicit_StageEventSource_QInstance_local_static_guard = flags;
        BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_src[1] = 0;
        uint64_t source = BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_srcQ;
        (void)source;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator1);
        BSTArrayBase_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_array1);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator2);
        BSTArrayBase_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_array2);
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_allocator3);
        BSTArrayBase_ctor(&BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_array3);
        BSTSingletonImplicit_StageEventSource_QInstance_instance_src.m_bRegistered = 0;
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_Main);
    }

    uint32_t* result = (uint32_t*)&BSTSingletonImplicit_StageEventSource_QInstance_instance_src;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_StageEventSource_QInstance_initBarrier = 2;
    }
    return result;
}
}   // namespace ns_BSTSingletonImplicit_StageEventSource_QInstance

// @f4 0x140d527a0
namespace ns_BSTEventSource_BGSFootstepEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BGSFootstepEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_RegisterSink

// @f4 0x140d52950
namespace ns_BSTEventSource_MainStatus_StageEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MainStatus_StageEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MainStatus_StageEvent_RegisterSink

// @f4 0x140d52b00
namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_HUDSubtitleDisplayEvent_RegisterSink

// @f4 0x140d52cf0
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140d52d50
namespace ns_BSTArray_RemoveFast_Main {
void BSTArray_RemoveFast_Main(void* storage, uint32_t first, uint32_t count)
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
}   // namespace ns_BSTArray_RemoveFast_Main

// @f4 0x140d52db0
namespace ns_BSTObjectArena_RemoveHeadPage_Main {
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
void BSTObjectArena_RemoveHeadPage_Main(NodeQueue* queue, bool release)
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
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Main

// @f4 0x140d52e30
namespace ns_BSTObjectArena_RemoveHeadPage_Main_2 {
struct Node
{
    uint8_t unknown000[0x80];
    Node* parent;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    Node* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_Main_2(Object* object, bool removeNow)
{
    Node** headLink = &object->head;
    Node* head = *headLink;
    Node* parent = head->parent;
    if (head == object->tail)
    {
        object->headLink = headLink;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, head);
        *headLink = parent;
    }
    else
    {
        Node* stored = object->unknown020;
        head->parent = stored;
        Node* previousHead = *headLink;
        *headLink = parent;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Main_2

// @f4 0x140d52eb0
namespace ns_BSTObjectArena_Reserve_Main {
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

void** BSTObjectArena_Reserve_Main(BlockPool* pool)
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
}   // namespace ns_BSTObjectArena_Reserve_Main

// @f4 0x140d52f40
namespace ns_BSTObjectArena_Reserve_Main_2 {
// One 32-entry block of a ChunkedQueue.
struct ChunkedQueueBlock {
    uint32_t items[32];
    ChunkedQueueBlock* next;
};

// The block allocator at the start of the queue.
struct ChunkedQueueAllocator {
    void* BSTObjectArenaScrapAlloc_Allocate(size_t size);

    char unknown00[0x10];
};

// A queue of 4-byte entries stored in linked fixed-size blocks, with a free list of recycled blocks.
struct ChunkedQueue {
    ChunkedQueueAllocator allocator;
    ChunkedQueueBlock** tailLink;
    ChunkedQueueBlock* writeBlock;
    ChunkedQueueBlock* freeBlocks;
    uint32_t* writePos;
    ChunkedQueueBlock* headBlock;
    uint32_t count;

    uint32_t* AddEntry();
};

// src: reasoned name (reserves the next entry, starting a new block when the current one is full)
uint32_t* ChunkedQueue::AddEntry()
{
    if (!writeBlock || writePos == writeBlock->items + 32) {
        ChunkedQueueBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<ChunkedQueueBlock*>(allocator.BSTObjectArenaScrapAlloc_Allocate(sizeof(ChunkedQueueBlock)));
        }
        if (block) {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        writeBlock = block;
        writePos = block->items;
        if (!headBlock)
            headBlock = block;
    }
    ++count;
    return writePos++;
}
}   // namespace ns_BSTObjectArena_Reserve_Main_2
