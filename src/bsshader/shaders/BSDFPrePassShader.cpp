// Functions of bsshader/shaders/BSDFPrePassShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <string.h>

// @f4 0x142861d60
namespace ns_BSDFPrePassShader_KillSDM {
// Stand-in (Q5 flagged until include/ has the class).
class Rel {
public:
    virtual void Slot0();
    virtual void Slot1();
    long refc;          // +0x08
};

extern Rel* spBoneTintingMaskTexture;
extern Rel* spBoneTintingScanTexture;

void BSDFPrePassShader_KillSDM()
{
    Rel* o = spBoneTintingMaskTexture;
    if (o) {
        spBoneTintingMaskTexture = 0;
        if (_InterlockedDecrement(&o->refc) == 0) {
            o->Slot1();
        }
    }
    Rel* o2 = spBoneTintingScanTexture;
    if (o2) {
        spBoneTintingScanTexture = 0;
        if (_InterlockedDecrement(&o2->refc) == 0) {
            o2->Slot1();
        }
    }
}
}   // namespace ns_BSDFPrePassShader_KillSDM

// @f4 0x142861dc0
namespace ns_BSDFPrePassShader_InitChargenBoneTintTextures {
extern void* sCharGenBoneTintMaskTexture_uValue_str;
extern void* sCharGenBoneTintScanTexture_uValue_str;
extern unsigned char spBoneTintingMaskTexture[];
extern unsigned char spBoneTintingScanTexture[];

void BSShaderManager_GetTexture(void*, bool, void*, int, uint8_t, uint8_t);

void BSDFPrePassShader_InitChargenBoneTintTextures()
{
    BSShaderManager_GetTexture(sCharGenBoneTintMaskTexture_uValue_str, true, spBoneTintingMaskTexture, 0, 0, 0);
    BSShaderManager_GetTexture(sCharGenBoneTintScanTexture_uValue_str, true, spBoneTintingScanTexture, 0, 0, 0);
}
}   // namespace ns_BSDFPrePassShader_InitChargenBoneTintTextures

// @f4 0x142861e20
namespace ns_BSDFPrePassShader_FreeChargenBoneTintTextures {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

extern RefCounted* spBoneTintingMaskTexture;
extern RefCounted* spBoneTintingScanTexture;

void BSDFPrePassShader_FreeChargenBoneTintTextures()
{
    RefCounted* first = spBoneTintingMaskTexture;
    if (first != NULL)
    {
        spBoneTintingMaskTexture = NULL;
        if (_InterlockedDecrement(&first->refCount) == 0)
            first->unknown008();
    }
    RefCounted* second = spBoneTintingScanTexture;
    if (second != NULL)
    {
        spBoneTintingScanTexture = NULL;
        if (_InterlockedDecrement(&second->refCount) == 0)
            second->unknown008();
    }
}
}   // namespace ns_BSDFPrePassShader_FreeChargenBoneTintTextures

// @f4 0x142861e80
namespace ns_BSDFPrePassShader_ctor {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* BSDFPrePassShader_vftable;
extern "C" void* BSDFPrePassShader_vftable_2;
extern "C" void* BSDFPrePassShader_pInstance;

struct BSDFPrePassShader {
    void* vtable;
    uint64_t unk08;
    void* vtableReload;
    uint32_t unk18;
};

extern "C" BSDFPrePassShader* BSDFPrePassShader_ctor(BSDFPrePassShader* self)
{
    BSShader_ctor(self, "DFPrepass");
    self->unk18 = 4;
    self->vtable = &BSDFPrePassShader_vftable;
    self->vtableReload = &BSDFPrePassShader_vftable_2;
    BSDFPrePassShader_pInstance = self;
    return self;
}
}   // namespace ns_BSDFPrePassShader_ctor

// @f4 0x142861f00
namespace ns_BSDFPrePassShader_RestoreTechnique {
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
    uint32_t& StateB0() { return RenderField<uint32_t>(this, 0xb0); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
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
extern uint32_t DefaultDepthMode;

static inline RenderStateBlock& StateOf(RenderContext* current)
{
    const size_t stateOffset = 0x1b70;
    if (current)
        return RenderField<RenderStateBlock>(current, stateOffset);
    return RenderField<RenderStateBlock>(BSGraphics_pDefaultContext, stateOffset);
}

struct BSDFPrePassShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSDFPrePassShader* shader);

void BSDFPrePassShader::RestoreTechnique(uint32_t technique)
{
    if (technique & 0x1000) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateB0() != 0) {
            state.Dirty() |= 4;
            state.StateB0() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        uint32_t mode = DefaultDepthMode;
        if (state.BlendMode() != mode) {
            state.Dirty() |= 4;
            state.BlendMode() = mode;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSDFPrePassShader_RestoreTechnique

// @f4 0x142863910
namespace ns_BSDFPrePassShader_RestoreMaterial {
class BSShaderMaterial;

class BSDFPrePassShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFPrePassShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSDFPrePassShader_RestoreMaterial

// @f4 0x142863920
namespace ns_BSDFPrePassShader_SetupMaterialSecondary {
struct TextureResource {
    void *view;
    unsigned char resourceData[0x34];
    unsigned char minimumLod;
};

struct SourceTexture {
    unsigned char textureData[0x38];
    TextureResource *resource;
};

struct MaterialTextures {
    unsigned char materialData[0x48];
    SourceTexture *slot9;
    SourceTexture *slot10;
    SourceTexture *otherTexture;
    SourceTexture *slot11;
    unsigned char textureData[0x58];
    SourceTexture *slot7;
};

struct TextureStageState {
    unsigned addressMode[16];
    unsigned filterMode[16];
    void *views[16];
    unsigned minimumLod[16];

    void setResource(unsigned slot, const TextureResource *resource, void *view, unsigned &viewsDirty,
                     unsigned &samplersDirty) {
        if (views[slot] != view) {
            viewsDirty |= 1u << slot;
            views[slot] = view;
            if (resource && minimumLod[slot] != resource->minimumLod) {
                minimumLod[slot] = resource->minimumLod;
                samplersDirty |= 1u << slot;
            }
        }
    }

    void setSampler(unsigned slot, unsigned address, unsigned filter, unsigned &dirty) {
        if (addressMode[slot] != address) {
            dirty |= 1u << slot;
            addressMode[slot] = address;
        }
        if (filterMode[slot] != filter) {
            dirty |= 1u << slot;
            filterMode[slot] = filter;
        }
    }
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

inline TexturePipelineState &CurrentTextureState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

struct BSDFPrePassShader {
    unsigned char shaderData[0x118];
    unsigned flags;
    void SetupMaterial(const MaterialTextures *material);
};

// src: RTTI BSDFPrePassShader, material texture bindings in virtual slot 6
void BSDFPrePassShader::SetupMaterial(const MaterialTextures *material) {
    if ((flags & (1u << 21)) || (flags & (1u << 22))) {
        {
            const TextureResource *resource = material->slot9 ? material->slot9->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(9, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(9, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot10 ? material->slot10->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(10, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(10, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot11 ? material->slot11->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.vertex.setResource(11, resource, view, bindings.vertexViewsDirty, bindings.vertexSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.vertex.setSampler(11, 3, 1, samplers.vertexSamplersDirty);
        }
        {
            const TextureResource *resource = material->slot7 ? material->slot7->resource : 0;
            void *view = resource ? resource->view : 0;
            TexturePipelineState &bindings = CurrentTextureState();
            bindings.pixel.setResource(7, resource, view, bindings.pixelViewsDirty, bindings.pixelSamplersDirty);
            TexturePipelineState &samplers = CurrentTextureState();
            samplers.pixel.setSampler(7, 3, 1, samplers.pixelSamplersDirty);
        }
    }
}
}   // namespace ns_BSDFPrePassShader_SetupMaterialSecondary

// @f4 0x142867750
namespace ns_BSDFPrePassShader_RestoreGeometry {
struct RenderPassState {
    unsigned int dirty;
    unsigned char renderBindings[0xa4];
    unsigned int depthMode;
    unsigned int stencilMode;
    unsigned int stencilState;
    unsigned int stencilReference;
    unsigned int rasterState;
    unsigned int cullMode;
    unsigned int depthBias;
    unsigned int rasterOptions;
    unsigned int blendMode;
    unsigned int blendOptions;
    unsigned int writeMode;
};

struct RenderPassContext {
    unsigned char contextData[0x1b70];
    RenderPassState state;
};

extern __declspec(thread) RenderPassContext* BSGraphics_pCurContext;
extern RenderPassContext* BSGraphics_pDefaultContext;

inline RenderPassState& CurrentPassState()
{
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}

namespace BSGraphics {
class StructuredBuffer;
class IndexBuffer;
class ByteBuffer;
class Renderer {
public:
    void VSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void PSSetStructuredBufferSR(unsigned int auiSlot, StructuredBuffer* apBuffer);
    void VSSetBufferSR(unsigned int aSlot, ByteBuffer* apBuffer);
};
}
extern BSGraphics::Renderer BSGraphics_gRenderer;
extern void BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_VertexBuffer(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);
extern void BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_IndexBuffer(BSGraphics::Renderer* self, unsigned int aSlot, BSGraphics::IndexBuffer* apBuffer);

class BSShaderProperty {
public:
    unsigned char propertyData[0x30];
    unsigned __int64 Flags;
};

class BSRenderPass {
public:
    void* pCommandBuffer;
    void* pShader;
    BSShaderProperty* pShaderProperty;
    void* pGeometry;
    void* pInstanceData;
    unsigned char passState[0x24];
    unsigned char ucPassType;
};

class BSShader {
public:
    virtual ~BSShader();
    unsigned char shaderData[0x110];
};

class BSDFPrePassShader : public BSShader {
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;
    virtual void RestoreGeometry(BSRenderPass* apCurrentPass);
};

// src: PC_PDB_2019 0x142867750
void BSDFPrePassShader::RestoreGeometry(BSRenderPass* apCurrentPass)
{
    if ((apCurrentPass->pShaderProperty->Flags & 0x2000000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    {
        RenderPassState& state = CurrentPassState();
        if (state.blendMode != 0) {
            state.dirty |= 16;
            state.blendMode = 0;
        }
    }
    if (apCurrentPass->ucPassType == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if ((apCurrentPass->pShaderProperty->Flags & 0x1000000000ull) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (apCurrentPass->pInstanceData && (uiCurrentTechniqueID & 0x20)) {
        BSGraphics_gRenderer.VSSetStructuredBufferSR(6, 0);
        BSGraphics_gRenderer.VSSetStructuredBufferSR(5, 0);
        BSGraphics_gRenderer.PSSetStructuredBufferSR(6, 0);
        BSGraphics_gRenderer.PSSetStructuredBufferSR(5, 0);
    }
    if ((uiCurrentTechniqueID & (1u << 28)) && (uiCurrentTechniqueID & (1u << 27))) {
        BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_VertexBuffer(&BSGraphics_gRenderer, 4, 0);
        BSGraphics_Renderer_VSSetBufferSR_u_int_BSGraphics_IndexBuffer(&BSGraphics_gRenderer, 6, 0);
        BSGraphics_gRenderer.VSSetBufferSR(7, 0);
        BSGraphics_gRenderer.VSSetStructuredBufferSR(8, 0);
    }
}
}   // namespace ns_BSDFPrePassShader_RestoreGeometry

// @f4 0x142867950
namespace ns_BSDFPrePassShader_GetTechniqueName {
void BSDFPrePassShader_GetTechniqueName(const void* shader, unsigned int flags, char* name, unsigned int capacity)
{
    strcpy_s(name, capacity, "PP");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "T");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "BT");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "L");
    if (flags & (1u << 6))
        strcat_s(name, capacity, "E");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "G");
    if (flags & (1u << 8))
        strcat_s(name, capacity, "At");
    if (flags & (1u << 9))
        strcat_s(name, capacity, "Lodl");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "Tree");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "Lodi");
    if (flags & (1u << 12))
        strcat_s(name, capacity, "Clm");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Msn");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Glow");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Blnd");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Ms");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "H");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "St");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "Th");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "Tn");
    if (flags & (1u << 21))
        strcat_s(name, capacity, "D");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Dm");
    if (flags & (1u << 23))
        strcat_s(name, capacity, "Ps");
    if (flags & (1u << 24))
        strcat_s(name, capacity, "Aam");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "Llodb");
    if (flags & (1u << 26))
        strcat_s(name, capacity, "Gr");
    if (flags & (1u << 27))
        strcat_s(name, capacity, "I");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "C");
    if (flags & (1u << 29))
        strcat_s(name, capacity, "Cv");
    if (flags & (1u << 30))
        strcat_s(name, capacity, "Bt");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Face");
}
}   // namespace ns_BSDFPrePassShader_GetTechniqueName

// @f4 0x142867cc0
namespace ns_BSDFPrePassShader_SetDefaultZMode {
// BSDFPrePassShader_SetDefaultZMode: stores the given 32-bit value in the global DefaultDepthMode.
// src: reasoned (name unknown)
extern uint32_t DefaultDepthMode;

void BSDFPrePassShader_SetDefaultZMode(uint32_t a_value)
{
    DefaultDepthMode = a_value;
}
}   // namespace ns_BSDFPrePassShader_SetDefaultZMode

// @f4 0x142867cd0
namespace ns_BSDFPrePassShader_GetBonesVertexConstant {
class BSDFPrePassShader;

unsigned int BSDFPrePassShader_GetBonesVertexConstant(const BSDFPrePassShader*)
{
    return 26u;
}
}   // namespace ns_BSDFPrePassShader_GetBonesVertexConstant

// @f4 0x142867ce0
namespace ns_lambda_b1b998a0_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_b1b998a0_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_b1b998a0_ctor

// @f4 0x142867cf0
namespace ns_lambda_b1b998a0_operator_call {
struct BSResource_Entry;

struct BSResource_RHandleType
{
    unsigned int pEntry; // src: PDB 1.10.155
};

extern void *BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_Streamer_RescheduleEntry_TES_2(void *streamer, BSResource_Entry *entry, unsigned int pEntry);

bool __fastcall lambda_b1b998a0_operator_call(  // src: PDB 1.10.155
    const BSResource_RHandleType *handle,
    BSResource_Entry **a2)
{
    BSResource_Entry *v2 = *a2;
    if (v2 != nullptr)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((void *)((uintptr_t)BSTSingletonSDMBase_pinstanceS_23 + 0x200), v2, handle->pEntry);
    }
    return false;
}
}   // namespace ns_lambda_b1b998a0_operator_call

// @f4 0x142867d80
namespace ns_lambda_f86af920_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_f86af920_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_f86af920_operator_call

// @f4 0x142867da0
namespace ns_lambda_f86af920_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_f86af920_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_f86af920_helper_func_cdecl

// @f4 0x142867ec0
namespace ns_BSDFPrePassShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSDFPrePassShader (src: RTTI)
struct BSDFPrePassShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSDFPrePassShader@@6B@
extern const void* const BSDFPrePassShader_vftable[];
// src: RTTI vtable ??_7BSDFPrePassShader@@6BBSReloadShaderI@@@
extern const void* const BSDFPrePassShader_vftable_2[];
extern void* BSDFPrePassShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSDFPrePassShader vtable)
BSDFPrePassShader* BSDFPrePassShader_ScalarDeletingDestructor(BSDFPrePassShader* object, uint32_t flags)
{
    object->vtable = BSDFPrePassShader_vftable;
    object->vtableBSReloadShaderI = BSDFPrePassShader_vftable_2;
    BSDFPrePassShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSDFPrePassShader_scalar_deleting_dtor

// @f4 0x142867f40
namespace ns_BSGraphics_Renderer_ApplyConstantGroupDS {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66(unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) Type* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();

void BSGraphics_Renderer_ApplyConstantGroupDS(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	BSGraphics_CheckCurrentThread();
	BSGraphics_pContext->V66((unsigned int)auiArg2, 1, auiArg1);
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupDS

// @f4 0x142867f90
namespace ns_BSGraphics_Renderer_ApplyConstantGroupHS {
class Type;

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62(unsigned int, unsigned int, unsigned __int64);
};

extern __declspec(thread) Type* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();

void BSGraphics_Renderer_ApplyConstantGroupHS(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	BSGraphics_CheckCurrentThread();
	BSGraphics_pContext->V62((unsigned int)auiArg2, 1, auiArg1);
}
}   // namespace ns_BSGraphics_Renderer_ApplyConstantGroupHS

// @f4 0x142868320
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_DomainShader_BSGraphics_ConstantGroupLevel {
struct Result1;
class Type;
struct Localm18;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66(unsigned int, unsigned int, Result1*);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) Type* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
Result1* BSGraphics_Context_GetConstantBuffer_BSGraphics_DomainShader_BSGraphics_ConstantGroupLevel(unsigned __int64, unsigned __int64, unsigned int);

Result1* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_DomainShader_BSGraphics_ConstantGroupLevel(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	BSGraphics_CheckCurrentThread();
	Result1* r1 = BSGraphics_Context_GetConstantBuffer_BSGraphics_DomainShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, auiArg1, (unsigned int)auiArg2);
	if (r1->u0)
	{
	BSGraphics_pContext->V66((unsigned int)auiArg2, 1, r1);
	BSGraphics_pContext->V14(r1->u0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_DomainShader_BSGraphics_ConstantGroupLevel

// @f4 0x1428683e0
namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_HullShader_BSGraphics_ConstantGroupLevel {
struct Result1;
class Type;
struct Localm18;

struct Result1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

class Type
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14(unsigned __int64, unsigned int, unsigned int, unsigned int, void*);
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62(unsigned int, unsigned int, Result1*);
};

struct Localm18
{
	unsigned __int64 u0;
	char pad08[0x8];
};

extern __declspec(thread) unsigned __int64 BSGraphics_pCurContext;
extern __declspec(thread) Type* BSGraphics_pContext;
void BSGraphics_CheckCurrentThread();
Result1* BSGraphics_Context_GetConstantBuffer_BSGraphics_HullShader_BSGraphics_ConstantGroupLevel(unsigned __int64, unsigned __int64, unsigned int);

Result1* BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_HullShader_BSGraphics_ConstantGroupLevel(void*, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	Localm18 kLocalm18;
	BSGraphics_CheckCurrentThread();
	Result1* r1 = BSGraphics_Context_GetConstantBuffer_BSGraphics_HullShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, auiArg1, (unsigned int)auiArg2);
	if (r1->u0)
	{
	BSGraphics_pContext->V62((unsigned int)auiArg2, 1, r1);
	BSGraphics_pContext->V14(r1->u0, 0, 4, 0, &kLocalm18);
	r1->u8 = kLocalm18.u0;
	}
	return r1;
}
}   // namespace ns_BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_HullShader_BSGraphics_ConstantGroupLevel

// @f4 0x1428688f0
namespace ns_BSGraphics_Renderer_SetDSTextureMode {
extern unsigned __int64 BSGraphics_pDefaultContext;
extern __declspec(thread) void* BSGraphics_pCurContext;

namespace BSGraphics {

enum TextureAddressMode {
    TAM_WRAP = 0,
    TAM_CLAMP = 1,
    TAM_MIRROR = 2,
    TAM_BORDER = 3
};

enum TextureFilterMode {
    TFM_POINT = 0,
    TFM_BILINEAR = 1,
    TFM_TRILINEAR = 2,
    TFM_ANISOTROPIC = 3
};

struct RendererShadowState {
    unsigned char pad0[0x10];
    unsigned int uiDSTextureStateDirty;
    unsigned char pad14[0x20c];
    TextureAddressMode eDSTextureAddressMode[16];
    TextureFilterMode eDSTextureFilterMode[16];
};

struct Context {
    unsigned char pad[0x1b70];
    RendererShadowState ShadowState;
};

class Renderer {
public:
    void SetDSTextureMode(unsigned int auiStage, TextureAddressMode aeAddrMode, TextureFilterMode aeFilterMode);
};

} // namespace BSGraphics

void BSGraphics::Renderer::SetDSTextureMode(unsigned int auiStage, BSGraphics::TextureAddressMode aeAddrMode, BSGraphics::TextureFilterMode aeFilterMode) // src: PC_PDB_2019 0x1428688f0
{
    void* tlsContext = BSGraphics_pCurContext;
    BSGraphics::Context* context;
    BSGraphics::RendererShadowState* shadowState;
    if (tlsContext != nullptr) {
        context = (BSGraphics::Context*)tlsContext;
        shadowState = &context->ShadowState;
    } else {
        context = (BSGraphics::Context*)BSGraphics_pDefaultContext;
        shadowState = &context->ShadowState;
    }

    unsigned int bit = 1u;
    if (shadowState->eDSTextureAddressMode[auiStage] != aeAddrMode) {
        shadowState->eDSTextureAddressMode[auiStage] = aeAddrMode;
        shadowState->uiDSTextureStateDirty |= bit << auiStage;
    }
    if (shadowState->eDSTextureFilterMode[auiStage] != aeFilterMode) {
        shadowState->eDSTextureFilterMode[auiStage] = aeFilterMode;
        shadowState->uiDSTextureStateDirty |= bit << auiStage;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetDSTextureMode

// @f4 0x142c0a210
namespace ns_atexit_spBoneTintingMaskTexture {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* spBoneTintingMaskTexture;

void atexit_spBoneTintingMaskTexture()
{
    RefObject* object = spBoneTintingMaskTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spBoneTintingMaskTexture

// @f4 0x142c0a230
namespace ns_atexit_spBoneTintingScanTexture {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* spBoneTintingScanTexture;

void atexit_spBoneTintingScanTexture()
{
    RefObject* object = spBoneTintingScanTexture;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spBoneTintingScanTexture

// @f4 0x142c0a250
namespace ns_atexit_BSDFPrePassShader_SetupGeometry_strBoneTintingED {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strBoneTintingED_BSDFPrePassShader;
void BSFixedString_dtor(void *object);

void atexit_BSDFPrePassShader_SetupGeometry_strBoneTintingED() { BSFixedString_dtor(&strBoneTintingED_BSDFPrePassShader); }
}   // namespace ns_atexit_BSDFPrePassShader_SetupGeometry_strBoneTintingED
