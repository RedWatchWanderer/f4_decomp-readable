// Functions of bsshader/shaders/BSParticleShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1428bee80
namespace ns_BSParticleShader_ctor {
uint64_t BSShader_ctor(uint64_t, uint64_t);

extern unsigned char string_3540[];
extern unsigned char BSParticleShader_vftable[];
extern unsigned char BSParticleShader_vftable_2[];
extern uint64_t BSParticleShader_pInstance;

uint64_t BSParticleShader_ctor(uint64_t arg1)
{
    BSShader_ctor(arg1, reinterpret_cast<uintptr_t>(string_3540));
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 3;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSParticleShader_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSParticleShader_vftable_2);
    BSParticleShader_pInstance = arg1;
    return arg1;
}
}   // namespace ns_BSParticleShader_ctor

// @f4 0x1428beed0
namespace ns_BSParticleShader_dtor {
extern void* BSParticleShader_vftable[]; // ??_7BSParticleShader@@6B@
extern void* BSParticleShader_vftable_2[]; // the vtable of the reload interface part at 0x10

class BSParticleShader;
extern BSParticleShader* BSParticleShader_pInstance; // BSParticleShader::pInstance

void BSShader_DeleteShaders();                         // releases the shared particle resources
void BSShader_dtor(BSParticleShader* shader); // BSShader destructor

// src: RTTI
class BSParticleShader
{
public:
    void BSParticleShader_dtor();

    void**   vtable;       // 0x00
    uint64_t unk08;
    void**   reloadVtable; // 0x10, the BSReloadShaderI part
};

// Destructor: reinstalls this class's vtables, clears the instance pointer, releases the shared resources, then
// destroys the base part.
void BSParticleShader::BSParticleShader_dtor()
{
    vtable = BSParticleShader_vftable;
    reloadVtable = BSParticleShader_vftable_2;
    BSParticleShader_pInstance = NULL;
    BSShader_DeleteShaders();
    BSShader_dtor(this);
}
}   // namespace ns_BSParticleShader_dtor

// @f4 0x1428bef20
namespace ns_BSParticleShader_RestoreTechnique {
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
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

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

struct BSParticleShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSParticleShader* shader);

void BSParticleShader::RestoreTechnique(uint32_t technique)
{
    if (technique != 4 && technique != 5) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.BlendMode() != 3) {
            state.Dirty() |= 4;
            state.BlendMode() = 3;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSParticleShader_RestoreTechnique

// @f4 0x1428bef80
namespace ns_BSParticleShader_SetupTechnique {
struct RenderPassState {
  unsigned int dirty;
  unsigned char stateData[0xa8 - 4];
  unsigned int depthMode;
  unsigned char pipelineBindings[0x620 - 0xac];
  void *geometryConstantBuffer;
};

struct RenderPassContext {
  unsigned char contextData[0x1b70];
  RenderPassState state;
};

struct ContextMethods {
  void *deviceMethods[7];
  void (*VSSetConstantBuffers)(void *, unsigned, unsigned, void **);
  void *shaderMethods[7];
  void (*Unmap)(void *, void *, unsigned);
};
struct DeviceContext {
  ContextMethods *methods;
};

struct ConstantGroup {
  void *buffer;
  float *data;
};
struct VertexShaderInfo {
  unsigned char shaderData[0x73];
  unsigned char constantIndex;
};

extern __declspec(thread) RenderPassContext *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern RenderPassContext *BSGraphics_pDefaultContext;
extern VertexShaderInfo *BSShader_pCurrentVertexShader;
extern char BSGraphics_gRenderer;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];
extern unsigned BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth;
extern unsigned BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
extern float BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern float BSParticleShader_fFOVAdjust;

inline RenderPassState &CurrentPassState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

class BSShader;
extern unsigned int BSParticleShaderMacros_GetVertexShaderID(unsigned int auiID);
extern unsigned int BSParticleShaderMacros_GetPixelShaderID(unsigned int auiID);
extern bool BSShader_BeginTechnique(BSShader *self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(void *self, void *apShader, int aeLevel);
extern void BSGraphics_CheckCurrentThread();

class BSShader {
public:
  virtual void Destroy();
  unsigned char shaderData[0x110];
};
class BSParticleShader : public BSShader {
public:
  unsigned int uiCurrentTechniqueID;
  virtual bool SetupTechnique(unsigned int auiCurrentPass);
};

// src: PC_PDB_2019 0x1428bef80
bool BSParticleShader::SetupTechnique(unsigned int auiCurrentPass) {
  unsigned int vertexShaderID = BSParticleShaderMacros_GetVertexShaderID(auiCurrentPass);
  unsigned int pixelShaderID = BSParticleShaderMacros_GetPixelShaderID(auiCurrentPass);
  bool result = BSShader_BeginTechnique(this, vertexShaderID, 0, 0, pixelShaderID);
  if (result) {
    ConstantGroup *group = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 0);
    uiCurrentTechniqueID = auiCurrentPass;
    unsigned int width = (unsigned int)((float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiWidth * BSGraphics_gRenderTargetManager_fDynamicWidthRatio);
    unsigned int height = (unsigned int)((float)BSGraphics_gRenderTargetManager_pRenderTargetDataA_1_uiHeight * BSGraphics_gRenderTargetManager_fDynamicHeightRatio);
    float aspect = (float)width / (float)height;
    unsigned char index = BSShader_pCurrentVertexShader->constantIndex;
    float *constants = index != 0xff ? group->data + index : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    float scale = 1.0f / BSParticleShader_fFOVAdjust;
    constants[0] = scale;
    constants[1] = scale * aspect;
    constants[2] = 1.0f;
    constants[3] = 1.0f;
    if (auiCurrentPass - 4 > 1) {
      RenderPassState &state = CurrentPassState();
      if (state.depthMode != 1) {
        state.dirty |= 4;
        state.depthMode = 1;
      }
    }
    BSGraphics_CheckCurrentThread();
    if (group->buffer)
      BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
    BSGraphics_CheckCurrentThread();
    RenderPassState &state = CurrentPassState();
    if (group->buffer != state.geometryConstantBuffer) {
      BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 0, 1, &group->buffer);
      state.geometryConstantBuffer = group->buffer;
    }
  }
  return result;
}
}   // namespace ns_BSParticleShader_SetupTechnique
