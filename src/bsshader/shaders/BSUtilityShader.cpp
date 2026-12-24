// Functions of bsshader/shaders/BSUtilityShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <DirectXMath.h>
#include <string.h>

// @f4 0x1428bc260
namespace ns_BSUtilityShader_GeometrySetupShadowMapTexture {
namespace BSGraphics
{
class RenderTargetManager
{
 public:
    void SetTextureRenderTarget(unsigned int a, int b, bool c);
};
}

extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;


struct StateBlock
{
    char pad0[0x18];
    unsigned int dirty;
    char pad1[0x36c - 0x1c];
    int a;
    char pad2[0x3ac - 0x370];
    int b;
};

struct Context
{
    char pad[0x1b70];
    StateBlock state;
};

extern Context* BSGraphics_pDefaultContext;
extern __declspec(thread) Context* BSGraphics_pCurContext;

struct Inner
{
    char pad[0x54];
    int target;
};

struct Item
{
    char pad[0x198];
    Inner* inner;
};

struct Owner
{
    char pad[0x30];
    Item** items;
};

void BSUtilityShader_GeometrySetupShadowMapTexture(Owner* self, unsigned int index)
{
    BSGraphics_gRenderTargetManager.SetTextureRenderTarget(3, self->items[index]->inner->target, false);
    Context* ctx = BSGraphics_pCurContext;
    StateBlock* s = ctx ? &ctx->state : &BSGraphics_pDefaultContext->state;
    if (s->a != 0)
    {
        s->dirty |= 8;
        s->a = 0;
    }
    if (s->b != 0)
    {
        s->dirty |= 8;
        s->b = 0;
    }
}
}   // namespace ns_BSUtilityShader_GeometrySetupShadowMapTexture

// @f4 0x1428bc2f0
namespace ns_BSUtilityShader_GeometrySetupConstantShadowMap {
using namespace DirectX;

extern float BSShadowLight_fSecondSplitBiasScale;
extern float BSShadowLight_fDepthBiasScale;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];

class NiSkinInstance;

// src: reasoned
class BSGeometry
{
public:
    unsigned char unk000[0x140];
    NiSkinInstance* spSkinInstance;
};

// src: reasoned
class BSLight
{
public:
    virtual ~BSLight();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void GetProjection(unsigned int auiIndex, XMFLOAT4X4A& arMatrix);
    virtual bool IsFrustumLight() const;
    virtual void unk30();
    virtual bool IsParabolicLight() const;
};

// src: reasoned
class BSShadowLight : public BSLight
{
public:
    unsigned char unk008[0x188];
    unsigned int uiNumProjections;
    unsigned char unk194[0x3C];
    float fShadowBias;
};

// src: PDB 1.10.155
class BSRenderPass
{
public:
    char* pCommandBuffer;
    void* pShader;
    void* pShaderProperty;
    BSGeometry* pGeometry;
    void* pInstanceGroupPass;
    void* pDebrisInstanceGroupPass;
    BSLight** ppSceneLights;
    BSRenderPass* pNext;
    BSRenderPass* pPassGroupNext;
    unsigned int uiPassEnum;
    unsigned char eAccumulationHint;
    unsigned char ucExtraParam;
    unsigned char ucLODMode;
    bool bFirstPerson;
    unsigned char ucNumLights;
};

namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

class PixelShader
{
public:
    unsigned char unk00[0x58];
    unsigned char ConstantTable[4];
};

class RendererShadowState
{
public:
    unsigned char unk000[0x6B0];
    XMVECTOR PosAdjust;
};

class Context
{
public:
    unsigned char unk0000[0x1B70];
    RendererShadowState kShadowState;
};

extern __declspec(thread) Context* BSGraphics_pCurContext;
extern Context* BSGraphics_pDefaultContext;
extern PixelShader* BSShader_pCurrentPixelShader;

inline RendererShadowState* GetShadowState()
{
    Context* pContext = BSGraphics_pCurContext;
    return pContext ? &pContext->kShadowState : &BSGraphics_pDefaultContext->kShadowState;
}
}

class BSShader
{
public:
    unsigned char unk000[280];
};

class BSUtilityShader : public BSShader
{
public:
    unsigned int uiCurrentTechniqueID;
    unsigned int uiCurrentDecl;

    static void GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup);
};

inline float* GetPSConstant(BSGraphics::ConstantGroup* apGroup, unsigned int auiIndex)
{
    unsigned char ucOffset = BSGraphics::BSShader_pCurrentPixelShader->ConstantTable[auiIndex];
    if (ucOffset != 0xFF)
        return apGroup->pData + ucOffset;
    return BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}

__forceinline XMVECTOR TransformPos(FXMVECTOR P, const XMMATRIX& M)
{
    return _mm_add_ps(_mm_add_ps(_mm_mul_ps(XMVectorSplatY(P), M.r[1]), _mm_mul_ps(XMVectorSplatX(P), M.r[0])), _mm_add_ps(_mm_mul_ps(XMVectorSplatZ(P), M.r[2]), M.r[3]));
}

__forceinline XMMATRIX LoadXfer(const XMFLOAT4X4A& m)
{
    XMMATRIX M;
    M.r[0] = _mm_load_ps(&m._11);
    M.r[1] = _mm_load_ps(&m._21);
    M.r[2] = _mm_load_ps(&m._31);
    M.r[3] = _mm_load_ps(&m._41);
    return M;
}

__forceinline XMMATRIX ShadowXfer(FXMVECTOR P, CXMMATRIX M)
{
    return XMMatrixTranspose(XMMATRIX(M.r[0], M.r[1], M.r[2], TransformPos(P, M)));
}

// src: PC_PDB_2019 0x1428bc2f0
void BSUtilityShader::GeometrySetupConstantShadowMap(BSRenderPass* apPass, unsigned int auiLightIndex, BSGraphics::ConstantGroup* apPixelGroup)
{
    BSShadowLight* pLight = (BSShadowLight*)apPass->ppSceneLights[auiLightIndex];
    XMVECTOR kPosAdjust = BSGraphics::GetShadowState()->PosAdjust;
    XMFLOAT4X4A kxfer;
    if (!pLight->IsFrustumLight() && !pLight->IsParabolicLight())
    {
        float* pOut = GetPSConstant(apPixelGroup, 3);
        for (unsigned int i = 0; i < pLight->uiNumProjections; ++i)
        {
            unsigned int uiOffset = i * 12;
            if (apPass->ucExtraParam & (1 << i))
            {
                XMVECTOR* pDst = (XMVECTOR*)(pOut + uiOffset);
                pLight->GetProjection(i, kxfer);
XMMATRIX kT;
if (apPass->pGeometry->spSkinInstance) kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kT = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
pDst[0] = kT.r[0]; pDst[1] = kT.r[1]; pDst[2] = kT.r[2];
            }
        }
    }
    else
    {
        XMMATRIX& kOut = *(XMMATRIX*)GetPSConstant(apPixelGroup, 3);
        pLight->GetProjection(0, kxfer);
if (apPass->pGeometry->spSkinInstance) kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
else kOut = ShadowXfer(kPosAdjust, LoadXfer(kxfer));
    }
    float* pParams = GetPSConstant(apPixelGroup, 0);
    pParams[1] = pLight->fShadowBias * 0.00025f * BSShadowLight_fDepthBiasScale;
    pParams[2] = pLight->fShadowBias * 0.00025f * 0.33333334f * BSShadowLight_fSecondSplitBiasScale;
}
}   // namespace ns_BSUtilityShader_GeometrySetupConstantShadowMap

// @f4 0x1428bc630
namespace ns_BSUtilityShader_RestoreGeometry {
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

struct RenderProperty {
    unsigned char propertyData[0x118];
    unsigned int flags;
};

struct PassMaterial {
    unsigned char materialData[0x30];
    unsigned __int64 flags;
};

struct RenderPassInfo {
    unsigned char passData[0x10];
    PassMaterial* material;
    unsigned char geometryData[0x34];
    unsigned char type;
};

void BSUtilityShader_RestoreGeometry(const RenderProperty* property, const RenderPassInfo* pass)
{
    bool special = (property->flags & (1u << 9)) && (property->flags & (1u << 12));
    if (pass->material && (pass->material->flags & (1ULL << 36)) > 0) {
        RenderPassState& state = CurrentPassState();
        if (state.cullMode != 1) {
            state.dirty |= 8;
            state.cullMode = 1;
        }
    }
    if (property->flags & (1u << 9)) {
        RenderPassState& state = CurrentPassState();
        if (state.depthMode != 3) {
            state.dirty |= 4;
            state.depthMode = 3;
        }
    }
    if (property->flags & (1u << 24)) {
        RenderPassState& state = CurrentPassState();
        if (state.writeMode != 1) {
            state.dirty |= 16;
            state.writeMode = 1;
        }
    }
    if (property->flags & (1u << 20)) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& depth = CurrentPassState();
        if (depth.depthMode != 3) {
            depth.dirty |= 4;
            depth.depthMode = 3;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.writeMode != 1) {
            blend.dirty |= 16;
            blend.writeMode = 1;
        }
    }
    if (!special && pass->type == 10) {
        RenderPassState& state = CurrentPassState();
        if (state.stencilMode != 0 || state.stencilReference != 255) {
            state.dirty |= 4;
            state.stencilMode = 0;
            state.stencilReference = 255;
        }
    }
    if (property->flags & (1u << 22)) {
        RenderPassState& raster = CurrentPassState();
        if (raster.depthBias != 0) {
            raster.dirty |= 8;
            raster.depthBias = 0;
        }
        RenderPassState& blend = CurrentPassState();
        if (blend.blendMode != 0) {
            blend.dirty |= 16;
            blend.blendMode = 0;
        }
    }
}
}   // namespace ns_BSUtilityShader_RestoreGeometry

// @f4 0x1428bc8d0
namespace ns_BSUtilityShader_GetTechniqueName {
extern int BSsprintf_char_u_int64_char(char* name, size_t capacity, const char* format, ...);

void BSUtilityShader_GetTechniqueName(const void* shader, unsigned flags, char* name, unsigned capacity)
{
    BSsprintf_char_u_int64_char(name, capacity, "BSUtility");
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
    if (flags & (1u << 7))
        strcat_s(name, capacity, "At");
    if ((flags & (1u << 9)) && !(flags & (1u << 12)))
        strcat_s(name, capacity, "Norm");
    if (flags & (1u << 10))
        strcat_s(name, capacity, "NFall");
    if (flags & (1u << 11))
        strcat_s(name, capacity, "NClamp");
    if ((flags & (1u << 12)) && !(flags & (1u << 9)))
        strcat_s(name, capacity, "NClear");
    if (flags & (1u << 13))
        strcat_s(name, capacity, "Depth");
    if (flags & (1u << 14))
        strcat_s(name, capacity, "Sm");
    if (flags & (1u << 15))
        strcat_s(name, capacity, "Smclamp");
    if (flags & (1u << 16))
        strcat_s(name, capacity, "Smpb");
    if (flags & (1u << 17))
        strcat_s(name, capacity, "DbgCol");
    if (flags & (1u << 22))
        strcat_s(name, capacity, "Tint");
    if (flags & (1u << 18))
        strcat_s(name, capacity, "Pssm");
    if (flags & (1u << 19))
        strcat_s(name, capacity, "SilCol");
    if (flags & (1u << 20))
        strcat_s(name, capacity, "GryMsk");
    if (flags & (1u << 25))
        strcat_s(name, capacity, "BaseTex");
    if (flags & (1u << 28))
        strcat_s(name, capacity, "AdditionalAlphaMask");
    if ((flags & (1u << 9)) && (flags & (1u << 12)))
        strcat_s(name, capacity, "Stencil");
    if (flags & (1u << 31))
        strcat_s(name, capacity, "Tess");
}
}   // namespace ns_BSUtilityShader_GetTechniqueName

// @f4 0x1428bcba0
namespace ns_BSUtilityShader_GetBonesVertexConstant {
class BSUtilityShader;

unsigned int BSUtilityShader_GetBonesVertexConstant(const BSUtilityShader*)
{
    return 10u;
}
}   // namespace ns_BSUtilityShader_GetBonesVertexConstant

// @f4 0x1428bcbb0
namespace ns_lambda_5147d0be_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_5147d0be_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_5147d0be_ctor

// @f4 0x1428bcbc0
namespace ns_lambda_5147d0be_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5147d0be_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5147d0be_operator_call

// @f4 0x1428bcc50
namespace ns_lambda_25792863_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_25792863_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_25792863_operator_call

// @f4 0x1428bcc70
namespace ns_lambda_25792863_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_25792863_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_25792863_helper_func_cdecl

// @f4 0x1428bcca0
namespace ns_BSUtilityShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSUtilityShader (src: RTTI)
struct BSUtilityShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSUtilityShader@@6B@
extern const void* const BSUtilityShader_vftable[];
// src: RTTI vtable ??_7BSUtilityShader@@6BBSReloadShaderI@@@
extern const void* const BSUtilityShader_vftable_2[];
extern void* BSUtilityShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSUtilityShader vtable)
BSUtilityShader* BSUtilityShader_ScalarDeletingDestructor(BSUtilityShader* object, uint32_t flags)
{
    object->vtable = BSUtilityShader_vftable;
    object->vtableBSReloadShaderI = BSUtilityShader_vftable_2;
    BSUtilityShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSUtilityShader_scalar_deleting_dtor
