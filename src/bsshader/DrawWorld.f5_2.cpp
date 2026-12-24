// Functions of bsshader/DrawWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"

// @f4 0x142855e60
namespace ns_DrawWorld_DeferredComposite {
class NiCamera;
class BSShaderProperty;
class BSGeometry;
class BSLight;
class ImageSpaceManager;

template <class T> class NiPointer {
public:
  NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

class BSTriShape : public NiRefObject {};

class BSShader {
public:
  virtual ~BSShader();
  char cShaderState[0x110]; // not decoded here
};

// Offsets below are the ones this function reads; the names of the last two fields are inferred.
class BSDFCompositeShader : public BSShader {
public:
  char cTechniqueState[8];
  BSGeometry *pScreenGeometry; // 0x120
};

class BSRenderPass {
public:
  BSRenderPass(BSShader *apShader, BSShaderProperty *apProperty, BSGeometry *apGeometry, unsigned int auiPassEnum,
               unsigned char aucNumLights, BSLight **appLights);
  ~BSRenderPass();
  char cLinks[0x48];       // not decoded here
  unsigned int uiPassEnum; // 0x48
  unsigned char ucFlags;   // 0x4c (inferred)
  unsigned char ucNumLights;
  unsigned char ucLODMode; // 0x4e (inferred)
  char cTail[0x11];
};

class ImageSpaceEffectParam {
public:
  virtual ~ImageSpaceEffectParam() {}
};

class BSImagespaceShaderCopyParam : public ImageSpaceEffectParam {
public:
  BSImagespaceShaderCopyParam() : bPointSample(true) {}
  bool bPointSample; // 0x8 (name inferred)
};

class ImageSpaceEffect {
public:
  struct EffectDesc;
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *apTriShape, ImageSpaceEffectParam *apParam);
  virtual void Dispatch(ImageSpaceEffectParam *apParam, bool abCompute, unsigned int auiIndex, EffectDesc *apDesc);
  virtual void Setup(ImageSpaceManager *apManager, ImageSpaceEffectParam *apParam);
  virtual void Shutdown();
  virtual void BorrowTextures(ImageSpaceEffectParam *apParam);
  virtual void ReturnTextures();
  virtual void UpdateComputeShaderParam(unsigned int auiIndex);
  virtual bool IsActive();
};

class BSImagespaceShader : public BSShader, public ImageSpaceEffect {};

// The effect in slot 71 keeps an enable byte at 0x121 (class and field names inferred).
class ImageSpaceEffectOption : public ImageSpaceEffect {
public:
  char cEffectState[0x119];
  bool bEnabled; // 0x121
};

template <class T> struct NiTPrimitiveArray {
  void *vtable;
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  T GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }
};

class ImageSpaceManager {
public:
  ImageSpaceEffect *GetEffect(int aiEffect) const { return pEffectList.GetAt(aiEffect); }
  BSImagespaceShader *GetShaderEffect(int aiEffect) const { return static_cast<BSImagespaceShader *>(GetEffect(aiEffect)); }
  NiPointer<BSTriShape> GetDynamicScreenTriShape() const { return spDynamicScreenTriShape; }
  void RenderEffect(int aiEffect, ImageSpaceEffectParam *apParam) {
    BSImagespaceShader *pShader = GetShaderEffect(aiEffect);
    pShader->Render(GetDynamicScreenTriShape(), apParam);
  }

  int ScissorRect[4];
  NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;
  BSTriShape *spScreenTriShape, *spScreenTriShapeColors, *spDynamicScreenTriShape;
};

namespace BSGraphics {
class State;
class Renderer;
class RenderTargetManager;

// The part of the per-thread render state this function touches (field names inferred).
struct RendererShadowState {
  unsigned int uiStateUpdateFlags;
  char cShaderState[0x14];
  unsigned int uiPSTextureDirtyFlags; // 0x18
  char cRenderState[0xc8 - 0x1c];
  unsigned int uiAlphaBlendMode; // 0xc8
  unsigned int uiPad0cc;
  unsigned int uiDepthStencilDepthMode; // 0xd0
  char cTextureState[0x3a0 - 0xd4];
  unsigned int uiPSTextureFilterMode[16]; // 0x3a0
};
struct Context {
  char cDeviceData[0x1b70];
  RendererShadowState ShadowState;
};
} // namespace BSGraphics

extern BSGraphics::Context *BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;

static inline BSGraphics::RendererShadowState &CurrentShadowState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->ShadowState : BSGraphics_pDefaultContext->ShadowState;
}
static inline unsigned int GetDepthStencilDepthMode() { return CurrentShadowState().uiDepthStencilDepthMode; }
static inline void SetDepthStencilDepthMode(unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiDepthStencilDepthMode != auiMode) {
    rState.uiStateUpdateFlags |= 0x10;
    rState.uiDepthStencilDepthMode = auiMode;
  }
}
static inline void SetAlphaBlendMode(unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiAlphaBlendMode != auiMode) {
    rState.uiStateUpdateFlags |= 0x10;
    rState.uiAlphaBlendMode = auiMode;
  }
}
static inline void SetTextureFilterMode(unsigned int auiStage, unsigned int auiMode) {
  BSGraphics::RendererShadowState &rState = CurrentShadowState();
  if (rState.uiPSTextureFilterMode[auiStage] != auiMode) {
    rState.uiPSTextureDirtyFlags |= 1 << auiStage;
    rState.uiPSTextureFilterMode[auiStage] = auiMode;
  }
}

struct BSBatchRendererState {
  char cPassState[0x1c];
  int iCount; // 0x1c (inferred)
};
class BSShaderAccumulator {
public:
  char cAccumulationState[0x478];
  BSBatchRendererState *pDecalState; // 0x478 (inferred)
};
class ShadowSceneNode {
public:
  char cSceneState[0x2f8];
  float fFogAmount; // 0x2f8 (inferred)
};

extern BSGraphics::State BSGraphics_gState;
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern unsigned int DrawWorld_CompositeThreadStage;
extern NiCamera *DrawWorld_pCamera;
extern BSShaderAccumulator *DrawWorld_spDrawWorldAccum;
extern ShadowSceneNode *DrawWorld_pShadowSceneNode;
extern ImageSpaceManager *ImageSpaceManager_pInstance;
extern BSShader *BSDFCompositeShader_pInstance;
extern bool BSShaderManager_St_ScreenSpaceReflectionsEnabled, BSShaderManager_St_ForceDisableSSR, BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled, DrawWorld_bTiledLighting, DrawWorld_hasWaterPrepass, BSWaterShader_bUnderWater, DrawWorld_b1stPersonEnable;
extern float DrawWorld_fFullFar, DrawWorld_fFullNear;
extern int ImageSpaceEffectTemporalAA_MaskS;

extern void BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
extern void BSThreadStagesManager_SetThreadStage(unsigned int auiStage);
extern void BSGraphics_State_SetCameraData(BSGraphics::State *self, const NiCamera *apCamera, bool aAddJitter, float aDepthNear,
                          float aDepthFar);
extern bool BSShaderAccumulator_GetPassesInGroup(BSShaderAccumulator *self, int aiGroup);
extern void BSGraphics_RenderTargetManager_SetCurrentRenderTarget(BSGraphics::RenderTargetManager *self, int aIndex, int aRenderTarget, int aMode);
extern void BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(BSGraphics::RenderTargetManager *self, int aDepthStencilTarget, int aMode, int aSlice,
                          bool abUseHTILE);
extern void BSGraphics_RenderTargetManager_SetCurrentViewportDefault(BSGraphics::RenderTargetManager *self);
extern BSShader *BSShaderManager_GetShader(int aiShaderIndex);
extern bool BSBatchRenderer_RenderPassImmediately(BSRenderPass *apRenderpass, unsigned int uicurrentPass, bool abAlphaPass);
extern void BSBatchRenderer_EndPass();
extern void BSShaderAccumulator_RenderGeometryGroup(BSShaderAccumulator *self, unsigned int auiGeometryGroup, bool abAlphaPass);
extern void BSGraphics_RenderTargetManager_AcquireDepthStencil(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_Renderer_SetClearColor(BSGraphics::Renderer *self, float r, float g, float b, float a);
extern void BSGraphics_RenderTargetManager_ReleaseDepthStencil(BSGraphics::RenderTargetManager *self, int aDepthTarget);
extern void BSGraphics_RenderTargetManager_AcquireRenderTarget(BSGraphics::RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_RenderTargetManager_ReleaseRenderTarget(BSGraphics::RenderTargetManager *self, int aRenderTarget);
extern void BSGraphics_Renderer_RestorePreviousClearColor(BSGraphics::Renderer *self);
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_BSGraphics_TextureAddressMode_bool(BSGraphics::RenderTargetManager *self, unsigned int aStage, int aRenderTarget, int aMode,
                          bool aCopy);
// Departs from the PDB (SyncDepthTarget(int)): the call site passes a second argument, so the address is shared
// with a two-parameter function.
extern void BSGraphics_RenderTargetManager_SyncRenderTarget(BSGraphics::RenderTargetManager *self, int aDepthTarget, bool abSecond);
extern void DrawWorld_Restore1stPersonToWorld();

namespace DrawWorld {
// src: PC_PDB_2019 0x142855e60
void DeferredComposite() {
  BSDFCompositeShaderEnvmapAccumulator_CopyPendingTexturesToArray();
  BSThreadStagesManager_SetThreadStage(DrawWorld_CompositeThreadStage);
  BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, 0.0f, 1.0f);
  bool bDecals = BSShaderAccumulator_GetPassesInGroup(DrawWorld_spDrawWorldAccum, 10);
  bool bSSR = BSShaderManager_St_ScreenSpaceReflectionsEnabled && !BSShaderManager_St_ForceDisableSSR;
  bool bWetness = BSShaderManager_St_ScreenSpaceSubsurfaceScatteringEnabled;
  bool bSplit = bSSR || bWetness;
  if (bSplit)
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 2, 3);
  else
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
  BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
  BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
  BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
  unsigned int uiFlags = 8;
  if (!bSplit) {
    uiFlags |= 0x20;
    if (!bDecals)
      uiFlags |= 0x40;
    if (ImageSpaceManager_pInstance->GetEffect(69)->IsActive() || ImageSpaceManager_pInstance->GetEffect(70)->IsActive() ||
        static_cast<ImageSpaceEffectOption *>(ImageSpaceManager_pInstance->GetEffect(71))->bEnabled)
      uiFlags |= 0x200;
  }
  if (DrawWorld_pShadowSceneNode->fFogAmount > 0.0f)
    uiFlags |= 0x20000;
  if (DrawWorld_bTiledLighting)
    uiFlags |= 0x10000;
  if (bWetness)
    uiFlags |= 0x80;
  BSRenderPass temppass(BSDFCompositeShader_pInstance, 0, static_cast<BSDFCompositeShader *>(BSShaderManager_GetShader(6))->pScreenGeometry,
                        uiFlags, 0, 0);
  temppass.ucLODMode = 0;
  BSBatchRenderer_RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
  BSBatchRenderer_EndPass();
  if (bDecals) {
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    unsigned int uiOldDepthMode = GetDepthStencilDepthMode();
    SetDepthStencilDepthMode(9);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 30, 3);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 21, false);
    SetDepthStencilDepthMode(uiOldDepthMode);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, -1, 3);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, 0.0f, 1.0f);
    if (ImageSpaceEffectTemporalAA_MaskS == 0)
      ImageSpaceEffectTemporalAA_MaskS = 2;
  } else {
    if (ImageSpaceEffectTemporalAA_MaskS < 1 || ImageSpaceEffectTemporalAA_MaskS > 4 || ImageSpaceEffectTemporalAA_MaskS == 2)
      ImageSpaceEffectTemporalAA_MaskS = 0;
  }
  if (bSSR) {
    BSGraphics_RenderTargetManager_AcquireDepthStencil(&BSGraphics_gRenderTargetManager, 2);
    bool bHadDecals = DrawWorld_hasWaterPrepass;
    DrawWorld_hasWaterPrepass = DrawWorld_spDrawWorldAccum->pDecalState && DrawWorld_spDrawWorldAccum->pDecalState->iCount != 0;
    int iDepthMode = (bHadDecals || DrawWorld_hasWaterPrepass) ? 0 : 3;
    BSGraphics_Renderer_SetClearColor(&BSGraphics_gRenderer, 0.0f, 0.0f, 0.0f, 0.0f);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 4, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, 8, 0);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 2, iDepthMode, 0, false);
    if (DrawWorld_hasWaterPrepass) {
      BSImagespaceShader *pCopy = ImageSpaceManager_pInstance->GetShaderEffect(76);
      BSImagespaceShaderCopyParam copyParam;
      pCopy->Render(ImageSpaceManager_pInstance->GetDynamicScreenTriShape(), &copyParam);
      BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 11, false);
    }
    ImageSpaceManager_pInstance->RenderEffect(195, 0);
    BSGraphics_RenderTargetManager_ReleaseDepthStencil(&BSGraphics_gRenderTargetManager, 2);
    SetAlphaBlendMode(0);
    SetDepthStencilDepthMode(2);
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, 0.0f, 1.0f);
    ImageSpaceManager_pInstance->RenderEffect(196, 0);
    BSGraphics_RenderTargetManager_AcquireRenderTarget(&BSGraphics_gRenderTargetManager, 6);
    ImageSpaceManager_pInstance->RenderEffect(197, 0);
    ImageSpaceManager_pInstance->RenderEffect(198, 0);
    BSGraphics_RenderTargetManager_ReleaseRenderTarget(&BSGraphics_gRenderTargetManager, 6);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
    BSGraphics_Renderer_RestorePreviousClearColor(&BSGraphics_gRenderer);
  } else {
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 1, -1, 3);
    BSGraphics_RenderTargetManager_SetCurrentDepthStencilTarget(&BSGraphics_gRenderTargetManager, 1, 3, 0, false);
    BSGraphics_RenderTargetManager_SetCurrentViewportDefault(&BSGraphics_gRenderTargetManager);
  }
  BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, false, DrawWorld_fFullNear, DrawWorld_fFullFar);
  if (bSplit) {
    unsigned int uiFogFlags = 0x20;
    if (!bDecals)
      uiFogFlags |= 0x40;
    if (bSSR)
      uiFogFlags |= 0x800;
    if (bWetness) {
      uiFogFlags |= 0x100;
      BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_BSGraphics_TextureAddressMode_bool(&BSGraphics_gRenderTargetManager, 15, 40, 0, false);
      SetTextureFilterMode(15, 0);
    }
    if (DrawWorld_bTiledLighting)
      uiFogFlags |= 0x10000;
    if (ImageSpaceManager_pInstance->GetEffect(69)->IsActive() || ImageSpaceManager_pInstance->GetEffect(70)->IsActive() ||
        static_cast<ImageSpaceEffectOption *>(ImageSpaceManager_pInstance->GetEffect(71))->bEnabled)
      uiFogFlags |= 0x200;
    if (uiFogFlags) {
      BSRenderPass temppassfog(BSDFCompositeShader_pInstance, 0,
                               static_cast<BSDFCompositeShader *>(BSShaderManager_GetShader(6))->pScreenGeometry, uiFogFlags, 0,
                               0);
      temppassfog.ucLODMode = 0;
      BSBatchRenderer_RenderPassImmediately(&temppassfog, temppassfog.uiPassEnum, false);
      BSBatchRenderer_EndPass();
    }
  }
  if (bDecals) {
    BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
    BSRenderPass temppass(BSDFCompositeShader_pInstance, 0, static_cast<BSDFCompositeShader *>(BSShaderManager_GetShader(6))->pScreenGeometry,
                          BSWaterShader_bUnderWater ? 0x8040 : 0x40, 0, 0);
    temppass.ucLODMode = 0;
    BSBatchRenderer_RenderPassImmediately(&temppass, temppass.uiPassEnum, false);
    BSBatchRenderer_EndPass();
    BSGraphics_RenderTargetManager_SetCurrentRenderTarget(&BSGraphics_gRenderTargetManager, 0, 1, 3);
    BSShaderAccumulator_RenderGeometryGroup(DrawWorld_spDrawWorldAccum, 10, false);
    BSGraphics_RenderTargetManager_SyncRenderTarget(&BSGraphics_gRenderTargetManager, 2, false);
  }
  BSGraphics_State_SetCameraData(&BSGraphics_gState, DrawWorld_pCamera, true, DrawWorld_fFullNear, DrawWorld_fFullFar);
  if (DrawWorld_b1stPersonEnable)
    DrawWorld_Restore1stPersonToWorld();
}
} // namespace DrawWorld
}   // namespace ns_DrawWorld_DeferredComposite
