// Functions of bsshader/shaders/BSUtilityShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include <emmintrin.h>

// @f4 0x1428bbb10
namespace ns_BSUtilityShader_CreateCommandBuffer {
class BSRenderPass;
struct NiAlphaProperty;
struct BSMergeInstancedTriShape;
class BSShader;
extern char bfail_BSUtilityShader;
extern char BSGraphics_gRenderer[];
extern unsigned BSShaderManager_St_uiTextureTransformCurrentBuffer, BSShaderManager_usRenderMode;
extern const float real_3f800000, real_3b808081, real_3b80802c;
extern const __m128 DirectX_g_XMMask3;
extern const __m128i DirectX_g_XMIdentityR3;
extern NiAlphaProperty *BSRenderPass_GetAlphaProperty(const BSRenderPass *);
extern unsigned BSUtilityShaderMacros_GetVertexShaderID(unsigned), BSUtilityShaderMacros_GetPixelShaderID(unsigned);
extern unsigned BSUtilityShaderVertexConstants_GetSize(unsigned), BSUtilityShaderPixelConstants_GetSize(unsigned, unsigned);
extern void BSGraphics_Renderer_BuildTextureCommandBuffer(void *, unsigned, void *, int, int, void *);
extern void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_2(void *, unsigned, void *, void *);
extern void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3(void *, unsigned, void *, void *);
extern void BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer(void *, unsigned, void *, void *);
extern void BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer(void *, unsigned, void *, void *);
extern unsigned BSMergeInstancedTriShape_GetStartIndex(const BSMergeInstancedTriShape *, unsigned);
extern void *BSShader_BuildCommandBuffer(BSShader *, void *);
struct NiAlphaProperty {
  char object[0x18];
  void *controller;
  char state[8];
  unsigned short flags;
  unsigned char threshold;
};
struct NiSourceTexture {
  char state[0x38];
  void *rendererTexture;
};
struct BSLightingShaderMaterialBase {
  char state[12];
  float offset[2][2], scale[2][2];
  char surface[0x1c];
  NiSourceTexture *texture;
  char textures[0x20];
  int addressMode;
};
struct BSEffectData {
  char state[0x20];
  NiSourceTexture *dissolveTexture;
  char params[0x54];
  unsigned char threshold;
};
struct BSLightingShaderProperty {
  char object[0x18];
  void *controller;
  char property[0x10];
  unsigned __int64 flags;
  char state[0x18];
  BSEffectData *effect;
  BSLightingShaderMaterialBase *material;
};
struct BSGeometry {
  struct Methods {
    void *base[63];
    BSMergeInstancedTriShape *(*AsMergeInstancedTriShape)(BSGeometry *);
  } *methods;
  char object[0x68];
  NiTransform world;
  char state[0x88];
  BSLightingShaderProperty *property;
  void *skin, *renderer;
  unsigned __int64 vertexDesc;
  unsigned char type;
};
struct BSMergeInstancedTriShape {
  char object[0x148];
  struct GeometryData {
    void *state, *vertices, *indices;
  } *data;
  char state[0x20];
  void *indirectArgs, *instanceData;
  enum { kConstantCount = 8, kVectorSize = 4 };
  unsigned instanceConstants[kConstantCount];
};
class BSRenderPass {
public:
  char state[0x18];
  BSGeometry *geometry;
  char passState[0x28];
  unsigned technique;
  unsigned char group, flags, lod;
};
namespace BSGraphics {
struct VertexShader {
  unsigned id;
  char state[0x64];
  unsigned char offsets[32];
};
struct PixelShader {
  unsigned id;
  char state[0x54];
  unsigned char offsets[32];
};
} // namespace BSGraphics
using BSGraphics::PixelShader;
using BSGraphics::VertexShader;

template <class Program> struct BSShaderTable {
  struct Entry {
    Program *program;
    Entry *next;
  };
  char state[12];
  unsigned capacity;
  void *allocator;
  Entry *sentinel;
  void *freeList;
  Entry *entries;
  __forceinline Entry *Find(unsigned id) const {
    Entry *foundEntry = 0;
    if (entries) {
      Entry *entry = entries + ((capacity - 1) & id);
      if (entry && entry->next) {
        do {
          if (entry->program->id == id) {
            foundEntry = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return foundEntry;
  }
  __forceinline bool GetAt(unsigned id, Program *&program) const {
    Entry *entry = Find(id);
    if (entry)
      program = entry->program;
    return entry != 0;
  }
};
class BSShader {
public:
  char base[0x20];
  BSShaderTable<VertexShader> vertexPrograms;
  char otherTables[0x60];
  BSShaderTable<PixelShader> pixelPrograms;
  char shaderState[0x38];
};
class BSUtilityShader : public BSShader {
public:
  void *CreateCommandBuffer(BSRenderPass *apCurrentPass);
  unsigned uiCurrentTechniqueID, uiCurrentDecl;
};
namespace BSGraphics {
struct CommandBufferShaderResource {
  char state[16];
};
struct CommandBufferTexture {
  char state[24];
};
} // namespace BSGraphics
using BSGraphics::CommandBufferShaderResource;
using BSGraphics::CommandBufferTexture;

struct BuildCommandBufferParam {
  BSGeometry *geometry;
  unsigned vertexCount, pixelCount, textureCount, resourceCount, lod;
  float *vertexData, *pixelData;
  CommandBufferTexture *textures;
  CommandBufferShaderResource *resources;
  VertexShader *shader;
  unsigned alphaMode, depthStencilMode, rasterMode, stencilRef, worldOffset, previousOffset;
  unsigned instanceCount, flags;
};
static __forceinline void ExtendVertex(unsigned &count, unsigned index, unsigned offset) {
  unsigned end = BSUtilityShaderVertexConstants_GetSize(index) + (offset >> 2);
  if (end > count)
    count = end;
}
// src: PC_PDB_2019 0x1428bbb10
void *BSUtilityShader::CreateCommandBuffer(BSRenderPass *apCurrentPass) {
  if (bfail_BSUtilityShader)
    return 0;
  BSGeometry *geometry = apCurrentPass->geometry;
  BSLightingShaderProperty *property = geometry->property;
  BSLightingShaderMaterialBase *material = property->material;
  NiAlphaProperty *alpha = BSRenderPass_GetAlphaProperty(apCurrentPass);
  if ((geometry->type < 3 || geometry->type > 5) && geometry->type != 8)
    return 0;
  unsigned id = apCurrentPass->technique;
  if (apCurrentPass->group == 10 || property->controller || (alpha && alpha->controller) ||
      (id & (1u << 9)))
    return 0;
  if (id & (1u << 28))
    return 0;
  unsigned textureCount = 0, resourceCount = 0, vertexCount = 0, pixelCount = 0;
  unsigned vsid = BSUtilityShaderMacros_GetVertexShaderID(id), psid = BSUtilityShaderMacros_GetPixelShaderID(id);
  // Both programs must be present for this technique. GetAt leaves its output untouched on a miss.
  VertexShader *pvshader;
  PixelShader *ppshader;
  vertexPrograms.GetAt(vsid, pvshader);
  pixelPrograms.GetAt(psid, ppshader);
  CommandBufferTexture texbuf[16];
  CommandBufferShaderResource srbuf[16];
  __declspec(align(16)) float pvconstants[1024], ppconstants[1024];
  if ((id & 2) && (id & 0x2040280)) {
    unsigned uv = BSShaderManager_St_uiTextureTransformCurrentBuffer;
    if (material->offset[uv][0] != 0 || material->offset[uv][1] != 0 ||
        material->scale[uv][0] != real_3f800000 || material->scale[uv][1] != real_3f800000)
      return 0;
    if (id & 0x2040080) {
      BSGraphics_Renderer_BuildTextureCommandBuffer(BSGraphics_gRenderer, 0, material->texture ? &material->texture->rendererTexture : 0,
                    material->addressMode, 3, texbuf);
      ++textureCount;
    }
  }
  BSEffectData *effect = property->effect;
  if (!(id & 4)) {
    const __m128 *world = reinterpret_cast<const __m128 *>(&geometry->world);
    __m128 t = world[3];
    __m128 s = _mm_shuffle_ps(world[3], world[3], 255);
    t = _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(_mm_and_ps(t, DirectX_g_XMMask3)), DirectX_g_XMIdentityR3));
    __m128 x = _mm_mul_ps(world[0], s);
    __m128 y = _mm_mul_ps(world[1], s);
    __m128 z = _mm_mul_ps(world[2], s);
    unsigned offset = pvshader->offsets[0];
    float *dest = pvconstants + offset;
    ExtendVertex(vertexCount, 0, offset);
    __m128 out[4];
    __m128 xylo = _mm_shuffle_ps(x, y, 0x44);
    __m128 xyhi = _mm_shuffle_ps(x, y, 0xee);
    __m128 ztlo = _mm_shuffle_ps(z, t, 0x44);
    __m128 zthi = _mm_shuffle_ps(z, t, 0xee);
    out[0] = _mm_shuffle_ps(xylo, ztlo, 0x88);
    out[1] = _mm_shuffle_ps(xylo, ztlo, 0xdd);
    out[2] = _mm_shuffle_ps(xyhi, zthi, 0x88);
    out[3] = _mm_shuffle_ps(xyhi, zthi, 0xdd);
    _mm_store_ps(dest + 4, out[1]);
    _mm_store_ps(dest, out[0]);
    _mm_store_ps(dest + 12, out[3]);
    _mm_store_ps(dest + 8, out[2]);
  }
  if (!(id & 0x1c000)) {
    if ((id & (1u << 20)) && effect && effect->dissolveTexture)
      return 0;
    if ((id & (1u << 17)) || (id & (1u << 19)) || ((id & (1u << 24)) && BSShaderManager_usRenderMode - 33 <= 2))
      return 0;
  }
  unsigned worldOffset = ~0u;
  if (pvshader->offsets[6] != 255) {
    unsigned offset = pvshader->offsets[6];
    ExtendVertex(vertexCount, 6, offset);
    worldOffset = 4 * offset;
  }
  unsigned previousOffset = ~0u;
  if (pvshader->offsets[11] != 255) {
    unsigned offset = pvshader->offsets[11];
    ExtendVertex(vertexCount, 11, offset);
    previousOffset = 4 * offset;
    ExtendVertex(vertexCount, 12, pvshader->offsets[12]);
  }
  BSMergeInstancedTriShape *shape = geometry->methods->AsMergeInstancedTriShape(geometry);
  if (shape) {
    const unsigned count = BSMergeInstancedTriShape::kConstantCount;
    const unsigned width = BSMergeInstancedTriShape::kVectorSize;
    BSMergeInstancedTriShape::GeometryData *data = shape->data;
    BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_2(BSGraphics_gRenderer, 5, data->vertices, &srbuf[0]);
    BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer_3(BSGraphics_gRenderer, 6, data->indices, &srbuf[1]);
    BSGraphics_Renderer_BuildVSBufferSRCommandBuffer_BSGraphicsRenderer(BSGraphics_gRenderer, 7, shape->instanceData, &srbuf[2]);
    BSGraphics_Renderer_BuildVSStructuredBufferSRCommandBuffer(BSGraphics_gRenderer, 8, shape->indirectArgs, &srbuf[3]);
    resourceCount = 4;
    if (pvshader->offsets[8] != 255) {
      unsigned offset = pvshader->offsets[8];
      unsigned *dest = reinterpret_cast<unsigned *>(pvconstants + offset);
      ExtendVertex(vertexCount, 8, offset);
      const unsigned *src = shape->instanceConstants;
      for (unsigned i = 0; i < count && i < width; ++i)
        dest[i] = src[i];
    }
    if (pvshader->offsets[9] != 255) {
      unsigned offset = pvshader->offsets[9];
      unsigned *dest = reinterpret_cast<unsigned *>(pvconstants + offset);
      ExtendVertex(vertexCount, 9, offset);
      const unsigned *src = shape->instanceConstants;
      for (unsigned i = width; i < count && i < 2 * width; ++i)
        dest[i - width] = src[i];
      dest[2] = BSMergeInstancedTriShape_GetStartIndex(shape, apCurrentPass->lod);
    }
  }
  if ((alpha && (alpha->flags & 1)) || (id & 128)) {
    unsigned offset = ppshader->offsets[0];
    float *dest = ppconstants + offset;
    unsigned end = BSUtilityShaderPixelConstants_GetSize(0, 0) + (offset >> 2);
    if (end > pixelCount)
      pixelCount = end;
    if (effect)
      *dest = effect->threshold * real_3b808081;
    else if (alpha->flags & 1)
      *dest = 254.0f / 255;
    else {
      *dest = alpha->threshold * real_3b808081 + real_3b80802c;
      if (alpha->threshold == 4)
        *dest += real_3b808081;
    }
  }
  BuildCommandBufferParam param;
  unsigned depthStencilMode = 1;
  if ((id & (1u << 13)) || (id & (1u << 14)))
    depthStencilMode = 0;
  unsigned rasterMode = 1;
  if ((property->flags & (1ULL << 36)) > 0)
    rasterMode = 0;
  param.depthStencilMode = depthStencilMode;
  param.geometry = geometry;
  param.pixelData = ppconstants;
  param.textures = texbuf;
  param.alphaMode = 0;
  param.resources = srbuf;
  param.instanceCount = 0;
  param.flags = 0;
  param.rasterMode = rasterMode;
  param.vertexData = pvconstants;
  param.shader = pvshader;
  param.worldOffset = worldOffset;
  param.previousOffset = previousOffset;
  param.stencilRef = ~0u;
  param.textureCount = textureCount;
  param.pixelCount = pixelCount;
  param.resourceCount = resourceCount;
  param.vertexCount = vertexCount;
  param.lod = apCurrentPass->lod;
  return BSShader_BuildCommandBuffer(this, &param);
}
}   // namespace ns_BSUtilityShader_CreateCommandBuffer
