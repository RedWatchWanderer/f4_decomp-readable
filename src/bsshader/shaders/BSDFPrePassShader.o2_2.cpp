// Functions of bsshader/shaders/BSDFPrePassShader in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"

// @f4 0x142862000
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSDFPrePassShader_SetupTechnique {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct Vec4 {
  float x, y, z, w;
};
struct ClipVolume {
  NiPoint3 center, extent;
};
struct SourceResource {
  void *view;
  unsigned char descriptor[0x34];
  unsigned char minimumLod;
};
struct SourceTexture {
  unsigned char textureInfo[0x38];
  SourceResource *resource;
};
struct RendererShadowState {
  unsigned uiDirty, otherDirty[4], uiPSTextureDirty, uiPSTextureStateDirty;
  unsigned char bufferState[0x2a - 0x1c];
  bool UsesVertexIndexBuffer;
  unsigned char targetState[0xa8 - 0x2b];
  unsigned eDepthStencilDepthMode, eDepthStencilStencilMode,
      eDepthStencilExMode;
  unsigned char blendState[0xd0 - 0xb4];
  unsigned eAlphaBlendWriteMode;
  unsigned char textureState[0x360 - 0xd4];
  unsigned ePSTextureAddressMode[16], ePSTextureFilterMode[16];
  void *pPSTexture[16];
  unsigned uiPSTextureMinLodMode[16];
  unsigned char computeState[0x620 - 0x4a0];
  void *pVertexConstantBuffer[3], *pPixelConstantBuffer[3];
  unsigned char shaderState[0x6b0 - 0x650];
  NiPoint3A PosAdjust;
};
struct RenderThread {
  unsigned char rendererData[0x1b70];
  RendererShadowState state;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *base[7];
  BindBuffers VSSetConstantBuffers;
  void *drawAndMap[7];
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct ShaderLayout {
  unsigned char shaderData[0x58];
  unsigned char offset[48];
};
struct ConstantGroup {
  void *buffer;
  float *data;
  Vec4 &at(unsigned char offset) {
    return *reinterpret_cast<Vec4 *>(data + offset);
  }
};
struct SceneData {
  unsigned char scene[0x2fc];
  float scale;
};
class BSShader {
protected:
  bool BeginTechnique(unsigned, unsigned, unsigned, unsigned);
public:
  virtual bool SetupTechnique(unsigned);
  unsigned char shaderData[0x110];
};
class BSDFPrePassShader : public BSShader {
  unsigned uiCurrentTechniqueID, uiCurrentDecl;

public:
  virtual bool SetupTechnique(unsigned auiCurrentPass);
};

extern __declspec(thread) RenderThread *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern RenderThread *BSGraphics_pDefaultContext;
extern char BSGraphics_gRenderer, BSGraphics_gRenderTargetManager;
extern SceneData *BSShaderManager_St;
extern ShaderLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern Vec4 BSGraphics_Renderer_GetShaderConstantPointer_tmp[4], BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[4], BSShaderManager_St_LoadedRange_r;
extern ClipVolume BSShaderManager_St_ClipVolume_0_x;
extern int BSShaderManager_St_uiPipboyScreenTarget;
extern bool ForceZWrites, bTextureTransformOff_2;
extern float fLODLandSpecPower_uValue_str, fLODLandSpecScale_uValue_str, fPipboyScreenGlassDepth_uValue_str, fPipboyScreenGlassRefractStrength_uValue_str,
    BSShaderManager_St_fPipboyScreenDiffuseIntensityWA, BSShaderManager_St_fPipboyScreenEmitIntensityWA;
extern SourceTexture *BSGraphics_gState_pDefaultHeightMap_m_pObject;
namespace BSDFPrePassShaderMacros {
  unsigned GetVertexShaderID(unsigned);
  unsigned GetPixelShaderID(unsigned);
}
extern unsigned BSDFPrePassShaderMacros_GetHullShaderID(unsigned), BSDFPrePassShaderMacros_GetDomainShaderID(unsigned);
// Both shader layouts supply the same table of byte offsets.
// The renderer and the render target manager are only passed by address.
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(void *, ShaderLayout *, int);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(void *, ShaderLayout *, int);
namespace BSGraphics { void CheckCurrentThread(); }
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(void *, unsigned, int, bool);

__forceinline RendererShadowState &currentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
inline void setIndexBuffer(bool enabled) {
  RendererShadowState &ia = currentState();
  if (enabled != ia.UsesVertexIndexBuffer) {
    ia.uiDirty |= 32;
    ia.UsesVertexIndexBuffer = enabled;
  }
}
inline void setWriteMode(unsigned mode) {
  RendererShadowState &state = currentState();
  if (state.eAlphaBlendWriteMode != mode) {
    state.eAlphaBlendWriteMode = mode;
    state.uiDirty |= 16;
  }
}
inline void setDepthEx(unsigned mode) {
  RendererShadowState &state = currentState();
  if (state.eDepthStencilExMode != mode) {
    state.eDepthStencilExMode = mode;
    state.uiDirty |= 4;
  }
}
inline void setResource(unsigned slot, SourceTexture *texture) {
  SourceResource *resource = texture ? texture->resource : 0;
  void *view = resource ? resource->view : 0;
  RendererShadowState &s = currentState();
  if (s.pPSTexture[slot] != view) {
    s.pPSTexture[slot] = view;
    s.uiPSTextureDirty |= 1u << slot;
    if (resource && s.uiPSTextureMinLodMode[slot] != resource->minimumLod) {
      s.uiPSTextureMinLodMode[slot] = resource->minimumLod;
      s.uiPSTextureStateDirty |= 1u << slot;
    }
  }
}
inline void setSampler(unsigned slot, unsigned address, unsigned filter) {
  RendererShadowState &s = currentState();
  if (s.ePSTextureAddressMode[slot] != address) {
    s.uiPSTextureStateDirty |= 1u << slot;
    s.ePSTextureAddressMode[slot] = address;
  }
  if (s.ePSTextureFilterMode[slot] != filter) {
    s.uiPSTextureStateDirty |= 1u << slot;
    s.ePSTextureFilterMode[slot] = filter;
  }
}
inline void setAddressMode(RendererShadowState &s, unsigned slot, unsigned address) {
  if (s.ePSTextureAddressMode[slot] != address) {
    s.ePSTextureAddressMode[slot] = address;
    s.uiPSTextureStateDirty |= 1u << slot;
  }
}
inline void setFilterMode(RendererShadowState &filterState, unsigned slot, unsigned filter) {
  if (filterState.ePSTextureFilterMode[slot] != filter) {
    filterState.ePSTextureFilterMode[slot] = filter;
    filterState.uiPSTextureStateDirty |= 1u << slot;
  }
}
inline void applyGroup(ConstantGroup *group, unsigned level, bool vertex) {
  BSGraphics::CheckCurrentThread();
  if (group->buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
  BSGraphics::CheckCurrentThread();
  RendererShadowState &s = currentState();
  void *&bound =
      vertex ? s.pVertexConstantBuffer[level] : s.pPixelConstantBuffer[level];
  if (group->buffer != bound) {
    if (vertex)
      BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, level, 1,
                                                   &group->buffer);
    else
      BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, level, 1,
                                                   &group->buffer);
    bound = group->buffer;
  }
}

// src: PC_PDB_2019 0x142862000
bool BSDFPrePassShader::SetupTechnique(unsigned auiCurrentPass) {
  unsigned vs = BSDFPrePassShaderMacros::GetVertexShaderID(auiCurrentPass);
  unsigned hs = BSDFPrePassShaderMacros_GetHullShaderID(auiCurrentPass);
  unsigned ds = BSDFPrePassShaderMacros_GetDomainShaderID(auiCurrentPass);
  unsigned ps = BSDFPrePassShaderMacros::GetPixelShaderID(auiCurrentPass);
  bool success = BeginTechnique(vs, hs, ds, ps);
  if (success) {
    uiCurrentTechniqueID = auiCurrentPass;
    uiCurrentDecl = auiCurrentPass & 255;
    bool procedural =
        (auiCurrentPass & (1u << 28)) && (auiCurrentPass & (1u << 27));
    setIndexBuffer(!procedural);
    ConstantGroup *pixel = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 0);
    if (auiCurrentPass & (1u << 15))
      setWriteMode(1);
    else
      setWriteMode(2);
    unsigned mask = 0x234806a4 | (procedural ? 0u : (1u << 28));
    if (!(auiCurrentPass & mask) && !ForceZWrites) {
      RendererShadowState &s = currentState();
      if (s.eDepthStencilDepthMode != 1) {
        s.uiDirty |= 4;
        s.eDepthStencilDepthMode = 1;
      }
    }
    if (auiCurrentPass & (1u << 12)) {
      if (currentState().eDepthStencilDepthMode == 1)
        setDepthEx(13);
      else
        setDepthEx(12);
    }
    ConstantGroup *vertex = 0;
    if ((auiCurrentPass & (1u << 9)) && !(auiCurrentPass & (1u << 29))) {
      vertex = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
      unsigned char slot = BSShader_pCurrentVertexShader->offset[22];
      Vec4 &out = slot != 255 ? vertex->at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp[0];
      const NiPoint3 &pos = currentState().PosAdjust;
      out.x = BSShaderManager_St_LoadedRange_r.x - pos.x;
      out.y = BSShaderManager_St_LoadedRange_r.y - pos.y;
      out.z = BSShaderManager_St_LoadedRange_r.z - 15.0f;
      out.w = BSShaderManager_St_LoadedRange_r.w - 15.0f;
    }
    if (auiCurrentPass & (1u << 29)) {
      if (!vertex)
        vertex = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
      const NiPoint3 &pos = currentState().PosAdjust;
      unsigned char slot = BSShader_pCurrentVertexShader->offset[41];
      Vec4 *out = slot != 255 ? &vertex->at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
      ClipVolume adjustedClipVolume;
      const float x = BSShaderManager_St_ClipVolume_0_x.center.x - pos.x;
      const float y = BSShaderManager_St_ClipVolume_0_x.center.y - pos.y;
      const float z = BSShaderManager_St_ClipVolume_0_x.center.z - pos.z;
      adjustedClipVolume.center = NiPoint3(x, y, z);
      adjustedClipVolume.extent = BSShaderManager_St_ClipVolume_0_x.extent;
      memcpy_s(out, sizeof(NiPoint3), &adjustedClipVolume.center,
               sizeof(NiPoint3));
      memcpy_s(out + 1, sizeof(NiPoint3), &adjustedClipVolume.extent,
               sizeof(NiPoint3));
    }
    if (vertex)
      applyGroup(vertex, 0, true);
    if (auiCurrentPass & (1u << 5)) {
      for (unsigned slot = 0; slot < 16; ++slot) {
        setResource(slot, BSGraphics_gState_pDefaultHeightMap_m_pObject);
        setAddressMode(currentState(), slot, 3);
        setFilterMode(currentState(), slot, 3);
      }
      setSampler(15, 3, 1);
    }
    unsigned char slot = BSShader_pCurrentPixelShader->offset[18];
    if (slot != 255) {
      Vec4 &out = pixel->at(slot);
      out.x = fLODLandSpecPower_uValue_str;
      out.y = fLODLandSpecScale_uValue_str;
      const NiPoint3 &pos = currentState().PosAdjust;
      out.z = pos.x;
      out.w = pos.y;
    }
    if ((auiCurrentPass & (1u << 16)) && !(auiCurrentPass & (1u << 11)))
      BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, 4, BSShaderManager_St_uiPipboyScreenTarget, false);
    if (BSShader_pCurrentVertexShader->offset[21] != 255) {
      ConstantGroup *material = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 1);
      unsigned char offset = BSShader_pCurrentVertexShader->offset[21];
      Vec4 &out = offset != 255 ? material->at(offset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp[0];
      out.x = 0;
      out.y = 0;
      out.z = 1;
      out.w = 1;
      applyGroup(material, 1, true);
      bTextureTransformOff_2 = true;
    }
    if ((auiCurrentPass & (1u << 23)) && !(auiCurrentPass & (1u << 10))) {
      unsigned char offset = BSShader_pCurrentPixelShader->offset[16];
      Vec4 &out = offset != 255 ? pixel->at(offset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[0];
      out.x = fPipboyScreenGlassDepth_uValue_str;
      out.y = fPipboyScreenGlassRefractStrength_uValue_str;
      out.z = BSShaderManager_St_fPipboyScreenDiffuseIntensityWA;
      out.w = BSShaderManager_St_fPipboyScreenEmitIntensityWA;
      BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, 4, BSShaderManager_St_uiPipboyScreenTarget, false);
      setSampler(4, 0, 3);
    }
    slot = BSShader_pCurrentPixelShader->offset[6];
    if (slot != 255) {
      Vec4 &out = pixel->at(slot);
      out.x = BSShaderManager_St->scale;
      out.y = 0;
      out.z = 0;
      out.w = 0;
    }
    applyGroup(pixel, 0, false);
  }
  return success;
}
}   // namespace ns_BSDFPrePassShader_SetupTechnique
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
