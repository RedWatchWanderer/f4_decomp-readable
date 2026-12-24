// Functions of bsshader/shaders/BSLightingShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"

// @f4 0x14289e500
namespace ns_BSLightingShader_RestoreGeometry {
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
    uint32_t& ModeBc() { return RenderField<uint32_t>(this, 0xbc); }
    uint32_t& StateAc() { return RenderField<uint32_t>(this, 0xac); }
    uint32_t& StateB4() { return RenderField<uint32_t>(this, 0xb4); }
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

struct LightingMaterial {
    uint64_t& Flags() { return RenderField<uint64_t>(this, 0x30); }
};

struct LightingPass {
    LightingMaterial*& Material() { return RenderField<LightingMaterial*>(this, 0x10); }
    uint8_t& Mode() { return RenderField<uint8_t>(this, 0x4c); }
};

struct BSLightingShader {
    void RestoreGeometry(LightingPass* pass);
};

void BSLightingShader::RestoreGeometry(LightingPass* pass)
{
    LightingMaterial* material = pass->Material();
    if (!((material->Flags() & 0x100000000ull) > 0) && pass->Mode() != 3)
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if (!((material->Flags() & 0x80000000ull) > 0))
        StateOf(BSGraphics_pCurContext).SetBlendMode(3);
    if ((material->Flags() & 0x1000000000ull) > 0) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.ModeBc() != 1) {
            state.Dirty() |= 8;
            state.ModeBc() = 1;
        }
    }
    if (pass->Mode() == 10) {
        RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
        if (state.StateAc() != 0 || state.StateB4() != 0xff) {
            state.Dirty() |= 4;
            state.StateAc() = 0;
            state.StateB4() = 0xff;
        }
    }
    StateOf(BSGraphics_pCurContext).ClearViewAndSlot(14);
    StateOf(BSGraphics_pCurContext).ClearViewAndSlot(8);
}
}   // namespace ns_BSLightingShader_RestoreGeometry

// @f4 0x14289e6d0
namespace ns_BSLightingShader_FindLoadedTechniqueID {
int BSLightingShader_FindLoadedTechniqueID(int callerValue, int value)
{
    (void)callerValue;
    return value;
}
}   // namespace ns_BSLightingShader_FindLoadedTechniqueID

// @f4 0x14289e6e0
namespace ns_BSLightingShader_IncrementFrameID {
// inc dword ptr [rcx + 0x150]. // src: reasoned name

void BSLightingShader_IncrementFrameID(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x150));
}
}   // namespace ns_BSLightingShader_IncrementFrameID

// @f4 0x14289e6f0
namespace ns_BSLightingShader_GetTechniqueName {
extern int BSsprintf(char * apDest, unsigned __int64 auiSize, char const * apFormat, ...);

class BSLightingShader
{
public:
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
};

// src: PC_PDB_2019 0x14289e6f0
void BSLightingShader::GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize)
{
    BSsprintf(apBuffer, auiBufferSize, "BSLighting");
    if (auiTechniqueID & 0x1)
        strcat_s(apBuffer, auiBufferSize, "Vc");
    if (auiTechniqueID & 0x2)
        strcat_s(apBuffer, auiBufferSize, "Sk");
    if (auiTechniqueID & 0x4)
        strcat_s(apBuffer, auiBufferSize, "Msn");
    if (auiTechniqueID & 0x8)
        strcat_s(apBuffer, auiBufferSize, "Projuv");
    if (auiTechniqueID & 0x20)
        strcat_s(apBuffer, auiBufferSize, "Pipboy");
    if (auiTechniqueID & 0x80)
        strcat_s(apBuffer, auiBufferSize, "Menu");
    switch ((auiTechniqueID >> 8) & 0x3F)
    {
    case 0:
        break;
    case 1:
        strcat_s(apBuffer, auiBufferSize, "Envmap");
        break;
    case 2:
        strcat_s(apBuffer, auiBufferSize, "Glowmap");
        break;
    case 3:
        strcat_s(apBuffer, auiBufferSize, "Parallax");
        break;
    case 4:
        strcat_s(apBuffer, auiBufferSize, "Face");
        break;
    case 5:
        strcat_s(apBuffer, auiBufferSize, "SkinTint");
        break;
    case 6:
        strcat_s(apBuffer, auiBufferSize, "Hair");
        break;
    case 7:
        strcat_s(apBuffer, auiBufferSize, "ParallaxOcc");
        break;
    case 8:
        strcat_s(apBuffer, auiBufferSize, "MTLand");
        break;
    case 19:
        strcat_s(apBuffer, auiBufferSize, "MTLandLODBlend");
        break;
    case 9:
        strcat_s(apBuffer, auiBufferSize, "LODLand");
        break;
    case 18:
        strcat_s(apBuffer, auiBufferSize, "LODLandNoise");
        break;
    case 11:
        strcat_s(apBuffer, auiBufferSize, "MultiLayerParallax");
        break;
    case 12:
        strcat_s(apBuffer, auiBufferSize, "Tree");
        break;
    case 13:
        strcat_s(apBuffer, auiBufferSize, "LODObj");
        break;
    case 15:
        strcat_s(apBuffer, auiBufferSize, "LODObjHD");
        break;
    case 14:
        strcat_s(apBuffer, auiBufferSize, "MultiIndexTriShapeSnow");
        break;
    case 16:
        strcat_s(apBuffer, auiBufferSize, "Eye");
        break;
    default:
        strcat_s(apBuffer, auiBufferSize, "?");
        break;
    }
}
}   // namespace ns_BSLightingShader_GetTechniqueName

// @f4 0x14289e900
namespace ns_BSLightingShader_GeometrySetupConstantWorldViewProj {
struct ID3D11Buffer;

namespace DirectX
{
    typedef __m128 XMVECTOR;

    struct XMMATRIX
    {
        XMVECTOR r[4];

        XMMATRIX() {}
        XMMATRIX(XMVECTOR R0, XMVECTOR R1, XMVECTOR R2, XMVECTOR R3)
        {
            r[0] = R0;
            r[1] = R1;
            r[2] = R2;
            r[3] = R3;
        }
        XMMATRIX& operator=(const XMMATRIX& M)
        {
            r[0] = M.r[0];
            r[1] = M.r[1];
            r[2] = M.r[2];
            r[3] = M.r[3];
            return *this;
        }
    };

    XMMATRIX XMMatrixMultiplyTranspose(const XMMATRIX& M1, const XMMATRIX& M2);
}

class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

// Renderer shadow state; only the fields used here are named.
struct RendererShadowState
{
    uint8_t unk000[0x6b0];
    DirectX::XMVECTOR PosAdjust;
    uint8_t unk6c0[0xe0];
    DirectX::XMMATRIX CameraViewProj;
};

struct RendererContext
{
    uint8_t unk0000[0x1b70];
    RendererShadowState state;
};

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;

inline RendererShadowState* GetShadowState()
{
    RendererContext* context = BSGraphics_pCurContext;
    return context ? &context->state : &BSGraphics_pDefaultContext->state;
}

struct ShaderProgram
{
    uint8_t unk00[0x68];
    uint8_t WorldViewProjOffset;
};

extern ShaderProgram* BSShader_pCurrentVertexShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[16];
extern const DirectX::XMVECTOR DirectX_g_XMOne;

inline DirectX::XMVECTOR VectorSetWOne(DirectX::XMVECTOR v)
{
    DirectX::XMVECTOR result = _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 2, 1, 3));
    result = _mm_move_ss(result, DirectX_g_XMOne);
    return _mm_shuffle_ps(result, result, _MM_SHUFFLE(0, 2, 1, 3));
}

class BSLightingShader
{
public:
    static void GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld);
};

// src: PC_PDB_2019 0x14289e900
void BSLightingShader::GeometrySetupConstantWorldViewProj(BSGraphics::ConstantGroup* apPerGeometryVS, NiTransform const& aWorld)
{
    DirectX::XMVECTOR translate = _mm_load_ps(&aWorld.m_Translate.x);
    DirectX::XMVECTOR position = _mm_sub_ps(translate, GetShadowState()->PosAdjust);
    DirectX::XMVECTOR scale = _mm_shuffle_ps(translate, translate, _MM_SHUFFLE(3, 3, 3, 3));

    DirectX::XMMATRIX world(_mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[0]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[1]), scale),
                            _mm_mul_ps(_mm_load_ps(aWorld.m_Rotate.m_pEntry[2]), scale),
                            VectorSetWOne(position));

    ShaderProgram* __restrict p = BSShader_pCurrentVertexShader;
    uint8_t offset = p->WorldViewProjOffset;
    float* dest = offset != 0xff ? apPerGeometryVS->pData + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    *(DirectX::XMMATRIX*)dest = DirectX::XMMatrixMultiplyTranspose(world, GetShadowState()->CameraViewProj);
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantWorldViewProj

// @f4 0x14289ea10
namespace ns_BSLightingShader_GeometrySetupConstantWorld {
struct ID3D11Buffer;

namespace BSGraphics {
class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiMatrix3 {
public:
    __m128 row[3];
};

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    __m128 m_TranslateScale;
};

struct CameraData {
    char pad0[0x6b0];
    __m128 cameraPos;
};

struct RendererState {
    char pad0[0x1b70];
    CameraData data;
};

struct ShaderSlot {
    char pad[0x69];
    unsigned char index;
};

class BSLightingShader {
public:
    static void GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld);
};

extern ShaderSlot* BSShader_pCurrentVertexShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp[];
extern RendererState* BSGraphics_pDefaultContext;
extern __declspec(thread) RendererState* BSGraphics_pCurContext;
namespace DirectX {
__declspec(align(16)) struct XMVECTORF32 { union { float f[4]; __m128 v; }; };
extern const XMVECTORF32 g_XMOne;
}

inline CameraData* GetCameraData()
{
    if (BSGraphics_pCurContext)
        return &BSGraphics_pCurContext->data;
    return &BSGraphics_pDefaultContext->data;
}

// src: PC_PDB_2019 0x14289ea10
void BSLightingShader::GeometrySetupConstantWorld(BSGraphics::ConstantGroup* apPerGeometryVS, const NiTransform& aWorld)
{
    float* dest;
    if (BSShader_pCurrentVertexShader->index != 0xff)
        dest = apPerGeometryVS->pData + BSShader_pCurrentVertexShader->index;
    else
        dest = BSGraphics_Renderer_GetShaderConstantPointer_tmp;
    __m128 world = aWorld.m_TranslateScale;
    CameraData* state = GetCameraData();
    __m128 s = _mm_shuffle_ps(world, world, 0xff);
    __m128 t = _mm_sub_ps(world, state->cameraPos);
    __m128 r0 = _mm_mul_ps(aWorld.m_Rotate.row[0], s);
    __m128 r2 = _mm_mul_ps(aWorld.m_Rotate.row[2], s);
    t = _mm_shuffle_ps(t, t, 0x27);
    t = _mm_move_ss(t, DirectX::g_XMOne.v);
    t = _mm_shuffle_ps(t, t, 0x27);
    __m128 r1 = _mm_mul_ps(aWorld.m_Rotate.row[1], s);
    __m128 rows[4];
    rows[0] = r0;
    rows[1] = r1;
    rows[2] = r2;
    rows[3] = t;
    _MM_TRANSPOSE4_PS(rows[0], rows[1], rows[2], rows[3]);
    _mm_store_ps(dest, rows[0]);
    _mm_store_ps(dest + 4, rows[1]);
    _mm_store_ps(dest + 8, rows[2]);
    _mm_store_ps(dest + 12, rows[3]);
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantWorld

// @f4 0x14289f360
namespace ns_BSLightingShader_GeometrySetupConstantDirectionalAmbientLight {
namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        void* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };
}

class NiPoint4 { public: float x, y, z, w; };
class NiMatrix3 { public: __declspec(align(16)) NiPoint4 m_pEntry[3]; };

struct AmbientMatrix
{
    __declspec(align(16)) float m[4][4];
};

struct PixelShaderLayout
{
    unsigned char pad5c[0x5c];
    unsigned char ambientOffset;
};

extern "C"
{
    extern PixelShaderLayout* BSShader_pCurrentPixelShader;
    extern AmbientMatrix BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
    extern float real_3f800000;
}

class BSLightingShader
{
public:
    enum Space
    {
        SPACE_WORLD = 0,
        SPACE_MODEL = 1
    };

private:
    static void GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace);
};

// src: PC_PDB_2019 0x14289f360
void BSLightingShader::GeometrySetupConstantDirectionalAmbientLight(BSGraphics::ConstantGroup* apPerGeometryPS, NiMatrix3 const& aModelToWorld, Space aeSpace)
{
    unsigned char slotByte = BSShader_pCurrentPixelShader->ambientOffset;
    if (slotByte == 0xff)
        return;
    size_t slot = slotByte;

    float* output = apPerGeometryPS->pData;
    AmbientMatrix const* source = &BSShaderManager_St_DirectionalAmbientTransform_m_Rotate_m_pEntry_0_v_x;
    AmbientMatrix modelToColor;

    modelToColor.m[3][3] = real_3f800000;

    if (aeSpace == SPACE_MODEL)
    {
        __m128 v0 = _mm_load_ps(&aModelToWorld.m_pEntry[0].x);
        __m128 v1 = _mm_load_ps(&aModelToWorld.m_pEntry[1].x);

        __m128 col0 = _mm_load_ps(source->m[0]);
        __m128 col1 = _mm_load_ps(source->m[1]);
        __m128 col2 = _mm_load_ps(source->m[2]);

        // r0: a0 = shuffle(v0,0)*col0
        __m128 a0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x00), col0);
        // r0: b0 = shuffle(v0,0x55)*col1
        __m128 b0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0x55), col1);
        // r0: c0 = shuffle(v0,0xaa)*col2
        __m128 c0 = _mm_mul_ps(_mm_shuffle_ps(v0, v0, 0xaa), col2);
        // r0 result
        __m128 r0 = _mm_add_ps(_mm_add_ps(b0, a0), c0);

        // r1: a1 = shuffle(v1,0)*col0
        __m128 a1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x00), col0);
        // r1: b1 = shuffle(v1,0x55)*col1
        __m128 b1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0x55), col1);
        // r1: c1 = shuffle(v1,0xaa)*col2
        __m128 c1 = _mm_mul_ps(_mm_shuffle_ps(v1, v1, 0xaa), col2);
        __m128 r1 = _mm_add_ps(_mm_add_ps(b1, a1), c1);

        // r2
        __m128 v2 = _mm_load_ps(&aModelToWorld.m_pEntry[2].x);
        __m128 a2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x00), col0);
        __m128 b2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0x55), col1);
        __m128 c2 = _mm_mul_ps(_mm_shuffle_ps(v2, v2, 0xaa), col2);
        __m128 r2 = _mm_add_ps(_mm_add_ps(b2, a2), c2);

        _mm_store_ss(&modelToColor.m[0][0], r0);
        _mm_store_ss(&modelToColor.m[0][1], _mm_shuffle_ps(r0, r0, 0x55));
        _mm_store_ss(&modelToColor.m[0][2], _mm_shuffle_ps(r0, r0, 0xaa));
        _mm_store_ss(&modelToColor.m[0][3], _mm_shuffle_ps(r0, r0, 0xff));

        _mm_store_ss(&modelToColor.m[1][0], r1);
        _mm_store_ss(&modelToColor.m[1][1], _mm_shuffle_ps(r1, r1, 0x55));
        _mm_store_ss(&modelToColor.m[1][2], _mm_shuffle_ps(r1, r1, 0xaa));
        _mm_store_ss(&modelToColor.m[1][3], _mm_shuffle_ps(r1, r1, 0xff));

        _mm_store_ss(&modelToColor.m[2][0], r2);
        _mm_store_ss(&modelToColor.m[2][1], _mm_shuffle_ps(r2, r2, 0x55));
        float t0 = source->m[3][0];
        _mm_store_ss(&modelToColor.m[2][2], _mm_shuffle_ps(r2, r2, 0xaa));
        float t1 = source->m[3][1];
        modelToColor.m[3][0] = t0;
        float t2 = source->m[3][2];
        modelToColor.m[3][1] = t1;
        float r2w = _mm_cvtss_f32(_mm_shuffle_ps(r2, r2, 0xff));
        modelToColor.m[2][3] = r2w;
        modelToColor.m[3][2] = t2;
        source = &modelToColor;
    }

    float* dest = output + slot;
    dest[0] = source->m[0][0];
    dest[1] = source->m[1][0];
    dest[2] = source->m[2][0];
    dest[3] = source->m[3][0];
    dest[4] = source->m[0][1];
    dest[5] = source->m[1][1];
    dest[6] = source->m[2][1];
    dest[7] = source->m[3][1];
    dest[8] = source->m[0][2];
    dest[9] = source->m[1][2];
    dest[10] = source->m[2][2];
    dest[11] = source->m[3][2];
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantDirectionalAmbientLight

// @f4 0x14289f550
namespace ns_BSLightingShader_GeometrySetupConstantPointLights {
extern "C" float powf(float, float);

struct LightVector {
    float x, y, z;
    LightVector operator-(const LightVector &v) const {
        LightVector result = {x - v.x, y - v.y, z - v.z};
        return result;
    }
};
struct LightConstant {
    LightVector xyz;
    float w;
};
struct LightMatrix {
    __m128 rows[4];
    __m128 project(const LightVector &p) const {
        __m128 v = _mm_movelh_ps(_mm_unpacklo_ps(_mm_load_ss(&p.x), _mm_load_ss(&p.y)), _mm_load_ss(&p.z));
        __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), rows[0]);
        __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), rows[1]);
        __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), rows[2]);
        __m128 h = _mm_add_ps(_mm_add_ps(_mm_add_ps(z, rows[3]), y), x);
        return _mm_div_ps(h, _mm_shuffle_ps(h, h, 0xff));
    }
    static void store(LightVector &out, __m128 h) {
        _mm_store_ss(&out.x, h);
        _mm_store_ss(&out.y, _mm_shuffle_ps(h, h, 0x55));
        _mm_store_ss(&out.z, _mm_shuffle_ps(h, h, 0xaa));
    }
};
struct PointLightShape {
    char sceneData[0xa0];
    LightVector position;
    char lightState[0x12c - 0xac];
    LightVector color;
    float radius, properties[2], intensity;
};
struct ShaderPointLight {
    char sceneState[0x10];
    float fade;
    char lightState[0xb8 - 0x14];
    PointLightShape *shape;
};
struct LightPass {
    char passData[0x30];
    ShaderPointLight **lights;
};
struct LightSlotLayout {
    char shaderData[0x58];
    unsigned char position, color;
};
extern LightSlotLayout *BSShader_pCurrentPixelShader;
extern LightConstant BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];
struct LightConstantGroup {
    void *buffer;
    float *data;
    LightConstant *slot(unsigned char offset) const {
        return offset != 255 ? reinterpret_cast<LightConstant *>(data + offset) : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
    }
};
struct LightShaderManager;
extern LightShaderManager BSGraphics_gRenderer;
extern const LightVector &BSGraphics_Renderer_QPosAdjust(LightShaderManager *);
extern LightVector BSShaderManager_St_ForwardLightOffset_x;

void BSLightingShader_GeometrySetupConstantPointLights(LightConstantGroup *group, const LightPass *pass, const LightMatrix &matrix,
                   int count, int, float scale, int space) {
    LightConstant *colors = group->slot(BSShader_pCurrentPixelShader->color);
    LightConstant *positions = group->slot(BSShader_pCurrentPixelShader->position);
    const int limit = count < 6 ? count : 6;
    colors[0].w = float(count);
    for (int i = 0; i < limit; ++i) {
        const ShaderPointLight *light = pass->lights[i + 1];
        const PointLightShape *shape = light->shape;
        LightVector linear = {powf(shape->color.x, 2.2f), powf(shape->color.y, 2.2f),
                              powf(shape->color.z, 2.2f)};
        const float intensity = shape->intensity * light->fade;
        linear.x *= intensity;
        linear.y *= intensity;
        linear.z *= intensity;
        colors[i].xyz.x = linear.x;
        colors[i].xyz.y = linear.y;
        colors[i].xyz.z = linear.z;
        LightVector p = shape->position - BSShaderManager_St_ForwardLightOffset_x;
        if (space == 1) {
            __m128 projected = matrix.project(p);
            LightMatrix::store(positions[i].xyz, projected);
            positions[i].w = shape->radius / scale;
        } else {
            const LightVector &eye = BSGraphics_Renderer_QPosAdjust(&BSGraphics_gRenderer);
            p.x -= eye.x;
            p.y -= eye.y;
            p.z -= eye.z;
            positions[i].xyz.x = p.x;
            positions[i].xyz.y = p.y;
            positions[i].xyz.z = p.z;
            positions[i].w = shape->radius;
        }
    }
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantPointLights

// @f4 0x14289fa10
namespace ns_BSLightingShader_MaterialSetupConstantSpecular {
namespace BSGraphics
{
class ConstantGroup
{
public:
    void* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};
}

class NiColor
{
public:
    NiColor() {}
    NiColor(float fR, float fG, float fB) : r(fR), g(fG), b(fB) {}
    NiColor operator*(float fScalar) const
    {
        NiColor kResult(*this);
        kResult.r *= fScalar;
        kResult.g *= fScalar;
        kResult.b *= fScalar;
        return kResult;
    }

    float r;
    float g;
    float b;
};

static inline NiColor SRGBToLinear(const NiColor& akColor)
{
    NiColor kResult;
    kResult.r = powf(akColor.r, 2.2f);
    kResult.g = powf(akColor.g, 2.2f);
    kResult.b = powf(akColor.b, 2.2f);
    return kResult;
}

class BSLightingShaderMaterialBase
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    NiColor kSpecularColor;
    uint32_t unk44;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    float fSmoothness;
    float fSpecularColorScale;
};

struct ConstantIndices
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68;
    uint8_t unk70;
    unsigned char ucSpecularColor;
};

extern ConstantIndices* BSShader_pCurrentPixelShader;

class BSLightingShader
{
protected:
    static void MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat);
};

// src: PC_PDB_2019 0x14289fa10
void BSLightingShader::MaterialSetupConstantSpecular(BSGraphics::ConstantGroup* apPerMaterialGroupPS, BSLightingShaderMaterialBase const* apShaderMat)
{
    unsigned char ucIndex = BSShader_pCurrentPixelShader->ucSpecularColor;
    if (ucIndex != 0xff)
    {
        float* pData = apPerMaterialGroupPS->pData + ucIndex;
        NiColor kColor;
        kColor = SRGBToLinear(apShaderMat->kSpecularColor);
        *reinterpret_cast<NiColor*>(pData) = kColor * apShaderMat->fSpecularColorScale;
        pData[3] = apShaderMat->fSmoothness;
    }
}
}   // namespace ns_BSLightingShader_MaterialSetupConstantSpecular

// @f4 0x14289fb40
namespace ns_BSLightingShader_GeometrySetupConstantEmit {
struct ID3D11Buffer;
struct ID3D11PixelShader;

namespace BSGraphics
{
    // src: PC_PDB_2019, constant group layout
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    // src: modding community, shader metadata and constant offset table
    class PixelShader
    {
    public:
        unsigned int id;
        ID3D11PixelShader* shader;
        ConstantGroup constantGroups[3];
        uint8_t constantOffsets[64];
    };
}

// src: modding community, scene object and shader property layouts
class NiTimeController;
class NiExtraData;
class BSRenderPass;
class BSFadeNode;
class BSEffectShaderData;
class BSShaderMaterial;

class NiObjectNET : public NiObject
{
public:
    BSFixedString name;
    NiTimeController* controller;
    NiExtraData** extraData;
    uint16_t extraDataSize;
    uint16_t extraDataCapacity;
};

class NiProperty : public NiObjectNET
{
};

class NiShadeProperty : public NiProperty
{
};

class BSShaderProperty : public NiShadeProperty
{
public:
    class RenderPassArray
    {
    public:
        BSRenderPass* head;
    };

    float alpha;
    int lastRenderPassState;
    uint64_t flags;
    RenderPassArray renderPasses;
    RenderPassArray debugRenderPasses;
    BSFadeNode* fadeNode;
    BSEffectShaderData* effectData;
    BSShaderMaterial* material;
    unsigned int lastAccumTime;
    float lodFade;
};

// src: modding community, Gamebryo color components
class NiColor
{
public:
    float r;
    float g;
    float b;
};

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019, lighting shader property layout
class BSLightingShaderProperty : public BSShaderProperty
{
public:
    NiColorA kProjectedUVParams;
    NiColorA kProjectedUVColor;
    RenderPassArray kDepthMapRenderPassListA[3];
    BSRenderPass* pDepthRenderPass;
    RenderPassArray kForwardPassList;
    NiColor* pEmitColor;
    BSFixedString rootName;
    float fEmitColorScale;
    float fForcedDarkness;
    float fSpecularLODFade;
    float fEnvmapLODFade;
    unsigned int uiBaseTechniqueID;
    unsigned int ClearCommandBufferCount;
    unsigned short usDebugTintIndex;
    unsigned short usStencilRef;
};

extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader; // src: reasoned, current pixel shader
extern NiColor BSGraphics_Renderer_GetShaderConstantPointer_tmp_2; // src: PC_PDB_2019, tmp
extern const float real_400ccccd; // src: reasoned, emissive color exponent

class BSLightingShader
{
protected:
    static void GeometrySetupConstantEmit(
        BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty);
};

// src: PC_PDB_2019 0x14289fb40
void BSLightingShader::GeometrySetupConstantEmit(
    BSGraphics::ConstantGroup* apPerGeometryPS, BSLightingShaderProperty* apProperty)
{
    const unsigned int emitColorConstant = 7; // src: reasoned, emissive color constant index
    const uint8_t offset = BSShader_pCurrentPixelShader->constantOffsets[emitColorConstant];
    NiColor* destination = offset != UINT8_MAX
        ? reinterpret_cast<NiColor*>(apPerGeometryPS->pData + offset)
        : &BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;

    const NiColor& source = *apProperty->pEmitColor;
    // Q14: Preserve the channel as the first operand of the scalar products.
    NiColor color;
    color.g = source.g;
    const float scale = apProperty->fEmitColorScale;
    color.r = _mm_cvtss_f32(_mm_mul_ss(_mm_load_ss(&source.r), _mm_set_ss(scale)));
    color.g = color.g * scale;
    color.r = powf(color.r, real_400ccccd);
    color.g = powf(color.g, real_400ccccd);
    color.b = powf(source.b * scale, real_400ccccd);
    *destination = color;
}
}   // namespace ns_BSLightingShader_GeometrySetupConstantEmit

// @f4 0x14289fd50
namespace ns_BSLightingShader_TechniqueSetupConstantHighDetailRange {
struct ID3D11Buffer;
struct ID3D11VertexShader;

class NiColorA
{
public:
    NiColorA() : r(0.0f), g(0.0f), b(0.0f), a(0.0f) {}
    float r, g, b, a;
};

namespace BSGraphics
{
    class ConstantGroup
    {
    public:
        ID3D11Buffer* pBuffer;
        float* pData;
        bool DataIsCpuWorkBuffer;
    };

    class VertexShader
    {
    public:
        unsigned int uiID;
        ID3D11VertexShader* pShader;
        unsigned int uiByteCodeSize;
        ConstantGroup ConstantBuffers[3];
        unsigned __int64 uiShaderDesc;
        unsigned char ConstantTable[32];
    };

    struct RendererShadowState
    {
        unsigned char pad00[0x6b0];
        float fPosAdjustX;
        float fPosAdjustY;
    };

    struct RenderContext
    {
        unsigned char pad00[0x1b70];
        RendererShadowState kShadowState;
    };

    namespace Utility
    {
        void CopyNiColorAToFloat(float* apDst, const NiColorA& arSrc);
    }
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;
extern "C" BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
extern "C" float BSGraphics_Renderer_GetShaderConstantPointer_tmp[4];
extern "C" float BSShaderManager_St_LoadedRange_r;
extern "C" float BSShaderManager_St_LoadedRange_g;
extern "C" float BSShaderManager_St_LoadedRange_b;
extern "C" float BSShaderManager_St_LoadedRange_a;
extern "C" float real_41700000;

static inline BSGraphics::RendererShadowState* GetShadowState()
{
    BSGraphics::RenderContext* ctx = BSGraphics_pCurContext;
    if (ctx) {
        return &ctx->kShadowState;
    }
    return &BSGraphics_pDefaultContext->kShadowState;
}

class BSLightingShader
{
protected:
    static void TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS);
};

// src: PC_PDB_2019 0x14289fd50
void BSLightingShader::TechniqueSetupConstantHighDetailRange(BSGraphics::ConstantGroup* apPerTechniqueVS)
{
    NiColorA range;
    BSGraphics::RendererShadowState* pState = GetShadowState();
    range.r = BSShaderManager_St_LoadedRange_r - pState->fPosAdjustX;
    range.g = BSShaderManager_St_LoadedRange_g - pState->fPosAdjustY;
    range.b = BSShaderManager_St_LoadedRange_b - real_41700000;
    range.a = BSShaderManager_St_LoadedRange_a - real_41700000;

    const unsigned char offset = BSShader_pCurrentVertexShader->ConstantTable[8];
    BSGraphics::Utility::CopyNiColorAToFloat(
        offset != 0xff ? apPerTechniqueVS->pData + offset : BSGraphics_Renderer_GetShaderConstantPointer_tmp,
        range);
}
}   // namespace ns_BSLightingShader_TechniqueSetupConstantHighDetailRange
