// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x142857480
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_DrawWorld_Render_PreUI {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142857480

class NiColor {
public:
    float r;
    float g;
    float b;
};

class NiColorA : public NiColor {
public:
    float a;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(float afX, float afY, float afZ) : NiPoint3(afX, afY, afZ) {}
    NiPoint3A(const NiPoint3& arPoint) {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
    }
};

struct NiMatrix3Row {
    NiPoint3 v;
    float w;
};

struct NiMatrix3 {
    NiMatrix3Row entry[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiTimeController;
class NiExtraData;
class NiNode;

class NiObjectNET : public NiObject {
public:
    BSFixedString m_kName;
    NiTimeController* m_spControllers;
    NiExtraData** m_ppkExtra;
};

class NiAVObject : public NiObjectNET {
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
};

class NiCamera : public NiAVObject {
};

namespace BSGraphics {
    class RenderTargetManager {
    public:
        void SetCurrentViewportDefault();
        void UpdateDynamicResolution(const NiPoint3A& arA, const NiPoint3A& arB, const NiPoint3A& arC, const NiPoint3A& arD);
    };
}

class ImageSpaceEffect {
};

class ImageSpaceEffectScalableAmbientObscuranceCS : public ImageSpaceEffect {
public:
    void ActivateFullResolution();
};

class ImageSpaceManager {
public:
    enum ImageSpaceEffectEnum {
        kEffect_SAOCS = 71
    };

    void UpdateDynamicGeometry();

    void* pVTable;
    uint64_t uiRenderTargetCount;
    uint64_t uiEffectFlags;
    ImageSpaceEffect** ppEffects;
};

namespace BSPreCulledObjects {
    bool QEnabled();
}

namespace NVGodrays {
    struct PostprocessSettings;
    void ApplyLighting(NiCamera* apCamera, PostprocessSettings* apSettings, NiColor* apColor);
}

class SkyLightingColors {
public:
    NiColor aColors[25];
    NiColor kFogLightColor;
};

class SkyData {
public:
    void* apSkyNodes[23];
    SkyLightingColors* pLightingColors;
};

class ShadowSceneNode {
public:
    void* apSceneSlots[65];
    SkyData* pSky;
    uint64_t uiRenderFlags0;
    uint64_t uiRenderFlags1;
    uint32_t uiRenderFlags2;
    bool bRenderToggle224;
    bool bShadowRenderActive;
};

class BSShaderAccumulator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void SetActiveShadowSceneNodeFlag(bool abFlag);

    void* apAccumState[32];
    uint8_t bFlag : 1;
};

class RenderCallbackArg;

namespace DrawWorld {
    void DoUmbraQuery();
    void LightUpdate();
    void MainAccum();
    void MainRenderSetup();
    void OpaqueWireframe();
    void DeferredPrePass();
    void UpdateMotionBlur();
    void DeferredDecals();
    void ImagespaceSAO();
    void NvidiaHBAO();
    void DeferredLightsImpl();
    void DeferredComposite();
    void Forward();
    void Refraction();
    void Render_PreUI();
}

extern bool DrawWorld_bShadows;
extern bool BSShaderManager_St_ForceDisableDirLights;
extern bool DrawWorld_bHasGodrays;
extern bool DrawWorld_bRenderGodrays;
extern bool DrawWorld_bWaterEnable;
extern bool NVHBAO_bEnable_uValue_str;
extern bool ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled;
extern BSShaderAccumulator* DrawWorld_p1stPerson;
extern ShadowSceneNode* BSShaderManager_St;
extern RenderCallbackArg* DrawWorld_pDrawWorldGeomListCullProc0;
extern void (*DrawWorld_UpdateWaterFunc)(RenderCallbackArg* apArg);
extern void (*DrawWorld_OcclusionMapRenderFn)();
extern void (*DrawWorld_VATSEffectRenderFunc)(NiCamera* apCamera);
extern NiCamera* DrawWorld_pCamera;
extern float DrawWorld_kPreviousWorldDir;
extern float DrawWorld_kPreviousWorldDir_y;
extern float DrawWorld_kPreviousWorldDir_z;
extern float DrawWorld_kPreviousWorldLoc;
extern float DrawWorld_kPreviousWorldLoc_y;
extern float DrawWorld_kPreviousWorldLoc_z;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern ImageSpaceManager* ImageSpaceManager_pInstance;
extern NVGodrays::PostprocessSettings DrawWorld_kGodrayPostSettings;

void DrawWorld::Render_PreUI() {
    DrawWorld_bShadows = BSShaderManager_St_ForceDisableDirLights ? false : DrawWorld_bShadows;
    DrawWorld_bHasGodrays = false;

    bool bFlag = DrawWorld_p1stPerson->bFlag;
    if (DrawWorld_bWaterEnable) {
        ShadowSceneNode* pState = BSShaderManager_St;
        bool bOld = pState->bShadowRenderActive;
        pState->bShadowRenderActive = true;
        DrawWorld_UpdateWaterFunc(DrawWorld_pDrawWorldGeomListCullProc0);
        pState->bShadowRenderActive = bOld;
    }
    DoUmbraQuery();
    BSGraphics_gRenderTargetManager.UpdateDynamicResolution(
        NiPoint3A(DrawWorld_pCamera->m_kWorld.m_Translate),
        NiPoint3A(DrawWorld_kPreviousWorldLoc, DrawWorld_kPreviousWorldLoc_y, DrawWorld_kPreviousWorldLoc_z),
        NiPoint3A(DrawWorld_pCamera->m_kWorld.m_Rotate.entry[0].v),
        NiPoint3A(DrawWorld_kPreviousWorldDir, DrawWorld_kPreviousWorldDir_y, DrawWorld_kPreviousWorldDir_z));
    ImageSpaceManager_pInstance->UpdateDynamicGeometry();
    if (!BSPreCulledObjects::QEnabled()) {
        LightUpdate();
    }
    MainAccum();
    DrawWorld_OcclusionMapRenderFn();
    MainRenderSetup();
    OpaqueWireframe();
    DeferredPrePass();
    UpdateMotionBlur();
    DeferredDecals();
    ImagespaceSAO();
    if (NVHBAO_bEnable_uValue_str) {
        ImageSpaceEffectScalableAmbientObscuranceCS_IsDownscaled = false;
        static_cast<ImageSpaceEffectScalableAmbientObscuranceCS*>(
            ImageSpaceManager_pInstance->ppEffects[ImageSpaceManager::kEffect_SAOCS])->ActivateFullResolution();
        NvidiaHBAO();
    }
    DeferredLightsImpl();
    DeferredComposite();
    Forward();
    Refraction();
    if (DrawWorld_bRenderGodrays && DrawWorld_bHasGodrays) {
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
        NiColorA fogLightColor;
        static_cast<NiColor&>(fogLightColor) = BSShaderManager_St->pSky->pLightingColors->kFogLightColor;
        NVGodrays::ApplyLighting(DrawWorld_pCamera, &DrawWorld_kGodrayPostSettings, &fogLightColor);
        BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
    }
    DrawWorld_VATSEffectRenderFunc(DrawWorld_pCamera);
    DrawWorld_p1stPerson->SetActiveShadowSceneNodeFlag(bFlag);
}
}   // namespace ns_DrawWorld_Render_PreUI
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
