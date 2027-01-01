// Functions of bsshader/ImageSpaceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <string.h>
#include "NiPoint3.h"
#include <math.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "types/BSRenderPass.h"
#include "enums/BSGraphics.h"
#include "types/ImageSpaceData.h"
#include "types/ImageSpaceManager.h"
#include "types/ImageSpaceModData.h"

// @f4 0x1427dac90  bsshader/ImageSpaceManager.cpp:1457
extern char PushedData[];

// Copies the shared settings at 0x146722150 into the object, flagging it when the value at +0x10c is positive.
void ImageSpaceManager_RestoreEOFData(ImageSpaceManager* object)
{
    memcpy_s(reinterpret_cast<char*>(&object->kCurrentEOFData), 0xb0, PushedData, 0xb0);
    if (object->kCurrentEOFData.kModData.fDataA[13] > 0.0f) {
        object->UseBokehDepthOfField = true;
    }
}

// @f4 0x1427dace0  bsshader/ImageSpaceManager.cpp:1473
struct Settings {
    char pad00[0x34];
    float strength;  // 34
};
struct Object {
    char pad00[0x80];
    char block[0x136];  // 80
    bool UseBokehDepthOfField;        // 1B6
};
void ImageSpaceData_ApplyBaseModifier(void* block, void* a, void* b, float d);
void ImageSpaceData_ApplyModifierData(void* block, Settings* settings);

// Fills the block at +0x80 (ImageSpaceData_ApplyBaseModifier, ImageSpaceData_ApplyModifierData), flagging the object when the settings' strength is positive.
void ImageSpaceManager_ApplyModifier(Object* object, void* aMult, void* aAdd, Settings* aModData, float afStrength)
{
    ImageSpaceData_ApplyBaseModifier(object->block, aMult, aAdd, afStrength);
    ImageSpaceData_ApplyModifierData(object->block, aModData);
    if (aModData->strength > 0.0f) {
        object->UseBokehDepthOfField = true;
    }
}

// @f4 0x1427daf70  bsshader/ImageSpaceManager.cpp:1525
namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromPoint {

struct Camera  // src: PDB 1.10.155
{
    char pad[0xa0];
    NiPoint3 worldTranslation;
};

extern "C" Camera* BSShaderManager_spCamera;

// ImageSpaceManager::GetDepthOfFieldParamsFromPoint  // src: PDB 1.10.155
void ImageSpaceManager_GetDepthOfFieldParamsFromPoint(const NiPoint3* aWorldPoint, NiPoint2* aParams)
{
    Camera* camera = BSShaderManager_spCamera;
    float dx = aWorldPoint->x - camera->worldTranslation.x;
    float dy = aWorldPoint->y - camera->worldTranslation.y;
    float dz = aWorldPoint->z - camera->worldTranslation.z;
    aParams->x = sqrt(dy * dy + dx * dx + dz * dz);
}
}   // namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromPoint

// @f4 0x1427dafc0  bsshader/ImageSpaceManager.cpp:1536
namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound {
struct NiBound
{
    float x, y, z;
};

struct Camera
{
    char pad0[0xa0];
    NiBound pos;        // +0xa0
};

extern "C" Camera *BSShaderManager_spCamera;

// src: reasoned (distance from the camera position, written out)
float ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound(const NiBound& aWorldBound, NiPoint2* aParams)
{
    NiBound p = aWorldBound;
    NiBound c = BSShaderManager_spCamera->pos;

    float dy = p.y - c.y;
    float dx = p.x - c.x;
    float dz = p.z - c.z;

    float sum = dy * dy;
    sum += dx * dx;
    sum += dz * dz;

    aParams->x = sqrtf(sum);
    return aParams->x;
}
}   // namespace ns_ImageSpaceManager_GetDepthOfFieldParamsFromWorldBound

// @f4 0x142807200  bsshader/shaders/bsimagespaceshadervls.h:78
namespace ns_BSImagespaceShaderVLSSliceCoord_SetupGeometry {
struct ShaderVector {
  float x, y, z, w;
};
struct DirectX_XMMATRIX {
  __m128 r[4];
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), r[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), r[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), r[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), r[3]);
    return _mm_add_ps(_mm_add_ps(w, z), _mm_add_ps(y, x));
  }
};
struct BSShadowFrustumLight {
  char scene[0x90];
  __m128 position;
  char settings[0x160];
  float fNearClip, fFarClip;
};
struct BSImagespaceShaderVLSSliceCoord {
  // src: RTTI and the geometry setup slot of the slice-coordinate shader.
  void SetupGeometry(BSRenderPass *pass);
  char shaderState[0x240];
  BSShadowFrustumLight *pLight;
};
struct ScatterShaderLayout {
  char header[0x58];
  unsigned char offsets[16];
};
struct ConstantGroup {
  void *pBuffer;
  float *pData;
};
union CameraPosition {
  __m128 simd;
  ShaderVector values;
};
struct DrawState {
  char previousBindings[0x648];
  void *pixelConstants;
  char cameraState[0x6b0 - 0x650];
  CameraPosition eye;
  char cameraMatrices[0x720 - 0x6c0];
  DirectX_XMMATRIX view, projection;
};
struct ScatterRenderContext {
  char renderer[0x1b70];
  DrawState state;
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct GraphicsContext;
struct GraphicsMethods {
  void *baseMethods[14];
  long (*Map)(GraphicsContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(GraphicsContext *, void *, unsigned);
  void (*PSSetConstantBuffers)(GraphicsContext *, unsigned, unsigned,
                               void *const *);
};
struct GraphicsContext {
  const GraphicsMethods *methods;
};
extern __declspec(thread) GraphicsContext *BSGraphics_pContext;
extern __declspec(thread) ScatterRenderContext *BSGraphics_pCurContext;
extern ScatterRenderContext *BSGraphics_pDefaultContext;
extern ScatterShaderLayout *BSShader_pCurrentPixelShader;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_PixelShader(ScatterRenderContext *,
                                    ScatterShaderLayout *, int);
static inline DrawState &GetRendererShadowState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void setConstant(ConstantGroup &group, unsigned slot,
                               const ShaderVector &value) {
  unsigned char at = BSShader_pCurrentPixelShader->offsets[slot];
  if (at != 0xff) {
    ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
    out->x = value.x;
    out->y = value.y;
    out->z = value.z;
    out->w = value.w;
  }
}

extern DirectX_XMMATRIX *DirectX_XMMatrixMultiply(DirectX_XMMATRIX *, const DirectX_XMMATRIX *,
                                   const DirectX_XMMATRIX *);
void BSImagespaceShaderVLSSliceCoord::SetupGeometry(BSRenderPass *pass) {
  ScatterShaderLayout *layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &group = *BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  if (group.pBuffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.pBuffer, 0, 4, 0, &mapped);
    group.pData = static_cast<float *>(mapped.data);
  }

  DrawState &camera = GetRendererShadowState();
  BSShadowFrustumLight *light = this->pLight;
  __m128 position = _mm_sub_ps(light->position, camera.eye.simd);
  position.m128_f32[3] = 1.0f;
  DirectX_XMMATRIX transform;
  DirectX_XMMatrixMultiply(&transform, &GetRendererShadowState().view, &GetRendererShadowState().projection);
  position = transform.transform(position);
  float inverseW = 1.0f / position.m128_f32[3];
  ShaderVector &coords = reinterpret_cast<ShaderVector &>(position);
  coords.x *= inverseW;
  coords.y *= inverseW;
  float x = coords.x, y = coords.y;
  unsigned char rangeSlot = BSShader_pCurrentPixelShader->offsets[0];
  if (rangeSlot != 0xff) {
    float *out = group.pData + rangeSlot;
    float znear = light->fNearClip, zfar = light->fFarClip;
    out[0] = (fabsf(x) > 1.0f || fabsf(y) > 1.0f) ? 0.0f : 1.0f;
    out[1] = znear;
    out[2] = zfar;
    out[3] = 0.0f;
  }
  ShaderVector location = {x, y, 512.0f, 128.0f};
  setConstant(group, 1, location);
  BSGraphics_CheckCurrentThread();
  if (group.pBuffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.pBuffer, 0);
  BSGraphics_CheckCurrentThread();
  DrawState &state = GetRendererShadowState();
  if (group.pBuffer != state.pixelConstants) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &group.pBuffer);
    state.pixelConstants = group.pBuffer;
  }
}
}   // namespace ns_BSImagespaceShaderVLSSliceCoord_SetupGeometry

// @f4 0x1428074a0  bsshader/shaders/bsimagespaceshadervls.h:183
namespace ns_BSImagespaceShaderVLSSliceInterp_SetupGeometry {
struct ShaderVector {
  float x, y, z, w;
};
struct DirectX_XMMATRIX {
  __m128 r[4];
  __m128 transform(__m128 v) const {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), r[0]);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), r[1]);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), r[2]);
    __m128 w = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xff), r[3]);
    return _mm_add_ps(_mm_add_ps(w, z), _mm_add_ps(y, x));
  }
};
struct BSShadowFrustumLight {
  char scene[0x90];
  __m128 position;
  char settings[0x160];
  float fNearClip, fFarClip;
};
struct BSImagespaceShaderVLSSliceInterp {
  // src: RTTI and the geometry setup slot of the slice-interpolation shader.
  void SetupGeometry(BSRenderPass *pass);
  char shaderState[0x240];
  BSShadowFrustumLight *pLight;
};
struct ScatterShaderLayout {
  char header[0x58];
  unsigned char offsets[16];
};
struct ConstantGroup {
  void *pBuffer;
  float *pData;
};
union CameraPosition {
  __m128 simd;
  ShaderVector values;
};
struct DrawState {
  char previousBindings[0x648];
  void *pixelConstants;
  char cameraState[0x6b0 - 0x650];
  CameraPosition eye;
  char cameraMatrices[0x720 - 0x6c0];
  DirectX_XMMATRIX view, projection;
};
struct ScatterRenderContext {
  char renderer[0x1b70];
  DrawState state;
};
struct MappedResource {
  void *data;
  unsigned rowPitch, depthPitch;
};
struct GraphicsContext;
struct GraphicsMethods {
  void *baseMethods[14];
  long (*Map)(GraphicsContext *, void *, unsigned, unsigned, unsigned,
              MappedResource *);
  void (*Unmap)(GraphicsContext *, void *, unsigned);
  void (*PSSetConstantBuffers)(GraphicsContext *, unsigned, unsigned,
                               void *const *);
};
struct GraphicsContext {
  const GraphicsMethods *methods;
};
extern __declspec(thread) GraphicsContext *BSGraphics_pContext;
extern __declspec(thread) ScatterRenderContext *BSGraphics_pCurContext;
extern ScatterRenderContext *BSGraphics_pDefaultContext;
extern ScatterShaderLayout *BSShader_pCurrentPixelShader;
extern void BSGraphics_CheckCurrentThread();
extern ConstantGroup *BSGraphics_Context_GetConstantBuffer_PixelShader(ScatterRenderContext *,
                                    ScatterShaderLayout *, int);
static inline DrawState &GetRendererShadowState() {
  return BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state;
}
static inline void setConstant(ConstantGroup &group, unsigned slot,
                               const ShaderVector &value) {
  unsigned char at = BSShader_pCurrentPixelShader->offsets[slot];
  if (at != 0xff) {
    ShaderVector *out = reinterpret_cast<ShaderVector *>(group.pData + at);
    out->x = value.x;
    out->y = value.y;
    out->z = value.z;
    out->w = value.w;
  }
}

extern DirectX_XMMATRIX *DirectX_XMMatrixMultiply(DirectX_XMMATRIX *, const DirectX_XMMATRIX *,
                                   const DirectX_XMMATRIX *);
void BSImagespaceShaderVLSSliceInterp::SetupGeometry(BSRenderPass *pass) {
  ScatterShaderLayout *layout = BSShader_pCurrentPixelShader;
  BSGraphics_CheckCurrentThread();
  ConstantGroup &group = *BSGraphics_Context_GetConstantBuffer_PixelShader(BSGraphics_pCurContext, layout, BSGraphics::CONSTANT_GROUP_LEVEL_GEOMETRY);
  if (group.pBuffer) {
    MappedResource mapped;
    BSGraphics_pContext->methods->Map(BSGraphics_pContext, group.pBuffer, 0, 4, 0, &mapped);
    group.pData = static_cast<float *>(mapped.data);
  }

  DrawState &camera = GetRendererShadowState();
  BSShadowFrustumLight *light = this->pLight;
  __m128 position = _mm_sub_ps(light->position, camera.eye.simd);
  position.m128_f32[3] = 1.0f;
  DirectX_XMMATRIX transform;
  DirectX_XMMatrixMultiply(&transform, &GetRendererShadowState().view, &GetRendererShadowState().projection);
  position = transform.transform(position);
  float inverseW = 1.0f / position.m128_f32[3];
  ShaderVector &coords = reinterpret_cast<ShaderVector &>(position);
  coords.x *= inverseW;
  coords.y *= inverseW;
  float x = coords.x, y = coords.y;
  unsigned char rangeSlot = BSShader_pCurrentPixelShader->offsets[0];
  if (rangeSlot != 0xff) {
    float *out = group.pData + rangeSlot;
    float znear = light->fNearClip, zfar = light->fFarClip;
    out[0] = (fabsf(x) > 1.0f || fabsf(y) > 1.0f) ? 0.0f : 1.0f;
    out[1] = zfar;
    out[2] = znear;
  }
  ShaderVector location = {x, y, 512.0f, 128.0f};
  setConstant(group, 1, location);
  BSGraphics_CheckCurrentThread();
  if (group.pBuffer)
    BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group.pBuffer, 0);
  BSGraphics_CheckCurrentThread();
  DrawState &state = GetRendererShadowState();
  if (group.pBuffer != state.pixelConstants) {
    BSGraphics_pContext->methods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1,
                                                 &group.pBuffer);
    state.pixelConstants = group.pBuffer;
  }
}
}   // namespace ns_BSImagespaceShaderVLSSliceInterp_SetupGeometry
