// Functions of bsshader/shaders/BSWaterShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14288e5e0
namespace ns_BSWaterShader_RestoreGeometry {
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

struct WaterPassData {
    uint32_t& Flags() { return RenderField<uint32_t>(this, 0x48); }
};

struct BSWaterShader {
    uint32_t& Options() { return RenderField<uint32_t>(this, 0x11c); }
    void RestoreGeometry(WaterPassData* pass);
};

void BSWaterShader::RestoreGeometry(WaterPassData* pass)
{
    uint32_t flags = pass->Flags();
    uint32_t options = Options();
    uint32_t mode = (flags >> 13) & 0xf;
    if ((flags & 0x40) && mode == 9)
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if ((options & 0x90) || (mode - 9) <= 1)
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(7);
    if ((options >> 9) & 1)
        StateOf(BSGraphics_pCurContext).ClearViewAndSlot(8);
}
}   // namespace ns_BSWaterShader_RestoreGeometry

// @f4 0x14288e6f0
namespace ns_BSWaterShader_GetTechniqueName {
// src: PC_PDB_2019 0x14288e6f0

class BSWaterShader {
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

void BSWaterShader::GetTechniqueName(unsigned int auiTechniqueID, char* apBuffer, unsigned int auiBufferSize)
{
    FormatTextBuffer(apBuffer, auiBufferSize, "BSWater");

    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "NTex");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Va");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Int");
    if (auiTechniqueID & 0x40)
        strcat_s(apBuffer, auiBufferSize, "Disp");
    if (auiTechniqueID & 0x4) {
        if (auiTechniqueID & 0x100)
            strcat_s(apBuffer, auiBufferSize, "Cube");
        else
            strcat_s(apBuffer, auiBufferSize, "Refl");
        if (auiTechniqueID & 0x200)
            strcat_s(apBuffer, auiBufferSize, "SSLR");
    }
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Refr");
    if (auiTechniqueID & 0x10)
        strcat_s(apBuffer, auiBufferSize, "Dpth");
    if (auiTechniqueID & 0x1000)
        strcat_s(apBuffer, auiBufferSize, "Underwater");

    unsigned int uiSpecular = (auiTechniqueID >> 13) & 0xF;
    unsigned int uiSpec = uiSpecular < 8 ? uiSpecular : 0;
    if (uiSpec) {
        strcat_s(apBuffer, auiBufferSize, "Specular");
    } else {
        switch (uiSpecular) {
        case 8: strcat_s(apBuffer, auiBufferSize, "LOD"); break;
        case 9: strcat_s(apBuffer, auiBufferSize, "Stencil"); break;
        case 10: strcat_s(apBuffer, auiBufferSize, "StencilDisp"); break;
        case 11: strcat_s(apBuffer, auiBufferSize, "Simple"); break;
        }
    }
}
}   // namespace ns_BSWaterShader_GetTechniqueName

// @f4 0x14288e8a0
namespace ns_BSWaterShader_GeometrySetupConstantWorldViewProj {
namespace DirectX {
struct XMMATRIX {
    __m128 r[4];
    XMMATRIX() {}
    XMMATRIX& operator=(const XMMATRIX& M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
XMMATRIX XMMatrixMultiplyTranspose(XMMATRIX const& M1, XMMATRIX const& M2);
}

class NiTransform {
public:
    __m128 m_Rotate[3];
    __m128 m_TranslateAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

struct ShaderConstantOffsets {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60;
    uint8_t worldViewProjOffset;
};

struct RenderState {
    uint8_t unk00[0x6b0];
    __m128 cameraPos;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX viewProj;
};

struct GraphicsContext {
    uint8_t unk00[0x1b70];
    RenderState state;
};

extern ShaderConstantOffsets* BSShader_pCurrentVertexShader;
extern DirectX::XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern GraphicsContext* BSGraphics_pDefaultContext;
extern __declspec(thread) GraphicsContext* BSGraphics_pCurContext;

inline RenderState& GetRenderState() {
    GraphicsContext* pCtx = BSGraphics_pCurContext;
    return pCtx ? pCtx->state : BSGraphics_pDefaultContext->state;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14288e8a0
void BSWaterShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld) {
    uint8_t offset = BSShader_pCurrentVertexShader->worldViewProjOffset;
    DirectX::XMMATRIX* pDest;
    if (offset != 0xFF) {
        pDest = reinterpret_cast<DirectX::XMMATRIX*>(apPerGeometryVS->pData + offset);
    } else {
        pDest = &BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    }

    __m128 transAndScale = aWorld.m_TranslateAndScale;
    const __m128& camPos = GetRenderState().cameraPos;
    __m128 scale = _mm_shuffle_ps(transAndScale, transAndScale, 0xFF);
    __m128 relPos = _mm_sub_ps(transAndScale, camPos);
    __m128 one = _mm_set1_ps(1.0f);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);
    relPos = _mm_move_ss(relPos, one);
    relPos = _mm_shuffle_ps(relPos, relPos, 0x27);

    DirectX::XMMATRIX world;
    world.r[1] = _mm_mul_ps(aWorld.m_Rotate[1], scale);
    world.r[0] = _mm_mul_ps(aWorld.m_Rotate[0], scale);
    world.r[3] = relPos;
    world.r[2] = _mm_mul_ps(aWorld.m_Rotate[2], scale);

    *pDest = DirectX::XMMatrixMultiplyTranspose(world, GetRenderState().viewProj);
}
}   // namespace ns_BSWaterShader_GeometrySetupConstantWorldViewProj

// @f4 0x14288e9b0
namespace ns_BSWaterShader_GeometrySetupConstantTextureProj {
struct ID3D11Buffer;

namespace DirectX {
struct __declspec(align(16)) XMMATRIX {
    __m128 r[4];

    XMMATRIX() {}

    XMMATRIX(__m128 row0, __m128 row1, __m128 row2, const __m128& row3) {
        r[0] = row0;
        r[1] = row1;
        r[2] = row2;
        r[3] = row3;
    }

    XMMATRIX& operator=(const XMMATRIX& matrix) {
        r[0] = matrix.r[0];
        r[1] = matrix.r[1];
        r[2] = matrix.r[2];
        r[3] = matrix.r[3];
        return *this;
    }
};

XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& left, const XMMATRIX& right);
}

class NiTransform {
public:
    __m128 rotation[3];
    __m128 translationAndScale;
};

namespace BSGraphics {
class ConstantGroup {
public:
    float* GetConstant(unsigned char offset) const { return data + offset; }

private:
    ID3D11Buffer* buffer;
    float* data;
};

struct PixelShader {
    unsigned char stateBeforeConstantOffsets[0x58];
    unsigned char textureProjectionOffset;
};

struct RendererShadowState {
    unsigned char stateBeforePositionAdjust[0x6b0];
    __m128 positionAdjust;
    unsigned char stateBeforeTextureProjection[0xe0];
    DirectX::XMMATRIX textureProjection;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
extern DirectX::XMMATRIX BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
extern const __m128 DirectX_g_XMOne;
}

class BSWaterShader {
protected:
    void GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* constants, const NiTransform& world);
};

static inline BSGraphics::RendererShadowState& GetShadowState()
{
    BSGraphics::RendererContext* context = BSGraphics_pCurContext;
    return context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
}

// src: PC_PDB_2019 0x14288e9b0
void BSWaterShader::GeometrySetupConstantTextureProj(BSGraphics::ConstantGroup* constants,
                                                      const NiTransform& world)
{
    const unsigned char offset = BSShader_pCurrentPixelShader->textureProjectionOffset;
    DirectX::XMMATRIX* destination = offset != 0xff
        ? reinterpret_cast<DirectX::XMMATRIX*>(constants->GetConstant(offset)) : &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;

    const __m128 translation = world.translationAndScale;
    const __m128& positionAdjust = GetShadowState().positionAdjust;
    const __m128 scale = _mm_shuffle_ps(translation, translation, _MM_SHUFFLE(3, 3, 3, 3));
    __m128 relativeTranslation = _mm_sub_ps(translation, positionAdjust);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    relativeTranslation = _mm_move_ss(relativeTranslation, DirectX_g_XMOne);
    relativeTranslation = _mm_shuffle_ps(relativeTranslation, relativeTranslation, _MM_SHUFFLE(0, 2, 1, 3));
    DirectX::XMMATRIX worldMatrix;
    worldMatrix.r[1] = _mm_mul_ps(world.rotation[1], scale);
    worldMatrix.r[0] = _mm_mul_ps(world.rotation[0], scale);
    worldMatrix.r[3] = relativeTranslation;
    worldMatrix.r[2] = _mm_mul_ps(world.rotation[2], scale);
    *destination = DirectX::XMMatrixMultiplyTranspose(worldMatrix, GetShadowState().textureProjection);
}
}   // namespace ns_BSWaterShader_GeometrySetupConstantTextureProj

// @f4 0x14288eac0
namespace ns_BSWaterShader_GeometrySetupConstantWorld {
namespace DirectX
{
    struct XMVECTORF32
    {
        union
        {
            float f[4];
            __m128 v;
        };
    };

    struct XMMATRIX
    {
        __m128 r[4];
    };

    inline XMMATRIX XMMatrixTranspose(const XMMATRIX& M)
    {
        __m128 vTemp1 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp3 = _mm_shuffle_ps(M.r[0], M.r[1], _MM_SHUFFLE(3, 2, 3, 2));
        __m128 vTemp2 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(1, 0, 1, 0));
        __m128 vTemp4 = _mm_shuffle_ps(M.r[2], M.r[3], _MM_SHUFFLE(3, 2, 3, 2));

        XMMATRIX mResult;
        mResult.r[0] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[1] = _mm_shuffle_ps(vTemp1, vTemp2, _MM_SHUFFLE(3, 1, 3, 1));
        mResult.r[2] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(2, 0, 2, 0));
        mResult.r[3] = _mm_shuffle_ps(vTemp3, vTemp4, _MM_SHUFFLE(3, 1, 3, 1));
        return mResult;
    }

    extern const XMVECTORF32 g_XMOne;
}

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    struct CameraStateData
    {
        uint8_t m_kData[0x6b0];
        __m128 m_vWorldOffset;
    };

    struct RenderTargetState
    {
        uint8_t m_kData[0x1b70];
        CameraStateData m_kCameraState;
    };
}

struct ShaderTechniqueDesc
{
    uint8_t m_kPad[0x69];
    uint8_t m_ucWorldOffset;
};

extern "C" ShaderTechniqueDesc* BSShader_pCurrentVertexShader;
extern "C" __m128 BSGraphics_Renderer_GetShaderConstantPointer_tmp[3];
extern "C" __declspec(thread) BSGraphics::RenderTargetState* BSGraphics_pCurContext;
extern "C" BSGraphics::RenderTargetState* BSGraphics_pDefaultContext;

class NiTransform
{
public:
    __m128 m_RotateRow0;
    __m128 m_RotateRow1;
    __m128 m_RotateRow2;
    __m128 m_TranslateAndScale;
};

class BSWaterShader
{
protected:
    void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

static inline BSGraphics::CameraStateData* GetCameraState()
{
    BSGraphics::RenderTargetState* pState = BSGraphics_pCurContext;
    if (pState)
        return &pState->m_kCameraState;
    return &BSGraphics_pDefaultContext->m_kCameraState;
}

// src: PC_PDB_2019 0x14288eac0
void BSWaterShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    uint8_t ucOffset = BSShader_pCurrentVertexShader->m_ucWorldOffset;
    __m128* pDest;
    if (ucOffset != 0xff)
        pDest = reinterpret_cast<__m128*>(apPerGeometryVS->pData + ucOffset);
    else
        pDest = BSGraphics_Renderer_GetShaderConstantPointer_tmp;

    __m128 vTransScale = aWorld.m_TranslateAndScale;
    BSGraphics::CameraStateData* pCam = GetCameraState();

    __m128 vScale = _mm_shuffle_ps(vTransScale, vTransScale, 0xff);
    __m128 vTrans = _mm_sub_ps(vTransScale, pCam->m_vWorldOffset);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);
    vTrans = _mm_move_ss(vTrans, DirectX::g_XMOne.v);
    vTrans = _mm_shuffle_ps(vTrans, vTrans, 0x27);

    DirectX::XMMATRIX mWorld;
    mWorld.r[0] = _mm_mul_ps(aWorld.m_RotateRow0, vScale);
    mWorld.r[1] = _mm_mul_ps(aWorld.m_RotateRow1, vScale);
    mWorld.r[2] = _mm_mul_ps(aWorld.m_RotateRow2, vScale);
    mWorld.r[3] = vTrans;

    DirectX::XMMATRIX mT = DirectX::XMMatrixTranspose(mWorld);
    pDest[0] = mT.r[0];
    pDest[1] = mT.r[1];
    pDest[2] = mT.r[2];
}
}   // namespace ns_BSWaterShader_GeometrySetupConstantWorld

// @f4 0x14288eb90
namespace ns_BSWaterShader_GetTechniqueCount {
int BSWaterShader_GetTechniqueCount(void* self) { return 106496; }
}   // namespace ns_BSWaterShader_GetTechniqueCount

// @f4 0x14288eba0
namespace ns_lambda_a69708c8_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_a69708c8_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_a69708c8_ctor

// @f4 0x14288ebb0
namespace ns_lambda_a69708c8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a69708c8_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a69708c8_operator_call

// @f4 0x14288ec40
namespace ns_lambda_e6b9693b_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_e6b9693b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_e6b9693b_operator_call

// @f4 0x14288ec60
namespace ns_lambda_e6b9693b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_e6b9693b_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_e6b9693b_helper_func_cdecl

// @f4 0x14288ec90
namespace ns_BSWaterShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSWaterShader (src: RTTI)
struct BSWaterShader {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableBSReloadShaderI;
};

// src: RTTI vtable ??_7BSWaterShader@@6B@
extern const void* const BSWaterShader_vftable[];
// src: RTTI vtable ??_7BSWaterShader@@6BBSReloadShaderI@@@
extern const void* const BSWaterShader_vftable_2[];
extern void* BSWaterShader_pInstance;
void BSShader_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSWaterShader vtable)
BSWaterShader* BSWaterShader_ScalarDeletingDestructor(BSWaterShader* object, uint32_t flags)
{
    object->vtable = BSWaterShader_vftable;
    object->vtableBSReloadShaderI = BSWaterShader_vftable_2;
    BSWaterShader_pInstance = 0;
    BSShader_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSWaterShader_scalar_deleting_dtor
