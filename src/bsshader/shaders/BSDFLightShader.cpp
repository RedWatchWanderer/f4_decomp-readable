// Functions of bsshader/shaders/BSDFLightShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1428c0130
namespace ns_BSDFLightShader_ctor {
struct NiObject {
  virtual ~NiObject();
  virtual void DeleteThis();
  long references;

  unsigned retain() { return _InterlockedIncrement(&references); }
  unsigned release() {
    unsigned n = _InterlockedDecrement(&references);
    if (!n)
      DeleteThis();
    return n;
  }
};

struct GeometrySource {
  virtual ~GeometrySource();
  virtual void query1();
  virtual void query2();
  virtual void query3();
  virtual void query4();
  virtual void query5();
  virtual void query6();
  virtual void query7();
  virtual NiObject *getGeometry();
};
struct GeneratedMesh : NiObject {
  char sceneData[0x118];
  GeometrySource **sources;
};

struct GeometryPtr {
  NiObject *value;
  void operator=(NiObject *next) {
    NiObject *old = value;
    if (old != next) {
      if (next)
        next->retain();
      value = next;
      if (old)
        old->release();
    }
  }
};
struct BSDFLightShader {
  struct Header {
    void initialize();
    const void *methods;
    unsigned long long baseState;
    const void *interfaceMethods;
    unsigned type;
    char programState[0x104];
  } header;
  GeometryPtr quad, sphere, cone, lightVolume;
};
struct NiPoint2 {
  float u, v;
};
struct NiColorA {
  float r, g, b, a;
};
extern const unsigned char BSDFLightShader_vftable[], BSDFLightShader_vftable_2[];
extern BSDFLightShader *BSDFLightShader_pInstance;
extern __declspec(thread) unsigned etMemContextS_2;
extern unsigned uiOrthoShadowFilter_uValue_str, uiShadowFilter_uValue_str, BSDFLightShader_uiOrthoFilter, BSDFLightShader_uiNonOrthoFilter;
extern const NiColorA NiColorA_BLACK;
extern void BSShader_ctor(BSDFLightShader::Header *, const char *);
extern NiObject *BSGraphics_Utility_CreateTriShape(unsigned, const unsigned short *, unsigned,
                               const NiPoint3 *, const NiPoint2 *, void *,
                               void *, void *, void *, void *, void *, void *,
                               void *, void *, void *, bool);
extern GeneratedMesh *BSShaderUtil_GenerateSphere(float, NiColorA, NiColorA, unsigned,
                                    unsigned);
extern NiObject *BSShaderUtil_GenerateHemisphere(float, NiColorA);
extern NiObject *BSShaderUtil_GenerateUnscaledBox();

struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned c) : saved(etMemContextS_2) { etMemContextS_2 = c; }
  void restore() { etMemContextS_2 = saved; }
};
inline void BSDFLightShader::Header::initialize() {
  BSShader_ctor(this, "DFLight");
  methods = BSDFLightShader_vftable;
  interfaceMethods = BSDFLightShader_vftable_2;
}
BSDFLightShader *BSDFLightShader_ctor(BSDFLightShader *shader) {
  shader->header.initialize();
  shader->quad.value = 0;
  shader->sphere.value = 0;
  shader->cone.value = 0;
  shader->lightVolume.value = 0;
  MemoryContext context(26);
  shader->header.type = 4;
  BSDFLightShader_pInstance = shader;
  NiPoint3 vertices[4] = {{-1, 1, 0}, {-1, -1, 0}, {1, -1, 0}, {1, 1, 0}};
  NiPoint2 uv[4] = {{0, 0}, {0, 1}, {1, 1}, {1, 0}};
  unsigned short indices[6] = {0, 1, 2, 0, 2, 3};
  shader->quad = BSGraphics_Utility_CreateTriShape(2, indices, 4, vertices, uv, 0, 0, 0, 0, 0, 0, 0,
                               0, 0, 0, false);
  GeneratedMesh *mesh =
      BSShaderUtil_GenerateSphere(1.22077f, NiColorA_BLACK, NiColorA_BLACK, 18, 18);
  if (mesh)
    mesh->retain();
  shader->sphere = (*mesh->sources)->getGeometry();
  mesh->release();
  shader->cone = BSShaderUtil_GenerateHemisphere(1.22077f, NiColorA_BLACK);
  shader->lightVolume = BSShaderUtil_GenerateUnscaledBox();
  context.restore();
  BSDFLightShader_uiOrthoFilter = uiOrthoShadowFilter_uValue_str < 5 ? uiOrthoShadowFilter_uValue_str : 5;
  BSDFLightShader_uiNonOrthoFilter = uiShadowFilter_uValue_str < 3 ? uiShadowFilter_uValue_str : 3;
  return shader;
}
}   // namespace ns_BSDFLightShader_ctor

// @f4 0x1428c0430
namespace ns_BSDFLightShader_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// src: RTTI (??_7BSDFLightShader@@6B@ at BSDFLightShader_vftable and ??_7BSDFLightShader@@6BBSReloadShaderI@@@ at BSDFLightShader_vftable_2,
// the two vtables this teardown installs).
extern const void* BSDFLightShader_vftable;
extern const void* BSDFLightShader_vftable_2;

struct BSDFLightShader;

// The shader's single instance, cleared when it is torn down.
extern BSDFLightShader* BSDFLightShader_pInstance;

// A BSDFLightShader: the shader base part (torn down by BSShader_dtor) with the reload-shader interface's vtable at
// +0x10, up to +0x120, then four reference-counted pointers of its own.
struct BSDFLightShader
{
	const void* m_vtable;        // 000
	uint64_t    unk008;          // 008
	const void* m_reloadVtable;  // 010
	uint64_t unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050;  // 018-057
	uint64_t unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090;  // 058-097
	uint64_t unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0;  // 098-0D7
	uint64_t unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110;  // 0D8-117
	uint64_t unk118;                                                          // 118-11F
	NiPointer<NiRefObject> m_object120;  // 120
	NiPointer<NiRefObject> m_object128;  // 128
	NiPointer<NiRefObject> m_object130;  // 130
	NiPointer<NiRefObject> m_object138;  // 138

	void* BSDFLightShader_dtor();
	void* BSShader_dtor();
};

// The destructor written out: installs the class's two vtables, clears the single instance, releases the pointers at
// +0x138, +0x130, +0x128 and +0x120, then the base part's teardown.
void* BSDFLightShader::BSDFLightShader_dtor()
{
	m_vtable = &BSDFLightShader_vftable;
	m_reloadVtable = &BSDFLightShader_vftable_2;
	BSDFLightShader_pInstance = 0;
	m_object138.Release();
	m_object130.Release();
	m_object128.Release();
	m_object120.Release();
	return BSShader_dtor();
}
}   // namespace ns_BSDFLightShader_dtor

// @f4 0x1428c04e0
namespace ns_BSDFLightShader_RestoreTechnique {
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
    uint32_t& BlendMode() { return RenderField<uint32_t>(this, 0xa8); }
    void*& View(uint32_t slot) { return RenderField<void*>(this, 0x3e0 + slot * sizeof(void*)); }

    void ClearView(uint32_t slot)
    {
        if (View(slot) != 0) {
            DirtyViews() |= 1u << slot;
            View(slot) = 0;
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
    void RestoreTechnique(uint32_t technique);
};

void BSShader_EndTechnique(BSDFLightShader* shader);

void BSDFLightShader::RestoreTechnique(uint32_t technique)
{
    uint32_t flags = Flags();
    if (!((flags >> 8) & 1) && !(flags & 1) && !(flags & 2) && flags != 0x20000) {
        StateOf(BSGraphics_pCurContext).SetDepthMode(1);
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.BlendMode() != 3) {
                state.Dirty() |= 4;
                state.BlendMode() = 3;
            }
        }
        {
            RenderStateBlock& state = StateOf(BSGraphics_pCurContext);
            if (state.ModeBc() != 1) {
                state.Dirty() |= 8;
                state.ModeBc() = 1;
            }
        }
    }
    StateOf(BSGraphics_pCurContext).ClearView(4);
    StateOf(BSGraphics_pCurContext).ClearView(0);
    StateOf(BSGraphics_pCurContext).ClearView(2);
    StateOf(BSGraphics_pCurContext).ClearView(1);
    StateOf(BSGraphics_pCurContext).ClearView(3);
    BSShader_EndTechnique(this);
}
}   // namespace ns_BSDFLightShader_RestoreTechnique

// @f4 0x1428c06a0
namespace ns_BSDFLightShader_SetupTechnique {
class BSDFLightShader {
public:
    bool SetupTechnique(uint32_t technique);
};

class RenderContext;

struct ActiveTechnique {
    uint32_t technique;
    uint32_t passIndex;
};

extern __declspec(thread) RenderContext* BSGraphics_pCurContext;
extern RenderContext* BSGraphics_pDefaultContext;

uint32_t BSDFLightShaderMacros_GetVertexShaderID(uint32_t technique);
uint32_t BSDFLightShaderMacros_GetPixelShaderID(uint32_t technique);
bool BSShader_BeginTechnique(BSDFLightShader* shader, uint32_t vertexTechnique, uint32_t geometryTechnique,
                   uint32_t hullTechnique, uint32_t pixelTechnique);

// src: RTTI (owning class); reasoned name from selecting shaders and recording the active technique.
bool BSDFLightShader::SetupTechnique(uint32_t technique)
{
    const uint32_t vertexTechnique = BSDFLightShaderMacros_GetVertexShaderID(technique);
    const uint32_t pixelTechnique = BSDFLightShaderMacros_GetPixelShaderID(technique);
    const bool configured = BSShader_BeginTechnique(this, vertexTechnique, 0, 0, pixelTechnique);
    if (configured) {
        ActiveTechnique* activeTechnique = reinterpret_cast<ActiveTechnique*>(
            reinterpret_cast<unsigned char*>(this) + 0x118);
        activeTechnique->technique = technique;
        activeTechnique->passIndex = 0;

        const uint32_t techniqueKeepsRenderMode = 1u << 8;
        if ((technique & techniqueKeepsRenderMode) == 0) {
            RenderContext* context = BSGraphics_pCurContext;
            unsigned char* state;
            if (context) {
                state = reinterpret_cast<unsigned char*>(context) + 0x1b70;
            } else {
                state = reinterpret_cast<unsigned char*>(BSGraphics_pDefaultContext) + 0x1b70;
            }
            uint32_t& dirtyFlags = *reinterpret_cast<uint32_t*>(state);
            uint32_t& renderMode = *reinterpret_cast<uint32_t*>(state + 0xd0);
            const uint32_t requiredRenderMode = 2;
            const uint32_t renderModeDirtyBit = 0x10;
            if (renderMode != requiredRenderMode) {
                dirtyFlags |= renderModeDirtyBit;
                renderMode = requiredRenderMode;
            }
        }
    }
    return configured;
}
}   // namespace ns_BSDFLightShader_SetupTechnique

// @f4 0x1428c0760
namespace ns_BSDFLightShader_SetupMaterial {
class BSShaderMaterial;

class BSDFLightShader {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFLightShader::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSDFLightShader_SetupMaterial

// @f4 0x1428c0770
namespace ns_BSDFLightShader_RestoreMaterial {
class BSShaderMaterial;

class BSDFLightShader {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSDFLightShader::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSDFLightShader_RestoreMaterial

// @f4 0x1428c31a0
namespace ns_BSDFLightShader_SetupPointLightGeometryStencil {
class BSLight;
class BSShader {};
class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometryStencil(BSLight *apLight);
};
struct ConstantGroup { void *buffer; };
struct DeviceContext;
struct ContextMethods {
    void *deviceMethods[7];
    void (*VSSetConstantBuffers)(DeviceContext *, unsigned, unsigned, void **);
    void *shaderMethods[7];
    void (*Unmap)(DeviceContext *, void *, unsigned);
};
struct DeviceContext { ContextMethods *methods; };
struct ShadowState {
    unsigned dirty;
    unsigned resourceState[4];
    unsigned dirtyTextures;
    char targets[0xb0-0x18];
    unsigned cullMode;
    char rasterState[8];
    unsigned depthMode;
    char depthState[8];
    unsigned alphaMode;
    unsigned blendState;
    unsigned writeMode;
    char resourceBindings[0x3e0-0xd4];
    void *textures[4];
    char otherBindings[0x630-0x400];
    void *geometryConstantBuffer;
    void clearTexture(unsigned slot) {
        if (textures[slot]) {
            dirtyTextures |= 1u << slot;
            textures[slot] = 0;
        }
    }
};
struct RendererState { char deviceData[0x1b70]; ShadowState shadow; };
extern RendererState *BSGraphics_pDefaultContext;
extern __declspec(thread) RendererState *BSGraphics_pCurContext;
extern __declspec(thread) DeviceContext *BSGraphics_pContext;
extern char BSGraphics_gRenderer;
extern void *BSShader_pCurrentVertexShader;
static inline ShadowState &shadowState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->shadow : BSGraphics_pDefaultContext->shadow;
}
extern unsigned BSDFLightShaderMacros_GetVertexShaderID(unsigned);
extern unsigned BSDFLightShaderMacros_GetPixelShaderID(unsigned);
extern bool BSShader_BeginTechnique(BSShader *,unsigned,unsigned,unsigned,unsigned);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(void *, void *, int);
extern void BSDFLightShader_SetupPointLightTransforms(BSDFLightShader *, BSLight *, ConstantGroup *);
extern void BSGraphics_CheckCurrentThread();
// src: PC_PDB_2019 0x1428c31a0
bool BSDFLightShader::SetupPointLightGeometryStencil(BSLight *apLight) {
    unsigned vs = BSDFLightShaderMacros_GetVertexShaderID(260);
    unsigned ps = BSDFLightShaderMacros_GetPixelShaderID(260);
    bool success = BSShader_BeginTechnique(this, vs, 0, 0, ps);
    if (success) {
        ShadowState &raster = shadowState();
        if (raster.cullMode != 1) {
            raster.dirty |= 4;
            raster.cullMode = 1;
        }
        ShadowState &depth = shadowState();
        if (depth.depthMode) {
            depth.dirty |= 8;
            depth.depthMode = 0;
        }
        ShadowState &write = shadowState();
        if (write.writeMode) {
            write.dirty |= 16;
            write.writeMode = 0;
        }
        ShadowState &blend = shadowState();
        if (blend.alphaMode) {
            blend.dirty |= 16;
            blend.alphaMode = 0;
        }
        ConstantGroup *group = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer,BSShader_pCurrentVertexShader,2);
        BSDFLightShader_SetupPointLightTransforms(this, apLight, group);
        BSGraphics_CheckCurrentThread();
        if (group->buffer)
            BSGraphics_pContext->methods->Unmap(BSGraphics_pContext, group->buffer, 0);
        BSGraphics_CheckCurrentThread();
        ShadowState &bindings = shadowState();
        if (group->buffer != bindings.geometryConstantBuffer) {
            BSGraphics_pContext->methods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &group->buffer);
            bindings.geometryConstantBuffer = group->buffer;
        }
        shadowState().clearTexture(0);
        shadowState().clearTexture(2);
        shadowState().clearTexture(1);
        shadowState().clearTexture(3);
    }
    return success;
}
}   // namespace ns_BSDFLightShader_SetupPointLightGeometryStencil

// @f4 0x1428c37a0
namespace ns_BSDFLightShader_SetupPointLightGeometry {
extern "C" float powf(float, float);

typedef __m128 XMVECTOR;
struct XMMATRIX {
    XMVECTOR r[4];
    XMMATRIX() {}
    XMMATRIX(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
    }
    XMMATRIX &operator=(const XMMATRIX &M) {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
};
struct __declspec(align(16)) XMFLOAT4X4A {
    float m[4][4];
};
struct XMFLOAT4 {
    float x, y, z, w;
    __forceinline XMFLOAT4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {}
};

__forceinline XMMATRIX XMLoadFloat4x4A(const XMFLOAT4X4A *pSource) {
    XMMATRIX M;
    M.r[0] = _mm_load_ps(&pSource->m[0][0]);
    M.r[1] = _mm_load_ps(&pSource->m[1][0]);
    M.r[2] = _mm_load_ps(&pSource->m[2][0]);
    M.r[3] = _mm_load_ps(&pSource->m[3][0]);
    return M;
}
__forceinline XMVECTOR XMVectorInsertW(XMVECTOR v, XMVECTOR w) {
    XMVECTOR result = _mm_shuffle_ps(v, v, 0x27);
    result = _mm_move_ss(result, w);
    return _mm_shuffle_ps(result, result, 0x27);
}
__forceinline XMVECTOR XMVector3Transform(XMVECTOR v, const XMMATRIX &m) {
    XMVECTOR x = _mm_shuffle_ps(v, v, 0x00);
    XMVECTOR y = _mm_shuffle_ps(v, v, 0x55);
    XMVECTOR z = _mm_shuffle_ps(v, v, 0xaa);
    x = _mm_mul_ps(x, m.r[0]);
    y = _mm_mul_ps(y, m.r[1]);
    z = _mm_mul_ps(z, m.r[2]);
    z = _mm_add_ps(z, m.r[3]);
    y = _mm_add_ps(y, x);
    return _mm_add_ps(y, z);
}
__forceinline XMVECTOR XMVector3TransformCoord(XMVECTOR v, const XMMATRIX &m) {
    XMVECTOR result = _mm_shuffle_ps(v, v, 0xaa);
    result = _mm_mul_ps(result, m.r[2]);
    result = _mm_add_ps(result, m.r[3]);
    XMVECTOR temp = _mm_shuffle_ps(v, v, 0x55);
    temp = _mm_mul_ps(temp, m.r[1]);
    result = _mm_add_ps(result, temp);
    temp = _mm_shuffle_ps(v, v, 0x00);
    temp = _mm_mul_ps(temp, m.r[0]);
    result = _mm_add_ps(result, temp);
    temp = _mm_shuffle_ps(result, result, 0xff);
    return _mm_div_ps(result, temp);
}
__forceinline XMMATRIX XMMatrixTranspose(const XMMATRIX &m) {
    XMVECTOR temp1 = _mm_shuffle_ps(m.r[0], m.r[1], 0x44);
    XMVECTOR temp3 = _mm_shuffle_ps(m.r[0], m.r[1], 0xee);
    XMVECTOR temp2 = _mm_shuffle_ps(m.r[2], m.r[3], 0x44);
    XMVECTOR temp4 = _mm_shuffle_ps(m.r[2], m.r[3], 0xee);
    XMMATRIX result;
    result.r[0] = _mm_shuffle_ps(temp1, temp2, 0x88);
    result.r[1] = _mm_shuffle_ps(temp1, temp2, 0xdd);
    result.r[2] = _mm_shuffle_ps(temp3, temp4, 0x88);
    result.r[3] = _mm_shuffle_ps(temp3, temp4, 0xdd);
    return result;
}

class NiColor {
public:
    float r, g, b;
    NiColor() {}
    NiColor(float fR, float fG, float fB) {
        r = fR;
        g = fG;
        b = fB;
    }
    NiColor operator*(float fScalar) const {
        NiColor result = *this;
        result.r *= fScalar;
        result.g *= fScalar;
        result.b *= fScalar;
        return result;
    }
};

struct __declspec(align(16)) NiTransform {
    XMVECTOR rotate[3];
    float translate[3];
    float scale;
};
// Private stand-in for NiLight/NiPointLight: only the members this function reads, at their listing offsets.
struct NiLight {
    char objectData[0x70];
    NiTransform kWorld;
    char lightData[0x12c - 0xb0];
    NiColor kDiffuse;
    // The PDB has NiColor m_kSpec here; the listing reads only its first float, as the light radius.
    float fRadius;
    char specular[0x144 - 0x13c];
    float fDimmer;
    char lightState[0x170 - 0x148];
    float kAttenuation[3];
};
struct NiTexture {
    char textureData[0x38];
    void *pRendererTexture;
};
// Private stand-in for BSLight: the vtable is padded so GetProjection lands on slot 4 (call [rax+0x20]).
class BSLight {
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void GetProjection(unsigned int auiIndex, XMFLOAT4X4A &aProjection) const;
    char refData[0x8];
    float fLODDimmer;
    char lightData[0xa0 - 0x14];
    float fSpotParam[2];
    char boundsData[0xb8 - 0xa8];
    NiLight *spLight;
    char listData[0x158 - 0xc0];
    NiTexture *spGoboTexture;
    char flags[0x17d - 0x160];
    bool bStencilVolume;
    char flags2[0x180 - 0x17e];
    int kShape;
};

struct RendererState {
    unsigned int uiDirty;
    char stateData[0x14];
    unsigned int uiSamplerDirty;
    char renderState[0xa8 - 0x1c];
    unsigned int eDepthStencilMode;
    unsigned int eStencilRef;
    unsigned int eCullMode;
    char rasterState[8];
    unsigned int eDepthMode;
    char depthState[8];
    unsigned int eAlphaMode;
    unsigned int eBlendState;
    unsigned int eWriteMode;
    char resourceState[0x360 - 0xd4];
    unsigned int eAddressMode[16];
    unsigned int eFilterMode[16];
    char bindings[0x630 - 0x3e0];
    void *pVertexConstantBuffer;
    char bindings2[0x648 - 0x638];
    void *pPixelConstantBuffer;
    char cameraData[0x6b0 - 0x650];
    XMVECTOR kPosAdjust;
    char cameraState[0x720 - 0x6c0];
    XMMATRIX kViewMat;
    __forceinline void SetTextureMode(unsigned int auiStage, unsigned int aeAddress, unsigned int aeFilter) {
        if (aeAddress != eAddressMode[auiStage]) {
            eAddressMode[auiStage] = aeAddress;
            uiSamplerDirty |= 1u << auiStage;
        }
        if (aeFilter != eFilterMode[auiStage]) {
            eFilterMode[auiStage] = aeFilter;
            uiSamplerDirty |= 1u << auiStage;
        }
    }

};
struct Renderer {
    char deviceData[0x1b70];
    RendererState kState;
};
struct ConstantLayout {
    unsigned char ucOffsets[0x80];
};
struct ConstantGroup {
    void *pBuffer;
    float *pData;
};
struct Device;
struct DeviceMethods {
    void *baseMethods[7];
    void (*VSSetConstantBuffers)(Device *, unsigned int, unsigned int, void **);
    void *shaderMethods[7];
    void (*Unmap)(Device *, void *, unsigned int);
    void (*PSSetConstantBuffers)(Device *, unsigned int, unsigned int, void **);
};
struct Device {
    DeviceMethods *pMethods;
};
struct RenderTargetManager;
struct RendererShadowState;

extern __declspec(thread) Renderer *BSGraphics_pCurContext;
extern __declspec(thread) Device *BSGraphics_pContext;
extern Renderer *BSGraphics_pDefaultContext;
extern RendererShadowState BSGraphics_gRenderer;
extern RenderTargetManager BSGraphics_gRenderTargetManager;
extern float BSGraphics_gRenderTargetManager_fDynamicWidthRatio, BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
extern ConstantLayout *BSShader_pCurrentVertexShader, *BSShader_pCurrentPixelShader;
extern float BSGraphics_Renderer_GetShaderConstantPointer_tmp_2[];

class BSShader {
protected:
    bool BeginTechnique(unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID);
    char shaderData[0x118];
};
class BSDFLightShader : public BSShader {
public:
    bool SetupPointLightGeometry(BSLight *apLight, unsigned int auiTechnique, bool abSetupState);
    unsigned int uiCurrentTechniqueID;
};

// The PDB gives GetShaderVersion no parameter; the listing loads the technique into ecx before the call.
extern unsigned int BSDFLightShaderMacros_GetVertexShaderID(unsigned int auiTechnique);
extern unsigned int BSDFLightShaderMacros_GetPixelShaderID(unsigned int auiID);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(RendererShadowState *self, ConstantLayout *apShader, int aeLevel);
extern void BSDFLightShader_SetupPointLightTransforms(BSDFLightShader *self, BSLight *apLight, ConstantGroup *apVertexGroup);
extern ConstantGroup *BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(RendererShadowState *self, ConstantLayout *apShader, int aeLevel);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(RenderTargetManager *self);
extern unsigned int BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(RenderTargetManager *self);
extern XMMATRIX DirectX_XMMatrixMultiplyTranspose(const XMMATRIX &M1, const XMMATRIX &M2);
extern void BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(RendererShadowState *self, unsigned int auiStage, void *apTexture);
extern void BSGraphics_CheckCurrentThread();
extern void BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(RenderTargetManager *self, unsigned int aStage, int aRenderTarget, bool aCopy);
extern void BSGraphics_RenderTargetManager_SetTextureDepth_u_int_int_BSGraphics_TextureAddressMode(RenderTargetManager *self, unsigned int aStage, int aDepthTarget, int aMode);
// Not in the PDB map; declared from the call sites (index in ecx, technique in edx).
extern unsigned int BSDFLightShaderPixelConstants_GetSize(unsigned int auiIndex, unsigned int auiTechnique);

__forceinline RendererState &CurrentState() {
    return BSGraphics_pCurContext ? BSGraphics_pCurContext->kState : BSGraphics_pDefaultContext->kState;
}
__forceinline void SetState(unsigned int RendererState::*apField, unsigned int aeValue, unsigned int auiDirty) {
    RendererState &kstate = CurrentState();
    if (kstate.*apField != aeValue) {
        kstate.*apField = aeValue;
        kstate.uiDirty |= auiDirty;
    }

}
__forceinline float *PixelConstant(ConstantGroup *apGroup, unsigned int auiIndex, unsigned int auiTechnique) {
    BSDFLightShaderPixelConstants_GetSize(auiIndex, auiTechnique);
    unsigned char ucOffset = BSShader_pCurrentPixelShader->ucOffsets[0x58 + auiIndex];
    return ucOffset != 255 ? apGroup->pData + ucOffset : BSGraphics_Renderer_GetShaderConstantPointer_tmp_2;
}
__forceinline bool PixelConstantUsed(unsigned int auiIndex) {
    return BSShader_pCurrentPixelShader->ucOffsets[0x58 + auiIndex] != 255;
}
__forceinline XMMATRIX &AsMatrix(float *p) {
    return *reinterpret_cast<XMMATRIX *>(p);
}
__forceinline XMVECTOR &AsVector(float *p) {
    return *reinterpret_cast<XMVECTOR *>(p);
}

// src: PC_PDB_2019 0x1428c37a0
bool BSDFLightShader::SetupPointLightGeometry(BSLight *apLight, unsigned int auiTechnique, bool abSetupState) {
    uiCurrentTechniqueID = auiTechnique;
    unsigned int uiVertexShader = BSDFLightShaderMacros_GetVertexShaderID(auiTechnique);
    unsigned int uiPixelShader = BSDFLightShaderMacros_GetPixelShaderID(auiTechnique);
    bool bResult = BeginTechnique(uiVertexShader, 0, 0, uiPixelShader);
    if (bResult) {
        if (abSetupState) {
            if (apLight->bStencilVolume) {
                SetState(&RendererState::eCullMode, 2, 4);
                SetState(&RendererState::eDepthMode, 2, 8);
                SetState(&RendererState::eWriteMode, 2, 0x10);
                SetState(&RendererState::eAlphaMode, 5, 0x10);
            } else {
                SetState(&RendererState::eCullMode, 0, 4);
                SetState(&RendererState::eDepthMode, 2, 8);
                SetState(&RendererState::eDepthStencilMode, 5, 4);
                SetState(&RendererState::eWriteMode, 2, 0x10);
                SetState(&RendererState::eAlphaMode, 5, 0x10);
            }
        }
        ConstantGroup *pVertexGroup = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_VertexShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentVertexShader, 2);
        if (!apLight->bStencilVolume)
            BSDFLightShader_SetupPointLightTransforms(this, apLight, pVertexGroup);
        NiLight *pLight = apLight->spLight;
        ConstantGroup *pPixelGroup = BSGraphics_Renderer_GetShaderConstantGroup_BSGraphics_PixelShader_BSGraphics_ConstantGroupLevel(&BSGraphics_gRenderer, BSShader_pCurrentPixelShader, 2);
        float *pPosition = PixelConstant(pPixelGroup, 1, auiTechnique);
        float *pColor = PixelConstant(pPixelGroup, 2, auiTechnique);
        XMVECTOR kPosAdjust = CurrentState().kPosAdjust;
        XMVECTOR kPos = _mm_sub_ps(_mm_load_ps(pLight->kWorld.translate), kPosAdjust);
        // Not PDB locals (kPosAdjust, kPos, vRadius, kview): the listing loads the radius at +0x3c2, before the
        // subtract, and keeps the view rows in xmm12-xmm15 for the whole function.
        XMVECTOR vRadius = _mm_set_ss(pLight->fRadius);
        XMMATRIX kview = CurrentState().kViewMat;
        AsVector(pPosition) = XMVectorInsertW(XMVector3TransformCoord(kPos, kview), vRadius);
        // Not a PDB local: the by-value copy is what brings the rbp frame of the listing (lea rbp at +0x0d).
        NiColor kDiffuse = pLight->kDiffuse;
        float fFade = apLight->fLODDimmer;
        float fDimmer = pLight->fDimmer;
        NiColor kcolor;
        kcolor = NiColor(powf(kDiffuse.r, 2.2f), powf(kDiffuse.g, 2.2f), powf(kDiffuse.b, 2.2f));
        kcolor = kcolor * fFade;
        kcolor = kcolor * fDimmer;
        pColor[0] = kcolor.r;
        pColor[1] = kcolor.g;
        pColor[3] = 0.0f;
        pColor[2] = kcolor.b;
        float *pInvSize = PixelConstant(pPixelGroup, 0, auiTechnique);
        float fWidthRatio = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
        float fWidth = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetWidth(&BSGraphics_gRenderTargetManager) * fWidthRatio;
        float fHeightRatio = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
        float fHeight = (float)BSGraphics_RenderTargetManager_QCurrentRenderTargetHeight(&BSGraphics_gRenderTargetManager) * fHeightRatio;
        pInvSize[0] = 1.0f / fWidth;
        pInvSize[1] = 1.0f / fHeight;
        if (PixelConstantUsed(15)) {
            float fWidthRatio = BSGraphics_gRenderTargetManager_fDynamicWidthRatio;
            float fHeightRatio = BSGraphics_gRenderTargetManager_fDynamicHeightRatio;
            float *pRatio = PixelConstant(pPixelGroup, 15, auiTechnique);
            *reinterpret_cast<XMFLOAT4 *>(pRatio) = XMFLOAT4(fWidthRatio, fHeightRatio, 0.0f, 0.0f);
        }
        float *pAttenuation = PixelConstant(pPixelGroup, 3, auiTechnique);
        pAttenuation[0] = pLight->kAttenuation[0];
        pAttenuation[1] = pLight->kAttenuation[1];
        pAttenuation[2] = pLight->kAttenuation[2];
        if (apLight->kShape == 6) {
            float *pSpotDirection = PixelConstant(pPixelGroup, 5, auiTechnique);
            XMVECTOR kDirection = XMVector3TransformCoord(pLight->kWorld.rotate[0], kview);
            AsVector(pSpotDirection) = XMVectorInsertW(kDirection, _mm_load_ss(&apLight->fSpotParam[1]));
            float *pSpotParam = PixelConstant(pPixelGroup, 13, auiTechnique);
            pSpotParam[0] = apLight->fSpotParam[0];
        }
        NiTexture *pGoboTexture = apLight->spGoboTexture;
        if (pGoboTexture && (auiTechnique & 0x1000)) {
            float *pGoboProjection = PixelConstant(pPixelGroup, 9, auiTechnique);
            XMMATRIX kinvview = XMMatrixTranspose(kview);
            XMFLOAT4X4A kxfer;
            apLight->GetProjection(0, kxfer);
            // Not a PDB local: the rows stay in xmm2-xmm4 (+0x7a9) and are stored to klightproj after the shuffles.
            XMMATRIX kxfermat = XMLoadFloat4x4A(&kxfer);
            kxfermat.r[3] = XMVector3Transform(kPosAdjust, kxfermat);
            XMMATRIX klightproj = kxfermat;
            AsMatrix(pGoboProjection) = DirectX_XMMatrixMultiplyTranspose(kinvview, klightproj);
            BSGraphics_Renderer_SetTexture_u_int_BSGraphics_Texture(&BSGraphics_gRenderer, 7, pGoboTexture->pRendererTexture);
            CurrentState().SetTextureMode(7, 0, 1);
        }
        BSGraphics_CheckCurrentThread();
        if (pVertexGroup->pBuffer)
            BSGraphics_pContext->pMethods->Unmap(BSGraphics_pContext, pVertexGroup->pBuffer, 0);
        if (pPixelGroup->pBuffer)
            BSGraphics_pContext->pMethods->Unmap(BSGraphics_pContext, pPixelGroup->pBuffer, 0);
        BSGraphics_CheckCurrentThread();
        RendererState &kbindings = CurrentState();
        if (pVertexGroup->pBuffer != kbindings.pVertexConstantBuffer) {
            BSGraphics_pContext->pMethods->VSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pVertexGroup->pBuffer);
            kbindings.pVertexConstantBuffer = pVertexGroup->pBuffer;
        }
        if (pPixelGroup->pBuffer != kbindings.pPixelConstantBuffer) {
            BSGraphics_pContext->pMethods->PSSetConstantBuffers(BSGraphics_pContext, 2, 1, &pPixelGroup->pBuffer);
            kbindings.pPixelConstantBuffer = pPixelGroup->pBuffer;
        }
        if (abSetupState) {
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, 0, 0x1a, false);
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, 2, 0x1e, false);
            BSGraphics_RenderTargetManager_SetTextureRenderTarget_u_int_int_bool(&BSGraphics_gRenderTargetManager, 1, 0x1b, false);
            BSGraphics_RenderTargetManager_SetTextureDepth_u_int_int_BSGraphics_TextureAddressMode(&BSGraphics_gRenderTargetManager, 3, 1, 0);
            CurrentState().SetTextureMode(0, 0, 0);
            CurrentState().SetTextureMode(2, 0, 0);
            CurrentState().SetTextureMode(1, 0, 0);
            CurrentState().SetTextureMode(3, 0, 0);
        }
    }
    return bResult;
}
}   // namespace ns_BSDFLightShader_SetupPointLightGeometry

// @f4 0x142b4fa80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader;

void init_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader

// @f4 0x142c0b7c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSDFLightShader
