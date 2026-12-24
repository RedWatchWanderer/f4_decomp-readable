// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140d3d590
namespace ns_Main_DrawWorld_PreRender {
class NiNode;
class NiCamera;
class BSTriShape;
class BSShaderAccumulator;
class BSGeometryListCullingProcess;
class TESWorldSpace;
class PositionPlayerEvent;

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer(T* apObj, int) : pObject(apObj) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

class HandleManager;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

// The lookup fills a raw slot; the reference it adds is handed to the returned pointer.
static inline NiPointer<Actor> GetActorFromHandle(ActorHandle& arHandle)
{
    Actor* pActor = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, reinterpret_cast<NiPointer<Actor>&>(pActor));
    return NiPointer<Actor>(pActor, 0);
}

// src: PC_PDB_2019 (NiAVObject)
class NiAVObject
{
public:
    void* pVtable;
    unsigned char pad_008[0x100];
    unsigned long long uiFlags;   // 0x108
};

// The animation graph holder's variable lookups, read through its vtable.  src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class GraphVariableReader
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;   // slot 17 (+0x88)
};


// The reference's virtual slots past TESForm's.  src: PC_PDB_2019 (TESObjectREFR vtable)
class PlayerCharacter : public Actor
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390)
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398)
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0)
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8)
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0)
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8)
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0)
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8)
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0)
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8)
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0)
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8)
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0)
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8)
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400)
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408)
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410)
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418)
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420)
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428)
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430)
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438)
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440)
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448)
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450)
    // overloads share their slots in reverse order of declaration
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460)
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    bool GetGraphVariableBool(unsigned int aGraphVarId, bool& arOut) const
    {
        return reinterpret_cast<const GraphVariableReader*>(reinterpret_cast<const char*>(this) + 0x48)
            ->GetGraphVariableImpl(aGraphVarId, arOut);
    }
};

// Stops at the first high actor whose 3D is shown.
struct AnyActorVisibleFunctor
{
    AnyActorVisibleFunctor(bool& arbVisible) : rbVisible(arbVisible) {}
    BSContainer::ForEachResult operator()(ActorHandle& arHandle)
    {
        ActorHandle handle = arHandle;
        NiPointer<Actor> spActor = GetActorFromHandle(handle);
        rbVisible = spActor && static_cast<PlayerCharacter*>(spActor.pObject)->Get3D() &&
                    !static_cast<bool>((static_cast<PlayerCharacter*>(spActor.pObject)->Get3D()->uiFlags >> 39) & 1);
        return rbVisible ? BSContainer::FER_STOP : BSContainer::FER_CONTINUE;
    }

    bool& rbVisible;
};

class Main;

// src: PC_PDB_2019 (PlayerCamera)
class PlayerCamera
{
public:
    void Get1stPersonCameraPosition(NiPoint3& arPos);
    float GetAdjustedWorldFOV() const;
    float GetAdjusted1stPersonFOV() const;

private:
    bool QCameraEquals(unsigned int auiCameraState) const;
    friend class Main;
};

class UI;
extern UI* BSTSingletonSDMBase_pinstanceS_26;

class UI
{
public:
    static UI* QInstance() { return BSTSingletonSDMBase_pinstanceS_26; }
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

namespace InterfaceStrings
{
const BSFixedString& QMainMenu();
const BSFixedString& QMapMenu();
}

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    NiNode* Get3D() const;

    unsigned char pad_000[0x40];
    unsigned short sCellFlags;   // 0x40
};

class TESWorldSpace
{
public:
    bool GetNoSky() const;

    unsigned char pad_000[0x88];
    unsigned char cFlags;   // 0x88
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;

    unsigned char pad_000[0x58];
    TESObjectCELL* pInteriorCell;   // 0x58
};

class Sun
{
public:
    void SetAccumulator(BSShaderAccumulator* apAccumulator);

    unsigned char pad_000[0x28];
    NiNode* pSunBaseNode;   // 0x28
};

class Precipitation
{
public:
    static void RenderOcclusionMap();

    unsigned char pad_000[0x80];
    void* pCurrentPrecip;   // 0x80
    void* pLastPrecip;      // 0x88
};

// src: PC_PDB_2019 (Sky)
class Sky
{
public:
    static Sky* GetInstance();

    unsigned char pad_000[0x80];
    Sun* pSun;   // 0x80
    unsigned char pad_088[0x18];
    Precipitation* pPrecip;   // 0xa0
    unsigned char pad_0a8[0x2c4];
    int eMode;   // 0x36c
};

// src: PC_PDB_2019 (TESWaterSystem)
class TESWaterSystem
{
public:
    void HideAllDisplacementWater();
    NiNode* GetWaterRoot();

    unsigned char pad_000[0x10];
    int iAccumulationCount;   // 0x10
    unsigned char pad_014[0x9c];
    bool bUnderWater;   // 0xb0
};

// src: PC_PDB_2019 (ProcessLists)
class ProcessLists
{
public:
    static void Accumulate1stPersonEffects(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& arObjects);

    unsigned char pad_000[0x40];
    BSTArrayHeapAllocator HighActorHandleArrayAlloc;   // 0x40
    unsigned int uiHighActorHandleCount;               // 0x50

};

class VATS
{
public:
    unsigned char pad_000[0x40];
    int eMode;   // 0x40
};

// src: PC_PDB_2019 (SceneGraph)
class SceneGraph
{
public:
    virtual void unresolved_vfunc_0();   // slot 0 (+0x0)
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual float GetFarDistance() const;   // slot 67 (+0x218)
    virtual float GetNearDistance() const;   // slot 68 (+0x220)

    unsigned char pad_008[0x138];
    void* pCamera;           // 0x140
    unsigned char pad_148[0x8];
    void* pCullingProcess;   // 0x150
    unsigned char pad_158[0x4];
    float fCameraFOV;        // 0x15c
};

class NiNodeChildren
{
public:
    unsigned char pad_000[0x134];
    unsigned short usChildCount;   // 0x134
};

class TESObjectLAND
{
public:
    static void CullLandShaderBuffers();
};

class VatsEffectControl
{
public:
    static void RenderQueriesAndMask(NiCamera* apCamera);
};

class BSImagespaceShaderLensFlare
{
public:
    static void RenderLensFlare(const NiCamera& arCamera);
};

namespace nsPipboy_LocalMap
{
void RenderCompanionLocalMap();
}

namespace DrawWorld
{
BSGeometryListCullingProcess* QGeometryListCullingProcess();
void Set1stPersonCameraLocation(const NiPoint3& arLocation);
void SetSunQueryGeom(BSTriShape* apGeom);
void SetWeatherRoot(NiNode* apRoot);
void SetPathingDebugZBiasRoot(NiNode* apRoot);
void Set1stPerson(NiAVObject* apObject);
void SetCombatDebugRoot(NiAVObject* apObject);
void SetWaterRoot(NiAVObject* apObject);
void SetScreenSplatterRoot(NiAVObject* apObject);
void SetScreenSplatterCamera(NiCamera* apCamera);
void SetAdjusted1stPersonFOV(float afFOV);
void SetPathingDebugZBias(float afBias);
void SetFarDistance(float afDistance);
void SetScenegraphThreadStage(unsigned int auiStage);
void Set1stPersonThreadStage(unsigned int auiStage);
void SetCompositeThreadStage(unsigned int auiStage);
void SetUpdateCameraFOV(bool abUpdate);
void Set1stPersonInWorld(bool abInWorld);
void SetWaterEnable(bool abEnable);
void SetRenderingMenuBG(bool abRendering);
void SetShadows(bool abShadows);
void SetFixedWorld(bool abFixed);
void SetVATSEffectRenderFunc(void (*apFunc)(NiCamera*));
void SetLandscapeCullFunc(void (*apFunc)());
void SetInterface3DPostAARenderFunc(void (*apFunc)(unsigned int));
void SetInterface3DRenderFunc(void (*apFunc)(unsigned int));
void SetAdditional1stPersonFunc(void (*apFunc)(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>&));
void SetCompanionLocalMapRenderFunc(void (*apFunc)());
void SetLensFlareRenderFunc(void (*apFunc)(const NiCamera&));
void SetRainOcclusion(bool abOcclusion);
void SetRainDirection(const NiPoint3& arDirection);
void SetRainDistance(const float& arDistance);
void ClearSunShadowFocusTargets();
}

void DrawWorld_SetAnyActorsVisible(bool abAnyActorsVisible);
void DrawWorld_SetCamera(void* apCamera);
void DrawWorld_SetCullingProcess(void* apCullingProcess);
void DrawWorld_SetAdjustedWorldFOV(float afFOV);
void DrawWorld_SetNearDistance(float afDistance);
void DrawWorld_SetScenegraphThreadStage(unsigned int auiStage);
void DrawWorld_SetShadows(bool abSky);
void DrawWorld_SetScreenSplatter(bool abScreenSplatter);
void DrawWorld_SetAdditional1stPersonFunc(void (*apFunc)(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>&));
void DrawWorld_SetOcclusionMapRenderFunc(void (*apFunc)());
void TESWaterSystem_UpdateWaterSystemCallback(NiCamera* apCamera);
void Interface3D_Renderer_RenderPreAA(unsigned int auiDestination);
void Interface3D_Renderer_RenderPostAA(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& arObjects);

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
extern UI* BSTSingletonSDMBase_pinstanceS_26;
extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_32;
extern VATS* BSTSingletonSDMBase_pinstanceS_57;
extern float fCellAppTime_2;
extern NiNodeChildren* ScreenSplatter_spRoot;
extern NiCamera* ScreenSplatter_spCamera;
extern unsigned int TESObjectCELL_iNodeCullFlags;
extern bool Precipitation_bRainOcclusion;
extern float Precipitation_fCurrentCubeSize;
extern NiPoint3 Precipitation_kRainDirection;
extern Sky* Main_pSky;
extern TES* tes_2;
extern SceneGraph* Main_spWorldRoot;
extern BSTriShape* Main_spSkyRoot;
extern NiNode* Main_spWeatherRoot;
extern PlayerCharacter* pPlayer_2;
extern float BSDFCompositeShader_DirectionalFogPower;
extern const float fDirectionalFogPower_uValue_str;
extern float BSWaterShader_DirectionalFogPower;
extern int BSShaderManager_St_uiCameraInWaterState;
extern float* BSShaderManager_St;
extern unsigned int BSShaderManager_St_uiFrameCount;
extern unsigned int BSShaderManager_St_uiForceDisableFrame;

struct ShadowFocusFlags
{
    bool bFlag0;
    bool bFlag1;
    bool bFlag2;
};
extern ShadowFocusFlags BSShaderManager_St_ForceDisableSSR;
extern ShadowFocusFlags BSShaderManager_St_PendingForceDisableSSR;

// src: PC_PDB_2019 (Main)
class Main : public BSTEventSink<PositionPlayerEvent>
{
public:
    unsigned char pad_008[0x1ca];
    bool bRenderingMenuBG;   // 0x1d2

    static SceneGraph* WorldRootNode() { return Main_spWorldRoot; }

protected:
    void DrawWorld_PreRender(int auiDestination);
    void SetupShadowFocus();
};

// src: PC_PDB_2019 0x140d3d590
void Main::DrawWorld_PreRender(int auiDestination)
{
    NiPoint3 firstPersonLoc;
    BSTSingletonSDMBase_pinstanceS_6->Get1stPersonCameraPosition(firstPersonLoc);

    bool bfirstPersonInWorld = false;
    pPlayer_2->GetGraphVariableBool(0x11, bfirstPersonInWorld);

    bool bUpdateCameraFOV = !(pPlayer_2->Get3D(true)->uiFlags & 1) &&
                            !UI::QInstance()->GetMenuOpen(InterfaceStrings::QMainMenu()) &&
                            !BSTSingletonSDMBase_pinstanceS_6->QCameraEquals(3);

    bool bShadows;
    if (!static_cast<bool>((TESObjectCELL_iNodeCullFlags >> 11) & 1) &&
        (!tes_2->pInteriorCell || static_cast<bool>((tes_2->pInteriorCell->sCellFlags >> 1) & 1) ||
         UI::QInstance()->GetMenuOpen(InterfaceStrings::QMapMenu()))) {
        bShadows = true;
    } else {
        BSShaderManager_St_uiCameraInWaterState = 0;
        bShadows = false;
        BSTSingletonSDMBase_pinstanceS_32->iAccumulationCount = 0;
        BSTSingletonSDMBase_pinstanceS_32->bUnderWater = false;
        BSTSingletonSDMBase_pinstanceS_32->HideAllDisplacementWater();
    }

    bool bSky = (!tes_2->pInteriorCell &&
                 !(tes_2->GetWorldSpace() && tes_2->GetWorldSpace()->GetNoSky()) &&
                 Sky::GetInstance()->eMode != 0) ||
                (tes_2->pInteriorCell && static_cast<bool>((tes_2->pInteriorCell->sCellFlags >> 8) & 1) &&
                 static_cast<bool>((tes_2->pInteriorCell->sCellFlags >> 11) & 1));

    bool anyActorsVisible;
    NiAVObject* pPlayer3D = pPlayer_2->Get3D(false);
    if (pPlayer3D && !static_cast<bool>(pPlayer3D->uiFlags & 1) && !static_cast<bool>((pPlayer3D->uiFlags >> 39) & 1)) {
        anyActorsVisible = true;
    } else {
        anyActorsVisible = false;
        AnyActorVisibleFunctor findVisible(anyActorsVisible);
        ActorHandle* pIter = 0;
        if (BSTSingletonSDMBase_pinstanceS_15->uiHighActorHandleCount)
            pIter = static_cast<ActorHandle*>(BSTSingletonSDMBase_pinstanceS_15->HighActorHandleArrayAlloc.data);
        ActorHandle* pEnd = !BSTSingletonSDMBase_pinstanceS_15->uiHighActorHandleCount ? 0 : static_cast<ActorHandle*>(BSTSingletonSDMBase_pinstanceS_15->HighActorHandleArrayAlloc.data) + BSTSingletonSDMBase_pinstanceS_15->uiHighActorHandleCount;
        for (; pIter != pEnd; ++pIter) {
            if (findVisible(*pIter) != BSContainer::FER_CONTINUE)
                break;
        }
    }

    BSWaterShader_DirectionalFogPower = BSDFCompositeShader_DirectionalFogPower = fDirectionalFogPower_uValue_str;
    DrawWorld_SetAnyActorsVisible(anyActorsVisible);
    DrawWorld::Set1stPersonCameraLocation(firstPersonLoc);
    DrawWorld_SetCamera(Main_spWorldRoot->pCamera);
    DrawWorld_SetCullingProcess(Main_spWorldRoot->pCullingProcess);
    DrawWorld::SetSunQueryGeom(Main_spSkyRoot);
    DrawWorld::SetWeatherRoot(Main_spWeatherRoot);
    DrawWorld::SetPathingDebugZBiasRoot(Main_pSky->pSun->pSunBaseNode);
    DrawWorld::Set1stPerson(pPlayer_2->Get3D(true));
    NiNode* pCellRoot = 0;
    if (tes_2->pInteriorCell)
        pCellRoot = tes_2->pInteriorCell->Get3D();
    DrawWorld::SetCombatDebugRoot(reinterpret_cast<NiAVObject*>(pCellRoot));
    DrawWorld::SetWaterRoot(reinterpret_cast<NiAVObject*>(BSTSingletonSDMBase_pinstanceS_32->GetWaterRoot()));
    DrawWorld::SetScreenSplatterRoot(reinterpret_cast<NiAVObject*>(ScreenSplatter_spRoot));
    DrawWorld::SetScreenSplatterCamera(ScreenSplatter_spCamera);
    WorldRootNode()->fCameraFOV = BSTSingletonSDMBase_pinstanceS_6->GetAdjustedWorldFOV();
    DrawWorld_SetAdjustedWorldFOV(BSTSingletonSDMBase_pinstanceS_6->GetAdjustedWorldFOV());
    DrawWorld::SetAdjusted1stPersonFOV(BSTSingletonSDMBase_pinstanceS_6->GetAdjusted1stPersonFOV());
    DrawWorld::SetPathingDebugZBias(fCellAppTime_2);
    DrawWorld::SetFarDistance(Main_spWorldRoot->GetFarDistance());
    DrawWorld_SetNearDistance(Main_spWorldRoot->GetNearDistance());
    DrawWorld::SetScenegraphThreadStage(auiDestination);
    DrawWorld::Set1stPersonThreadStage(4);
    DrawWorld_SetScenegraphThreadStage(3);
    DrawWorld::SetCompositeThreadStage(5);
    DrawWorld::SetUpdateCameraFOV(bUpdateCameraFOV);
    DrawWorld::Set1stPersonInWorld(bfirstPersonInWorld);
    DrawWorld::SetWaterEnable(BSTSingletonSDMBase_pinstanceS_57->eMode != 1);
    DrawWorld::SetRenderingMenuBG(bRenderingMenuBG);
    DrawWorld::SetShadows(bShadows);
    DrawWorld::SetFixedWorld(tes_2->GetWorldSpace() && (tes_2->GetWorldSpace()->cFlags & 0x40));
    DrawWorld_SetShadows(bSky);
    bool bScreenSplatter;
    if (!ScreenSplatter_spRoot)
        bScreenSplatter = false;
    else
        bScreenSplatter = ScreenSplatter_spRoot->usChildCount > 0;
    DrawWorld_SetScreenSplatter(bScreenSplatter);
    DrawWorld::SetVATSEffectRenderFunc(TESWaterSystem_UpdateWaterSystemCallback);
    DrawWorld::SetLandscapeCullFunc(TESObjectLAND::CullLandShaderBuffers);
    DrawWorld::SetInterface3DPostAARenderFunc(reinterpret_cast<void (*)(unsigned int)>(VatsEffectControl::RenderQueriesAndMask));
    DrawWorld::SetInterface3DRenderFunc(Interface3D_Renderer_RenderPreAA);
    DrawWorld::SetAdditional1stPersonFunc(Interface3D_Renderer_RenderPostAA);
    DrawWorld::SetCompanionLocalMapRenderFunc(nsPipboy_LocalMap::RenderCompanionLocalMap);
    DrawWorld_SetAdditional1stPersonFunc(ProcessLists::Accumulate1stPersonEffects);
    DrawWorld::SetLensFlareRenderFunc(BSImagespaceShaderLensFlare::RenderLensFlare);
    DrawWorld_SetOcclusionMapRenderFunc(Precipitation::RenderOcclusionMap);
    DrawWorld::SetRainOcclusion(Precipitation_bRainOcclusion && 0.0f < BSShaderManager_St[0xbf] &&
                                (Main_pSky->pPrecip->pCurrentPrecip || Main_pSky->pPrecip->pLastPrecip));
    DrawWorld::SetRainDirection(Precipitation_kRainDirection);
    float fRainDistance = Precipitation_fCurrentCubeSize * 0.5f;
    DrawWorld::SetRainDistance(fRainDistance);
    Sun* pSun = Main_pSky->pSun;
    pSun->SetAccumulator(reinterpret_cast<BSShaderAccumulator*>(DrawWorld::QGeometryListCullingProcess()));

    if (BSShaderManager_St_uiFrameCount > BSShaderManager_St_uiForceDisableFrame + 240) {
        BSShaderManager_St_PendingForceDisableSSR.bFlag0 = false;
        BSShaderManager_St_PendingForceDisableSSR.bFlag1 = false;
        BSShaderManager_St_PendingForceDisableSSR.bFlag2 = false;
    }
    BSShaderManager_St_ForceDisableSSR.bFlag0 = BSShaderManager_St_PendingForceDisableSSR.bFlag0;
    BSShaderManager_St_ForceDisableSSR.bFlag1 = BSShaderManager_St_PendingForceDisableSSR.bFlag1;
    BSShaderManager_St_ForceDisableSSR.bFlag2 = BSShaderManager_St_PendingForceDisableSSR.bFlag2;

    if (bSky && !BSShaderManager_St_ForceDisableSSR.bFlag2)
        SetupShadowFocus();
    else
        DrawWorld::ClearSunShadowFocusTargets();
}
}   // namespace ns_Main_DrawWorld_PreRender
