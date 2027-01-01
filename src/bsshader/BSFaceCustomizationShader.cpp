// Functions of bsshader/BSFaceCustomizationShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include "types/BSShaderMaterial.h"
#include "types/BSFaceCustomizationShader.h"
#include "types/BSRenderPass.h"
#include "enums/BSGraphics.h"

// @f4 0x142883b20  bsshader/BSFaceCustomizationShader.cpp:72
namespace ns_BSFaceCustomizationShader_dtor {
class BSTriShape
{
public:
    virtual ~BSTriShape();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct BSFaceCustomizationShader
{
    const void* const* shaderDispatch;
    uint32_t m_uiRefCount;
    const void* const* secondaryDispatch;
    unsigned char shaderState[0x108];
    BSTriShape* spScreenTriShape;
};

extern const void* const BSFaceCustomizationShader_vftable_NiRefObject[];
extern const void* const BSFaceCustomizationShader_vftable_BSReloadShaderI[];
extern BSFaceCustomizationShader* BSFaceCustomizationShader_pInstance;

void BSShader_dtor(BSFaceCustomizationShader* shader);

void BSFaceCustomizationShader_dtor(BSFaceCustomizationShader* shader)
{
    shader->shaderDispatch = BSFaceCustomizationShader_vftable_NiRefObject;
    shader->secondaryDispatch = BSFaceCustomizationShader_vftable_BSReloadShaderI;
    BSFaceCustomizationShader_pInstance = 0;

    BSTriShape* resource = shader->spScreenTriShape;
    if (resource && !_InterlockedDecrement(&resource->m_uiRefCount))
        resource->DeleteThis();

    BSShader_dtor(shader);
}
}   // namespace ns_BSFaceCustomizationShader_dtor

// @f4 0x142883b80  bsshader/BSFaceCustomizationShader.cpp:125
namespace ns_BSFaceCustomizationShader_SetupTechnique {
struct TextureResource {
  void *view;
  unsigned char resourceData[0x34];
  unsigned char minimumLod;
};

struct TextureStageState {
  unsigned addressMode[16];
  unsigned filterMode[16];
  void *views[16];
  unsigned minimumLod[16];
};

struct TexturePipelineState {
  unsigned renderFlags[3];
  unsigned pixelViewsDirty, pixelSamplersDirty;
  unsigned vertexViewsDirty, vertexSamplersDirty;
  unsigned char pipelineData[0x220 - 0x1c];
  TextureStageState pixel;
  TextureStageState vertex;
};

struct ShaderContext {
  unsigned char contextData[0x1b70];
  TexturePipelineState state;
};

extern __declspec(thread) ShaderContext *BSGraphics_pCurContext;
extern ShaderContext *BSGraphics_pDefaultContext;

extern TextureResource *BSFaceCustomizationShader_pmaskTexA[5];

inline TexturePipelineState &currentState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
inline void updateVertexView(TexturePipelineState &state, unsigned slot,
                             TextureResource *texture, void *view) {
  if (state.vertex.views[slot] != view) {
    state.vertexViewsDirty |= 1u << slot;
    state.vertex.views[slot] = view;
    if (texture && state.vertex.minimumLod[slot] != texture->minimumLod) {
      state.vertex.minimumLod[slot] = texture->minimumLod;
      state.vertexSamplersDirty |= 1u << slot;
    }
  }
}
inline void setVertexSampler(unsigned slot, unsigned addressMode,
                             unsigned filterMode) {
  TexturePipelineState &state = currentState();
  if (state.vertex.addressMode[slot] != addressMode) {
    state.vertexSamplersDirty |= 1u << slot;
    state.vertex.addressMode[slot] = addressMode;
  }
  if (state.vertex.filterMode[slot] != filterMode) {
    state.vertexSamplersDirty |= 1u << slot;
    state.vertex.filterMode[slot] = filterMode;
  }
}
extern unsigned BSFaceCustomizationShaderMacros_GetVertexShaderID(unsigned);
extern unsigned BSFaceCustomizationShaderMacros_GetPixelShaderID(unsigned);
struct BSFaceCustomizationShader {
  unsigned char shaderData[0x118];
  unsigned uiCurrentTechniqueID, uiCurrentDecl;
  bool SetupTechnique(unsigned technique);
  bool BSShader_BeginTechnique(unsigned vertex, unsigned pixel, unsigned geometry,
                     unsigned flags);
};
// src: RTTI and BSShader virtual slot 2
bool BSFaceCustomizationShader::SetupTechnique(unsigned auiCurrentPass) {
  unsigned uivsid = BSFaceCustomizationShaderMacros_GetVertexShaderID(auiCurrentPass);
  unsigned uipsid = BSFaceCustomizationShaderMacros_GetPixelShaderID(auiCurrentPass);
  bool success = BSShader_BeginTechnique(uivsid, 0, 0, uipsid);
  if (success) {
    uiCurrentTechniqueID = auiCurrentPass;
    uiCurrentDecl = 0;
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[0];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 0, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[1];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 1, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[2];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 2, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[3];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 3, texture, view);
    }
    {
      TextureResource *texture = BSFaceCustomizationShader_pmaskTexA[4];
      void *view = texture ? texture->view : 0;
      TexturePipelineState &state = currentState();
      updateVertexView(state, 4, texture, view);
    }
    setVertexSampler(0, 0, 1);
    setVertexSampler(1, 0, 1);
    setVertexSampler(2, 0, 1);
    setVertexSampler(3, 0, 1);
    setVertexSampler(4, 0, 1);
  }
  return success;
}
}   // namespace ns_BSFaceCustomizationShader_SetupTechnique

// @f4 0x142883f20  bsshader/BSFaceCustomizationShader.cpp:169
namespace ns_BSFaceCustomizationShader_RestoreTechnique {
// Shader virtual function slot 3: render state setup for a technique,
// then runs the shared technique setup.

struct RenderContext;

template <class Field, class Object>
static inline Field& RenderField(Object* object, size_t offset)
{
    return *reinterpret_cast<Field*>(reinterpret_cast<uint8_t*>(object) + offset);
}

// Render state block of a renderer context; the word at +0 records which states changed.
struct RenderStateBlock {
    uint32_t& Dirty() { return RenderField<uint32_t>(this, 0); }
    uint32_t& DirtyViews() { return RenderField<uint32_t>(this, 0x14); }
    uint8_t& ViewSlotSet() { return RenderField<uint8_t>(this, 0x28); }
    uint8_t& AlphaToCoverage() { return RenderField<uint8_t>(this, 0x2a); }
    uint32_t& StencilMode() { return RenderField<uint32_t>(this, 0xc4); }
    uint32_t& DepthMode() { return RenderField<uint32_t>(this, 0xd0); }
    uint32_t& ModeC0() { return RenderField<uint32_t>(this, 0xc0); }
    uint32_t& ModeC8() { return RenderField<uint32_t>(this, 0xc8); }
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
        }
    }

    void SetDepthMode(uint32_t mode)
    {
        if (DepthMode() != mode) {
            Dirty() |= 0x10;
            DepthMode() = mode;
        }
    }
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSFaceCustomizationShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSFaceCustomizationShader* shader);

void BSFaceCustomizationShader::RestoreTechnique(uint32_t auiCurrentPass)
{
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeC8() != 0) {
            state.Dirty() |= 0x10;
            state.ModeC8() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    StateOf(BSGraphics_pCurContext).ClearView(0);
    StateOf(BSGraphics_pCurContext).ClearView(1);
    StateOf(BSGraphics_pCurContext).ClearView(2);
    StateOf(BSGraphics_pCurContext).ClearView(3);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSFaceCustomizationShader_RestoreTechnique

// @f4 0x142884090  bsshader/BSFaceCustomizationShader.cpp:191
namespace ns_BSFaceCustomizationShader_SetupMaterial {

class BSFaceCustomizationShader {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::SetupMaterial(const BSShaderMaterial* apMaterial)
{
}
}   // namespace ns_BSFaceCustomizationShader_SetupMaterial

// @f4 0x1428840a0  bsshader/BSFaceCustomizationShader.cpp:200


// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::RestoreMaterial(const BSShaderMaterial* material)
{
}

// @f4 0x1428840b0  bsshader/BSFaceCustomizationShader.cpp:207
namespace ns_BSFaceCustomizationShader_SetupGeometry {
struct FaceColor {
  float r, g, b, a;
};
struct FaceLayout {
  unsigned char shaderData[0x58];
  unsigned char offsets[0x18];
};
struct ConstantGroup {
  void *pBuffer;
  float *pData;
  FaceColor &at(unsigned char offset) {
    return *reinterpret_cast<FaceColor *>(pData + offset);
  }
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct DeviceContext;
typedef void (*BindBuffers)(DeviceContext *, unsigned, unsigned, void *const *);
struct DeviceMethods {
  void *baseMethods[7];
  BindBuffers VSSetConstantBuffers;
  void *drawMethods[6];
  long (*Map)(DeviceContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(DeviceContext *, void *, unsigned);
  BindBuffers PSSetConstantBuffers;
};
struct DeviceContext {
  DeviceMethods *methods;
};
struct BSGraphics_RendererShadowState {
  unsigned uiDirty;
  char blendState[0xcc];
  unsigned eAlphaBlendWriteMode;
  char otherBindings[0x630 - 0xd4];
  void *vertex;
  void *otherVertexBuffers[2];
  void *pixel;
};
struct BSGraphics_Context {
  char deviceData[0xa08];
  void *customizationBuffer;
  char otherResources[0x1b50 - 0xa10];
  void *MiscConstantGroup_pBuffer;
  char contextState[0x18];
  BSGraphics_RendererShadowState bindings;
};

extern BSGraphics_Context *BSGraphics_pDefaultContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern __declspec(thread) BSGraphics_Context *BSGraphics_pCurContext;
extern FaceLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern FaceColor BSGraphics_Renderer_GetShaderConstantPointer_tmp_2, BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_Context *, FaceLayout *, unsigned);
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_Context *, FaceLayout *, unsigned);

static inline BSGraphics_RendererShadowState &currentBindings() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->bindings : BSGraphics_pDefaultContext->bindings;
}

extern float BSFaceCustomizationShader_uiTextureCount, BSGraphics_gRenderTargetManager_pRenderTargetDataA_16_uiWidth, BSGraphics_gRenderTargetManager_pRenderTargetDataA_16_uiHeight;
extern void *BSFaceCustomizationShader_uiTextureFlags, *BSFaceCustomizationShader_fTintColors, *BSFaceCustomizationShader_fBlendMult, *BSFaceCustomizationShader_uiMapIndices;

static inline void mapConstants(ConstantGroup &group) {
  if (group.pBuffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.pBuffer, 0, 4, 0, &mapped);
    group.pData = static_cast<float *>(mapped.data);
  }
}
static inline void unmapConstants(ConstantGroup &group) {
  if (group.pBuffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.pBuffer, 0);
}

static inline char *mapBuffer(void *buffer) {
  MappedResource mapped;
  BSGraphics_pContext->methods->Map(BSGraphics_pContext, buffer, 0, 4, 0, &mapped);
  return static_cast<char *>(mapped.data);
}
struct BSFaceCustomizationShader {
  void SetupGeometry();
};

// src: RTTI BSFaceCustomizationShader, shader geometry override.
void BSFaceCustomizationShader::SetupGeometry() {
  FaceLayout *layout = BSShader_pCurrentVertexShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &vertex = *BSGraphics_Context_GetConstantBuffer_VertexShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  mapConstants(vertex);
  layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &pixel = *BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  mapConstants(pixel);
  unsigned char slot = BSShader_pCurrentVertexShader->offsets[17];
  FaceColor &ftransf = slot != 255 ? vertex.at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
  ftransf.r = 1;
  ftransf.g = 1;
  ftransf.b = 0;
  ftransf.a = 0;
  slot = BSShader_pCurrentPixelShader->offsets[0];
  FaceColor &puidata = slot != 255 ? pixel.at(slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
  memcpy(&puidata.r, &BSFaceCustomizationShader_uiTextureCount, sizeof(float));
  memcpy(&puidata.g, &BSGraphics_gRenderTargetManager_pRenderTargetDataA_16_uiWidth, sizeof(float));
  memcpy(&puidata.b, &BSGraphics_gRenderTargetManager_pRenderTargetDataA_16_uiHeight, sizeof(float));
  BSGraphics_CheckCurrentThread();
  unmapConstants(vertex);
  unmapConstants(pixel);
  BSGraphics_CheckCurrentThread();
  BSGraphics_RendererShadowState &state = currentBindings();
  if (vertex.pBuffer != state.vertex) {
    BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &vertex.pBuffer);
    state.vertex = vertex.pBuffer;
  }
  if (pixel.pBuffer != state.pixel) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &pixel.pBuffer);
    state.pixel = pixel.pBuffer;
  }
  BSGraphics_CheckCurrentThread();
  void *&buffer = BSGraphics_pCurContext->MiscConstantGroup_pBuffer;
  buffer = BSGraphics_pCurContext->customizationBuffer;
  char *pcustomConstants = mapBuffer(buffer);
  memcpy_s(pcustomConstants, 512, BSFaceCustomizationShader_uiTextureFlags, 512);
  memcpy_s(pcustomConstants + 512, 2048, BSFaceCustomizationShader_fTintColors, 2048);
  memcpy_s(pcustomConstants + 2560, 512, BSFaceCustomizationShader_fBlendMult, 512);
  memcpy_s(pcustomConstants + 3072, 2048, BSFaceCustomizationShader_uiMapIndices, 2048);
  BSGraphics_CheckCurrentThread();
  if (buffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, buffer, 0);
  BSGraphics_CheckCurrentThread();
  BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 12, 1, &buffer);
  BSGraphics_RendererShadowState &endState = currentBindings();
  if (endState.eAlphaBlendWriteMode != 2) {
    endState.uiDirty |= 16;
    endState.eAlphaBlendWriteMode = 2;
  }
}
}   // namespace ns_BSFaceCustomizationShader_SetupGeometry

// @f4 0x1428843f0  bsshader/BSFaceCustomizationShader.cpp:263


// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSFaceCustomizationShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
}

// @f4 0x142884400  bsshader/BSFaceCustomizationShader.cpp:80
// Returns zero.
int BSFaceCustomizationShader_GetShaderDeclFromID() { return 0; }

// @f4 0x142884410  bsshader/BSFaceCustomizationShader.cpp:276
void BSsprintf_char_uint64(void* buffer, uint32_t size, const char* text);

// Writes "BSFaceCustomization" into the buffer.
void BSFaceCustomizationShader_GetTechniqueName(void* unused1, void* auiTechniqueID, void* apBuffer, uint32_t auiBufferSize)
{
    BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSFaceCustomization");
}

// @f4 0x142884430  bsshader/BSFaceCustomizationShader.cpp:285
// mov eax, 1. // src: reasoned name

int BSFaceCustomizationShader_GetTechniqueCount(void)
{
    return 1;
}

// @f4 0x142884440
namespace ns_BSFaceCustomizationShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;extern void* BSFaceCustomizationShader_vftable_NiRefObject[];extern void* BSFaceCustomizationShader_vftable_BSReloadShaderI[];extern void* BSFaceCustomizationShader_pInstance;struct NiRefObject{virtual void v0();virtual void DeleteThis();long m_uiRefCount;};
struct BSFaceCustomizationShader{void* vtable;void* field08;void* secondVtable;void* field18;void* field20;void* field28;void* field30;void* VertexShaderMap_pTerminator;void* field40;void* VertexShaderMap_pTable;void* field50;void* field58;void* field60;void* HullShaderMap_pTerminator;void* field70;void* HullShaderMap_pTable;void* field80;void* field88;void* field90;void* DomainShaderMap_pTerminator;void* fielda0;void* DomainShaderMap_pTable;void* fieldb0;void* fieldb8;void* fieldc0;void* PixelShaderMap_pTerminator;void* fieldd0;void* PixelShaderMap_pTable;void* fielde0;void* fielde8;void* fieldf0;void* ComputeShaderMap_pTerminator;void* field100;void* ComputeShaderMap_pTable;void* pFXPFilename;void* field118;NiRefObject* spScreenTriShape;void BSShader_dtor();BSFaceCustomizationShader* BSFaceCustomizationShader_scalar_deleting_dtor(unsigned);};BSFaceCustomizationShader* BSFaceCustomizationShader::BSFaceCustomizationShader_scalar_deleting_dtor(unsigned flags){vtable=BSFaceCustomizationShader_vftable_NiRefObject;secondVtable=BSFaceCustomizationShader_vftable_BSReloadShaderI;BSFaceCustomizationShader_pInstance=0;NiRefObject* p=spScreenTriShape;if(p&&!_InterlockedDecrement(&p->m_uiRefCount))p->DeleteThis();BSShader_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace ns_BSFaceCustomizationShader_scalar_deleting_dtor
