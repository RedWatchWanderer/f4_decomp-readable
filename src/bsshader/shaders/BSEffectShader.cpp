// Functions of bsshader/shaders/BSEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142885410
namespace ns_BSEffectShader_ctor {
extern "C" void BSShader_ctor(void* self, const char* name);
extern "C" void* BSEffectShader_vftable;
extern "C" void* BSEffectShader_vftable_2;
extern "C" void* BSEffectShader_pInstance;

extern "C" void* BSEffectShader_ctor(void* self)
{
    BSShader_ctor(self, "Effect");
    *reinterpret_cast<void**>(self) = &BSEffectShader_vftable;
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x18) = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = &BSEffectShader_vftable_2;
    BSEffectShader_pInstance = self;
    return self;
}
}   // namespace ns_BSEffectShader_ctor

// @f4 0x142885490
namespace ns_BSEffectShader_RestoreTechnique {
// BSEffectShader, virtual function slot 3: resets the render states a technique needs,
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

struct BSEffectShader {
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSEffectShader* shader);

void BSEffectShader::RestoreTechnique(uint32_t technique)
{
    if (technique & 0x1000) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.View(3)) {
            state.DirtyViews() |= 8;
            state.Dirty() |= 1;
            state.View(3) = 0;
            state.ViewSlotSet() = 0;
        }
    }
    {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.AlphaToCoverage() != 1) {
            state.Dirty() |= 0x20;
            state.AlphaToCoverage() = 1;
        }
    }
    if (technique & 0x10000000)
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    else if (technique & 0x40000000)
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
    if (technique & 0x8000000) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StencilMode() != 0) {
            state.Dirty() |= 8;
            state.StencilMode() = 0;
        }
    }
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSEffectShader_RestoreTechnique

// @f4 0x1428865a0
namespace ns_BSEffectShader_RestoreMaterial {
struct RendererStateBlock
{
    uint32_t dirtyFlags;
    char pad04[0x10];
    uint32_t changeFlags;
    char pad18[0x10];
    bool active;
    char pad29[0x3f7];
    void* boundResource;
};

struct RendererContext
{
    char pad0000[0x1b70];
    RendererStateBlock state;
};

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

// src: reasoned name (clears the bound resource of the current thread's renderer context and marks it dirty)
void ClearBoundRendererResource()
{
    RendererContext* context = BSGraphics_pCurContext;
    RendererStateBlock* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->boundResource) {
        state->changeFlags |= 0x100;
        state->dirtyFlags |= 1;
        state->boundResource = 0;
        state->active = false;
    }
}
}   // namespace ns_BSEffectShader_RestoreMaterial

// @f4 0x1428887a0
namespace ns_BSEffectShader_GetTechniqueName {
void BSEffectShader_GetTechniqueName(const void* shader, unsigned int flags, char* name, unsigned int capacity)
{
    strcpy_s(name, capacity, "BSEffect");
    if (flags & (1u << 0))
        strcat_s(name, capacity, "Vc");
    if (flags & (1u << 1))
        strcat_s(name, capacity, "Sk");
    if (flags & (1u << 2))
        strcat_s(name, capacity, "Tex");
    if (flags & (1u << 3))
        strcat_s(name, capacity, "I");
    if (flags & (1u << 4))
        strcat_s(name, capacity, "Fo");
    if (flags & (1u << 5))
        strcat_s(name, capacity, "Ab");
    if (flags & (1u << 6))
        strcat_s(name, capacity, "Mb");
    if (flags & (1u << 7))
        strcat_s(name, capacity, "Ptcl");
    if (flags & (1u << 8))
        strcat_s(name, capacity, "Sptcl");
    if (flags & (1u << 9))
        strcat_s(name, capacity, "Mem");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "Lit");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "Projuv");
    if (flags & (1u << 12))
        strcat_s(name, capacity, "Soft");
    if ((flags & (1u << 13)) && (flags & (1u << 14)))
        strcat_s(name, capacity, "Grayca");
    else if (flags & (1u << 13))
        strcat_s(name, capacity, "Grayc");
    else if (flags & (1u << 14))
        strcat_s(name, capacity, "Graya");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Notexa");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Mbdecal");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "At");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "Sky");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "Env");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "Pip");
    if (flags & (1u << 21))
        strcat_s(name, capacity, "Rgbfo");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Dist");
    if (flags & (1u << 23))
        strcat_s(name, capacity, "N");
    if (flags & (1u << 24))
        strcat_s(name, capacity, "Envr");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "Envs");
    if (flags & (1u << 26))
        strcat_s(name, capacity, "Eye");
    if (flags & (1u << 27))
        strcat_s(name, capacity, "Uimr");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "D");
    if (flags & (1u << 29))
        strcat_s(name, capacity, "Mi");
    if (flags & (1u << 30))
        strcat_s(name, capacity, "Pma");
}
}   // namespace ns_BSEffectShader_GetTechniqueName

// @f4 0x142888af0
namespace ns_BSEffectShader_SetBloodParams {
extern float BSEffectShader_fFalloffThreshold;
extern float BSEffectShader_fAlphaToRGBScale;

void BSEffectShader_SetBloodParams(float value, float value2)
{
    BSEffectShader_fFalloffThreshold = value;
    BSEffectShader_fAlphaToRGBScale = value2;
}
}   // namespace ns_BSEffectShader_SetBloodParams

// @f4 0x142888b10
namespace ns_BSEffectShader_Shutdown {
// Does nothing (an empty override or callback).
void BSEffectShader_Shutdown()
{
}
}   // namespace ns_BSEffectShader_Shutdown

// @f4 0x142888b20
namespace ns_BSEffectShader_GetBonesVertexConstant {
class BSEffectShader;

unsigned int BSEffectShader_GetBonesVertexConstant(const BSEffectShader*)
{
    return 2u;
}
}   // namespace ns_BSEffectShader_GetBonesVertexConstant

// @f4 0x142888b30
namespace ns_lambda_438ac3e3_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_438ac3e3_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_438ac3e3_ctor

// @f4 0x142888b40
namespace ns_lambda_438ac3e3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_438ac3e3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_438ac3e3_operator_call

// @f4 0x142888bd0
namespace ns_lambda_ec22a14b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_ec22a14b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_ec22a14b_operator_call

// @f4 0x142888bf0
namespace ns_lambda_ec22a14b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_ec22a14b_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_ec22a14b_helper_func_cdecl

// @f4 0x142888c20
namespace ns_BSEffectShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSEffectShader (src: RTTI)
struct BSEffectShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSEffectShader@@6B@
extern const void* const BSEffectShader_vftable[];
// src: RTTI vtable ??_7BSEffectShader@@6BBSReloadShaderI@@@
extern const void* const BSEffectShader_vftable_2[];
extern void* BSEffectShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSEffectShader vtable)
BSEffectShader* BSEffectShader_ScalarDeletingDestructor(BSEffectShader* object, uint32_t flags)
{
    object->vtable = BSEffectShader_vftable;
    object->vtableBSReloadShaderI = BSEffectShader_vftable_2;
    BSEffectShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSEffectShader_scalar_deleting_dtor

// @f4 0x142888e20
namespace ns_BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture_u_int {
struct Source {
    void* handle;               // 0x0
    char pad08[0x3c - 0x8];
    uint8_t slot;               // 0x3c
};

struct RenderState {
    char pad00[0x14];
    uint32_t dirtyA;            // 0x14
    uint32_t dirtyB;            // 0x18
    char pad1c[0x3e0 - 0x1c];
    void* pointers[16];         // 0x3e0
    uint32_t slots[16];         // 0x460
};

struct Context {
    char pad[0x1b70];
    RenderState state;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;

void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture_u_int(void* unused, uint32_t index, Source* source, uint32_t minSlot)
{
    void* pointer = source ? source->handle : 0;
    RenderState& s = BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
    if (s.pointers[index] != pointer)
    {
        s.pointers[index] = pointer;
        s.dirtyA |= 1 << index;
    }
    uint32_t slot = source->slot;
    if (slot > minSlot)
        minSlot = slot;
    if (s.slots[index] != minSlot)
    {
        s.slots[index] = minSlot;
        s.dirtyB |= 1 << index;
    }
}
}   // namespace ns_BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture_u_int

// @f4 0x142b4e240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader();

void init_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader

// @f4 0x142c0ae10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSEffectShader
