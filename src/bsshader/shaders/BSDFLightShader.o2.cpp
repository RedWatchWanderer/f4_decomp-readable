// Functions of bsshader/shaders/BSDFLightShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c4290
namespace ns_BSDFLightShader_RestoreGeometry {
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

    void SetBlendMode(uint32_t mode)
    {
        if (BlendMode() != mode) {
            Dirty() |= 4;
            BlendMode() = mode;
        }
    }

    void ClearViewAndSlot(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            Dirty() |= 1;
            View(slot) = 0;
            ViewSlotSet() = 0;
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

struct BSDFLightShader {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x118); }
    void RestoreGeometry();
};

void BSDFLightShader::RestoreGeometry()
{
    if (!(Flags() & 0x100)) {
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(3);
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(4);
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(5);
        StateOf(BSGraphics_pCurContext).ClearView(8);
    }
}
}   // namespace ns_BSDFLightShader_RestoreGeometry

// @f4 0x1428c43b0
namespace ns_BSDFLightShader_GetShaderDeclFromID {
int BSDFLightShader_GetShaderDeclFromID()
{
    return 0;
}
}   // namespace ns_BSDFLightShader_GetShaderDeclFromID

// @f4 0x1428c43c0
namespace ns_BSDFLightShader_GetTechniqueName {
extern const char string_3541[];
extern const char string_3542[];
extern const char string_3543[];

int FormatTextBuffer(char* output, size_t size, const char* format, ...);

struct BSDFLightShader {
    void GetTechniqueName(uint32_t flags, char* output, uint32_t size) const;
};

void BSDFLightShader::GetTechniqueName(uint32_t flags, char* output, uint32_t size) const
{
    FormatTextBuffer(output, size, string_3541);
    if (flags & 1) {
        strcat_s(output, size, string_3542);
    }
    if (flags & 4) {
        strcat_s(output, size, string_3543);
    }
}
}   // namespace ns_BSDFLightShader_GetTechniqueName

// @f4 0x1428c4450
namespace ns_lambda_c9393e93_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_c9393e93_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_TES_2((char*)BSTSingletonSDMBase_pinstanceS_23 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_c9393e93_operator_call

// @f4 0x1428c44e0
namespace ns_lambda_f3711cc4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_f3711cc4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_f3711cc4_operator_call

// @f4 0x1428c4500
namespace ns_lambda_f3711cc4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_f3711cc4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_f3711cc4_helper_func_cdecl

// @f4 0x1428c4590
namespace ns_DirectX_XMMATRIX_operator_mul_assign {
struct Matrix {
    __m128 rows[4];
};
Matrix* DirectX_XMMatrixMultiply(Matrix* result, const Matrix* a, const void* b);

// Replaces the matrix with DirectX_XMMatrixMultiply's product of it and b.
Matrix* DirectX_XMMATRIX_operator_mul_assign(Matrix* matrix, const void* b)
{
    Matrix product;
    *matrix = *DirectX_XMMatrixMultiply(&product, matrix, b);
    return matrix;
}
}   // namespace ns_DirectX_XMMATRIX_operator_mul_assign

// @f4 0x1428c45d0
namespace ns_BSDFLightShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSDFLightShader_dtor(void*, int);

void* BSDFLightShader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSDFLightShader_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSDFLightShader_scalar_deleting_dtor
