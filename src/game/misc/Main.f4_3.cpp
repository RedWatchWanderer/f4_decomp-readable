// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdlib.h>
#include <string.h>

// @f4 0x140d36e50
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Main_Shutdown {
#define BSTARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void __stdcall CoUninitialize();

class VBase {
public:
    virtual ~VBase() {}
};

class MainInstance : public VBase {
public:
    uint8_t pad_08[0x20];
    bool bActive;
};

class TESInstance : public VBase {
public:
    uint8_t pad_08[0x90];
    void* pField98;
};

class VSlot2 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
};

class VSlot3 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

class SimpleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~SimpleArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class ArraySingleton {
public:
    void* pUnk00;
    SimpleArray items;
};

class INIPrefAccess : public SettingT<INIPrefSettingCollection> {
public:
    static __forceinline void WritePrefs() {
        InitCollection();
        INIPrefSettingCollection* pSrc = pCollection;
        InitCollection();
        const char* pName = pSrc->pSettingFile;
        INIPrefSettingCollection* pDst = pCollection;
        if (pName) {
            if (pName != pDst->pSettingFile)
                strcpy_s(pDst->pSettingFile, 0x104, pName);
        } else {
            pDst->pSettingFile[0] = 0;
        }
        if (pDst->Open(true)) {
            static_cast<INIPrefAccess*>(static_cast<void*>(pDst));
            // WriteSettings is protected on SettingCollection; call via helper
            WriteProtected(pDst);
            pDst->Close();
        }
    }
    struct CollectionAccess : public SettingCollection<Setting> {
        static __forceinline void CallWrite(SettingCollection<Setting>* p) {
            static_cast<CollectionAccess*>(p)->WriteSettings();
        }
    };
    static __forceinline void WriteProtected(SettingCollection<Setting>* p) {
        CollectionAccess::CallWrite(p);
    }
};

class GameSettingAccess : public SettingT<GameSettingCollection> {
public:
    static __forceinline void ClearSettings() {
        InitCollection();
        pCollection->Clear();
    }
};

static __forceinline void ReleaseNiRef(NiRefObject*& apPtr) {
    NiRefObject* p = apPtr;
    if (p) {
        apPtr = 0;
        p->DecRefCount();
    }
}

struct ScopedMemContext {
    uint32_t uiPrev;
    __forceinline ScopedMemContext(uint32_t auiCtx) { uiPrev = etMemContextS_2; etMemContextS_2 = auiCtx; }
    __forceinline ~ScopedMemContext() { etMemContextS_2 = uiPrev; }
};

class Main {
public:
    static void Shutdown();
};

extern MainInstance* appMain_2;
extern void* BSTSingletonSDMBase_pinstanceS_283;
extern void* BSTSingletonSDMBase_pinstanceS_122;
extern void* pIOManager_2;
extern void* BSTSingletonSDMBase_pinstanceS_14;
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern uint8_t BSPathManager_QInstance_instance;
extern "C" void atexit_BSPathManager_QInstance_instance();
extern void* BSTSingletonSDMBase_pinstanceS_55;
extern uint8_t TaskQueueInterface_bActive;
extern void* BSTSingletonSDMBase_pinstanceS_110;
extern VBase* BSTSingletonSDMBase_pinstanceS_57;
extern VBase* BSTSingletonSDMBase_pinstanceS_7;
extern void* BSTSingletonSDMBase_pinstanceS_42;
extern void* BSTSingletonSDMBase_pinstanceS_262;
extern ArraySingleton* BSTSingletonSDMBase_pinstanceS_264;
extern VBase* BSTSingletonSDMBase_pinstanceS_15;
extern NiRefObject* Main_spMenuRoot;
extern NiRefObject* Main_sp3DMenuRoot;
extern TESInstance* tes_2;
extern VBase* Sky_pInstance;
extern VBase* BSTSingletonSDMBase_pinstanceS_44;
extern NiRefObject* BSParticleSystemManager_spInstance;
extern VBase* BSTSingletonSDMBase_pinstanceS_45;
extern VBase* BSTSingletonSDMBase_pinstanceS_3;
extern VBase* BSTSingletonSDMBase_pinstanceS_115;
extern ArraySingleton* BSTSingletonSDMBase_pinstanceS_261;
extern void* BSTSingletonSDMBase_pinstanceS_49;
extern void* BSTSingletonSDMBase_pinstanceS_48;
extern void* BSTSingletonSDMBase_pinstanceS_50;
extern void* BSTSingletonSDMBase_pinstanceS_34;
extern void* BSTSingletonSDMBase_pinstanceS_267;
extern VBase* BSTSingletonSDMBase_pinstanceS_289;
extern VBase* BSTSingletonSDMBase_pinstanceS_285;
extern void* BSTSingletonSDMBase_pinstanceS_268;
extern void* BSTSingletonSDMBase_pinstanceS_290;
extern VBase* BSTSingletonSDMBase_pinstanceS_265;
extern void* BSTSingletonSDMBase_pinstanceS_41;
extern void* BSTSingletonSDMBase_pinstanceS_24;
extern void* BSTSingletonSDMBase_pinstanceS_75;
extern void* BSTSingletonSDMBase_pinstanceS_25;
extern VBase* BSTSingletonSDMBase_pinstanceS_292;
extern void* BSTSingletonSDMBase_pinstanceS_29;
extern void* BSTSingletonSDMBase_pinstanceS_84;
extern void* BSTSingletonSDMBase_pinstanceS_20;
extern void* FileFinder_pFinder;
extern VBase* BSTSingletonSDMBase_pinstanceS_36;
extern void* BSTSingletonSDMBase_pinstanceS_38;
extern VBase* BSTSingletonSDMBase_pinstanceS_287;
extern void* BSTSingletonSDMBase_pinstanceS_70;
extern VBase* BSTSingletonSDMBase_pinstanceS_43;
extern VBase* BSTSingletonSDMBase_pinstanceS_19;
extern void* BSTSingletonSDMBase_pinstanceS_71;
extern uint8_t BSGraphics_gRenderer;
extern void* BSTSingletonSDMBase_pinstanceS_74;
extern void* BSTSingletonSDMBase_pinstanceS_5;
extern ArraySingleton* BSTSingletonSDMBase_pinstanceS_93;
extern void* BSTSingletonSDMBase_pinstanceS_92;

void BSCompanionAutodiscover_KillSDM();
void BSSocket_KillSDM();
void PipboyCompanionService_KillSDM();
void BSPlatform_BSBethesdaPlatform_KillSDM();
void DeferredDeleter_EnableDeferredDeleter(bool);
void DeferredDeleter_DeleteAll();
void IOManager_Pause(void*);
void ModelLoader_Shutdown(void*);
void IOManager_Shutdown(void*);
void VatsEffectControl_Disable(bool);
void Main_ShutdownTextureUpdate();
void* BSPathManager_ctor(void*);
void BSPathManager_CancelCurrentPathsAndPause(void*);
void DynamicNavmesh_dtor(void*);
void FaceEmotionalIdles_KillVATSFaceIdles();
void FaceEmotionalIdles_KillSDM();
void NonMorphFaceManagement_KillSDM();
void EyeTrackingService_KillSDM();
void PendingHeadTrackQueue_KillSDM();
void* BSTSingletonImplicit_StageEventSource_QInstance();
void BSTEventSource_MainStatus_StageEvent_Notify(void*, void*);
void TESTrackedEvents_KillSDM();
void MiscStatManager_KillSDM();
void WorldCameraMode_ReturnAllToNormal();
void WorldCameraMode_KillSDM();
void JobListManager_Kill();
void AttractionObjectLOSManager_dtor(void*);
void* BSGameStreamUtility_QInstance();
void DetectionManager_Destroy();
void VatsEffectControl_KillSDM();
void BGSScene_KillSDM();
void BGSMoviePlayer_Destroy();
void Projectile_Manager_dtor(void*);
void Explosion_Manager_dtor(void*);
void DestructibleObjectMapManager_KillSDM();
void AttachMapManager_KillSDM();
void TESTopicInfo_KillSDM();
void BGSRefAlias_KillSDM();
void BGSKeyword_KillSDM();
void BreakableFXManager_KillSDM();
void ProcessLists_DetachTempEffects(void*, bool);
void ScreenSplatter_Shutdown();
void BSImagespaceShaderLensFlare_ShutdownLensFlare();
void RadioManager_KillSDM();
void BGSAudioMonitors_KillSDM();
void TESAudio_KillSDM();
void BSAudioManager_Shutdown(void*);
void* BSAudioManager_QInstance();
void BGSAcousticSpaceListener_KillSDM();
void NiAVObject_AttachParent(void*, void*);
void Main_Shutdown_UI_Systems();
void GameVM_BeginShutdown(void*);
void BGSPerk_Kill();
void CellAttachDetachEventSource_UnregisterSink(void*);
void BSMTAManager_KillSDM();
void BSDynamicObjectQueryManager_KillSDM();
void LoadedAreaBound_KillSDM();
void BGSTerrainManager_DeallocateStaticNodes();
void BGSInventoryInterface_dtor(void*);
void BGSDecalManager_dtor(void*);
void BGSDismembermentManager_dtor(void*);
void Calendar_dtor(void*);
void MovementAvoidBoxManager_dtor(void*);
void MovementNavmeshBoundsManager_dtor(void*);
void MovementControllerSetDescriptions_dtor(void*);
void Actor_MessageMapKillSDM();
void NavMeshObstacleManager_dtor(void*);
void BSPathManager_Release(void*);
void BSFaceGenManager_dtor(void*);
void CombatManager_dtor(void*);
void BGSDynamicPersistenceManager_Destroy();
void* BSTaskletManager_QInstance();
void BSTreeManager_dtor(void*);
void BGSLoadedReferenceCollection_Destroy();
void EffectSettingCollection_Reset();
void BGSGrassManager_dtor(void*);
void TESObjectLAND_KillStatics();
void BSTempEffectWeaponBlood_ClearAllEffects();
void Rumble_KillSDM();
void ControlMap_dtor(void*);
void BSInputEnableManager_dtor(void*);
void BGSTerrainManager_KillSDM();
void TESModelDB_KillSDM();
void BSStaticTriShapeDB_KillSDM();
void BSShaderSDM_KillSDM();
void BSBatchRenderer_KillSDM();
void BSProceduralLightningController_KillSDM();
void BSCullingGroup_KillSDM();
void BSTextureArray_KillSDM();
void FileFinder_dtor(void*);
void AppResourceCaching_KillSDM();
void AppResourceLoaders_KillSDM();
void BSFaceGenDB_KillSDM();
void BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(void*);
void BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(void*);
void BGSPackageProcedureSDM_KillSDM();
void AnimationObjects_dtor(void*);
void BGSAnimationSystemUtils_KillSDM();
void AnimationSystemUtils_KillSDM();
void BSMusicManager_KillSDM();
void BSAudioManager_KillSDM();
void LipSynchAnimDB_KillSDM();
void BGSTerrainVisibilityDataDB_KillSDM();
void TESTopic_KillSDM();
void TES_KillSDM();
void BSTEventSource_ActorEquipManagerEvent_Event_dtor(void*);
void DeferredDeleter_Shutdown();
void HandleManager_KillSDM();
void bhkVisualDebugger_KillSDM();
void BGSAttachTechniques_KillSDM();
void BSShaderManager_Free(bool);
void BSGraphics_Renderer_ClearResources(void*);
void BSMaterialManager_dtor(void*);
void BSTextureStreamer_KillSDM();
void BSTextureDB_KillSDM();
void BSTScatterTableBase_dtor_Main_2(void*);
void BSTScatterTableBase_dtor_Main(void*);
void BGSLocalizedStrings_KillSDM();
void BGSAudio_KillSDM();
void BShkbHkxDB_KillSDM();
void BSResource_KillSDM();
void BSGraphics_Renderer_Lock(void*);
void BSGraphics_Renderer_Shutdown(void*);
void BSGraphics_Renderer_Unlock(void*);
void NVFlex_Shutdown();
void HavokSystem_Kill();
void NiStaticDataManager_Shutdown();
void BSStringPool_KillSDM();
void BSCore_KillSDM();
void BSJobs_ShutdownSystem();
void BSSystemFileStreamer_Enable(bool);

// src: PC_PDB_2019 0x140d36e50
void Main::Shutdown() {
    ScopedMemContext kMainCtx(0x56);
    appMain_2->bActive = false;
    if (BSTSingletonSDMBase_pinstanceS_283)
        BSCompanionAutodiscover_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_122) {
        BSSocket_KillSDM();
        PipboyCompanionService_KillSDM();
    }
    BSPlatform_BSBethesdaPlatform_KillSDM();
    DeferredDeleter_EnableDeferredDeleter(false);
    DeferredDeleter_DeleteAll();
    if (pIOManager_2)
        IOManager_Pause(pIOManager_2);
    if (BSTSingletonSDMBase_pinstanceS_14)
        ModelLoader_Shutdown(BSTSingletonSDMBase_pinstanceS_14);
    if (pIOManager_2)
        IOManager_Shutdown(pIOManager_2);
    VatsEffectControl_Disable(true);
    Main_ShutdownTextureUpdate();
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(&BSPathManager_QInstance_instance);
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    BSPathManager_CancelCurrentPathsAndPause(&BSPathManager_QInstance_instance);
    {
        ScopedMemContext kCtx47(0x47);
        if (BSTSingletonSDMBase_pinstanceS_55) {
            DynamicNavmesh_dtor(BSTSingletonSDMBase_pinstanceS_55);
            BSTSingletonSDMBase_pinstanceS_55 = 0;
        }
    }
    TaskQueueInterface_bActive = 0;
    FaceEmotionalIdles_KillVATSFaceIdles();
    FaceEmotionalIdles_KillSDM();
    NonMorphFaceManagement_KillSDM();
    EyeTrackingService_KillSDM();
    PendingHeadTrackQueue_KillSDM();
    {
        unsigned int uiStage = 3;
        void* pStageSrc = BSTSingletonImplicit_StageEventSource_QInstance();
        BSTEventSource_MainStatus_StageEvent_Notify(pStageSrc, &uiStage);
    }
    TESTrackedEvents_KillSDM();
    MiscStatManager_KillSDM();
    WorldCameraMode_ReturnAllToNormal();
    WorldCameraMode_KillSDM();
    JobListManager_Kill();
    if (BSTSingletonSDMBase_pinstanceS_110) {
        AttractionObjectLOSManager_dtor(BSTSingletonSDMBase_pinstanceS_110);
        BSTSingletonSDMBase_pinstanceS_110 = 0;
    }
    static_cast<VSlot3*>(BSGameStreamUtility_QInstance())->Slot3();
    DetectionManager_Destroy();
    if (BSTSingletonSDMBase_pinstanceS_57) {
        BSTSingletonSDMBase_pinstanceS_57->~VBase();
        BSTSingletonSDMBase_pinstanceS_57 = 0;
    }
    VatsEffectControl_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_7) {
        BSTSingletonSDMBase_pinstanceS_7->~VBase();
        BSTSingletonSDMBase_pinstanceS_7 = 0;
    }
    BGSScene_KillSDM();
    BGSMoviePlayer_Destroy();
    if (BSTSingletonSDMBase_pinstanceS_42) {
        Projectile_Manager_dtor(BSTSingletonSDMBase_pinstanceS_42);
        BSTSingletonSDMBase_pinstanceS_42 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_262) {
        Explosion_Manager_dtor(BSTSingletonSDMBase_pinstanceS_262);
        BSTSingletonSDMBase_pinstanceS_262 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_264) {
        BSTSingletonSDMBase_pinstanceS_264->~ArraySingleton();
        BSTSingletonSDMBase_pinstanceS_264 = 0;
    }
    DestructibleObjectMapManager_KillSDM();
    AttachMapManager_KillSDM();
    TESTopicInfo_KillSDM();
    BGSRefAlias_KillSDM();
    BGSKeyword_KillSDM();
    BreakableFXManager_KillSDM();
    ProcessLists_DetachTempEffects(BSTSingletonSDMBase_pinstanceS_15, true);
    ReleaseNiRef(Main_spMenuRoot);
    ReleaseNiRef(Main_sp3DMenuRoot);
    if (tes_2->pField98) {
        delete Sky_pInstance;
        Sky_pInstance = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_44) {
        BSTSingletonSDMBase_pinstanceS_44->~VBase();
        BSTSingletonSDMBase_pinstanceS_44 = 0;
    }
    ScreenSplatter_Shutdown();
    BSImagespaceShaderLensFlare_ShutdownLensFlare();
    RadioManager_KillSDM();
    BGSAudioMonitors_KillSDM();
    TESAudio_KillSDM();
    BSAudioManager_Shutdown(BSAudioManager_QInstance());
    BGSAcousticSpaceListener_KillSDM();
    NiAVObject_AttachParent(BSParticleSystemManager_spInstance, 0);
    ReleaseNiRef(BSParticleSystemManager_spInstance);
    Main_Shutdown_UI_Systems();
    GameVM_BeginShutdown(BSTSingletonSDMBase_pinstanceS_45);
    BGSPerk_Kill();
    CellAttachDetachEventSource_UnregisterSink(BSTSingletonSDMBase_pinstanceS_3 ? static_cast<char*>(static_cast<void*>(BSTSingletonSDMBase_pinstanceS_3)) + 0x40 : 0);
    CellAttachDetachEventSource_UnregisterSink(BSTSingletonSDMBase_pinstanceS_115 ? static_cast<char*>(static_cast<void*>(BSTSingletonSDMBase_pinstanceS_115)) + 0x08 : 0);
    BSMTAManager_KillSDM();
    BSDynamicObjectQueryManager_KillSDM();
    LoadedAreaBound_KillSDM();
    delete tes_2;
    tes_2 = 0;
    BGSTerrainManager_DeallocateStaticNodes();
    if (BSTSingletonSDMBase_pinstanceS_261) {
        BSTSingletonSDMBase_pinstanceS_261->~ArraySingleton();
        BSTSingletonSDMBase_pinstanceS_261 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_49) {
        BGSInventoryInterface_dtor(BSTSingletonSDMBase_pinstanceS_49);
        BSTSingletonSDMBase_pinstanceS_49 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_48) {
        BGSDecalManager_dtor(BSTSingletonSDMBase_pinstanceS_48);
        BSTSingletonSDMBase_pinstanceS_48 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_50) {
        BGSDismembermentManager_dtor(BSTSingletonSDMBase_pinstanceS_50);
        BSTSingletonSDMBase_pinstanceS_50 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_34) {
        Calendar_dtor(BSTSingletonSDMBase_pinstanceS_34);
        BSTSingletonSDMBase_pinstanceS_34 = 0;
    }
    {
        ScopedMemContext kCtx12(0x12);
        if (BSTSingletonSDMBase_pinstanceS_45) {
            BSTSingletonSDMBase_pinstanceS_45->~VBase();
            BSTSingletonSDMBase_pinstanceS_45 = 0;
        }
        etMemContextS_2 = 0x47;
        if (BSTSingletonSDMBase_pinstanceS_267) {
            MovementAvoidBoxManager_dtor(BSTSingletonSDMBase_pinstanceS_267);
            BSTSingletonSDMBase_pinstanceS_267 = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_289) {
            BSTSingletonSDMBase_pinstanceS_289->~VBase();
            BSTSingletonSDMBase_pinstanceS_289 = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_285) {
            BSTSingletonSDMBase_pinstanceS_285->~VBase();
            BSTSingletonSDMBase_pinstanceS_285 = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_268) {
            MovementNavmeshBoundsManager_dtor(BSTSingletonSDMBase_pinstanceS_268);
            BSTSingletonSDMBase_pinstanceS_268 = 0;
        }
        etMemContextS_2 = 0x4c;
        if (BSTSingletonSDMBase_pinstanceS_290) {
            MovementControllerSetDescriptions_dtor(BSTSingletonSDMBase_pinstanceS_290);
            BSTSingletonSDMBase_pinstanceS_290 = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_115) {
            BSTSingletonSDMBase_pinstanceS_115->~VBase();
            BSTSingletonSDMBase_pinstanceS_115 = 0;
        }
        if (BSTSingletonSDMBase_pinstanceS_265) {
            BSTSingletonSDMBase_pinstanceS_265->~VBase();
            BSTSingletonSDMBase_pinstanceS_265 = 0;
        }
        Actor_MessageMapKillSDM();
        etMemContextS_2 = 0x4b;
        if (BSTSingletonSDMBase_pinstanceS_41) {
            NavMeshObstacleManager_dtor(BSTSingletonSDMBase_pinstanceS_41);
            BSTSingletonSDMBase_pinstanceS_41 = 0;
        }
        etMemContextS_2 = 0x4a;
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0) {
            BSPathManager_QInstance_local_static_guard |= 1;
            BSPathManager_ctor(&BSPathManager_QInstance_instance);
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        BSPathManager_Release(&BSPathManager_QInstance_instance);
        if (BSTSingletonSDMBase_pinstanceS_3) {
            BSTSingletonSDMBase_pinstanceS_3->~VBase();
            BSTSingletonSDMBase_pinstanceS_3 = 0;
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_24) {
        BSFaceGenManager_dtor(BSTSingletonSDMBase_pinstanceS_24);
        BSTSingletonSDMBase_pinstanceS_24 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_75) {
        CombatManager_dtor(BSTSingletonSDMBase_pinstanceS_75);
        BSTSingletonSDMBase_pinstanceS_75 = 0;
    }
    BGSDynamicPersistenceManager_Destroy();
    static_cast<VSlot2*>(BSTaskletManager_QInstance())->Slot2();
    if (BSTSingletonSDMBase_pinstanceS_25) {
        BSTreeManager_dtor(BSTSingletonSDMBase_pinstanceS_25);
        BSTSingletonSDMBase_pinstanceS_25 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_292) {
        BSTSingletonSDMBase_pinstanceS_292->~VBase();
        BSTSingletonSDMBase_pinstanceS_292 = 0;
    }
    BGSLoadedReferenceCollection_Destroy();
    EffectSettingCollection_Reset();
    if (BSTSingletonSDMBase_pinstanceS_29) {
        BGSGrassManager_dtor(BSTSingletonSDMBase_pinstanceS_29);
        BSTSingletonSDMBase_pinstanceS_29 = 0;
    }
    TESObjectLAND_KillStatics();
    BSTempEffectWeaponBlood_ClearAllEffects();
    delete appMain_2;
    appMain_2 = 0;
    Rumble_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_84) {
        ControlMap_dtor(BSTSingletonSDMBase_pinstanceS_84);
        BSTSingletonSDMBase_pinstanceS_84 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_20) {
        BSInputEnableManager_dtor(BSTSingletonSDMBase_pinstanceS_20);
        BSTSingletonSDMBase_pinstanceS_20 = 0;
    }
    INIPrefAccess::WritePrefs();
    BGSTerrainManager_KillSDM();
    TESModelDB_KillSDM();
    BSStaticTriShapeDB_KillSDM();
    BSShaderSDM_KillSDM();
    BSBatchRenderer_KillSDM();
    BSProceduralLightningController_KillSDM();
    BSCullingGroup_KillSDM();
    BSTextureArray_KillSDM();
    void* pFileFinder = FileFinder_pFinder;
    if (pFileFinder) {
        FileFinder_dtor(pFileFinder);
        MemoryManager::Instance().Deallocate(pFileFinder, false);
    }
    if (BSTSingletonSDMBase_pinstanceS_36) {
        BSTSingletonSDMBase_pinstanceS_36->~VBase();
        BSTSingletonSDMBase_pinstanceS_36 = 0;
    }
    AppResourceCaching_KillSDM();
    AppResourceLoaders_KillSDM();
    BSFaceGenDB_KillSDM();
    {
        ScopedMemContext kCtx42(0x42);
        void* pSubtitles = BSTSingletonSDMBase_pinstanceS_38;
        if (pSubtitles) {
            BSTValueEventSource_HUDSubtitleDisplayEvent_dtor(static_cast<char*>(pSubtitles) + 0x28);
            BSTArray_SubtitleInfo_BSTArrayHeapAllocator_dtor(static_cast<char*>(pSubtitles) + 0x08);
            BSTSingletonSDMBase_pinstanceS_38 = 0;
        }
    }
    BGSPackageProcedureSDM_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_287) {
        BSTSingletonSDMBase_pinstanceS_287->~VBase();
        BSTSingletonSDMBase_pinstanceS_287 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_70) {
        AnimationObjects_dtor(BSTSingletonSDMBase_pinstanceS_70);
        BSTSingletonSDMBase_pinstanceS_70 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_15) {
        BSTSingletonSDMBase_pinstanceS_15->~VBase();
        BSTSingletonSDMBase_pinstanceS_15 = 0;
    }
    BGSAnimationSystemUtils_KillSDM();
    AnimationSystemUtils_KillSDM();
    BSMusicManager_KillSDM();
    BSAudioManager_KillSDM();
    LipSynchAnimDB_KillSDM();
    BGSTerrainVisibilityDataDB_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_43) {
        BSTSingletonSDMBase_pinstanceS_43->~VBase();
        BSTSingletonSDMBase_pinstanceS_43 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_19) {
        BSTSingletonSDMBase_pinstanceS_19->~VBase();
        BSTSingletonSDMBase_pinstanceS_19 = 0;
    }
    TESTopic_KillSDM();
    TES_KillSDM();
    if (BSTSingletonSDMBase_pinstanceS_71) {
        BSTEventSource_ActorEquipManagerEvent_Event_dtor(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_71) + 0x08);
        BSTSingletonSDMBase_pinstanceS_71 = 0;
    }
    DeferredDeleter_Shutdown();
    HandleManager_KillSDM();
    bhkVisualDebugger_KillSDM();
    BGSAttachTechniques_KillSDM();
    BSShaderManager_Free(true);
    BSGraphics_Renderer_ClearResources(&BSGraphics_gRenderer);
    if (BSTSingletonSDMBase_pinstanceS_74) {
        BSMaterialManager_dtor(BSTSingletonSDMBase_pinstanceS_74);
        BSTSingletonSDMBase_pinstanceS_74 = 0;
    }
    BSTextureStreamer_KillSDM();
    BSTextureDB_KillSDM();
    void* pRange = BSTSingletonSDMBase_pinstanceS_5;
    if (pRange) {
        BSTScatterTableBase_dtor_Main_2(static_cast<char*>(pRange) + 0x48);
        BSTScatterTableBase_dtor_Main(static_cast<char*>(pRange) + 0x18);
        BSTSingletonSDMBase_pinstanceS_5 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_93) {
        BSTSingletonSDMBase_pinstanceS_93->~ArraySingleton();
        BSTSingletonSDMBase_pinstanceS_93 = 0;
    }
    BGSLocalizedStrings_KillSDM();
    BSTSingletonSDMBase_pinstanceS_92 = 0;
    BGSAudio_KillSDM();
    BShkbHkxDB_KillSDM();
    BSResource_KillSDM();
    BSGraphics_Renderer_Lock(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Shutdown(&BSGraphics_gRenderer);
    BSGraphics_Renderer_Unlock(&BSGraphics_gRenderer);
    NVFlex_Shutdown();
    HavokSystem_Kill();
    NiStaticDataManager_Shutdown();
    GameSettingAccess::ClearSettings();
    BSStringPool_KillSDM();
    BSCore_KillSDM();
    CoUninitialize();
    BSJobs_ShutdownSystem();
    BSSystemFileStreamer_Enable(false);
}
}   // namespace ns_Main_Shutdown
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
