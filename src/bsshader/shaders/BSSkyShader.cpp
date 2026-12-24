// Functions of bsshader/shaders/BSSkyShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x14287b130
namespace ns_BSSkyShader_SetupGeometry {
extern "C" float powf(float, float);

struct SkyColor {
    float r, g, b, a;
    SkyColor linear() const {
        SkyColor result = {powf(r, 2.2f), powf(g, 2.2f), powf(b, 2.2f), a};
        return result;
    }
};
struct SkyMatrix {
    __m128 row[4];
    void storeTransposed3(__m128 *dst) const {
        __m128 loXY = _mm_shuffle_ps(row[0], row[1], 0x44);
        __m128 hiXY = _mm_shuffle_ps(row[0], row[1], 0xee);
        __m128 loZW = _mm_shuffle_ps(row[2], row[3], 0x44);
        __m128 hiZW = _mm_shuffle_ps(row[2], row[3], 0xee);
        SkyMatrix m;
        m.row[0] = _mm_shuffle_ps(loXY, loZW, 0x88);
        m.row[1] = _mm_shuffle_ps(loXY, loZW, 0xdd);
        m.row[2] = _mm_shuffle_ps(hiXY, hiZW, 0x88);
        m.row[3] = _mm_shuffle_ps(hiXY, hiZW, 0xdd);
        _mm_store_ps(dst[0].m128_f32, m.row[0]);
        _mm_store_ps(dst[1].m128_f32, m.row[1]);
        _mm_store_ps(dst[2].m128_f32, m.row[2]);
    }
};
extern const __m128 DirectX_g_XMOne;
struct SkyTransform {
    __m128 rotation[3], translationScale;
    SkyMatrix relativeTo(__m128 origin) const {
        __m128 scale = _mm_shuffle_ps(translationScale, translationScale, 0xff);
        __m128 pos = _mm_sub_ps(translationScale, origin);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        pos = _mm_move_ss(pos, DirectX_g_XMOne);
        pos = _mm_shuffle_ps(pos, pos, 0x27);
        __m128 basis0 = _mm_mul_ps(rotation[0], scale);
        __m128 basis1 = _mm_mul_ps(rotation[1], scale);
        __m128 basis2 = _mm_mul_ps(rotation[2], scale);
        SkyMatrix m = {{basis0, basis1, basis2, pos}};
        return m;
    }
};
struct __declspec(align(16)) SceneTransform {
    __m128 rotation[3];
    float x, y, z, scale;
    SceneTransform() : scale(1.0f) {}
    SceneTransform &operator=(const SceneTransform &rhs) {
        rotation[0] = rhs.rotation[0];
        rotation[1] = rhs.rotation[1];
        rotation[2] = rhs.rotation[2];
        _mm_store_ps(&x, _mm_load_ps(&rhs.x));
        return *this;
    }
    SkyTransform packed() const {
        SkyTransform t = {{rotation[0], rotation[1], rotation[2]}, _mm_load_ps(&x)};
        return t;
    }
};
struct SkyGeometry {
    char sceneAndLocal[0x70];
    SceneTransform world;
    float worldBound[4];
    SceneTransform previousWorld;
    SceneTransform getWorld() const { return world; }
    SceneTransform getPrevious() const { return previousWorld; }
};
struct SkyTexture {
    char textureInfo[0x38];
    void *rendererTexture;
};
struct SkyProperty {
    char shaderProperty[0x70];
    SkyColor color;
    SkyTexture *base, *blend;
    char textureState[0x10];
    float blendFactor;
    unsigned short layer;
    bool useBlend;
    int type;
};
struct BSRenderPass {
    char linkAndShader[0x10];
    SkyProperty *property;
    SkyGeometry *geometry;
};
struct BSSkyShader {
    char shaderData[0x118];
    unsigned technique;
    void SetupGeometry(BSRenderPass *pass);
};
struct SkySamplerMask {
    unsigned bits;
    void set(unsigned slot) { bits |= 1u << slot; }
};
struct SkyState {
    unsigned dirty;
    char shaderState[0x14];
    SkySamplerMask samplerDirty;
    char renderState[0xc8 - 0x1c];
    unsigned blendMode;
    char textures[0x360 - 0xcc];
    unsigned addressMode[16], filterMode[16];
    char resourceState[0x630 - 0x3e0];
    void *vertexConstants;
    void *otherBuffers[2];
    void *pixelConstants;
    char cameraState[0x6b0 - 0x650];
    __m128 origin, previousOrigin;
    char cameraMatrices[0x7a0 - 0x6d0];
    SkyMatrix viewProjection;
};
struct SkyRenderer {
    char deviceData[0x1b70];
    SkyState state;
};
struct SkyCamera {
    char cameraData[0x570];
    __m128 position;
};
struct SkySettings {
    char materialData[0x9c];
    float scale;
};
struct SkyLayout {
    unsigned char slots[0x80];
};
struct SkyGroup {
    void *buffer;
    float *data;
};
struct SkyMappedResource {
    void *data;
    unsigned rowPitch, depthPitch;
};
struct SkyDevice;
typedef void (*SkyBind)(SkyDevice *, unsigned, unsigned, void *const *);
struct SkyDeviceMethods {
    void *baseMethods[7];
    SkyBind VSSetConstantBuffers;
    void *drawMethods[6];
    long (*Map)(SkyDevice *, void *, unsigned, unsigned, unsigned, SkyMappedResource *);
    void (*Unmap)(SkyDevice *, void *, unsigned);
    SkyBind PSSetConstantBuffers;
};
struct SkyDevice {
    SkyDeviceMethods *methods;
};
struct SkyShaderManager;
struct SkyOffset { float x, y; };
extern SkyOffset BSSkyShader_pCloudTexCoordOffset[], BSGraphics_Renderer_GetShaderConstantPointer_tmp;
extern SkyShaderManager BSGraphics_gRenderer;
extern SkyRenderer *BSGraphics_pDefaultContext;
extern __declspec(thread) SkyRenderer *BSGraphics_pCurContext;
extern __declspec(thread) SkyDevice *BSGraphics_pContext;
extern SkyLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern SkyTexture *BSGraphics_gState_pDefaultHeightMap_m_pObject, *BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject;
extern SkySettings *ImageSpaceManager_pInstance;
extern SkyColor NiColorA_BLACK, BSSkyShader_pSkyColor, BSSkyShader_pSkyColor_1_r, BSSkyShader_pSkyColor_2_r;
extern void BSGraphics_CheckCurrentThread();
extern SkyGroup *BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(SkyRenderer *, SkyLayout *, unsigned);
extern SkyGroup *BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(SkyRenderer *, SkyLayout *, unsigned);
extern SkyMatrix &DirectX_XMMatrixMultiplyTranspose(SkyMatrix &, const SkyMatrix &, const SkyMatrix &);
extern SkyCamera *BSShaderManager_GetCurrentAccumulator();
extern void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(SkyShaderManager *, unsigned, void *);
extern void BSGraphics_Renderer_SetTextureMode(SkyShaderManager *, unsigned, unsigned, unsigned);

static inline SkyState &currentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void mapGroup(SkyGroup *group) {
    if (group->buffer) {
        SkyMappedResource mapped;
        BSGraphics_pContext->methods->Map(BSGraphics_pContext, group->buffer, 0, 4, 0, &mapped);
        group->data = static_cast<float *>(mapped.data);
    }
}
static inline void bindSkyTexture(unsigned slot, SkyTexture *texture) {
    BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, slot, texture ? texture->rendererTexture : 0);
}

static inline void storeProjected(SkyMatrix *projected, SkyMatrix value, SkyState &viewState) {
    if (projected) {
        SkyMatrix productStorage;
        const SkyMatrix &product = DirectX_XMMatrixMultiplyTranspose(productStorage, value, viewState.viewProjection);
        *projected = product;
    }
}

static inline void finishSkyState(int type) {
    if (type == 0 || type == 6) {
        SkyState &state = currentState();
        if (state.blendMode != 2) {
            state.blendMode = 2;
            state.dirty |= 16;
        }
    }
}

// src: RTTI BSSkyShader and BSShader virtual slot 7
void BSSkyShader::SetupGeometry(BSRenderPass *pass) {
    SkyLayout *layout = BSShader_pCurrentVertexShader;
    BSGraphics_CheckCurrentThread();
    SkyGroup *vertex = BSGraphics_Context_GetConstantBuffer_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, layout, 2);
    mapGroup(vertex);
    layout = BSShader_pCurrentPixelShader;
    BSGraphics_CheckCurrentThread();
    SkyGroup *pixel = BSGraphics_Context_GetConstantBuffer_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(BSGraphics_pCurContext, layout, 2);
    mapGroup(pixel);
    unsigned mode = technique;
    SceneTransform worldSource, previousSource;
    worldSource = pass->geometry->getWorld();
    previousSource = pass->geometry->getPrevious();
    SkyTransform world = worldSource.packed();
    SkyTransform previous = previousSource.packed();
    SkyProperty *property = pass->property;
    SkyMatrix *projected = 0;
    __m128 *rows = 0;
    __m128 *oldRows = 0;
    if (BSShader_pCurrentVertexShader->slots[0x68] != 255)
        projected = reinterpret_cast<SkyMatrix *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x68]);
    if (BSShader_pCurrentVertexShader->slots[0x69] != 255)
        rows = reinterpret_cast<__m128 *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x69]);
    if (BSShader_pCurrentVertexShader->slots[0x6d] != 255)
        oldRows = reinterpret_cast<__m128 *>(vertex->data + BSShader_pCurrentVertexShader->slots[0x6d]);
    SkyMatrix relative = world.relativeTo(currentState().origin);
    storeProjected(projected, relative, currentState());
    if (rows)
        relative.storeTransposed3(rows);
    if (oldRows)
        previous.relativeTo(currentState().previousOrigin).storeTransposed3(oldRows);
    unsigned char eyeSlot = BSShader_pCurrentVertexShader->slots[0x6b];
    if (eyeSlot != 255) {
        float *eye = vertex->data + eyeSlot;
        const __m128 &origin = currentState().origin;
        __m128 diff = _mm_sub_ps(BSShaderManager_GetCurrentAccumulator()->position, origin);
        eye[0] = diff.m128_f32[0];
        eye[1] = diff.m128_f32[1];
        eye[2] = diff.m128_f32[2];
    }
    int type = property->type;
    unsigned char paramsSlot = BSShader_pCurrentPixelShader->slots[0x58];
    if (paramsSlot != 255) {
        float *params = pixel->data + paramsSlot;
        if (property->type == 3) {
            params[0] = property->blendFactor;
            if (mode == 7 && !property->useBlend)
                params[0] = 1.0f - params[0];
            unsigned char slot = BSShader_pCurrentVertexShader->slots[0x6c];
            SkyOffset &offset = slot != 255 ? *reinterpret_cast<SkyOffset *>(vertex->data + slot) : BSGraphics_Renderer_GetShaderConstantPointer_tmp;
            offset = BSSkyShader_pCloudTexCoordOffset[property->layer];
        }
        if (type != 6 && type != 1)
            params[1] = ImageSpaceManager_pInstance->scale;
        else
            params[1] = 0.0f;
    }
    unsigned char colorsSlot = BSShader_pCurrentVertexShader->slots[0x6a];
    if (colorsSlot != 255) {
        SkyColor *colors = reinterpret_cast<SkyColor *>(vertex->data + colorsSlot);
        switch (type) {
        case 0: case 1: case 3: case 5: case 6: case 7:
            colors[0] = property->color.linear();
            colors[1] = NiColorA_BLACK;
            colors[2] = NiColorA_BLACK;
            break;
        case 2:
            colors[0] = BSSkyShader_pSkyColor.linear();
            colors[1] = BSSkyShader_pSkyColor_1_r.linear();
            colors[2] = BSSkyShader_pSkyColor_2_r.linear();
            break;
        default:
            colors[0].r = 0.0f;
            colors[0].g = 0.0f;
            colors[0].b = 0.0f;
            colors[0].a = 1.0f;
            colors[1].r = 0.0f;
            colors[1].g = 0.0f;
            colors[1].b = 0.0f;
            colors[2].r = 0.0f;
            colors[2].g = 0.0f;
            colors[2].b = 0.0f;
            break;
        }
    }
    BSGraphics_CheckCurrentThread();
    if (vertex->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, vertex->buffer, 0);
    if (pixel->buffer)
        BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, pixel->buffer, 0);
    BSGraphics_CheckCurrentThread();
    SkyState &bindings = currentState();
    if (vertex->buffer != bindings.vertexConstants) {
        BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &vertex->buffer);
        bindings.vertexConstants = vertex->buffer;
    }
    if (pixel->buffer != bindings.pixelConstants) {
        BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pixel->buffer);
        bindings.pixelConstants = pixel->buffer;
    }
    bool applyPrimarySampler = false;
    switch (mode) {
    case 0: case 3:
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, BSGraphics_gState_pDefaultHeightMap_m_pObject);
        applyPrimarySampler = true;
        break;
    case 2: case 4: case 5: case 6: case 8: {
        if (property->base)
            bindSkyTexture(0, property->base);
        else
            bindSkyTexture(0, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
        SkyState &state = currentState();
        if (state.addressMode[0] != 3) {
            state.addressMode[0] = 3;
            state.samplerDirty.set(0);
        }
        if (state.filterMode[0] != 1) {
            state.samplerDirty.set(0);
            state.filterMode[0] = 1;
        }
        if (mode == 6) {
            SkyTexture *texture = property->blend ? property->blend : property->base;
            if (texture) {
                bindSkyTexture(1, texture);
                BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 1, 3, 1);
            }
        }
        break;
    }
    case 7: {
        SkyTexture *texture = property->base;
        if (property->useBlend)
            texture = property->blend;
        if (texture)
            bindSkyTexture(0, texture);
        else
            bindSkyTexture(0, BSGraphics_gState_pDefaultTextureDiffuseMap_m_pObject);
        applyPrimarySampler = true;
        break;
    }
    default:
        finishSkyState(type);
        return;
    }
    if (applyPrimarySampler)
        BSGraphics_Renderer_SetTextureMode(&BSGraphics_gRenderer, 0, 3, 1);
    finishSkyState(type);
}
}   // namespace ns_BSSkyShader_SetupGeometry

// @f4 0x14287bad0
namespace ns_BSSkyShader_RestoreGeometry {
extern uint64_t volatile BSGraphics_pDefaultContext;
extern __declspec(thread) bool BSGraphics_pCurContext[];

static __forceinline void Help_1(__int64 v1001)
{
    if ((unsigned int)*(int*)(200 + (char*)(v1001)) != (int)0)
    {
        *(unsigned int*)((char*)(v1001)) |= (unsigned int)16;
        *(int*)((char*)(v1001) + 200u) = (unsigned int)((unsigned int)0);
    }
}

static __forceinline char Cond_1(int v1002)
{
    return v1002 != (unsigned int)0;
}

static inline void Help_2(__int64& v1001, __int64 v1007)
{
    v1001 = (__int64)(v1007 + (__int64)7024);
}

__int64 BSSkyShader_RestoreGeometry(__int64 a0, __int64 a1)
{
    __int64 v1007;
    __int64 v1001;
    v1001 = ((*(__int64*)((char*)((__int64)(a1)) + 0x10)));
    unsigned int v1002 = (unsigned int)((*(int*)((char*)(v1001) + 168)));
    if (Cond_1(v1002))
    {
        if (v1002 != (unsigned int)0x6u)
        {
            goto tail_p2;
        }
    }
    v1007 = (__int64)(((__int64)(*(__int64*)BSGraphics_pCurContext)));
    if (v1007 == (__int64)0)
    {
        v1007 = (__int64)BSGraphics_pDefaultContext;
    }
    Help_2(v1001, v1007);
    Help_1(v1001);
tail_p2:
    return (__int64)((v1001));
}
}   // namespace ns_BSSkyShader_RestoreGeometry

// @f4 0x14287bb30
namespace ns_BSSkyShader_GetTechniqueName {
int BSsprintf_char_u_int64_char(char* buffer, size_t bufferSize, const char* format, ...);

class BSSkyShader {
public:
    virtual void GetTechniqueName(uint32_t techniqueID, char* buffer, uint32_t bufferSize);
};

// src: reasoned name from the technique name strings; stand-in class declaration
void BSSkyShader::GetTechniqueName(uint32_t techniqueID, char* buffer, uint32_t bufferSize) {
    switch (techniqueID) {
        case 0:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkySunOcclude");
            break;
        case 8:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkySunGlare");
            break;
        case 2:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkyMoonAndStarsMask");
            break;
        case 3:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkyStars");
            break;
        case 5:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkyClouds");
            break;
        case 6:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkyCloudsLerp");
            break;
        case 7:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkyCloudsFade");
            break;
        case 4:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSkyTexture");
            break;
        case 1:
            BSsprintf_char_u_int64_char(buffer, bufferSize, "BSSky");
            break;
    }
}
}   // namespace ns_BSSkyShader_GetTechniqueName

// @f4 0x14287bc30
namespace ns_BSSkyShader_ResetCloudTexcoordOffsets {
// src: PC_PDB_2019 0x14287bc30

extern volatile __int64 BSSkyShader_pCloudTexCoordOffset[32];

class BSSkyShader
{
public:
	static void ResetCloudTexcoordOffsets();
};

void BSSkyShader::ResetCloudTexcoordOffsets()
{
	for (int i = 0; i < 32; ++i)
	{
		BSSkyShader_pCloudTexCoordOffset[i] = 0;
	}
}
}   // namespace ns_BSSkyShader_ResetCloudTexcoordOffsets

// @f4 0x14287bc60
namespace ns_BSSkyShader_GetTechniqueID {
// Returns argument 1 unchanged.
int BSSkyShader_GetTechniqueID(int value) { return value; }
}   // namespace ns_BSSkyShader_GetTechniqueID

// @f4 0x14287bc70
namespace ns_BSSkyShader_GetTechniqueCount {
int BSSkyShader_GetTechniqueCount(void* self) { return 9; }
}   // namespace ns_BSSkyShader_GetTechniqueCount

// @f4 0x14287bc80
namespace ns_lambda_d82c530f_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_d82c530f_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_d82c530f_ctor

// @f4 0x14287bc90
namespace ns_lambda_d82c530f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_Streamer_RescheduleEntry_TES_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d82c530f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_TES_2(BSTSingletonSDMBase_pinstanceS_23 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_d82c530f_operator_call

// @f4 0x14287bd20
namespace ns_lambda_fdbdf0e6_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_fdbdf0e6_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_fdbdf0e6_operator_call

// @f4 0x14287bd40
namespace ns_lambda_fdbdf0e6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_23;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_fdbdf0e6_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, apArg);
	return true;
}
}   // namespace ns_lambda_fdbdf0e6_helper_func_cdecl

// @f4 0x14287bd70
namespace ns_BSSkyShader_scalar_deleting_dtor {
extern const unsigned char BSSkyShader_vftable[];
extern const unsigned char BSSkyShader_vftable_2[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void* BSSkyShader_pInstance;

// MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned int* initFence);

// MemoryManager::Deallocate  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);

// BSShader::~BSShader  // src: PDB 1.10.155
extern void BSShader_dtor(void* self);

struct BSSkyShader {
    const void* vftableNiRefObject;     // 0x00 // src: PDB 1.10.155
    char pad08[0x08];                   // 0x08
    const void* vftableBSReloadShaderI; // 0x10 // src: PDB 1.10.155
};

// BSSkyShader::`scalar deleting destructor'  // src: PDB 1.10.155
BSSkyShader* BSSkyShader_scalar_deleting_dtor(BSSkyShader* self, unsigned int flags)
{
    self->vftableNiRefObject = BSSkyShader_vftable;
    self->vftableBSReloadShaderI = BSSkyShader_vftable_2;
    BSSkyShader_pInstance = nullptr;
    BSShader_dtor(self);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSSkyShader_scalar_deleting_dtor
