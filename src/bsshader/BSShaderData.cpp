// Functions of bsshader/BSShaderData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <type_traits>
#include <math.h>
#include "BSFixedString.h"
#include <string.h>
#include "MemoryManager.h"
#include "shared/ConstructedObject.h"
#include "shared/HandleOwner.h"
#include "shared/NiColor.h"

// @f4 0x1427bd630
namespace ns_BSShaderData_ctor {
extern "C" void BSTArrayBase_ctor(void* self) throw();
extern "C" void BSTArrayHeapAllocator_ctor(void* self) throw();

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    void* handle;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

struct NiColor {
    NiColor() {}
    NiColor(float rr, float gg, float bb) : r(rr), g(gg), b(bb) {}

    float r;
    float g;
    float b;
};

struct NiColorA {
    NiColorA() {}
    NiColorA(float rr, float gg, float bb, float aa) : r(rr), g(gg), b(bb), a(aa) {}

    float r;
    float g;
    float b;
    float a;
};

struct NiPoint2 {
    NiPoint2() {}
    NiPoint2(float xx, float yy) : x(xx), y(yy) {}

    float x;
    float y;
};

extern "C" NiColor NiColor_BLACK;
extern "C" NiColorA NiColorA_BLACK;
extern "C" NiColor NiColor_GREY;

struct NiAlphaProperty {
    enum AlphaFunction : int {};
    enum TestFunction : int {};
};

struct BSGraphics {
    enum TextureAddressMode : int {};
};

class BSShaderTextureSet;
class BSLightingShaderPropertyFloatController;
class BSLightingShaderPropertyUShortController;
class BSLightingShaderPropertyColorController;
class BSEffectShaderPropertyFloatController;
class BSEffectShaderPropertyColorController;
class BSNiAlphaPropertyTestRefController;

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

inline const BSFixedString& BSShaderDataEmptyPath() {
    static BSFixedString empty("");
    return empty;
}

class BSShaderData : public BSIntrusiveRefCounted {
public:
    enum LightingShaderEnum : int {};

    BSShaderData();

    LightingShaderEnum eLightingShader;
    bool bSpecularEnabled;
    NiColor SpecularColor;
    float fSpecularMult;
    NiColor EmittanceColor;
    float fEmittanceColorScale;
    float fLightingInfluence;
    unsigned char ucEnvmapMinLOD;
    float fSmoothness;
    float fFresnelPower_ShaderDataEntry;
    float fWetnessControl_SpecScale_ShaderDataEntry;
    float fWetnessControl_SpecPowerScale_ShaderDataEntry;
    float fWetnessControl_SpecMin_ShaderDataEntry;
    float fWetnessControl_EnvMapScale_ShaderDataEntry;
    float fWetnessControl_FresnelPower_ShaderDataEntry;
    float fWetnessControl_Metalness_ShaderDataEntry;
    bool bWetnessControl_ScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float fAlpha;
    float fEmittanceMult;
    float fLookupScale;
    bool bEmitEnabled;
    BSFixedString materialPath;
    bool bAlphaBlend;
    NiAlphaProperty::AlphaFunction eAlphaSrcBlendMode;
    NiAlphaProperty::AlphaFunction eAlphaDestBlendMode;
    bool bAlphaTest;
    NiAlphaProperty::TestFunction eAlphaTestFunction;
    unsigned char ucAlphaTestRef;
    bool bEnableEditorAlphaRef;
    bool bVertexColors;
    bool bVertexAlpha;
    bool bModelSpaceNormals;
    bool bDecal;
    bool bExternalEmittance;
    bool bHideSecret;
    bool bNoFade;
    bool bDismemberment;
    bool bFacegen;
    bool SkinTint;
    bool bHair;
    bool bTwoSided;
    bool bTree;
    bool bBloodEnabled;
    bool bUniqueAlphaProperty;
    bool bEffectLightingEnabled;
    bool bCastShadows;
    bool bReceiveShadows;
    bool bDissolveFade;
    bool bGlowmap;
    bool bAssumeShadowmask;
    bool bScreenSpaceReflections;
    bool bNonOccluder;
    bool bSkewSpecularAlpha;
    bool Tessellate;
    bool bBackLighting;
    bool bSubSurfaceLighting;
    bool bRimLighting;
    float fSubSurfaceRolloff;
    float fRimPower;
    float fBackLightPower;
    bool bAnisoLighting;
    bool bZBufferWrite;
    bool bZBufferTest;
    bool bRefraction;
    float fRefractionPower;
    bool bRefractionFalloff;
    BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator> pLightingFloatControllerA;
    BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator> pLightingUShortControllerA;
    BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator> pLightingColorControllerA;
    BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator> pEffectFloatControllerA;
    BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator> pEffectColorControllerA;
    BSNiAlphaPropertyTestRefController* pAlphaRefTestController;
    bool bParallax;
    bool bParallaxOcclusion;
    bool bMultiLayerParallax;
    float fParallaxOcclusionHeightScale;
    float fParallaxOcclusionMaxPasses;
    float fParallaxLayerThickness;
    float fParallaxRefractionScale;
    float fParallaxInnerLayerUScale;
    float fParallaxInnerLayerVScale;
    float fDisplacementTextureBias;
    float fDisplacementTextureScale;
    float fTessellationPNScale;
    float fTessellationFadeDistance;
    float fTessellationBaseFactor;
    bool bTessellationNeedsDominantUVs;
    bool bTessellationNeedsCrackFreeNormals;
    bool bEnvironmentMapping;
    bool bEnvironmentMappingEye;
    bool bEnvironmentMappingWindow;
    float fEnvironmentMappingMaskScale;
    int iSkyTYpe;
    bool bReflectionsEnabled;
    bool bSilhouetteReflectionsEnabled;
    bool bRefractionsEnabled;
    bool bDepthEnabled;
    bool bVertexUVEnabled;
    bool bVertexAlphaDepthEnabled;
    bool bFoggingEnabled;
    bool bFalloffEnabled;
    bool bRGBFalloffEnabled;
    NiColorA FalloffData;
    bool bSoftEnabled;
    float fSoftDepth;
    NiPoint2 UVoffset;
    NiPoint2 UVScale;
    bool bGrayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    NiColor HairTintColor;
    BSShaderTextureSet* spTextureSet;
    BSGraphics::TextureAddressMode eClampMode;
};

// src: PC_PDB_2019 0x1427bd630
BSShaderData::BSShaderData()
    : BSIntrusiveRefCounted(),
      eLightingShader(static_cast<LightingShaderEnum>(0)),
      bSpecularEnabled(false),
      SpecularColor(NiColor_BLACK),
      fSpecularMult(0.0f),
      EmittanceColor(NiColor_BLACK),
      fEmittanceColorScale(1.0f),
      fLightingInfluence(1.0f),
      ucEnvmapMinLOD(0),
      fSmoothness(1.0f),
      fFresnelPower_ShaderDataEntry(5.0f),
      fWetnessControl_SpecScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecPowerScale_ShaderDataEntry(-1.0f),
      fWetnessControl_SpecMin_ShaderDataEntry(-1.0f),
      fWetnessControl_EnvMapScale_ShaderDataEntry(-1.0f),
      fWetnessControl_FresnelPower_ShaderDataEntry(-1.0f),
      fWetnessControl_Metalness_ShaderDataEntry(-1.0f),
      bWetnessControl_ScreenSpaceReflections(false),
      rootMaterialPath(),
      fAlpha(1.0f),
      fEmittanceMult(1.0f),
      fLookupScale(1.0f),
      bEmitEnabled(false),
      materialPath(BSShaderDataEmptyPath()),
      bAlphaBlend(false),
      eAlphaSrcBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(6)),
      eAlphaDestBlendMode(static_cast<NiAlphaProperty::AlphaFunction>(7)),
      bAlphaTest(false),
      eAlphaTestFunction(static_cast<NiAlphaProperty::TestFunction>(4)),
      ucAlphaTestRef(0),
      bEnableEditorAlphaRef(false),
      bVertexColors(true),
      bVertexAlpha(false),
      bModelSpaceNormals(false),
      bDecal(false),
      bExternalEmittance(false),
      bHideSecret(false),
      bNoFade(false),
      bDismemberment(false),
      bFacegen(false),
      SkinTint(false),
      bHair(false),
      bTwoSided(false),
      bTree(false),
      bBloodEnabled(false),
      bUniqueAlphaProperty(false),
      bEffectLightingEnabled(false),
      bCastShadows(false),
      bReceiveShadows(false),
      bDissolveFade(false),
      bGlowmap(false),
      bAssumeShadowmask(false),
      bScreenSpaceReflections(false),
      bNonOccluder(false),
      bSkewSpecularAlpha(false),
      Tessellate(false),
      bBackLighting(false),
      bSubSurfaceLighting(false),
      bRimLighting(false),
      fSubSurfaceRolloff(0.0f),
      fRimPower(0.0f),
      fBackLightPower(0.0f),
      bAnisoLighting(false),
      bZBufferWrite(true),
      bZBufferTest(true),
      bRefraction(false),
      fRefractionPower(0.0f),
      bRefractionFalloff(false),
      pLightingFloatControllerA(),
      pLightingUShortControllerA(),
      pLightingColorControllerA(),
      pEffectFloatControllerA(),
      pEffectColorControllerA(),
      pAlphaRefTestController(nullptr),
      bParallax(false),
      bParallaxOcclusion(false),
      bMultiLayerParallax(false),
      fParallaxOcclusionHeightScale(1.0f),
      fParallaxOcclusionMaxPasses(4.0f),
      fParallaxLayerThickness(5.0f),
      fParallaxRefractionScale(1.0f),
      fParallaxInnerLayerUScale(1.0f),
      fParallaxInnerLayerVScale(1.0f),
      fDisplacementTextureBias(0.0f),
      fDisplacementTextureScale(0.0f),
      fTessellationPNScale(0.0f),
      fTessellationFadeDistance(0.0f),
      fTessellationBaseFactor(0.0f),
      bTessellationNeedsDominantUVs(false),
      bTessellationNeedsCrackFreeNormals(false),
      bEnvironmentMapping(false),
      bEnvironmentMappingEye(false),
      bEnvironmentMappingWindow(false),
      fEnvironmentMappingMaskScale(1.0f),
      iSkyTYpe(0),
      bReflectionsEnabled(false),
      bSilhouetteReflectionsEnabled(false),
      bRefractionsEnabled(false),
      bDepthEnabled(false),
      bVertexUVEnabled(false),
      bVertexAlphaDepthEnabled(false),
      bFoggingEnabled(false),
      bFalloffEnabled(false),
      bRGBFalloffEnabled(false),
      FalloffData(NiColorA_BLACK),
      bSoftEnabled(false),
      fSoftDepth(100.0f),
      UVoffset(0.0f, 0.0f),
      UVScale(1.0f, 1.0f),
      bGrayscaleToPaletteColor(false),
      bGrayscaleToPaletteAlpha(false),
      HairTintColor(NiColor_GREY),
      spTextureSet(nullptr),
      eClampMode(static_cast<BSGraphics::TextureAddressMode>(0))
{
}
}   // namespace ns_BSShaderData_ctor

// @f4 0x1427be080
namespace ns_BSShaderData_SetupShaderFlags {
struct LightingOptions {
  unsigned char settingsBeforeSpecular[0x8];
  bool specular;
  unsigned char settingsBeforeVertexColors[0x85];
  bool vertexColors;
  unsigned char settingsBeforeModelSpaceNormals[0x1];
  bool modelSpaceNormals;
  bool decal;
  bool externalEmittance;
  bool localMapClear;
  bool noFade;
  bool dismemberment;
  bool face;
  bool faceGenTint;
  bool hairTint;
  bool twoSided;
  bool treeAnimation;
  bool weaponBlood;
  unsigned char settingsBeforeEffectLighting[0x1];
  bool effectLighting;
  bool castShadows;
  unsigned char settingsBeforeScreenDoorAlphaFade[0x1];
  bool screenDoorAlphaFade;
  bool glowMap;
  unsigned char settingsBeforeWireframe[0x2];
  bool wireframe;
  bool skewSpecularAlpha;
  bool tessellate;
  unsigned char settingsBeforeAnisotropicLighting[0x11];
  bool anisotropicLighting;
  bool depthWrite;
  bool depthTest;
  bool refraction;
  unsigned char settingsBeforeRefractionFalloff[0x4];
  bool refractionFalloff;
  unsigned char settingsBeforeMultilayerParallax[0x89];
  bool multilayerParallax;
  unsigned char settingsBeforeEnvironmentMap[0x2f];
  bool environmentMap;
  unsigned char settingsBeforeFalloff[0x14];
  bool falloff;
  bool rgbFalloff;
  unsigned char settingsBeforeSoftEffect[0x13];
  bool softEffect;
  unsigned char settingsBeforePaletteColor[0x17];
  bool paletteColor;
  bool paletteAlpha;
};
struct NiTriShape;
struct BSTriShape;
struct ShapeDispatch {
  void (*baseMethods[10])();
  BSTriShape *(*asTriShape)(void *);
  void (*geometryMethods[5])();
  NiTriShape *(*asNiTriShape)(void *);
};
struct SceneShape {
  ShapeDispatch *dispatch;
  unsigned char sceneObject[0x100];
  unsigned __int64 flags;
};
struct NiTriShapeData {
  unsigned char geometry[0x40];
  void *colors;
};
struct NiTriShape : SceneShape {
  unsigned char geometryState[0x20];
  NiTriShapeData *data;
  void *skin;
};
struct BSTriShape : SceneShape {
  unsigned char geometryState[0x30];
  void *skin;
  void *rendererData;
  unsigned __int64 vertexDesc;
  unsigned ColorOffset() const {
    return static_cast<unsigned>((vertexDesc >> 22) & 60);
  }
};
struct BSShaderProperty;
extern void BSShaderProperty_SetFlag(BSShaderProperty *, unsigned int, bool);

void BSShaderData_SetupShaderFlags(LightingOptions &options, BSShaderProperty *property,
                   SceneShape *shape, bool updateColors, bool preserveDecal) {
  bool skinned = false;
  if (shape) {
    if (shape->dispatch->asNiTriShape(shape)) {
      NiTriShape *geometry = static_cast<NiTriShape *>(shape);
      skinned = geometry->skin != 0;
      if (updateColors)
        options.vertexColors = geometry->data->colors != 0;
    } else if (shape->dispatch->asTriShape(shape)) {
      BSTriShape *geometry = static_cast<BSTriShape *>(shape);
      skinned = geometry->skin != 0;
      if (updateColors)
        options.vertexColors = geometry->ColorOffset() != 0;
    }
    if (options.wireframe)
      shape->flags |= 1ULL << 48;
    else
      shape->flags &= ~(1ULL << 48);
  }
  BSShaderProperty_SetFlag(property, 1, skinned);
  if (updateColors)
    BSShaderProperty_SetFlag(property, 37, options.vertexColors);
  BSShaderProperty_SetFlag(property, 7,
                options.environmentMap && !options.multilayerParallax);
  BSShaderProperty_SetFlag(property, 10, options.face);
  BSShaderProperty_SetFlag(property, 21, options.faceGenTint);
  BSShaderProperty_SetFlag(property, 12, options.modelSpaceNormals);
  BSShaderProperty_SetFlag(property, 15, options.refraction);
  BSShaderProperty_SetFlag(property, 16, options.refractionFalloff);
  BSShaderProperty_SetFlag(property, 18, options.hairTint);
  if (!preserveDecal) {
    BSShaderProperty_SetFlag(property, 26, options.decal);
    BSShaderProperty_SetFlag(property, 27, options.decal);
  }
  BSShaderProperty_SetFlag(property, 31, options.depthTest);
  BSShaderProperty_SetFlag(property, 32, options.depthWrite);
  BSShaderProperty_SetFlag(property, 20, options.localMapClear);
  BSShaderProperty_SetFlag(property, 35, options.noFade);
  BSShaderProperty_SetFlag(property, 47, options.dismemberment);
  BSShaderProperty_SetFlag(property, 62, options.effectLighting);
  BSShaderProperty_SetFlag(property, 6, options.falloff);
  BSShaderProperty_SetFlag(property, 8, options.rgbFalloff);
  BSShaderProperty_SetFlag(property, 56, options.multilayerParallax);
  BSShaderProperty_SetFlag(property, 61, options.treeAnimation);
  BSShaderProperty_SetFlag(property, 49, options.weaponBlood);
  BSShaderProperty_SetFlag(property, 30, options.softEffect);
  BSShaderProperty_SetFlag(property, 4, options.paletteColor);
  BSShaderProperty_SetFlag(property, 5, options.paletteAlpha);
  BSShaderProperty_SetFlag(property, 53, options.anisotropicLighting);
  BSShaderProperty_SetFlag(property, 9, options.castShadows);
  BSShaderProperty_SetFlag(property, 19, options.screenDoorAlphaFade);
  BSShaderProperty_SetFlag(property, 38, options.glowMap);
  BSShaderProperty_SetFlag(property, 36, options.twoSided);
  BSShaderProperty_SetFlag(property, 0, options.specular);
  BSShaderProperty_SetFlag(property, 29, options.externalEmittance);
  BSShaderProperty_SetFlag(property, 25, options.tessellate);
  BSShaderProperty_SetFlag(property, 54, options.skewSpecularAlpha);
}
}   // namespace ns_BSShaderData_SetupShaderFlags

// @f4 0x1427be450
namespace ns_BSShaderData_SetupWaterShaderFlags {
struct FlagSource {
    uint8_t unk000[0x188];
    uint8_t flag188;
    uint8_t unk189;
    uint8_t flag18a;
    uint8_t flag18b;
    uint8_t flag18c;
    uint8_t flag18d;
};

struct FlagTarget {
    uint8_t unk00[0x70];
    uint32_t flags;
};

void BSShaderData_SetupWaterShaderFlags(FlagSource* source, FlagTarget* target)
{
    if (source->flag188)
        target->flags |= 0x40;
    else
        target->flags &= ~0x40u;

    if (source->flag18a)
        target->flags |= 0x80;
    else
        target->flags &= ~0x80u;

    if (source->flag18b)
        target->flags |= 4;
    else
        target->flags &= ~4u;

    if (source->flag18c)
        target->flags |= 0x100;
    else
        target->flags &= ~0x100u;

    if (source->flag18d)
        target->flags |= 0x200;
    else
        target->flags &= ~0x200u;
}
}   // namespace ns_BSShaderData_SetupWaterShaderFlags

// @f4 0x1427be690
// src: PC_PDB_2019 BSShaderData::SetupTexturesLightingShader (bsshaderdata.cpp:478)
namespace ns_BSShaderData_SetupTexturesLightingShader {
// src: BSShaderData::ApplyMaterialData calls this method by name in ns_BSShaderData_ApplyMaterialData.
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t) = 0;
};

uint32_t SetupTexturesLightingShader(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1d0);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    const uint64_t value241 = *reinterpret_cast<const uint64_t*>(value171 + 0x78);
    if (!(value241 == value101)) {
        if (!(value101 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value101)->value);
        }
        *reinterpret_cast<uint64_t*>(value171 + 0x78) = value101;
        if (!(value241 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value241)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value241);
                reinterpret_cast<DispatchInterface_3f*>(value241)->Invoke(arg2, value171);
            }
        }
    }
    const uint64_t value661 = *reinterpret_cast<const uint64_t*>(arg2 + 0x58);
    const uint32_t value701 = *reinterpret_cast<const uint32_t*>(arg1 + 0x1d8);
    *reinterpret_cast<uint32_t*>(value661 + 0x70) = value701;
    return value701;
}
}   // namespace ns_BSShaderData_SetupTexturesLightingShader

// @f4 0x1427bef50
namespace ns_BSShaderData_SetupTexturesTallGrassShader {
struct Source {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual const char* GetName(uint32_t flags);
};

struct Owner {
    uint8_t base[0x1d0];
    Source* source;
};

class BSFixedString {
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

void BSFixedString_operator_assign(BSFixedString* destination, const BSFixedString& source) throw();

struct Destination {
    uint8_t base[0xe8];
    BSFixedString name;
};

// Copies the diffuse texture's name from the source into the destination.
// BSShaderData::SetupTexturesTallGrassShader  // src: PDB 1.10.155
void BSShaderData_SetupTexturesTallGrassShader(Owner* owner, Destination* destination)
{
    if (owner->source) {
        BSFixedString_operator_assign(&destination->name, BSFixedString(owner->source->GetName(0)));
    }
}
}   // namespace ns_BSShaderData_SetupTexturesTallGrassShader

// @f4 0x1427befb0
namespace ns_BSShaderData_SetupTexturesSkyShader {
extern "C" void* BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_operator_assign(void* self, void* str);

struct Cls {
    uint8_t unk00[0x1d0];
    void* unk1d0;
};

extern "C" void BSShaderData_SetupTexturesSkyShader(Cls* self, uint8_t* obj)
{
    void* ptr = self->unk1d0;
    if (ptr != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(ptr);
        const char* name = reinterpret_cast<const char* (*)(void*, int)>(vtbl[0x148 / 8])(ptr, 0);
        uint8_t buf[8];
        void* ret = BSFixedString_ctor_char(buf, name);
        BSFixedString_operator_assign(obj + 0x98, ret);
        BSFixedString_dtor(buf);
    }
}
}   // namespace ns_BSShaderData_SetupTexturesSkyShader

// @f4 0x1427bf030
namespace ns_BSShaderData_LoadBinary {
// Three float channels.  src: symbol map (the bound colour reader's signature names this type)
struct MaterialColor {
  float red;
  float green;
  float blue;
};

// Four float channels.
struct ColorA {
  float red;
  float green;
  float blue;
  float alpha;
};

// A pair of floats.
struct Point2 {
  float x;
  float y;
};

// A heap array of controller pointers: the allocator block, then the element count.
struct ControllerArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
};

struct StringPoolEntry;

// A pooled string.  src: symbol map (the bound path reader's signature names this type)
struct MaterialPath {
  StringPoolEntry *entry;
  const char *Text() const;
  uint32_t Length() const;
};

// src: RTTI
struct TextureSet;

// The virtual table of the texture set, one named entry per slot.
struct TextureSetDispatch {
  const void *destructor;
  // reasoned name: called when the last reference goes away
  void (*unk08)(TextureSet *);
  const void *unk010;
  const void *unk018;
  const void *unk020;
  const void *unk028;
  const void *unk030;
  const void *unk038;
  const void *unk040;
  const void *unk048;
  const void *unk050;
  const void *unk058;
  const void *unk060;
  const void *unk068;
  const void *unk070;
  const void *unk078;
  const void *unk080;
  const void *unk088;
  const void *unk090;
  const void *unk098;
  const void *unk0a0;
  const void *unk0a8;
  const void *unk0b0;
  const void *unk0b8;
  const void *unk0c0;
  const void *unk0c8;
  const void *unk0d0;
  const void *unk0d8;
  const void *unk0e0;
  const void *unk0e8;
  const void *unk0f0;
  const void *unk0f8;
  const void *unk100;
  const void *unk108;
  const void *unk110;
  const void *unk118;
  const void *unk120;
  const void *unk128;
  const void *unk130;
  const void *unk138;
  const void *unk140;
  const void *unk148;
  const void *unk150;
  const void *unk158;
  // reasoned name: stores the path of one texture slot
  void (*unk160)(TextureSet *, int32_t, const char *);
};

// The texture set a material owns.
struct TextureSet {
  const TextureSetDispatch *dispatch;
  long refCount;
  MaterialPath paths[10];

  uint32_t IncRef() { return (uint32_t)_InterlockedIncrement(&refCount); }

  uint32_t DecRef() {
    uint32_t remaining = (uint32_t)_InterlockedDecrement(&refCount);
    if (remaining == 0)
      dispatch->unk08(this);
    return remaining;
  }
};

// The serialized state of one shader material.
// src: PC_PDB_2019 0x1427bf030
struct LocalBSShaderData {
  uint32_t refCount;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eLightingShader;
  // src: PC_PDB_2019 0x1427bf030
  bool bSpecularEnabled;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor SpecularColor;
  // src: PC_PDB_2019 0x1427bf030
  float fSpecularMult;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor EmittanceColor;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceColorScale;
  // src: PC_PDB_2019 0x1427bf030
  float fLightingInfluence;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucEnvmapMinLOD;
  // src: PC_PDB_2019 0x1427bf030
  float fSmoothness;
  // src: PC_PDB_2019 0x1427bf030
  float fFresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecPowerScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_SpecMin_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_EnvMapScale_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_FresnelPower_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  float fWetnessControl_Metalness_ShaderDataEntry;
  // src: PC_PDB_2019 0x1427bf030
  bool bWetnessControl_ScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath rootMaterialPath;
  // src: PC_PDB_2019 0x1427bf030
  float fAlpha;
  // src: PC_PDB_2019 0x1427bf030
  float fEmittanceMult;
  // src: PC_PDB_2019 0x1427bf030
  float fLookupScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bEmitEnabled;
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath materialPath;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaBlend;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaSrcBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaDestBlendMode;
  // src: PC_PDB_2019 0x1427bf030
  bool bAlphaTest;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eAlphaTestFunction;
  // src: PC_PDB_2019 0x1427bf030
  uint8_t ucAlphaTestRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnableEditorAlphaRef;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexColors;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool bModelSpaceNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bDecal;
  // src: PC_PDB_2019 0x1427bf030
  bool bExternalEmittance;
  // src: PC_PDB_2019 0x1427bf030
  bool bHideSecret;
  // src: PC_PDB_2019 0x1427bf030
  bool bNoFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bDismemberment;
  // src: PC_PDB_2019 0x1427bf030
  bool bFacegen;
  // src: PC_PDB_2019 0x1427bf030
  bool SkinTint;
  // src: PC_PDB_2019 0x1427bf030
  bool bHair;
  // src: PC_PDB_2019 0x1427bf030
  bool bTwoSided;
  // src: PC_PDB_2019 0x1427bf030
  bool bTree;
  // src: PC_PDB_2019 0x1427bf030
  bool bBloodEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bUniqueAlphaProperty;
  // src: PC_PDB_2019 0x1427bf030
  bool bEffectLightingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bCastShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bReceiveShadows;
  // src: PC_PDB_2019 0x1427bf030
  bool bDissolveFade;
  // src: PC_PDB_2019 0x1427bf030
  bool bGlowmap;
  // src: PC_PDB_2019 0x1427bf030
  bool bAssumeShadowmask;
  // src: PC_PDB_2019 0x1427bf030
  bool bScreenSpaceReflections;
  // src: PC_PDB_2019 0x1427bf030
  bool bNonOccluder;
  // src: PC_PDB_2019 0x1427bf030
  bool bSkewSpecularAlpha;
  // src: PC_PDB_2019 0x1427bf030
  bool Tessellate;
  // src: PC_PDB_2019 0x1427bf030
  bool bBackLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bSubSurfaceLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bRimLighting;
  // src: PC_PDB_2019 0x1427bf030
  float fSubSurfaceRolloff;
  // src: PC_PDB_2019 0x1427bf030
  float fRimPower;
  // src: PC_PDB_2019 0x1427bf030
  float fBackLightPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bAnisoLighting;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferWrite;
  // src: PC_PDB_2019 0x1427bf030
  bool bZBufferTest;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefraction;
  // src: PC_PDB_2019 0x1427bf030
  float fRefractionPower;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionFalloff;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pLightingFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pLightingUShortControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pLightingColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pEffectFloatControllerA;
  // src: PC_PDB_2019 0x1427bf030
  ControllerArray pEffectColorControllerA;
  // src: PC_PDB_2019 0x1427bf030
  void *pAlphaRefTestController;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallax;
  // src: PC_PDB_2019 0x1427bf030
  bool bParallaxOcclusion;
  // src: PC_PDB_2019 0x1427bf030
  bool bMultiLayerParallax;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionHeightScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxOcclusionMaxPasses;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxLayerThickness;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxRefractionScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerUScale;
  // src: PC_PDB_2019 0x1427bf030
  float fParallaxInnerLayerVScale;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureBias;
  // src: PC_PDB_2019 0x1427bf030
  float fDisplacementTextureScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationPNScale;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationFadeDistance;
  // src: PC_PDB_2019 0x1427bf030
  float fTessellationBaseFactor;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsDominantUVs;
  // src: PC_PDB_2019 0x1427bf030
  bool bTessellationNeedsCrackFreeNormals;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMapping;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingEye;
  // src: PC_PDB_2019 0x1427bf030
  bool bEnvironmentMappingWindow;
  // src: PC_PDB_2019 0x1427bf030
  float fEnvironmentMappingMaskScale;
  // src: PC_PDB_2019 0x1427bf030
  int32_t iSkyTYpe;
  // src: PC_PDB_2019 0x1427bf030
  bool bReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bSilhouetteReflectionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRefractionsEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexUVEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bVertexAlphaDepthEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFoggingEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  bool bRGBFalloffEnabled;
  // src: PC_PDB_2019 0x1427bf030
  ColorA FalloffData;
  // src: PC_PDB_2019 0x1427bf030
  bool bSoftEnabled;
  // src: PC_PDB_2019 0x1427bf030
  float fSoftDepth;
  // src: PC_PDB_2019 0x1427bf030
  Point2 UVoffset;
  // src: PC_PDB_2019 0x1427bf030
  Point2 UVScale;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteColor;
  // src: PC_PDB_2019 0x1427bf030
  bool bGrayscaleToPaletteAlpha;
  // src: PC_PDB_2019 0x1427bf030
  MaterialColor HairTintColor;
  // src: PC_PDB_2019 0x1427bf030
  TextureSet *spTextureSet;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t eClampMode;
};
static_assert(sizeof(LocalBSShaderData) == 480, "shader data size");

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const char *BSShaderDataUtils_DefaultRootMaterialName;
extern const MaterialColor NiColor_BLACK;

void MemoryManager_UpdateInitState(void *, int *);
void *MemoryManager_Allocate(void *, size_t, uint32_t, bool);
TextureSet *BSShaderTextureSet_ctor(void *);
void BSFixedString_ctor(MaterialPath *);
MaterialPath *BSFixedString_ctor_char(MaterialPath *, const char *);
MaterialPath *BSFixedString_operator_assign_2(MaterialPath *destination, MaterialPath *source);
const char *BSFixedString_QString(const MaterialPath *);
void BSFixedString_dtor(MaterialPath *);
void BSFixedString_operator_shl(MaterialPath *, const char *);
uint32_t BSFixedString_QLength(const MaterialPath *);

inline const char *MaterialPath::Text() const { return BSFixedString_QString(this); }

inline uint32_t MaterialPath::Length() const { return BSFixedString_QLength(this); }

// A read cursor over a block of serialized bytes.  src: symbol map (the bound colour and path
// readers' signatures name this type)
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;

  void ReadByte(uint8_t &value) {
    value = *cursor;
    ++cursor;
  }

  // Scalars are stored byte by byte.
  template <class T> void Read(T &value) {
    uint8_t *bytes = reinterpret_cast<uint8_t *>(&value);
    for (size_t index = 0; index < sizeof(T); ++index)
      ReadByte(bytes[index]);
  }

  // A path is a length followed by that many characters; an empty one leaves the destination alone.
  void ReadPath(MaterialPath &path) {
    uint32_t length;
    Read(length);
    if (length != 0) {
      MaterialPath temporary;
      MaterialPath *decoded =
          BSFixedString_ctor_char(&temporary, reinterpret_cast<const char *>(cursor));
      BSFixedString_operator_assign_2(&path, decoded);
      BSFixedString_dtor(&temporary);
      cursor += length;
    }
  }
};

MaterialReader *BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor(MaterialReader *, void *);
MaterialReader *BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString(MaterialReader *, MaterialPath *);

// Reads one texture path and hands it to the texture set.
inline void ReadTexture(MaterialReader *reader, MaterialPath &texName,
                        LocalBSShaderData *shaderData, int32_t slot) {
  reader->ReadPath(texName);
  TextureSet *textures = shaderData->spTextureSet;
  const TextureSetDispatch *dispatch = textures->dispatch;
  const char *text = texName.Text();
  dispatch->unk160(textures, slot, text);
}

// BSShaderData::LoadBinary: fills the material from its binary form; effect materials are type 0, lighting
// materials type 8.
// src: PC_PDB_2019 0x1427bf030
void BSShaderData_LoadBinary(LocalBSShaderData *shaderData, MaterialReader &arStreamer,
                   uint32_t aeShaderType) {
  // src: PC_PDB_2019 0x1427bf030
  MaterialPath texName;
  // src: PC_PDB_2019 0x1427bf030
  uint32_t version = 0;
  BSFixedString_ctor(&texName);
  if (!shaderData->spTextureSet) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void *storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(TextureSet), 0, false);
    TextureSet *textures = storage ? BSShaderTextureSet_ctor(storage) : nullptr;
    TextureSet *oldTextures = shaderData->spTextureSet;
    if (oldTextures != textures) {
      if (textures)
        textures->IncRef();
      shaderData->spTextureSet = textures;
      if (oldTextures)
        oldTextures->DecRef();
    }
  }

  uint32_t signature;
  arStreamer.Read(signature);
  arStreamer.Read(version);
  arStreamer.Read(shaderData->eClampMode);
  arStreamer.Read(shaderData->UVoffset.x);
  arStreamer.Read(shaderData->UVoffset.y);
  arStreamer.Read(shaderData->UVScale.x);
  arStreamer.Read(shaderData->UVScale.y);
  arStreamer.Read(shaderData->fAlpha);
  arStreamer.Read(shaderData->bAlphaBlend);
  arStreamer.Read(shaderData->eAlphaSrcBlendMode);
  arStreamer.Read(shaderData->eAlphaDestBlendMode);
  arStreamer.Read(shaderData->ucAlphaTestRef);
  arStreamer.Read(shaderData->bAlphaTest);
  arStreamer.Read(shaderData->bZBufferWrite);
  arStreamer.Read(shaderData->bZBufferTest);
  arStreamer.Read(shaderData->bScreenSpaceReflections);
  arStreamer.Read(shaderData->bWetnessControl_ScreenSpaceReflections);
  arStreamer.Read(shaderData->bDecal);
  arStreamer.Read(shaderData->bTwoSided);
  arStreamer.Read(shaderData->bNoFade);
  arStreamer.Read(shaderData->bNonOccluder);
  arStreamer.Read(shaderData->bRefraction);
  arStreamer.Read(shaderData->bRefractionFalloff);
  arStreamer.Read(shaderData->fRefractionPower);
  arStreamer.Read(shaderData->bEnvironmentMapping);
  arStreamer.Read(shaderData->fEnvironmentMappingMaskScale);
  arStreamer.Read(shaderData->bGrayscaleToPaletteColor);


  if (aeShaderType == 0) {
    shaderData->bNonOccluder = shaderData->bNonOccluder || !shaderData->bZBufferWrite;
    ReadTexture(&arStreamer, texName, shaderData, 0);
    ReadTexture(&arStreamer, texName, shaderData, 1);
    ReadTexture(&arStreamer, texName, shaderData, 2);
    ReadTexture(&arStreamer, texName, shaderData, 3);
    ReadTexture(&arStreamer, texName, shaderData, 4);
    arStreamer.Read(shaderData->bBloodEnabled);
    arStreamer.Read(shaderData->bEffectLightingEnabled);
    arStreamer.Read(shaderData->bFalloffEnabled);
    arStreamer.Read(shaderData->bRGBFalloffEnabled);
    arStreamer.Read(shaderData->bGrayscaleToPaletteAlpha);
    arStreamer.Read(shaderData->bSoftEnabled);
    arStreamer.Read(shaderData->EmittanceColor.red);
    arStreamer.Read(shaderData->EmittanceColor.green);
    arStreamer.Read(shaderData->EmittanceColor.blue);
    arStreamer.Read(shaderData->fEmittanceColorScale);
    arStreamer.Read(shaderData->FalloffData.red);
    arStreamer.Read(shaderData->FalloffData.green);
    arStreamer.Read(shaderData->FalloffData.blue);
    arStreamer.Read(shaderData->FalloffData.alpha);
    arStreamer.Read(shaderData->fLightingInfluence);
    arStreamer.Read(shaderData->ucEnvmapMinLOD);
    arStreamer.Read(shaderData->fSoftDepth);
  } else if (aeShaderType == 8) {
    ReadTexture(&arStreamer, texName, shaderData, 0);
    ReadTexture(&arStreamer, texName, shaderData, 1);
    ReadTexture(&arStreamer, texName, shaderData, 7);
    ReadTexture(&arStreamer, texName, shaderData, 3);
    ReadTexture(&arStreamer, texName, shaderData, 4);
    ReadTexture(&arStreamer, texName, shaderData, 2);
    ReadTexture(&arStreamer, texName, shaderData, 6);
    ReadTexture(&arStreamer, texName, shaderData, 5);
    ReadTexture(&arStreamer, texName, shaderData, 8);
    arStreamer.Read(shaderData->bEnableEditorAlphaRef);
    arStreamer.Read(shaderData->bRimLighting);
    arStreamer.Read(shaderData->fRimPower);
    arStreamer.Read(shaderData->fBackLightPower);
    arStreamer.Read(shaderData->bSubSurfaceLighting);
    arStreamer.Read(shaderData->fSubSurfaceRolloff);
    arStreamer.Read(shaderData->bSpecularEnabled);
    MaterialReader *section = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor(&arStreamer, &shaderData->SpecularColor);
    section->Read(shaderData->fSpecularMult);
    section->Read(shaderData->fSmoothness);
    section->Read(shaderData->fFresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecPowerScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_SpecMin_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_EnvMapScale_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_FresnelPower_ShaderDataEntry);
    section->Read(shaderData->fWetnessControl_Metalness_ShaderDataEntry);
    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString(&arStreamer, &shaderData->rootMaterialPath);
    if (shaderData->rootMaterialPath.Length() == 0)
      BSFixedString_operator_shl(&shaderData->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName);
    arStreamer.Read(shaderData->bAnisoLighting);
    arStreamer.Read(shaderData->bEmitEnabled);
    if (shaderData->bEmitEnabled) {
      arStreamer.Read(shaderData->EmittanceColor.red);
      arStreamer.Read(shaderData->EmittanceColor.green);
      arStreamer.Read(shaderData->EmittanceColor.blue);
    } else {
      shaderData->EmittanceColor = NiColor_BLACK;
    }
    arStreamer.Read(shaderData->fEmittanceMult);
    arStreamer.Read(shaderData->bModelSpaceNormals);
    arStreamer.Read(shaderData->bExternalEmittance);
    arStreamer.Read(shaderData->bBackLighting);
    arStreamer.Read(shaderData->bReceiveShadows);
    arStreamer.Read(shaderData->bHideSecret);
    arStreamer.Read(shaderData->bCastShadows);
    arStreamer.Read(shaderData->bDissolveFade);
    arStreamer.Read(shaderData->bAssumeShadowmask);
    arStreamer.Read(shaderData->bGlowmap);
    arStreamer.Read(shaderData->bEnvironmentMappingWindow);
    arStreamer.Read(shaderData->bEnvironmentMappingEye);
    arStreamer.Read(shaderData->bHair);
    section = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor(&arStreamer, &shaderData->HairTintColor);
    section->Read(shaderData->bTree);
    section->Read(shaderData->bFacegen);
    section->Read(shaderData->SkinTint);
    section->Read(shaderData->Tessellate);
    section->Read(shaderData->fDisplacementTextureBias);
    section->Read(shaderData->fDisplacementTextureScale);
    section->Read(shaderData->fTessellationPNScale);
    section->Read(shaderData->fTessellationBaseFactor);
    section->Read(shaderData->fTessellationFadeDistance);
    section->Read(shaderData->fLookupScale);
    if (version >= 1) {
      arStreamer.Read(shaderData->bSkewSpecularAlpha);
    }
  }
  BSFixedString_dtor(&texName);
}
}   // namespace ns_BSShaderData_LoadBinary

// @f4 0x1427c0720
namespace ns_BSShaderData_SaveBinary {
struct MaterialColor {
    float red;
    float green;
    float blue;
};

struct MaterialPath {
    const char* text;
};

struct TextureSet {
    const void* const* dispatch;

    const MaterialPath* GetPath(int32_t index) const
    {
        typedef const MaterialPath* (*GetTexturePath)(const TextureSet*, int32_t);
        return reinterpret_cast<GetTexturePath>(dispatch[40])(this, index);
    }

};

struct Material {
    const void* dispatch;
    bool specularEnabled;
    MaterialColor specularColor;
    float specularMult;
    MaterialColor emissiveColor;
    float baseColorScale;
    float lightingInfluence;
    uint8_t envmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessScreenSpaceReflections;
    MaterialPath rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscalePaletteScale;
    bool emittanceEnabled;
    std::aligned_storage<0xb, 1>::type materialState6d;
    bool alphaBlend;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    std::aligned_storage<0x7, 1>::type materialState85;
    uint8_t alphaTestReference;
    bool enableEditorAlphaRef;
    std::aligned_storage<0x2, 1>::type materialState8e;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    std::aligned_storage<1, 1>::type materialState95;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bloodEnabled;
    std::aligned_storage<1, 1>::type materialState9c;
    bool effectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowmap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    std::aligned_storage<0x8b, 1>::type materialStatec1;
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    std::aligned_storage<0xb, 1>::type materialState184;
    bool falloffEnabled;
    bool falloffColorEnabled;
    float falloffStartAngle;
    float falloffStopAngle;
    float falloffStartOpacity;
    float falloffStopOpacity;
    bool softEnabled;
    float softDepth;
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    bool grayscaleToPaletteAlpha;
    MaterialColor hairTintColor;
    TextureSet* textures;
    uint32_t uvTiling;
};

extern const char* BSShaderDataUtils_DefaultRootMaterialName;
void BSFixedString_ctor(MaterialPath*);
const char* BSFixedString_QString(const MaterialPath*);
void BSFixedString_dtor(MaterialPath*);
void BSFixedString_operator_shl(MaterialPath*, const char*);
uint32_t BSFixedString_QLength(const MaterialPath*);

struct MaterialWriter {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* cursor;

    template<class T> void Write(T value) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&value);
        for (size_t i = 0; i < sizeof(T); ++i) {
            *cursor = *source++;
            ++cursor;
        }
    }

    MaterialWriter& operator<<(MaterialColor color) {
        const uint8_t* source = reinterpret_cast<const uint8_t*>(&color);
        for (size_t i = 0; i < sizeof(color); ++i) {
            *cursor = *source++;
            ++cursor;
        }
        return *this;
    }

    template<class T> MaterialWriter& operator<<(const T& field) {
        Write(field);
        return *this;
    }

    void WritePath(const MaterialPath& path) {
        uint32_t length = BSFixedString_QLength(&path) + 1;
        const char* text = BSFixedString_QString(&path);
        Write(length);
        for (uint32_t i = 0; i < length; ++i) {
            *cursor = *text++;
            ++cursor;
        }
    }
};

extern void BSFixedString_operator_assign(MaterialPath*, const MaterialPath*);
extern MaterialWriter* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(MaterialWriter*, const MaterialPath*);
extern bool operator_eq_BSFixedString_char(const MaterialPath*, const char*);
extern const MaterialPath* BSFixedString_QEmptyString();

inline void RelativePath(MaterialPath& output, const MaterialPath* path) {
    BSFixedString_ctor(&output);
    if (BSFixedString_QLength(path) && (*BSFixedString_QString(path) == '\\' || *BSFixedString_QString(path) == '/'))
        BSFixedString_operator_shl(&output, BSFixedString_QString(path) + 1);
    else
        BSFixedString_operator_assign(&output, path);
}

void BSShaderData_SaveBinary(Material* material, MaterialWriter* writer, uint32_t shaderType)
{
    writer->Write('B');
    writer->Write('G');
    if (shaderType == 0)
        writer->Write('E');
    else
        writer->Write('S');
    writer->Write('M');
    writer->Write(uint32_t(2));
    writer->Write(material->uvTiling);
    writer->Write(material->uOffset);
    writer->Write(material->vOffset);
    writer->Write(material->uScale);
    writer->Write(material->vScale);
    writer->Write(material->alpha);
    writer->Write(material->alphaBlend);
    writer->Write(material->sourceBlend);
    writer->Write(material->destinationBlend);
    writer->Write(material->alphaTestReference);
    writer->Write(material->alphaTest);
    writer->Write(material->zBufferWrite);
    writer->Write(material->zBufferTest);
    writer->Write(material->screenSpaceReflections);
    writer->Write(material->wetnessScreenSpaceReflections);
    writer->Write(material->decal);
    writer->Write(material->twoSided);
    writer->Write(material->decalNoFade);
    writer->Write(material->nonOccluder);
    writer->Write(material->refraction);
    writer->Write(material->refractionFalloff);
    writer->Write(material->refractionPower);
    writer->Write(material->environmentMapping);
    writer->Write(material->environmentMappingMaskScale);
    writer->Write(material->grayscaleToPaletteColor);

    MaterialPath path;
    BSFixedString_ctor(&path);
    if (shaderType == 0) {
        {
            MaterialPath environment;
            MaterialPath grayscale;
            MaterialPath glow;
            MaterialPath normal;
            MaterialPath diffuse;
            TextureSet* textures = material->textures;
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            writer->WritePath(diffuse);
            writer->WritePath(normal);
            writer->WritePath(glow);
            writer->WritePath(grayscale);
            writer->WritePath(environment);
            BSFixedString_dtor(&diffuse);
            BSFixedString_dtor(&normal);
            BSFixedString_dtor(&glow);
            BSFixedString_dtor(&grayscale);
            BSFixedString_dtor(&environment);
        }
        writer->Write(material->bloodEnabled);
        writer->Write(material->effectLightingEnabled);
        writer->Write(material->falloffEnabled);
        writer->Write(material->falloffColorEnabled);
        writer->Write(material->grayscaleToPaletteAlpha);
        writer->Write(material->softEnabled);
        writer->Write(material->emissiveColor.red);
        writer->Write(material->emissiveColor.green);
        writer->Write(material->emissiveColor.blue);
        writer->Write(material->baseColorScale);
        writer->Write(material->falloffStartAngle);
        writer->Write(material->falloffStopAngle);
        writer->Write(material->falloffStartOpacity);
        writer->Write(material->falloffStopOpacity);
        writer->Write(material->lightingInfluence);
        writer->Write(material->envmapMinLOD);
        writer->Write(material->softDepth);
    } else if (shaderType == 8) {
        {
            MaterialPath displacement;
            MaterialPath flow;
            MaterialPath innerLayer;
            MaterialPath glow;
            MaterialPath environment;
            MaterialPath grayscale;
            MaterialPath smoothSpec;
            MaterialPath normal;
            MaterialPath diffuse;
            TextureSet* textures = material->textures;
            RelativePath(displacement, textures->GetPath(8));
            RelativePath(flow, textures->GetPath(5));
            RelativePath(innerLayer, textures->GetPath(6));
            RelativePath(glow, textures->GetPath(2));
            RelativePath(environment, textures->GetPath(4));
            RelativePath(grayscale, textures->GetPath(3));
            RelativePath(smoothSpec, textures->GetPath(7));
            RelativePath(normal, textures->GetPath(1));
            RelativePath(diffuse, textures->GetPath(0));
            MaterialWriter* output = writer;
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &diffuse);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &normal);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &smoothSpec);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &grayscale);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &environment);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &glow);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &innerLayer);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &flow);
            output = BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(output, &displacement);
            BSFixedString_dtor(&diffuse);
            BSFixedString_dtor(&normal);
            BSFixedString_dtor(&smoothSpec);
            BSFixedString_dtor(&grayscale);
            BSFixedString_dtor(&environment);
            BSFixedString_dtor(&glow);
            BSFixedString_dtor(&innerLayer);
            BSFixedString_dtor(&flow);
            BSFixedString_dtor(&displacement);
        }
        *writer << material->enableEditorAlphaRef
                << material->rimLighting
                << material->rimPower
                << material->backLightPower
                << material->subsurfaceLighting
                << material->subsurfaceLightingRolloff
                << material->specularEnabled
                << material->specularColor;
        writer->Write(material->specularMult);
        writer->Write(material->smoothness);
        writer->Write(material->fresnelPower);
        writer->Write(material->wetnessControlSpecScale);
        writer->Write(material->wetnessControlSpecPowerScale);
        writer->Write(material->wetnessControlSpecMin);
        writer->Write(material->wetnessControlEnvMapScale);
        writer->Write(material->wetnessControlFresnelPower);
        writer->Write(material->wetnessControlMetalness);
        if (operator_eq_BSFixedString_char(&material->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName))
            BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(writer, BSFixedString_QEmptyString());
        else
            BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString(writer, &material->rootMaterialPath);
        writer->Write(material->anisoLighting);
        writer->Write(material->emittanceEnabled);
        if (material->emittanceEnabled) {
            writer->Write(material->emissiveColor.red);
            writer->Write(material->emissiveColor.green);
            writer->Write(material->emissiveColor.blue);
        }
        *writer << material->emittanceMult
                << material->modelSpaceNormals
                << material->externalEmittance
                << material->backLighting
                << material->receiveShadows
                << material->hideSecret
                << material->castShadows
                << material->dissolveFade
                << material->assumeShadowmask
                << material->glowmap
                << material->environmentMappingWindow
                << material->environmentMappingEye
                << material->hair
                << material->hairTintColor;
        writer->Write(material->tree);
        writer->Write(material->facegen);
        writer->Write(material->skinTint);
        writer->Write(material->tessellate);
        writer->Write(material->displacementTextureBias);
        writer->Write(material->displacementTextureScale);
        writer->Write(material->tessellationPNScale);
        writer->Write(material->tessellationBaseFactor);
        writer->Write(material->tessellationFadeDistance);
        writer->Write(material->grayscalePaletteScale);
        writer->Write(material->skewSpecularAlpha);
    }
    BSFixedString_dtor(&path);
}
}   // namespace ns_BSShaderData_SaveBinary

// @f4 0x1427c1fc0
namespace ns_BSShaderData_LoadFromJSONStream {
struct TempA
{
    char data[0x30];
};

struct TempB
{
    char data[0xc0];
};

TempA* Json_Value_ctor_ValueType(TempA* self, void* arg) throw();
void Json_Value_dtor(TempA* self) throw();
TempB* Json_Reader_ctor(TempB* self) throw();
void Json_Reader_dtor(TempB* self) throw();
bool Json_Reader_parse_jsoncpp(TempB* b, const char* s, const char* t, TempA* a, bool flag) throw();
bool BSShaderData_LoadFromJSON(void* self, TempA* a, uint32_t n) throw();

extern char* (*imp_strrchr)(const char*, int);

bool BSShaderData_LoadFromJSONStream(void* self, const char* path, uint32_t n)
{
    bool result = false;
    TempA a;
    Json_Value_ctor_ValueType(&a, 0);
    TempB b;
    Json_Reader_ctor(&b);
    const char* p = imp_strrchr(path, 0x7d);
    if (p) {
        if (Json_Reader_parse_jsoncpp(&b, path, p + 1, &a, result)) {
            result = BSShaderData_LoadFromJSON(self, &a, n);
        }
    }
    Json_Reader_dtor(&b);
    Json_Value_dtor(&a);
    return result;
}
}   // namespace ns_BSShaderData_LoadFromJSONStream

// @f4 0x1427c2080
namespace ns_BSShaderData_LoadFromJSON {
struct JsonValue {
    JsonValue() {}
    JsonValue(const JsonValue& other);
    JsonValue Json_Value_get_char(const char* key, const JsonValue& fallback) const;
    JsonValue& Json_Value_operator_assign(JsonValue value);

    uint64_t payload;
    uint32_t type : 8;
    uint32_t ownsString : 1;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

static_assert(sizeof(JsonValue) == 40, "JSON value layout");
static_assert(offsetof(JsonValue, comments) == 16, "JSON comments offset");
static_assert(offsetof(JsonValue, startOffset) == 24, "JSON start offset");
static_assert(offsetof(JsonValue, endOffset) == 32, "JSON end offset");

struct MaterialColor {
    float red;
    float green;
    float blue;
};

struct StringPoolEntry;
struct MaterialPath {
    StringPoolEntry* entry;
};

struct BSTextureSet;
struct TextureSetDispatch {
    const void* slot0;
    void (*deleteThis)(BSTextureSet*);
    const void* slots2To40[39];
    const char* (*getPath)(const BSTextureSet*, int32_t);
};
static_assert(offsetof(TextureSetDispatch, getPath) == 0x148, "texture path getter");

struct BSTextureSet {
    const TextureSetDispatch* dispatch;
    long referenceCount;

    const char* GetPath(int32_t index) const { return dispatch->getPath(this, index); }
    void Retain() { uint32_t newRefCount = _InterlockedIncrement(&referenceCount); (void)newRefCount; }
    void Release() {
        uint32_t newRefCount = _InterlockedDecrement(&referenceCount);
        if (newRefCount == 0)
            dispatch->deleteThis(this);
    }
};

// src: the concrete constructor initializes ten pooled paths after the base.
struct BSShaderTextureSet : BSTextureSet { MaterialPath paths[10]; };
static_assert(sizeof(BSShaderTextureSet) == 0x60, "shader texture set size");

namespace EffectTexture {
    enum Slot { Base, Grayscale, Environment, Normal, EnvironmentMask };
}
namespace LightingTexture {
    enum Slot { Diffuse, Normal, Glow, Grayscale, Environment, Wrinkles,
                InnerLayer, SmoothSpecular, Displacement };
}

struct Material {
    const void* dispatch;
    bool specularEnabled;
    MaterialColor specularColor;
    float specularMult;
    MaterialColor emissiveColor;
    float baseColorScale;
    float lightingInfluence;
    uint8_t envmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessScreenSpaceReflections;
    MaterialPath rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscalePaletteScale;
    bool emittanceEnabled;
    std::aligned_storage<0xb, 1>::type materialState6d;
    bool alphaBlend;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    std::aligned_storage<0x7, 1>::type materialState85;
    uint8_t alphaTestReference;
    bool enableEditorAlphaRef;
    std::aligned_storage<0x2, 1>::type materialState8e;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    std::aligned_storage<0x1, 1>::type materialState95;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bloodEnabled;
    std::aligned_storage<0x1, 1>::type materialState9c;
    bool effectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowmap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    std::aligned_storage<0xa3, 1>::type materialStatec1;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    std::aligned_storage<0xb, 1>::type materialState184;
    bool falloffEnabled;
    bool falloffColorEnabled;
    float falloffStartAngle;
    float falloffStopAngle;
    float falloffStartOpacity;
    float falloffStopOpacity;
    bool softEnabled;
    float softDepth;
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    bool grayscaleToPaletteAlpha;
    MaterialColor hairTintColor;
    BSTextureSet* textures;
    uint32_t uvTiling;
};

struct MemoryManager;
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" const MaterialColor NiColor_BLACK;
const float degreesToRadians = 0.01745329252f;
extern "C" const char* TILE_U_JSON_NAME;
extern "C" const char* TILE_V_JSON_NAME;
extern "C" const char* U_OFFSET_JSON_NAME;
extern "C" const char* V_OFFSET_JSON_NAME;
extern "C" const char* U_SCALE_JSON_NAME;
extern "C" const char* V_SCALE_JSON_NAME;
extern "C" const char* ALPHA_JSON_NAME;
extern "C" const char* ALPHA_BLEND_MODE_JSON_NAME;
extern "C" const char* BLEND_MODE_NONE;
extern "C" const char* BLEND_MODE_STANDARD;
extern "C" const char* BLEND_MODE_ADDITIVE;
extern "C" const char* BLEND_MODE_MULTIPLICATIVE;
extern "C" const char* ALPHA_TEST_REF_JSON_NAME;
extern "C" const char* ALPHA_TEST_JSON_NAME;
extern "C" const char* ZBUFFER_WRITE_JSON_NAME;
extern "C" const char* ZBUFFER_TEST_JSON_NAME;
extern "C" const char* SCREENSPACEREFLECTION_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME;
extern "C" const char* DECAL_JSON_NAME;
extern "C" const char* TWO_SIDED_JSON_NAME;
extern "C" const char* DECAL_NO_FADE_JSON_NAME;
extern "C" const char* NONOCCLUDER_JSON_NAME;
extern "C" const char* SKEW_SPECULAR_ALPHA_JSON_NAME;
extern "C" const char* REFRACTION_JSON_NAME;
extern "C" const char* REFRACTION_FALLOFF_JSON_NAME;
extern "C" const char* REFRACTION_POWER_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME;
extern "C" const char* GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME;
extern "C" const char* BASE_TEXTURE_JSON_NAME;
extern "C" const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern "C" const char* GRAYSCALE_TEXTURE_JSON_NAME_ALT;
extern "C" const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern "C" const char* NORMAL_TEXTURE_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern "C" const char* BLOOD_ENABLED_JSON_NAME;
extern "C" const char* EFFECT_LIGHTING_ENABLED_JSON_NAME;
extern "C" const char* FALLOFF_ENABLED_JSON_NAME;
extern "C" const char* FALLOFF_COLOR_JSON_NAME;
extern "C" const char* GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME;
extern "C" const char* SOFT_ENABLED_JSON_NAME;
extern "C" const char* BASE_COLOR_JSON_NAME;
extern "C" const char* BASE_COLOR_JSON_NAME_ALT;
extern "C" const char* BASE_COLOR_SCALE_JSON_NAME;
extern "C" const char* FALLOFF_START_ANGLE_JSON_NAME;
extern "C" const char* FALLOFF_STOP_ANGLE_JSON_NAME;
extern "C" const char* FALLOFF_START_OPACITY_JSON_NAME;
extern "C" const char* FALLOFF_STOP_OPACITY_JSON_NAME;
extern "C" const char* LIGHTING_INFLUENCE_JSON_NAME;
extern "C" const char* ENVMAP_MIN_LOD_JSON_NAME;
extern "C" const char* SOFT_DEPTH_JSON_NAME;
extern "C" const char* DIFFUSE_TEXTURE_JSON_NAME;
extern "C" const char* SMOOTHSPEC_TEXTURE_JSON_NAME;
extern "C" const char* GLOW_TEXTURE_JSON_NAME;
extern "C" const char* INNER_LAYER_TEXTURE_JSON_NAME;
extern "C" const char* WRINKLES_TEXTURE_JSON_NAME;
extern "C" const char* DISPLACEMENT_TEXTURE_JSON_NAME;
extern "C" const char* ENABLE_EDITOR_ALPHA_REF_JSON_NAME;
extern "C" const char* RIM_LIGHTING_JSON_NAME;
extern "C" const char* RIM_POWER_JSON_NAME;
extern "C" const char* BACK_LIGHT_POWER_JSON_NAME;
extern "C" const char* SUBSURFACE_LIGHTING_JSON_NAME;
extern "C" const char* SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME;
extern "C" const char* SPECULAR_ENABLED_JSON_NAME;
extern "C" const char* SPECULAR_COLOR_JSON_NAME;
extern "C" const char* SPECULAR_MULT_JSON_NAME;
extern "C" const char* SMOOTHNESS_JSON_NAME;
extern "C" const char* FRESNEL_POWER_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SPEC_SCALE_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_SPEC_MIN_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME;
extern "C" const char* WETNESS_CONTROL_METALNESS_JSON_NAME;
extern "C" const char* ROOT_MATERIAL_PATH_JSON_NAME;
extern "C" const char* BSShaderDataUtils_DefaultRootMaterialName;
extern "C" const char* ANISO_LIGHTING_JSON_NAME;
extern "C" const char* EMIT_ENABLED_JSON_NAME;
extern "C" const char* EMIT_COLOR_JSON_NAME;
extern "C" const char* EMITTANCE_MULT_JSON_NAME;
extern "C" const char* MODEL_SPACE_NORMALS_JSON_NAME;
extern "C" const char* EXTERNAL_EMITTANCE_JSON_NAME;
extern "C" const char* BACK_LIGHTING_JSON_NAME;
extern "C" const char* RECEIVE_SHADOWS_JSON_NAME;
extern "C" const char* HIDE_SECRET_JSON_NAME;
extern "C" const char* CAST_SHADOWS_JSON_NAME;
extern "C" const char* DISSOLVE_FADE_JSON_NAME;
extern "C" const char* ASSUME_SHADOWMASK_JSON_NAME;
extern "C" const char* GLOWMAP_JSON_NAME;
extern "C" const char* PARALLAX_TYPE_JSON_NAME;
extern "C" const char* PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME;
extern "C" const char* PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME;
extern "C" const char* PARALLAX_INNER_LAYER_USCALE_JSON_NAME;
extern "C" const char* PARALLAX_INNER_LAYER_VSCALE_JSON_NAME;
extern "C" const char* PARALLAX_REFRACTION_SCALE_JSON_NAME;
extern "C" const char* PARALLAX_LAYER_THICKNESS_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_WINDOW_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_EYE_JSON_NAME;
extern "C" const char* ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME;
extern "C" const char* HAIR_JSON_NAME;
extern "C" const char* HAIR_TINT_COLOR_JSON_NAME;
extern "C" const char* TREE_JSON_NAME;
extern "C" const char* FACEGEN_JSON_NAME;
extern "C" const char* SKINTINT_JSON_NAME;
extern "C" const char* TESSELLATE_JSON_NAME;
extern "C" const char* DISPLACEMENT_BIAS_JSON_NAME;
extern "C" const char* DISPLACEMENT_SCALE_JSON_NAME;
extern "C" const char* TESSELLATION_PNSCALE_JSON_NAME;
extern "C" const char* TESSELLATION_BASEFACTOR_JSON_NAME;
extern "C" const char* TESSELLATION_FADEDISTANCE_JSON_NAME;
extern "C" const char* TESSELLATION_DOMINANTUV_JSON_NAME;
extern "C" const char* TESSELLATION_NORMALS_JSON_NAME;
extern "C" const char* GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BSShaderTextureSet* BSShaderTextureSet_ctor(void* storage);
void LoadJSONTexture(const char* property, int32_t index, JsonValue* properties, BSTextureSet* textures);
void ParseColor(const char* text, MaterialColor* color);

JsonValue* Json_Value_ctor_ValueType(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_bool(JsonValue* value, bool fallback);
JsonValue* Json_Value_ctor_int(JsonValue* value, int32_t fallback);
JsonValue* Json_Value_ctor_double(JsonValue* value, double fallback);
JsonValue* Json_Value_ctor_char_jsoncpp_2(JsonValue* value, const char* fallback);


JsonValue* Json_Value_operator_index_char_jsoncpp(JsonValue* value, const char* key);
void Json_Value_dtor(JsonValue* value);
bool Json_Value_isMember_jsoncpp_2(JsonValue* value, const char* key);
bool Json_Value_asBool(const JsonValue* value);
float Json_Value_asFloat(const JsonValue* value);
uint32_t Json_Value_asInt(const JsonValue* value);
const char* Json_Value_asCString(const JsonValue* value);

MaterialPath* BSFixedString_ctor_char(MaterialPath* path, const char* text);
MaterialPath* BSFixedString_operator_assign_2(MaterialPath* destination, MaterialPath* source);
void BSFixedString_dtor(MaterialPath* path);
uint32_t BSFixedString_QLength(const MaterialPath* path);
void BSFixedString_operator_shl(MaterialPath* path, const char* text);

inline void BuildFallback(JsonValue& value, bool fallback) { Json_Value_ctor_bool(&value, fallback); }
inline void BuildFallback(JsonValue& value, int32_t fallback) { Json_Value_ctor_int(&value, fallback); }
inline void BuildFallback(JsonValue& value, double fallback) { Json_Value_ctor_double(&value, fallback); }
inline void BuildFallback(JsonValue& value, const char* fallback) { Json_Value_ctor_char_jsoncpp_2(&value, fallback); }

template <class T>
inline void ReadMaterialProperty(JsonValue* properties, JsonValue& current, const char* const& key, T fallback)
{
    JsonValue defaultValue;
    BuildFallback(defaultValue, fallback);
    current.Json_Value_operator_assign(properties->Json_Value_get_char(key, defaultValue));
    Json_Value_dtor(&defaultValue);
}

inline bool ReadToggle(JsonValue* properties, JsonValue& current, const char* const& key, bool fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asBool(&current);
}

inline float ReadFloat(JsonValue* properties, JsonValue& current, const char* const& key, double fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asFloat(&current);
}

inline uint32_t ReadInteger(JsonValue* properties, JsonValue& current, const char* const& key, int32_t fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asInt(&current);
}

inline const char* ReadText(JsonValue* properties, JsonValue& current, const char* const& key, const char* fallback)
{
    ReadMaterialProperty(properties, current, key, fallback);
    return Json_Value_asCString(&current);
}

inline bool HasTexture(BSTextureSet* textures, int32_t index)
{
    const char* path = textures->GetPath(index);
    return path && *path;
}

// src: JSON property reads for the lighting and effect material branches.
bool BSShaderData_LoadFromJSON(Material* material, JsonValue* properties, int32_t materialType)
{
    JsonValue empty;
    JsonValue current;
    Json_Value_ctor_ValueType(&empty, 0);
    Json_Value_ctor_ValueType(&current, 0);

    if (!material->textures) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSShaderTextureSet), 0, false);
        BSTextureSet* textureSet = storage ? BSShaderTextureSet_ctor(storage) : nullptr;
        BSTextureSet* previous = material->textures;
        if (previous != textureSet) {
            if (textureSet)
                textureSet->Retain();
            material->textures = textureSet;
            if (previous)
                previous->Release();
        }
    }

    const bool tileU = ReadToggle(properties, current, TILE_U_JSON_NAME, true);
    const bool tileV = ReadToggle(properties, current, TILE_V_JSON_NAME, true);
    if (tileU)
        material->uvTiling = (tileV ? 1u : 0u) + 2;
    else
        material->uvTiling = tileV ? 1u : 0u;

    if (Json_Value_isMember_jsoncpp_2(properties, U_OFFSET_JSON_NAME))
        material->uOffset = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(properties, U_OFFSET_JSON_NAME));
    if (Json_Value_isMember_jsoncpp_2(properties, V_OFFSET_JSON_NAME))
        material->vOffset = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(properties, V_OFFSET_JSON_NAME));
    if (Json_Value_isMember_jsoncpp_2(properties, U_SCALE_JSON_NAME))
        material->uScale = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(properties, U_SCALE_JSON_NAME));
    if (Json_Value_isMember_jsoncpp_2(properties, V_SCALE_JSON_NAME))
        material->vScale = Json_Value_asFloat(Json_Value_operator_index_char_jsoncpp(properties, V_SCALE_JSON_NAME));

    material->alpha = ReadFloat(properties, current, ALPHA_JSON_NAME, 1.0);
    const char* blendMode = ReadText(properties, current, ALPHA_BLEND_MODE_JSON_NAME, BLEND_MODE_NONE);
    material->alphaBlend = blendMode && *blendMode && _stricmp(blendMode, BLEND_MODE_NONE) != 0;
    if (_stricmp(blendMode, BLEND_MODE_STANDARD) == 0) {
        material->sourceBlend = 6;
        material->destinationBlend = 7;
    } else if (_stricmp(blendMode, BLEND_MODE_ADDITIVE) == 0) {
        material->sourceBlend = 6;
        material->destinationBlend = 0;
    } else if (_stricmp(blendMode, BLEND_MODE_MULTIPLICATIVE) == 0) {
        material->sourceBlend = 4;
        material->destinationBlend = 1;
    }

    material->alphaTestReference = static_cast<uint8_t>(ReadInteger(properties, current, ALPHA_TEST_REF_JSON_NAME, 128));
    material->alphaTest = ReadToggle(properties, current, ALPHA_TEST_JSON_NAME, false);
    material->zBufferWrite = ReadToggle(properties, current, ZBUFFER_WRITE_JSON_NAME, true);
    material->zBufferTest = ReadToggle(properties, current, ZBUFFER_TEST_JSON_NAME, true);
    material->screenSpaceReflections = ReadToggle(properties, current, SCREENSPACEREFLECTION_JSON_NAME, false);
    material->wetnessScreenSpaceReflections = ReadToggle(properties, current, WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME, false);
    material->decal = ReadToggle(properties, current, DECAL_JSON_NAME, false);
    material->twoSided = ReadToggle(properties, current, TWO_SIDED_JSON_NAME, false);
    material->decalNoFade = ReadToggle(properties, current, DECAL_NO_FADE_JSON_NAME, false);
    material->nonOccluder = ReadToggle(properties, current, NONOCCLUDER_JSON_NAME, false);
    material->skewSpecularAlpha = ReadToggle(properties, current, SKEW_SPECULAR_ALPHA_JSON_NAME, false);
    material->refraction = ReadToggle(properties, current, REFRACTION_JSON_NAME, false);
    material->refractionFalloff = ReadToggle(properties, current, REFRACTION_FALLOFF_JSON_NAME, false);
    material->refractionPower = ReadFloat(properties, current, REFRACTION_POWER_JSON_NAME, 0.0);
    material->environmentMapping = ReadToggle(properties, current, ENVIRONMENT_MAPPING_JSON_NAME, false);
    material->environmentMappingMaskScale = ReadFloat(properties, current, ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME, 1.0);
    material->grayscaleToPaletteColor = ReadToggle(properties, current, GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME, false);

    if (materialType == 0) {
        material->nonOccluder = material->nonOccluder || !material->zBufferWrite;
        LoadJSONTexture(BASE_TEXTURE_JSON_NAME, EffectTexture::Base, properties, material->textures);
        if (Json_Value_isMember_jsoncpp_2(properties, GRAYSCALE_TEXTURE_JSON_NAME))
            LoadJSONTexture(GRAYSCALE_TEXTURE_JSON_NAME, EffectTexture::Grayscale, properties, material->textures);
        else
            LoadJSONTexture(GRAYSCALE_TEXTURE_JSON_NAME_ALT, EffectTexture::Grayscale, properties, material->textures);
        LoadJSONTexture(ENVIRONMENT_MAP_TEXTURE_JSON_NAME, EffectTexture::Environment, properties, material->textures);
        if (HasTexture(material->textures, EffectTexture::Environment))
            material->environmentMapping = true;
        LoadJSONTexture(NORMAL_TEXTURE_JSON_NAME, EffectTexture::Normal, properties, material->textures);
        LoadJSONTexture(ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME, EffectTexture::EnvironmentMask, properties, material->textures);

        material->bloodEnabled = ReadToggle(properties, current, BLOOD_ENABLED_JSON_NAME, false);
        material->effectLightingEnabled = ReadToggle(properties, current, EFFECT_LIGHTING_ENABLED_JSON_NAME, false);
        material->falloffEnabled = ReadToggle(properties, current, FALLOFF_ENABLED_JSON_NAME, false);
        material->falloffColorEnabled = ReadToggle(properties, current, FALLOFF_COLOR_JSON_NAME, false);
        material->grayscaleToPaletteAlpha = ReadToggle(properties, current, GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME, false);
        material->softEnabled = ReadToggle(properties, current, SOFT_ENABLED_JSON_NAME, false);
        if (Json_Value_isMember_jsoncpp_2(properties, BASE_COLOR_JSON_NAME))
            ReadMaterialProperty(properties, current, BASE_COLOR_JSON_NAME, "#ffffff");
        else
            ReadMaterialProperty(properties, current, BASE_COLOR_JSON_NAME_ALT, "#ffffff");
        ParseColor(Json_Value_asCString(&current), &material->emissiveColor);
        material->baseColorScale = ReadFloat(properties, current, BASE_COLOR_SCALE_JSON_NAME, 1.0);
        material->falloffStartAngle = cosf(ReadFloat(properties, current, FALLOFF_START_ANGLE_JSON_NAME, 0.0) * degreesToRadians);
        material->falloffStopAngle = cosf(ReadFloat(properties, current, FALLOFF_STOP_ANGLE_JSON_NAME, 0.0) * degreesToRadians);
        material->falloffStartOpacity = ReadFloat(properties, current, FALLOFF_START_OPACITY_JSON_NAME, 0.0);
        material->falloffStopOpacity = ReadFloat(properties, current, FALLOFF_STOP_OPACITY_JSON_NAME, 0.0);
        material->lightingInfluence = ReadFloat(properties, current, LIGHTING_INFLUENCE_JSON_NAME, 0.0);
        material->envmapMinLOD = static_cast<uint8_t>(ReadInteger(properties, current, ENVMAP_MIN_LOD_JSON_NAME, 0));
        material->softDepth = ReadFloat(properties, current, SOFT_DEPTH_JSON_NAME, 0.0);
    } else if (materialType == 8) {
        LoadJSONTexture(DIFFUSE_TEXTURE_JSON_NAME, LightingTexture::Diffuse, properties, material->textures);
        LoadJSONTexture(NORMAL_TEXTURE_JSON_NAME, LightingTexture::Normal, properties, material->textures);
        LoadJSONTexture(SMOOTHSPEC_TEXTURE_JSON_NAME, LightingTexture::SmoothSpecular, properties, material->textures);
        LoadJSONTexture(GRAYSCALE_TEXTURE_JSON_NAME, LightingTexture::Grayscale, properties, material->textures);
        LoadJSONTexture(ENVIRONMENT_MAP_TEXTURE_JSON_NAME, LightingTexture::Environment, properties, material->textures);
        LoadJSONTexture(GLOW_TEXTURE_JSON_NAME, LightingTexture::Glow, properties, material->textures);
        LoadJSONTexture(INNER_LAYER_TEXTURE_JSON_NAME, LightingTexture::InnerLayer, properties, material->textures);
        LoadJSONTexture(WRINKLES_TEXTURE_JSON_NAME, LightingTexture::Wrinkles, properties, material->textures);
        LoadJSONTexture(DISPLACEMENT_TEXTURE_JSON_NAME, LightingTexture::Displacement, properties, material->textures);

        material->enableEditorAlphaRef = ReadToggle(properties, current, ENABLE_EDITOR_ALPHA_REF_JSON_NAME, false);
        material->rimLighting = ReadToggle(properties, current, RIM_LIGHTING_JSON_NAME, false);
        material->rimPower = ReadFloat(properties, current, RIM_POWER_JSON_NAME, 2.0);
        material->backLightPower = ReadFloat(properties, current, BACK_LIGHT_POWER_JSON_NAME, 0.0);
        material->subsurfaceLighting = ReadToggle(properties, current, SUBSURFACE_LIGHTING_JSON_NAME, false);
        material->subsurfaceLightingRolloff = ReadFloat(properties, current, SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME, 0.30000001192092896);
        material->specularEnabled = ReadToggle(properties, current, SPECULAR_ENABLED_JSON_NAME, true);
        ParseColor(ReadText(properties, current, SPECULAR_COLOR_JSON_NAME, "#ffffff"), &material->specularColor);
        material->specularMult = ReadFloat(properties, current, SPECULAR_MULT_JSON_NAME, 80.0);
        material->smoothness = ReadFloat(properties, current, SMOOTHNESS_JSON_NAME, 1.0);
        material->fresnelPower = ReadFloat(properties, current, FRESNEL_POWER_JSON_NAME, 5.0);
        material->wetnessControlSpecScale = ReadFloat(properties, current, WETNESS_CONTROL_SPEC_SCALE_JSON_NAME, -1.0);
        material->wetnessControlSpecPowerScale = ReadFloat(properties, current, WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME, -1.0);
        material->wetnessControlSpecMin = ReadFloat(properties, current, WETNESS_CONTROL_SPEC_MIN_JSON_NAME, -1.0);
        material->wetnessControlEnvMapScale = ReadFloat(properties, current, WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME, -1.0);
        material->wetnessControlFresnelPower = ReadFloat(properties, current, WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME, -1.0);
        material->wetnessControlMetalness = ReadFloat(properties, current, WETNESS_CONTROL_METALNESS_JSON_NAME, -1.0);
        MaterialPath rootPath;
        MaterialPath* loadedPath = BSFixedString_ctor_char(&rootPath, ReadText(properties, current, ROOT_MATERIAL_PATH_JSON_NAME, ""));
        BSFixedString_operator_assign_2(&material->rootMaterialPath, loadedPath);
        BSFixedString_dtor(&rootPath);
        if (BSFixedString_QLength(&material->rootMaterialPath) == 0)
            BSFixedString_operator_shl(&material->rootMaterialPath, BSShaderDataUtils_DefaultRootMaterialName);
        material->anisoLighting = ReadToggle(properties, current, ANISO_LIGHTING_JSON_NAME, false);
        material->emittanceEnabled = ReadToggle(properties, current, EMIT_ENABLED_JSON_NAME, false);
        if (material->emittanceEnabled)
            ParseColor(ReadText(properties, current, EMIT_COLOR_JSON_NAME, "#ffffff"), &material->emissiveColor);
        else
            material->emissiveColor = NiColor_BLACK;
        material->emittanceMult = ReadFloat(properties, current, EMITTANCE_MULT_JSON_NAME, 1.0);
        material->modelSpaceNormals = ReadToggle(properties, current, MODEL_SPACE_NORMALS_JSON_NAME, false);
        material->externalEmittance = ReadToggle(properties, current, EXTERNAL_EMITTANCE_JSON_NAME, false);
        material->backLighting = ReadToggle(properties, current, BACK_LIGHTING_JSON_NAME, false);
        material->receiveShadows = ReadToggle(properties, current, RECEIVE_SHADOWS_JSON_NAME, false);
        material->hideSecret = ReadToggle(properties, current, HIDE_SECRET_JSON_NAME, false);
        material->castShadows = ReadToggle(properties, current, CAST_SHADOWS_JSON_NAME, false);
        material->dissolveFade = ReadToggle(properties, current, DISSOLVE_FADE_JSON_NAME, false);
        material->assumeShadowmask = ReadToggle(properties, current, ASSUME_SHADOWMASK_JSON_NAME, false);
        ReadMaterialProperty(properties, current, GLOWMAP_JSON_NAME, false);
        const char* glowTexture = material->textures->GetPath(LightingTexture::Glow);
        material->glowmap = glowTexture && *glowTexture ? Json_Value_asBool(&current) : false;
        ReadMaterialProperty(properties, current, PARALLAX_TYPE_JSON_NAME, "None");
        ReadMaterialProperty(properties, current, PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(properties, current, PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME, 4.0);
        ReadMaterialProperty(properties, current, PARALLAX_INNER_LAYER_USCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(properties, current, PARALLAX_INNER_LAYER_VSCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(properties, current, PARALLAX_REFRACTION_SCALE_JSON_NAME, 1.0);
        ReadMaterialProperty(properties, current, PARALLAX_LAYER_THICKNESS_JSON_NAME, 0.0);
        material->environmentMappingWindow = ReadToggle(properties, current, ENVIRONMENT_MAPPING_WINDOW_JSON_NAME, false);
        material->environmentMappingEye = ReadToggle(properties, current, ENVIRONMENT_MAPPING_EYE_JSON_NAME, false);
        ReadMaterialProperty(properties, current, ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME, true);
        material->hair = ReadToggle(properties, current, HAIR_JSON_NAME, false);
        ParseColor(ReadText(properties, current, HAIR_TINT_COLOR_JSON_NAME, "#808080"), &material->hairTintColor);
        material->tree = ReadToggle(properties, current, TREE_JSON_NAME, false);
        material->facegen = ReadToggle(properties, current, FACEGEN_JSON_NAME, false);
        material->skinTint = ReadToggle(properties, current, SKINTINT_JSON_NAME, false);
        material->tessellate = ReadToggle(properties, current, TESSELLATE_JSON_NAME, false);
        material->displacementTextureBias = ReadFloat(properties, current, DISPLACEMENT_BIAS_JSON_NAME, -0.5);
        material->displacementTextureScale = ReadFloat(properties, current, DISPLACEMENT_SCALE_JSON_NAME, 10.0);
        material->tessellationPNScale = ReadFloat(properties, current, TESSELLATION_PNSCALE_JSON_NAME, 1.0);
        material->tessellationBaseFactor = ReadFloat(properties, current, TESSELLATION_BASEFACTOR_JSON_NAME, 1.0);
        material->tessellationFadeDistance = ReadFloat(properties, current, TESSELLATION_FADEDISTANCE_JSON_NAME, 0.0);
        material->tessellationNeedsDominantUVs = ReadToggle(properties, current, TESSELLATION_DOMINANTUV_JSON_NAME, false);
        material->tessellationNeedsCrackFreeNormals = ReadToggle(properties, current, TESSELLATION_NORMALS_JSON_NAME, false);
        if (Json_Value_isMember_jsoncpp_2(properties, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME))
            material->grayscalePaletteScale = ReadFloat(properties, current, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME, material->grayscalePaletteScale);
        else
            material->grayscalePaletteScale = material->hairTintColor.red;
    }

    Json_Value_dtor(&current);
    Json_Value_dtor(&empty);
    return true;
}
}   // namespace ns_BSShaderData_LoadFromJSON

// @f4 0x1427c43c0
namespace ns_BSShaderData_SetupAlphaProperty {
struct StateSource
{
    uint8_t m_auUnk000[0x78];
    uint8_t m_bFlag0;     // 0x78
    uint8_t m_auUnk079[0x03];
    uint16_t m_uiBits14;  // 0x7c
    uint16_t m_auUnk07E;  // 0x7e
    uint16_t m_uiBits58;  // 0x80
    uint16_t m_auUnk082;  // 0x82
    uint8_t m_bFlag9;     // 0x84
    uint8_t m_auUnk085[0x07];
    uint8_t m_uiByte2A;   // 0x8c
    uint8_t m_bFlag15;    // 0x8d
};

struct StateTarget
{
    uint8_t m_auUnk000[0x28];
    uint16_t m_uiFlags;   // 0x28
    uint8_t m_uiByte2A;   // 0x2a
};

void BSShaderData_SetupAlphaProperty(StateSource* pSource, StateTarget* pTarget)
{
    if (pTarget == NULL)
        return;
    pTarget->m_uiFlags = (pTarget->m_uiFlags & 0xFFE1) | (pSource->m_uiBits14 << 1);
    pTarget->m_uiFlags = (pTarget->m_uiFlags & 0xFE1F) | (pSource->m_uiBits58 << 5);
    if (pSource->m_bFlag0)
        pTarget->m_uiFlags |= 1;
    else
        pTarget->m_uiFlags &= 0xFFFE;
    if (pSource->m_bFlag9)
        pTarget->m_uiFlags |= 0x200;
    else
        pTarget->m_uiFlags &= 0xFDFF;
    pTarget->m_uiByte2A = pSource->m_uiByte2A;
    if (pSource->m_bFlag15)
        pTarget->m_uiFlags |= 0x8000;
    else
        pTarget->m_uiFlags &= 0x7FFF;
}
}   // namespace ns_BSShaderData_SetupAlphaProperty

// @f4 0x1427c4470
// src: PC_PDB_2019 BSShaderData::ApplyMaterials (bsshaderdata.cpp:2609)
namespace ns_BSShaderData_ApplyMaterials {
// src: Wraps TraverseScenegraphGeometries with a fresh visitor and returns its result.
// The visitor is a private stand-in: it holds no state (its work is inlined in the walk).

struct WalkVisitor
{
};

int TraverseScenegraphGeometries(void* object, const WalkVisitor& visitor);   // the recursive walk

int BSShaderData_ApplyMaterials(void* object)
{
    return TraverseScenegraphGeometries(object, WalkVisitor());
}
}   // namespace ns_BSShaderData_ApplyMaterials

// @f4 0x1427c4490
// src: PC_PDB_2019 BSShaderData::LoadAndApplyMaterialData (bsshaderdata.cpp:2454)
namespace ns_BSShaderData_LoadAndApplyMaterialData {
// src: Looks up the shader property name and applies the resulting BSShaderData to the geometry.
extern "C" int BSFixedString_QLength(void* self);
extern "C" int BSShaderData_ctor(void* self);
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSMaterialDB_Demand(void* self, void* a, uint32_t b);
extern "C" void BSShaderData_ApplyMaterialData(void* self, void* a, uint32_t b);
extern "C" void BSShaderData_dtor(void* self);

struct Cls {
    uint8_t unk00[0x138];
    void* unk138;
};

struct Vtbl {
    uint8_t unk00[0x1b0];
    int (*fn1b0)(void*);
};

extern "C" void BSShaderData_LoadAndApplyMaterialData(Cls* self)
{
    if (self == nullptr) {
        return;
    }
    void* rbx = self->unk138;
    if (rbx == nullptr) {
        return;
    }
    if (BSFixedString_QLength(reinterpret_cast<uint8_t*>(rbx) + 0x10) == 0) {
        return;
    }
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(rbx);
    int v = vtbl->fn1b0(rbx);
    if (v != 8) {
        Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(rbx);
        if (vtbl2->fn1b0(rbx) != 0) {
            return;
        }
    }
    uint8_t buf[0x1e0];
    BSShaderData_ctor(buf);
    void* p = BSFixedString_QString(reinterpret_cast<uint8_t*>(rbx) + 0x10);
    if (BSMaterialDB_Demand(p, buf, 0) == 0) {
        BSShaderData_ApplyMaterialData(buf, self, 0);
    }
    BSShaderData_dtor(buf);
}
}   // namespace ns_BSShaderData_LoadAndApplyMaterialData

// @f4 0x1427c4550
namespace ns_BSShaderData_ApplyMaterialData {
class BSEffectShaderProperty;
class BSGeometry;
class BSLightingShaderProperty;
class BSShaderData;
class BSShaderProperty;
class NiAVObject;
class NiAlphaProperty;
void * AllocateDefaultAlignedBytes(unsigned __int64);
class BSEffectShaderProperty {
public:
    void LoadTextures(bool);
};
class BSLightingShaderProperty {
public:
    void MakeValidForRendering(BSGeometry *);
    void LoadTextureSet(unsigned int);
};
class BSShaderData {
public:
    void SetupShaderFlags(BSShaderProperty *, NiAVObject *, bool, bool);
    void SetupDataEffectMaterial(BSEffectShaderProperty *);
    void SetupTexturesLightingShader(BSLightingShaderProperty *);
    void SetupDataLightingShader(BSLightingShaderProperty *);
    void SetupEffectShaderProperty(BSEffectShaderProperty *);
    void SetupAlphaProperty(NiAlphaProperty *) const;
    void ApplyMaterialData(BSGeometry * apTarget, bool abSwap);
};
class BSShaderProperty {
public:
    void SetFlag(unsigned int, bool);
};

uint64_t NiAlphaProperty_ctor(uint8_t *);

// src: PC_PDB_2019 0x1427c4550
void BSShaderData::ApplyMaterialData(BSGeometry * apTarget, bool abSwap)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apTarget;
    uint8_t *v1;
    int64_t *v2;
    uint32_t v3;
    int v4;
    uint8_t *v5;
    uint8_t *v6;
    uint8_t *this_00;
    uint8_t *this_01;

    if (((a1 != (uint8_t *)0x0) && (v1 = *(uint8_t **)(a1 + 0x138), v1 != (uint8_t *)0x0)) && (v3 = ((BSFixedString *)((uint8_t *)(v1 + 0x10)))->QLength(), v3 != 0)) {
        v4 = (*(int (**)(uint8_t *))(*(int64_t *)v1 + 0x1b0))(v1);
        this_00 = (uint8_t *)0x0;
        if (v4 == 8) {
            this_00 = (uint8_t *)v1;
        }
        v4 = (*(int (**)(uint8_t *))(*(int64_t *)v1 + 0x1b0))(v1);
        this_01 = (uint8_t *)0x0;
        if (v4 == 0) {
            this_01 = (uint8_t *)v1;
        }
        if ((this_00 != (uint8_t *)0x0) || (this_01 != (uint8_t *)0x0)) {
            ((BSShaderData *)(self))->SetupShaderFlags((BSShaderProperty *)(v1), (NiAVObject *)((uint8_t *)a1), true, abSwap);
            if (this_00 != (uint8_t *)0x0) {
                ((BSShaderData *)(self))->SetupDataLightingShader((BSLightingShaderProperty *)(this_00));
                ((BSShaderData *)(self))->SetupTexturesLightingShader((BSLightingShaderProperty *)(this_00));
                ((BSLightingShaderProperty *)(this_00))->LoadTextureSet(0);
                v5 = (uint8_t *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 0x40))(a1);
                ((BSLightingShaderProperty *)(this_00))->MakeValidForRendering((BSGeometry *)(v5));
                v2 = *(int64_t **)(this_00 + 0x58);
                if ((v2 != (int64_t *)0x0) && (v4 = (*(int (**)(int64_t *))(*v2 + 0x28))(v2), v4 == 1)) {
                    if (self[0xa3] != (uint8_t)0x0) {
                        *(uint8_t *)((int64_t)v2 + 0xd4) = 1;
                    }
                    if (self[0x54] != (uint8_t)0x0) {
                        *(uint8_t *)((int64_t)v2 + 0xd5) = 1;
                    }
                }
            }
            else {
                ((BSShaderData *)(self))->SetupDataEffectMaterial((BSEffectShaderProperty *)(this_01));
                ((BSShaderData *)(self))->SetupEffectShaderProperty((BSEffectShaderProperty *)(this_01));
                ((BSEffectShaderProperty *)(this_01))->LoadTextures(true);
                ((BSShaderProperty *)((uint8_t *)this_01))->SetFlag(0x1d, (*(uint64_t *)(this_01 + 0x30) & 0x4000000000000000) > 0);
            }
            v6 = *(uint8_t **)(a1 + 0x130);
            if ((((self[0x78] != (uint8_t)0x0) && (abSwap)) && (this_00 != (uint8_t *)0x0)) && (self[0x91] == (uint8_t)0x0)) {
                self[0x78] = (uint8_t)0x0;
            }
            if ((self[0x84] == (uint8_t)0x0) && (self[0x78] == (uint8_t)0x0)) {
                if ((v6 != (uint8_t *)0x0) && (((uint8_t)v6[0x28] & 1) == 0)) {
                    (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)a1 + 0x150))(a1,0);
                }
            }
            else {
                if (v6 == (uint8_t *)0x0) {
                    v6 = ((uint8_t *)(AllocateDefaultAlignedBytes(0x30)));
                    if (v6 != (uint8_t *)0x0) {
                        v6 = (uint8_t *)NiAlphaProperty_ctor(v6);
                    }
                    else {
                        v6 = (uint8_t *)0x0;
                    }
                    (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)a1 + 0x150))(a1,v6);
                }
                ((BSShaderData *)(self))->SetupAlphaProperty((NiAlphaProperty *)(v6));
            }
            (*(void (**)(uint8_t *, uint8_t *))(*(int64_t *)v1 + 0x150))(v1,a1);
        }
    }
    return;
}
}   // namespace ns_BSShaderData_ApplyMaterialData

// @f4 0x1427c4800
namespace ns_BSShaderData_CopyTemplateData {
// src: PC_PDB_2019 0x1427c4800

struct TexCoord { float u; float v; };
struct MaterialTextureSet {
    virtual void Destroy();
    virtual void Release();

    void IncRefCount() { _InterlockedIncrement(&referenceCount); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&referenceCount);
        if (newRefCount == 0)
            Release();
    }

    long referenceCount;
};

// Reference-counted pointer to a texture set.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = pointer;
        if (previous != object) {
            if (object)
                object->IncRefCount();
            pointer = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pointer; }

    T* pointer;
};

struct Material {
    uint32_t format;
    uint32_t version;
    bool specularEnabled;
    float specularRed;
    float specularGreen;
    float specularBlue;
    float specularMult;
    float emittanceRed;
    float emittanceGreen;
    float emittanceBlue;
    float fBaseColorScale;
    float fLightingInfluence;
    uint8_t iEnvmapMinLOD;
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    bool wetnessControlScreenSpaceReflections;
    BSFixedString rootMaterialPath;
    float alpha;
    float emittanceMult;
    float grayscaleToPaletteScale;
    bool emitEnabled;
    BSFixedString materialName;
    bool blending;
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    uint32_t alphaTestFunction;
    uint8_t alphaTestRef;
    bool enableEditorAlphaRef;
    bool shaderOption08E;
    bool shaderOption08F;
    bool modelSpaceNormals;
    bool decal;
    bool externalEmittance;
    bool hideSecret;
    bool decalNoFade;
    bool shaderOption095;
    bool facegen;
    bool skinTint;
    bool hair;
    bool twoSided;
    bool tree;
    bool bBloodEnabled;
    bool shaderOption09C;
    bool bEffectLightingEnabled;
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    bool glowMap;
    bool assumeShadowmask;
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    uint8_t stateBeforeCachedShader[0x7f];
    void* cachedShader;
    bool shaderOption148;
    bool shaderOption149;
    bool shaderOption14A;
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    float displacementTextureBias;
    float displacementTextureScale;
    float tessellationPNScale;
    float tessellationFadeDistance;
    float tessellationBaseFactor;
    bool tessellationNeedsDominantUVs;
    bool tessellationNeedsCrackFreeNormals;
    bool environmentMapping;
    bool environmentMappingEye;
    bool environmentMappingWindow;
    float environmentMappingMaskScale;
    float shaderParameter184;
    bool shaderOption188;
    bool shaderOption189;
    bool shaderOption18A;
    bool shaderOption18B;
    bool shaderOption18C;
    bool shaderOption18D;
    bool shaderOption18E;
    bool bFalloffEnabled;
    bool bFalloffColorEnabled;
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    bool bSoftEnabled;
    float fSoftDepth;
    TexCoord uvOffset;
    TexCoord uvScale;
    bool grayscaleToPaletteColor;
    bool bGrayscaleToPaletteAlpha;
    float hairTintRed;
    float hairTintGreen;
    float hairTintBlue;
    NiPointer<MaterialTextureSet> textureSet;
    uint32_t tilingMode;

    void BSShaderData_CopyTemplateData(const Material* arRhs);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool aligned);
MaterialTextureSet* BSShaderTextureSet_ctor(void* storage);
void BSShaderTextureSet_CopyTextureFileNames(MaterialTextureSet* target, const MaterialTextureSet* source);
void BSFixedString_operator_assign(BSFixedString* target, const BSFixedString* source);

void Material::BSShaderData_CopyTemplateData(const Material* arRhs)
{
    Material* target = this;
    target->version = arRhs->version;
    target->specularEnabled = arRhs->specularEnabled;
    target->specularRed = arRhs->specularRed;
    target->specularGreen = arRhs->specularGreen;
    target->specularBlue = arRhs->specularBlue;
    target->specularMult = arRhs->specularMult;
    target->emittanceRed = arRhs->emittanceRed;
    target->emittanceGreen = arRhs->emittanceGreen;
    target->emittanceBlue = arRhs->emittanceBlue;
    target->fBaseColorScale = arRhs->fBaseColorScale;
    target->fLightingInfluence = arRhs->fLightingInfluence;
    target->iEnvmapMinLOD = arRhs->iEnvmapMinLOD;
    target->smoothness = arRhs->smoothness;
    target->alpha = arRhs->alpha;
    target->emittanceMult = arRhs->emittanceMult;
    target->grayscaleToPaletteScale = arRhs->grayscaleToPaletteScale;
    target->emitEnabled = arRhs->emitEnabled;
    BSFixedString_operator_assign(&target->materialName, &arRhs->materialName);
    target->blending = arRhs->blending;
    target->sourceBlend = arRhs->sourceBlend;
    target->destinationBlend = arRhs->destinationBlend;
    target->alphaTest = arRhs->alphaTest;
    target->alphaTestFunction = arRhs->alphaTestFunction;
    target->alphaTestRef = arRhs->alphaTestRef;
    target->enableEditorAlphaRef = arRhs->enableEditorAlphaRef;
    target->shaderOption08E = arRhs->shaderOption08E;
    target->shaderOption08F = arRhs->shaderOption08F;
    target->modelSpaceNormals = arRhs->modelSpaceNormals;
    target->decal = arRhs->decal;
    target->externalEmittance = arRhs->externalEmittance;
    target->hideSecret = arRhs->hideSecret;
    target->decalNoFade = arRhs->decalNoFade;
    target->shaderOption095 = arRhs->shaderOption095;
    target->facegen = arRhs->facegen;
    target->skinTint = arRhs->skinTint;
    target->hair = arRhs->hair;
    target->twoSided = arRhs->twoSided;
    target->tree = arRhs->tree;
    target->bBloodEnabled = arRhs->bBloodEnabled;
    target->shaderOption09C = arRhs->shaderOption09C;
    target->bEffectLightingEnabled = arRhs->bEffectLightingEnabled;
    target->castShadows = arRhs->castShadows;
    target->receiveShadows = arRhs->receiveShadows;
    target->dissolveFade = arRhs->dissolveFade;
    target->glowMap = arRhs->glowMap;
    target->assumeShadowmask = arRhs->assumeShadowmask;
    target->screenSpaceReflections = arRhs->screenSpaceReflections;
    target->nonOccluder = arRhs->nonOccluder;
    target->skewSpecularAlpha = arRhs->skewSpecularAlpha;
    target->tessellate = arRhs->tessellate;
    target->backLighting = arRhs->backLighting;
    target->subsurfaceLighting = arRhs->subsurfaceLighting;
    target->rimLighting = arRhs->rimLighting;
    target->subsurfaceLightingRolloff = arRhs->subsurfaceLightingRolloff;
    target->rimPower = arRhs->rimPower;
    target->backLightPower = arRhs->backLightPower;
    target->anisoLighting = arRhs->anisoLighting;
    target->zBufferWrite = arRhs->zBufferWrite;
    target->zBufferTest = arRhs->zBufferTest;
    target->refraction = arRhs->refraction;
    target->refractionPower = arRhs->refractionPower;
    target->refractionFalloff = arRhs->refractionFalloff;
    target->cachedShader = 0;
    target->shaderOption148 = arRhs->shaderOption148;
    target->shaderOption149 = arRhs->shaderOption149;
    target->shaderOption14A = arRhs->shaderOption14A;
    target->parallaxOcclusionHeightScale = arRhs->parallaxOcclusionHeightScale;
    target->parallaxOcclusionMaxPasses = arRhs->parallaxOcclusionMaxPasses;
    target->parallaxLayerThickness = arRhs->parallaxLayerThickness;
    target->parallaxRefractionScale = arRhs->parallaxRefractionScale;
    target->parallaxInnerLayerUScale = arRhs->parallaxInnerLayerUScale;
    target->parallaxInnerLayerVScale = arRhs->parallaxInnerLayerVScale;
    target->environmentMapping = arRhs->environmentMapping;
    target->environmentMappingEye = arRhs->environmentMappingEye;
    target->environmentMappingWindow = arRhs->environmentMappingWindow;
    target->environmentMappingMaskScale = arRhs->environmentMappingMaskScale;
    target->shaderParameter184 = arRhs->shaderParameter184;
    target->shaderOption188 = arRhs->shaderOption188;
    target->shaderOption189 = arRhs->shaderOption189;
    target->shaderOption18A = arRhs->shaderOption18A;
    target->shaderOption18B = arRhs->shaderOption18B;
    target->shaderOption18C = arRhs->shaderOption18C;
    target->shaderOption18D = arRhs->shaderOption18D;
    target->shaderOption18E = arRhs->shaderOption18E;
    target->bFalloffEnabled = arRhs->bFalloffEnabled;
    target->bFalloffColorEnabled = arRhs->bFalloffColorEnabled;
    target->fFalloffStartAngle = arRhs->fFalloffStartAngle;
    target->fFalloffStopAngle = arRhs->fFalloffStopAngle;
    target->fFalloffStartOpacity = arRhs->fFalloffStartOpacity;
    target->fFalloffStopOpacity = arRhs->fFalloffStopOpacity;
    target->bSoftEnabled = arRhs->bSoftEnabled;
    target->fSoftDepth = arRhs->fSoftDepth;
    target->uvOffset = arRhs->uvOffset;
    target->uvScale = arRhs->uvScale;
    target->grayscaleToPaletteColor = arRhs->grayscaleToPaletteColor;
    target->bGrayscaleToPaletteAlpha = arRhs->bGrayscaleToPaletteAlpha;
    target->hairTintRed = arRhs->hairTintRed;
    target->hairTintGreen = arRhs->hairTintGreen;
    target->hairTintBlue = arRhs->hairTintBlue;
    target->tilingMode = arRhs->tilingMode;
    target->fresnelPower = arRhs->fresnelPower;
    target->wetnessControlSpecScale = arRhs->wetnessControlSpecScale;
    target->wetnessControlSpecPowerScale = arRhs->wetnessControlSpecPowerScale;
    target->wetnessControlSpecMin = arRhs->wetnessControlSpecMin;
    target->wetnessControlEnvMapScale = arRhs->wetnessControlEnvMapScale;
    target->wetnessControlFresnelPower = arRhs->wetnessControlFresnelPower;
    target->wetnessControlMetalness = arRhs->wetnessControlMetalness;
    target->wetnessControlScreenSpaceReflections = arRhs->wetnessControlScreenSpaceReflections;
    BSFixedString_operator_assign(&target->rootMaterialPath, &arRhs->rootMaterialPath);

    if (arRhs->textureSet) {
        if (!target->textureSet) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
            target->textureSet = memory ? BSShaderTextureSet_ctor(memory) : 0;
        }
        BSShaderTextureSet_CopyTextureFileNames(target->textureSet, arRhs->textureSet);
    }
}
}   // namespace ns_BSShaderData_CopyTemplateData

// @f4 0x1427c4da0
namespace ns_ParseColorHelper {
extern float real_3b808081;

float ParseColorHelper(const uint8_t* text)
{
    uint8_t high = text[1];
    if ((uint8_t)(high - 'A') <= 5)
        high = (uint8_t)(high + 0xC9);
    else if ((uint8_t)(high - 'a') <= 5)
        high = (uint8_t)(high + 0xA9);
    else
        high = (uint8_t)(high + 0xD0);

    uint8_t low = text[0];
    if ((uint8_t)(low - 'A') <= 5)
        low = (uint8_t)(low + 0xC9);
    else if ((uint8_t)(low - 'a') <= 5)
        low = (uint8_t)(low + 0xA9);
    else
        low = (uint8_t)(low + 0xD0);

    int value = ((int8_t)low << 4) + (int8_t)high;
    return (float)value * real_3b808081;
}
}   // namespace ns_ParseColorHelper

// @f4 0x1427c4e00
namespace ns_ParseColor {
extern NiColor NiColor_WHITE; // white
extern NiColor NiColor_BLACK; // black

float ParseColorHelper(const char* text); // reads one two-digit hex channel as 0..1

// Parses a colour written as "fff", "000" or six hex digits, with an optional leading '#'.
void ParseColor(const char* text, NiColor* color)
{
    if (*text == '#')
    {
        ++text;
    }
    if (!_stricmp(text, "fff"))
    {
        *color = NiColor_WHITE;
    }
    else if (!_stricmp(text, "000"))
    {
        *color = NiColor_BLACK;
    }
    else
    {
        color->r = ParseColorHelper(text);
        color->g = ParseColorHelper(text + 2);
        color->b = ParseColorHelper(text + 4);
    }
}
}   // namespace ns_ParseColor

// @f4 0x1427c4fc0
namespace ns_BSShader_Util_BSShader_MetaData {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* TEXTURES_GROUP_JSON_VALUE;
extern const char* TILE_U_JSON_NAME;
extern const char* TILE_V_JSON_NAME;
extern const char* U_OFFSET_JSON_NAME;
extern const char* V_OFFSET_JSON_NAME;
extern const char* U_SCALE_JSON_NAME;
extern const char* V_SCALE_JSON_NAME;
extern const char* ALPHA_GROUP_JSON_VALUE;
extern const char* ALPHA_JSON_NAME;
extern const char* const ALPHA_MODE_BLEND_NAMES[];
extern const char* ALPHA_BLEND_MODE_JSON_NAME;
extern const char* ALPHA_TEST_REF_JSON_NAME;
extern const char* ALPHA_TEST_JSON_NAME;
extern const char* MISC_GROUP_JSON_VALUE;
extern const char* ZBUFFER_WRITE_JSON_NAME;
extern const char* ZBUFFER_TEST_JSON_NAME;
extern const char* SCREENSPACEREFLECTION_JSON_NAME;
extern const char* DECAL_JSON_NAME;
extern const char* TWO_SIDED_JSON_NAME;
extern const char* DECAL_NO_FADE_JSON_NAME;
extern const char* NONOCCLUDER_JSON_NAME;
extern const char* REFRACTION_GROUP_JSON_VALUE;
extern const char* REFRACTION_JSON_NAME;
extern const char* REFRACTION_FALLOFF_JSON_NAME;
extern const char* REFRACTION_POWER_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_GROUP_JSON_VALUE;
extern const char* ENVIRONMENT_MAPPING_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_GROUP_JSON_VALUE;
extern const char* GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME;

void BSShader_Util_BSShader_MetaData(JsonValue* schema);
JsonValue* Json_Value_ctor_ValueType(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_jsoncpp(JsonValue* destination, const JsonValue* value);
JsonValue* Json_Value_operator_index_char_jsoncpp(JsonValue* value, const char* key);
JsonValue* Json_Value_operator_assign(JsonValue* destination, JsonValue* value);
void Json_Value_clear(JsonValue* value);
void Json_Value_dtor(JsonValue* value);

JsonValue* BGSJSONUtil_CreateFilenameType(JsonValue* property, const char* extension);
JsonValue* BGSJSONUtil_CreateBoolType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateFloatType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateColorType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* BGSJSONUtil_CreateRangedType_JSONMetaData_2(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* BGSJSONUtil_AddSpinnerData(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* BGSJSONUtil_CreateEnumeratedType(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* BGSJSONUtil_AttachHelpData(JsonValue* property, const char* label, const char* description);
JsonValue* BGSJSONUtil_AddGroup(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = Json_Value_ctor_jsoncpp(&copy, configuredProperty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSShader_MetaData(JsonValue* schema)
{
    JsonValue property;
    JsonValue copy;
    Json_Value_ctor_ValueType(&property, 0);

    PublishProperty(schema, property, copy, TILE_U_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Tile U", "Whether to tile the U coordinate"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TILE_V_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Tile V", "Whether to tile the V coordinate"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, U_OFFSET_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "U offset", "U offset"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, V_OFFSET_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "V offset", "V offset"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, U_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "U scale", "U scale"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, V_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "V scale", "V scale"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ALPHA_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFloatType(&property),
            "Alpha Value", "Alpha value"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ALPHA_BLEND_MODE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateEnumeratedType(&property, ALPHA_MODE_BLEND_NAMES, 4),
            "Blend Mode", "Alpha blend mode"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ALPHA_TEST_REF_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(&property, 0, 255, 3),
            "Alpha Test Ref", "Alpha test reference value"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ALPHA_TEST_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Alpha Testing", "Whether to test alpha"), ALPHA_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ZBUFFER_WRITE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Z Write", "Whether Z Write is enabled"), MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ZBUFFER_TEST_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Z Test", "Whether Z Test is enabled"), MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SCREENSPACEREFLECTION_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Screen Space Reflections", "Whether Screen Space Reflections are used"), MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, DECAL_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Decal", "Whether this is a decal"), MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TWO_SIDED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Two Sided", "Whether this is a two sided material"), MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, DECAL_NO_FADE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Decal No Fade", "Decal no fade"), MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, NONOCCLUDER_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Non-occluder", "Whether this material is a nonoccluder"), MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, REFRACTION_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Refraction", "Whether refraction is enabled"), REFRACTION_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, REFRACTION_FALLOFF_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Refraction Falloff", "Whether refraction falloff is enabled"), REFRACTION_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, REFRACTION_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
            "Power", "Refraction power"), REFRACTION_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVIRONMENT_MAPPING_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Environment Mapping", "Whether environment mapping is enabled"), ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 10.0f, 3), 0.0f, 10.0f, 0.0099999998f, 2),
            "Mask Scale", "Environment mapping mask scale"), ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVIRONMENT_MAP_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Envmap", "Path to the environment map texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Color", "Grayscale to palette color"), GRAYSCALE_GROUP_JSON_VALUE));

    Json_Value_dtor(&property);
}
}   // namespace ns_BSShader_Util_BSShader_MetaData

// @f4 0x1427c5990
namespace ns_BSShader_Util_BSEffectShader_MetaData {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* BLOOD_GROUP_JSON_VALUE;
extern const char* BLOOD_ENABLED_JSON_NAME;
extern const char* TEXTURES_GROUP_JSON_VALUE;
extern const char* BASE_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* LIGHTING_GROUP_JSON_VALUE;
extern const char* EFFECT_LIGHTING_ENABLED_JSON_NAME;
extern const char* LIGHTING_INFLUENCE_JSON_NAME;
extern const char* FALLOFF_GROUP_JSON_VALUE;
extern const char* FALLOFF_ENABLED_JSON_NAME;
extern const char* FALLOFF_COLOR_JSON_NAME;
extern const char* FALLOFF_START_ANGLE_JSON_NAME;
extern const char* FALLOFF_START_OPACITY_JSON_NAME;
extern const char* FALLOFF_STOP_ANGLE_JSON_NAME;
extern const char* FALLOFF_STOP_OPACITY_JSON_NAME;
extern const char* GRAYSCALE_GROUP_JSON_VALUE;
extern const char* GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME;
extern const char* SOFT_GROUP_JSON_VALUE;
extern const char* SOFT_ENABLED_JSON_NAME;
extern const char* SOFT_DEPTH_JSON_NAME;
extern const char* BASE_GROUP_JSON_VALUE;
extern const char* BASE_COLOR_JSON_NAME;
extern const char* BASE_COLOR_SCALE_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_GROUP_JSON_VALUE;
extern const char* ENVMAP_MIN_LOD_JSON_NAME;

void BSShader_Util_BSShader_MetaData(JsonValue* schema);
JsonValue* Json_Value_ctor_ValueType(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_jsoncpp(JsonValue* destination, const JsonValue* value);
JsonValue* Json_Value_operator_index_char_jsoncpp(JsonValue* value, const char* key);
JsonValue* Json_Value_operator_assign(JsonValue* destination, JsonValue* value);
void Json_Value_clear(JsonValue* value);
void Json_Value_dtor(JsonValue* value);

JsonValue* BGSJSONUtil_CreateFilenameType(JsonValue* property, const char* extension);
JsonValue* BGSJSONUtil_CreateBoolType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateFloatType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateColorType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* BGSJSONUtil_CreateRangedType_JSONMetaData_2(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* BGSJSONUtil_AddSpinnerData(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* BGSJSONUtil_CreateEnumeratedType(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* BGSJSONUtil_AttachHelpData(JsonValue* property, const char* label, const char* description);
JsonValue* BGSJSONUtil_AddGroup(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = Json_Value_ctor_jsoncpp(&copy, configuredProperty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSEffectShader_MetaData(JsonValue* schema)
{
    BSShader_Util_BSShader_MetaData(schema);
    JsonValue property;
    JsonValue copy;
    Json_Value_ctor_ValueType(&property, 0);

    PublishProperty(schema, property, copy, BLOOD_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Enable", "Whether blood is enabled"), BLOOD_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, BASE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Base Texture", "Path to the base texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, GRAYSCALE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Palette", "Path to the palette texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Envmap Mask", "Path to the environment map mask texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, NORMAL_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
            "Normal", "Path to the normal texture"), TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, EFFECT_LIGHTING_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Enable", "Whether effect lighting is enabled"), LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, LIGHTING_INFLUENCE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Influence", "Material lighting influence"), LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FALLOFF_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Alpha", "Whether falloff settings drive alpha"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FALLOFF_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Color", "Whether falloff settings drive color"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FALLOFF_START_ANGLE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Start Angle", "Falloff start angle"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FALLOFF_START_OPACITY_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Start Opacity", "Falloff start opacity"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FALLOFF_STOP_ANGLE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 360.0f, 0.1f, 2),
            "Stop Angle", "Falloff stop angle"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FALLOFF_STOP_OPACITY_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 2),
            "Stop Opacity", "Falloff stop opacity"), FALLOFF_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Alpha", "Grayscale to palette alpha"), GRAYSCALE_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SOFT_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
            "Soft", "Whether softness is enabled"), SOFT_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SOFT_DEPTH_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 9999.0f, 3), 0.0f, 9999.0f, 1.0f, 1),
            "Depth", "Material softness depth"), SOFT_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, BASE_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
            "Base Color", "Base color for material"), BASE_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, BASE_COLOR_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 360.0f, 3), 0.0f, 360.0f, 0.01f, 2),
            "Color Scale", "Base color scale for material"), BASE_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVMAP_MIN_LOD_JSON_NAME,
        BGSJSONUtil_AddGroup(BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 16.0f, 3), 0.0f, 16.0f, 1.0f, 1),
            "Min LOD", "Min LOD"), ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    Json_Value_dtor(&property);
}
}   // namespace ns_BSShader_Util_BSEffectShader_MetaData

// @f4 0x1427c62b0
namespace ns_BSShader_Util_BSLightingShader_MetaData {
struct JsonValue {
    uint64_t payload;
    uint32_t typeAndFlags;
    void* comments;
    int64_t startOffset;
    int64_t endOffset;
};

extern const char* TEXTURES_GROUP_JSON_VALUE;
extern const char* DIFFUSE_TEXTURE_JSON_NAME;
extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* SMOOTHSPEC_TEXTURE_JSON_NAME;
extern const char* GLOW_TEXTURE_JSON_NAME;
extern const char* INNER_LAYER_TEXTURE_JSON_NAME;
extern const char* WRINKLES_TEXTURE_JSON_NAME;
extern const char* ALPHA_GROUP_JSON_VALUE;
extern const char* ENABLE_EDITOR_ALPHA_REF_JSON_NAME;
extern const char* RIM_LIGHTING_GROUP_JSON_VALUE;
extern const char* RIM_LIGHTING_JSON_NAME;
extern const char* RIM_POWER_JSON_NAME;
extern const char* BACK_LIGHTING_GROUP_JSON_VALUE;
extern const char* BACK_LIGHTING_JSON_NAME;
extern const char* BACK_LIGHT_POWER_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_GROUP_JSON_VALUE;
extern const char* SUBSURFACE_LIGHTING_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME;
extern const char* SPECULAR_GROUP_JSON_VALUE;
extern const char* SPECULAR_ENABLED_JSON_NAME;
extern const char* SPECULAR_COLOR_JSON_NAME;
extern const char* SPECULAR_MULT_JSON_NAME;
extern const char* SMOOTHNESS_JSON_NAME;
extern const char* FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_MIN_JSON_NAME;
extern const char* WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_METALNESS_JSON_NAME;
extern const char* ROOT_MATERIAL_PATH_JSON_NAME;
extern const char* ANISO_LIGHTING_JSON_NAME;
extern const char* EMITTANCE_GROUP_JSON_VALUE;
extern const char* EMIT_ENABLED_JSON_NAME;
extern const char* EMIT_COLOR_JSON_NAME;
extern const char* EMITTANCE_MULT_JSON_NAME;
extern const char* MISC_GROUP_JSON_VALUE;
extern const char* MODEL_SPACE_NORMALS_JSON_NAME;
extern const char* EXTERNAL_EMITTANCE_JSON_NAME;
extern const char* HIDE_SECRET_JSON_NAME;
extern const char* CAST_SHADOWS_JSON_NAME;
extern const char* DISSOLVE_FADE_JSON_NAME;
extern const char* GLOWMAP_GROUP_JSON_VALUE;
extern const char* GLOWMAP_JSON_NAME;
extern const char* PARALLAX_GROUP_JSON_VALUE;
extern const char* PARALLAX_TYPE_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_USCALE_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_VSCALE_JSON_NAME;
extern const char* PARALLAX_REFRACTION_SCALE_JSON_NAME;
extern const char* PARALLAX_LAYER_THICKNESS_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_GROUP_JSON_VALUE;
extern const char* ENVIRONMENT_MAPPING_WINDOW_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_EYE_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME;
extern const char* HAIR_GROUP_JSON_VALUE;
extern const char* HAIR_JSON_NAME;
extern const char* HAIR_TINT_COLOR_JSON_NAME;
extern const char* TREE_JSON_NAME;
extern const char* FACEGEN_JSON_NAME;
extern const char* SKINTINT_JSON_NAME;
extern const char* TESSELLATE_JSON_NAME;
extern const char* GRAYSCALE_GROUP_JSON_VALUE;
extern const char* GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME;
extern const char* TESSELLATION_PNSCALE_JSON_NAME;
extern const char* TESSELLATION_FADEDISTANCE_JSON_NAME;
extern const char* DISPLACEMENT_BIAS_JSON_NAME;
extern const char* DISPLACEMENT_SCALE_JSON_NAME;
extern const char* TESSELLATION_DOMINANTUV_JSON_NAME;
extern const char* TESSELLATION_NORMALS_JSON_NAME;
extern const char* const PARALLAX_TYPE_NAMES[];

void BSShader_Util_BSShader_MetaData(JsonValue* schema);
JsonValue* Json_Value_ctor_ValueType(JsonValue* value, int32_t type);
JsonValue* Json_Value_ctor_jsoncpp(JsonValue* destination, const JsonValue* value);
JsonValue* Json_Value_operator_index_char_jsoncpp(JsonValue* value, const char* key);
JsonValue* Json_Value_operator_assign(JsonValue* destination, JsonValue* value);
void Json_Value_clear(JsonValue* value);
void Json_Value_dtor(JsonValue* value);

JsonValue* BGSJSONUtil_CreateFilenameType(JsonValue* property, const char* extension);
JsonValue* BGSJSONUtil_CreateBoolType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateFloatType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateColorType(JsonValue* property);
JsonValue* BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(JsonValue* property, int32_t minimum, int32_t maximum, int32_t step);
JsonValue* BGSJSONUtil_CreateRangedType_JSONMetaData_2(JsonValue* property, float minimum, float maximum, int32_t precision);
JsonValue* BGSJSONUtil_AddSpinnerData(JsonValue* property, float minimum, float maximum, float step, int32_t precision);
JsonValue* BGSJSONUtil_CreateEnumeratedType(JsonValue* property, const char* const* choices, uint32_t count);
JsonValue* BGSJSONUtil_AttachHelpData(JsonValue* property, const char* label, const char* description);
JsonValue* BGSJSONUtil_AddGroup(JsonValue* property, const char* section);

inline void PublishProperty(JsonValue* schema, JsonValue& property, JsonValue& copy,
                            const char* const& key, const JsonValue* configuredProperty)
{
    JsonValue* value = Json_Value_ctor_jsoncpp(&copy, configuredProperty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(schema, key), value);
    Json_Value_clear(&property);
}

void BSShader_Util_BSLightingShader_MetaData(JsonValue* schema)
{
    BSShader_Util_BSShader_MetaData(schema);
    JsonValue property;
    JsonValue copy;
    Json_Value_ctor_ValueType(&property, 0);

    PublishProperty(schema, property, copy, DIFFUSE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Diffuse", "Path to the diffuse texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, NORMAL_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Normal", "Path to the normal texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, GRAYSCALE_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Palette", "Path to the palette texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SMOOTHSPEC_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Smoothness/Specular mask", "Path to the smoothness mask/specular mask texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, GLOW_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Glow", "Path to the glow or other specialty texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, INNER_LAYER_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "InnerLayer", "Path to the inner layer texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, WRINKLES_TEXTURE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "dds"),
                "Wrinkles", "Path to the wrinkles texture"),
            TEXTURES_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENABLE_EDITOR_ALPHA_REF_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Editor Alpha Test Ref", "Whether to enable editor alpha test ref"),
            ALPHA_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, RIM_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Rim Lighting", "Whether or not rim lighting is enabled"),
            RIM_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, RIM_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&property), 0.1f, 1e+01f, 0.1f, 1),
                "Power", "Rim lighting power"),
            RIM_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, BACK_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Back lighting", "Back lighting"),
            BACK_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, BACK_LIGHT_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&property), 0.0f, 1e+03f, 0.01f, 2),
                "Power", "Back lighting power"),
            BACK_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SUBSURFACE_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Subsurface Lighting", "Whether or not subsurface lighting is enabled"),
            SUBSURFACE_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateFloatType(&property), 0.0f, 1e+01f, 0.1f, 1),
                "Rolloff", "Subsurface lighting rolloff"),
            SUBSURFACE_LIGHTING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SPECULAR_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Specular", "Whether Specular is enabled"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SPECULAR_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
                "Specular color", "Specular color"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SPECULAR_MULT_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 255.0f, 3), 0.0f, 1e+01f, 0.01f, 2),
                "Specular Scale", "Specular Scale"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SMOOTHNESS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Smoothness", "Smoothness scale"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FRESNEL_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Fresnel Power", "Base Fresnel Power"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, WETNESS_CONTROL_SPEC_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Power Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, WETNESS_CONTROL_SPEC_MIN_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Spec Min Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Env Map Scale", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Fresnel Power", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, WETNESS_CONTROL_METALNESS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Wetness Control Metalness", "World Wetness Control Parms"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ROOT_MATERIAL_PATH_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateFilenameType(&property, "bgsm"),
                "RootMaterialPath", "Path to the root bgsm file"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ANISO_LIGHTING_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Anisotropic lighting", "Whether anisotropic lighting is enabled"),
            SPECULAR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, EMIT_ENABLED_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Emit", "Whether emittance is enabled"),
            EMITTANCE_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, EMIT_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
                "Color", "Emittance is color"),
            EMITTANCE_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, EMITTANCE_MULT_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Scale", "Emittance scale"),
            EMITTANCE_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, MODEL_SPACE_NORMALS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Model Space Normals", "Whether model space normals are enabled"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, EXTERNAL_EMITTANCE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "External emittance", "External emittance"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, HIDE_SECRET_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Hide Secret", "Hide secret... yeah, no clue"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, CAST_SHADOWS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Cast Shadows", "Whether this casts shadows"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, DISSOLVE_FADE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Dissolve Fade", "Dissolve Fade"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, GLOWMAP_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Apply Glowmap to Emit", "Apply glowmap to emittance"),
            GLOWMAP_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, PARALLAX_TYPE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateEnumeratedType(&property, PARALLAX_TYPE_NAMES, 4),
                "Type", "Type of parallax"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1e+01f, 3), 0.0f, 1e+01f, 0.1f, 1),
                "Height Scale", "Parallax occlusion height scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedUnsignedType_JSONMetaData_2(&property, 1, 320, 3), 1.0f, 3.2e+02f, 1.0f, 0),
                "Num Steps", "Parallax occlusion max pases"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, PARALLAX_INNER_LAYER_USCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer U Scale", "Parallax inner layer U scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, PARALLAX_INNER_LAYER_VSCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, -1e+02f, 1e+02f, 3), -1e+02f, 1e+02f, 0.1f, 1),
                "Inner Layer V Scale", "Parallax inner layer V scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, PARALLAX_REFRACTION_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Refraction Scale", "Parallax inner refraction scale"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, PARALLAX_LAYER_THICKNESS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 5.0f, 5e+02f, 3), 5.0f, 5e+02f, 0.1f, 1),
                "Layer Thickness", "Parallax layer thickness"),
            PARALLAX_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVIRONMENT_MAPPING_WINDOW_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Window", "Window environment mapping"),
            ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVIRONMENT_MAPPING_EYE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Eye", "Eye environment mapping"),
            ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, ENVIRONMENT_MAPPING_LIGHT_FADE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Light Fade", "Environment mapping light fade"),
            ENVIRONMENT_MAPPING_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, HAIR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Hair", "Whether or not hair is enabled"),
            HAIR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, HAIR_TINT_COLOR_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateColorType(&property),
                "Hair Tint", "Hair tint color"),
            HAIR_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TREE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Enable Tree", "Whether or not tree is enabled"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, FACEGEN_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Enable Facegen", "Whether or not facegen is enabled"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, SKINTINT_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Skin Tint", "Whether or not this is a skin tint material"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TESSELLATE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Tessellate", "Whether or not this object should be tessellated"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 3.6e+02f, 3), 0.0f, 1.0f, 0.001f, 3),
                "Scale", "Grayscale to palette scale"),
            GRAYSCALE_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TESSELLATION_PNSCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 1.0f, 3), 0.0f, 1.0f, 0.01f, 1),
                "PN Triangles Scale", "0 ==  flat tessellation, 1 == full PN Triangles."),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TESSELLATION_FADEDISTANCE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.01f, 1e+06f, 3), 0.01f, 1e+06f, 1.0f, 1),
                "Distance(m) at which Tessellation starts to fade in", "## is distance in meters"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, DISPLACEMENT_BIAS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, -1.0f, 1.0f, 3), -1.0f, 1.0f, 0.01f, 1),
                "Displacement Texture  Bias", "Value to add to the displacement before scale."),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, DISPLACEMENT_SCALE_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_AddSpinnerData(BGSJSONUtil_CreateRangedType_JSONMetaData_2(&property, 0.0f, 2e+01f, 3), 0.0f, 1.0f, 0.01f, 1),
                "Displacement Texture Scale", "Value to multiply the biased displacement by before offsetting tessellated verts"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TESSELLATION_DOMINANTUV_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Needs Dominant UV", "Whether or not this mesh needs dominant data generated for displacement"),
            MISC_GROUP_JSON_VALUE));

    PublishProperty(schema, property, copy, TESSELLATION_NORMALS_JSON_NAME,
        BGSJSONUtil_AddGroup(
            BGSJSONUtil_AttachHelpData(BGSJSONUtil_CreateBoolType(&property),
                "Needs Crackfree Normals", "Whether or not this mesh needs crackfree normals data generated"),
            MISC_GROUP_JSON_VALUE));

    Json_Value_dtor(&property);
}
}   // namespace ns_BSShader_Util_BSLightingShader_MetaData

// @f4 0x1427c7da0
namespace ns_BSShader_Util_SetJSONTextureName {
struct StringToken {
    StringToken* InitFromString(const char* str);
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Source {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual const char* getName(int index);
};

extern "C" {
    extern char str_empty;
}

void* Json_Value_operator_index_char_jsoncpp(void* manager, void* key);
void Json_Value_operator_assign(void* holder, StringToken* token);
StringToken* Json_Value_ctor_bool(StringToken* token, bool flag);

void BSShader_Util_SetJSONTextureName(void* arg1, void* arg2, void* arg3, Source* arg4, int index)
{
    StringToken token;
    const char* name = arg4->getName(index);
    StringToken* first = token.InitFromString(name ? name : &str_empty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arg1, arg2), first);
    int empty = (name == 0) || (*name == 0);
    StringToken* second = Json_Value_ctor_bool(&token, !(uint8_t)empty);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(arg1, arg3), second);
}
}   // namespace ns_BSShader_Util_SetJSONTextureName

// @f4 0x1427c7e70
namespace ns_BSShader_Util_BSShader_CollectValues {
struct JsonValue {
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct Material {
    uint8_t stateBeforeWetnessControlScreenSpaceReflections[0x54];
    bool wetnessControlScreenSpaceReflections;
    uint8_t stateBeforeAlpha[0xb];
    float alpha;
    uint8_t stateBeforeBlending[0x14];
    bool blending;
    uint8_t stateBeforeSourceBlend[0x3];
    uint32_t sourceBlend;
    uint32_t destinationBlend;
    bool alphaTest;
    uint8_t stateBeforeAlphaTestRef[0x7];
    uint8_t alphaTestRef;
    uint8_t stateBeforeDecal[0x4];
    bool decal;
    uint8_t stateBeforeDecalNoFade[0x2];
    bool decalNoFade;
    uint8_t stateBeforeTwoSided[0x4];
    bool twoSided;
    uint8_t stateBeforeScreenSpaceReflections[0x9];
    bool screenSpaceReflections;
    bool nonOccluder;
    bool skewSpecularAlpha;
    uint8_t stateBeforeZBufferWrite[0x13];
    bool zBufferWrite;
    bool zBufferTest;
    bool refraction;
    float refractionPower;
    bool refractionFalloff;
    uint8_t stateBeforeEnvironmentMapping[0xb9];
    bool environmentMapping;
    uint8_t stateBeforeEnvironmentMappingMaskScale[0x5];
    float environmentMappingMaskScale;
    uint8_t stateBeforeUOffset[0x28];
    float uOffset;
    float vOffset;
    float uScale;
    float vScale;
    bool grayscaleToPaletteColor;
    uint8_t stateBeforeTilingMode[0x1b];
    uint32_t tilingMode;
};

extern const char* TILE_U_JSON_NAME;
extern const char* TILE_V_JSON_NAME;
extern const char* U_OFFSET_JSON_NAME;
extern const char* V_OFFSET_JSON_NAME;
extern const char* U_SCALE_JSON_NAME;
extern const char* V_SCALE_JSON_NAME;
extern const char* ALPHA_JSON_NAME;
extern const char* ALPHA_BLEND_MODE_JSON_NAME;
extern const char* ALPHA_TEST_REF_JSON_NAME;
extern const char* ALPHA_TEST_JSON_NAME;
extern const char* ZBUFFER_WRITE_JSON_NAME;
extern const char* ZBUFFER_TEST_JSON_NAME;
extern const char* SCREENSPACEREFLECTION_JSON_NAME;
extern const char* WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME;
extern const char* DECAL_JSON_NAME;
extern const char* TWO_SIDED_JSON_NAME;
extern const char* DECAL_NO_FADE_JSON_NAME;
extern const char* REFRACTION_JSON_NAME;
extern const char* REFRACTION_FALLOFF_JSON_NAME;
extern const char* REFRACTION_POWER_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME;
extern const char* GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME;
extern const char* NONOCCLUDER_JSON_NAME;
extern const char* SKEW_SPECULAR_ALPHA_JSON_NAME;
extern const char* BLEND_MODE_NONE;
extern const char* BLEND_MODE_STANDARD;
extern const char* BLEND_MODE_ADDITIVE;
extern const char* BLEND_MODE_MULTIPLICATIVE;

JsonValue* Json_Value_ctor_char_jsoncpp_2(JsonValue* value, const char* text);
JsonValue* Json_Value_ctor_double(JsonValue* value, double number);
JsonValue* Json_Value_ctor_bool(JsonValue* value, bool flag);
JsonValue* Json_Value_ctor_int(JsonValue* value, unsigned number);
JsonValue* Json_Value_operator_index_char_jsoncpp(JsonValue* object, const char* key);
JsonValue* Json_Value_operator_assign(JsonValue* value, const JsonValue* other);

void BSShader_Util_BSShader_CollectValues(JsonValue* root, const Material* material)
{
    JsonValue value;
    bool tileU = false;
    bool tileV = false;
    switch (material->tilingMode) {
        case 1: tileV = true; break;
        case 2: tileU = true; break;
        case 3: tileU = tileV = true; break;
    }
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, TILE_U_JSON_NAME), Json_Value_ctor_bool(&value, tileU));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, TILE_V_JSON_NAME), Json_Value_ctor_bool(&value, tileV));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, U_OFFSET_JSON_NAME), Json_Value_ctor_double(&value, material->uOffset));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, V_OFFSET_JSON_NAME), Json_Value_ctor_double(&value, material->vOffset));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, U_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->uScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, V_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->vScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ALPHA_JSON_NAME), Json_Value_ctor_double(&value, material->alpha));
    const char* blendMode = BLEND_MODE_NONE;
    if (material->blending) {
        if (material->sourceBlend == 6) {
            if (material->destinationBlend == 7)
                blendMode = BLEND_MODE_STANDARD;
            else if (material->destinationBlend == 0)
                blendMode = BLEND_MODE_ADDITIVE;
        } else if (material->sourceBlend == 4 && material->destinationBlend == 1) {
            blendMode = BLEND_MODE_MULTIPLICATIVE;
        }
    }
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ALPHA_BLEND_MODE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, blendMode));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ALPHA_TEST_REF_JSON_NAME), Json_Value_ctor_int(&value, material->alphaTestRef));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ALPHA_TEST_JSON_NAME), Json_Value_ctor_bool(&value, material->alphaTest));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ZBUFFER_WRITE_JSON_NAME), Json_Value_ctor_bool(&value, material->zBufferWrite));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ZBUFFER_TEST_JSON_NAME), Json_Value_ctor_bool(&value, material->zBufferTest));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SCREENSPACEREFLECTION_JSON_NAME), Json_Value_ctor_bool(&value, material->screenSpaceReflections));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WETNESS_CONTROL_SCREENSPACEREFLECTION_JSON_NAME), Json_Value_ctor_bool(&value, material->wetnessControlScreenSpaceReflections));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, DECAL_JSON_NAME), Json_Value_ctor_bool(&value, material->decal));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, TWO_SIDED_JSON_NAME), Json_Value_ctor_bool(&value, material->twoSided));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, DECAL_NO_FADE_JSON_NAME), Json_Value_ctor_bool(&value, material->decalNoFade));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, NONOCCLUDER_JSON_NAME), Json_Value_ctor_bool(&value, material->nonOccluder));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SKEW_SPECULAR_ALPHA_JSON_NAME), Json_Value_ctor_bool(&value, material->skewSpecularAlpha));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, REFRACTION_JSON_NAME), Json_Value_ctor_bool(&value, material->refraction));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, REFRACTION_FALLOFF_JSON_NAME), Json_Value_ctor_bool(&value, material->refractionFalloff));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, REFRACTION_POWER_JSON_NAME), Json_Value_ctor_double(&value, material->refractionPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVIRONMENT_MAPPING_JSON_NAME), Json_Value_ctor_bool(&value, material->environmentMapping));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVIRONMENT_MAPPING_MASK_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->environmentMappingMaskScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, GRAYSCALE_TO_PALETTE_COLOR_JSON_NAME), Json_Value_ctor_bool(&value, material->grayscaleToPaletteColor));
}
}   // namespace ns_BSShader_Util_BSShader_CollectValues

// @f4 0x1427c8390
namespace ns_BSShader_Util_BSEffectShader_CollectValues {
extern float RAD_TO_DEG_BSShaderData;

struct JsonValue
{
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct MaterialTextureSet;

struct EffectMaterial {
    uint8_t materialStateBeforeBaseColorRed[0x1c];
    float baseColorRed;
    float baseColorGreen;
    float baseColorBlue;
    float fBaseColorScale;
    float fLightingInfluence;
    uint8_t iEnvmapMinLOD;
    uint8_t materialStateBeforeBBloodEnabled[0x6a];
    bool bBloodEnabled;
    uint8_t materialStateBeforeBEffectLightingEnabled[0x1];
    bool bEffectLightingEnabled;
    uint8_t materialStateBeforeBFalloffEnabled[0xf1];
    bool bFalloffEnabled;
    bool bFalloffColorEnabled;
    uint8_t materialStateBeforeFFalloffStartAngle[0x3];
    float fFalloffStartAngle;
    float fFalloffStopAngle;
    float fFalloffStartOpacity;
    float fFalloffStopOpacity;
    bool bSoftEnabled;
    uint8_t materialStateBeforeFSoftDepth[0x3];
    float fSoftDepth;
    uint8_t materialStateBeforeBGrayscaleToPaletteAlpha[0x11];
    bool bGrayscaleToPaletteAlpha;
    uint8_t materialStateBeforeTextureSet[0x12];
    MaterialTextureSet* textureSet;
};

extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern const char* HAS_NORMAL_TEXTURE_JSON_NAME;
extern const char* HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* HAS_ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME;
extern const char* BASE_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* HAS_BASE_TEXTURE_JSON_NAME;
extern const char* BLOOD_ENABLED_JSON_NAME;
extern const char* EFFECT_LIGHTING_ENABLED_JSON_NAME;
extern const char* FALLOFF_ENABLED_JSON_NAME;
extern const char* FALLOFF_COLOR_JSON_NAME;
extern const char* HAS_GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME;
extern const char* SOFT_ENABLED_JSON_NAME;
extern const char* BASE_COLOR_JSON_NAME;
extern const char* BASE_COLOR_SCALE_JSON_NAME;
extern const char* FALLOFF_START_ANGLE_JSON_NAME;
extern const char* FALLOFF_START_OPACITY_JSON_NAME;
extern const char* FALLOFF_STOP_ANGLE_JSON_NAME;
extern const char* FALLOFF_STOP_OPACITY_JSON_NAME;
extern const char* LIGHTING_INFLUENCE_JSON_NAME;
extern const char* ENVMAP_MIN_LOD_JSON_NAME;
extern const char* SOFT_DEPTH_JSON_NAME;


void BSShader_Util_BSShader_CollectValues(JsonValue* root, const EffectMaterial* material);
void BSShader_Util_SetJSONTextureName(JsonValue* root, const char* textureKey, const char* enableKey, MaterialTextureSet* textures, int32_t slot);
JsonValue* Json_Value_ctor_char_jsoncpp_2(JsonValue* value, const char* text);
JsonValue* Json_Value_ctor_double(JsonValue* value, double number);
JsonValue* Json_Value_ctor_bool(JsonValue* value, bool flag);
JsonValue* Json_Value_operator_index_char_jsoncpp(JsonValue* object, const char* key);
JsonValue* Json_Value_operator_assign(JsonValue* value, const JsonValue* other);

JsonValue* Json_Value_ctor_int(JsonValue* value, unsigned number);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}


void BSShader_Util_BSEffectShader_CollectValues(JsonValue* root, const EffectMaterial* material) {
    JsonValue value;
    char color[8];
    if (MaterialTextureSet* textures = material->textureSet) {
        BSShader_Util_SetJSONTextureName(root, BASE_TEXTURE_JSON_NAME, HAS_BASE_TEXTURE_JSON_NAME, textures, 0);
        BSShader_Util_SetJSONTextureName(root, GRAYSCALE_TEXTURE_JSON_NAME, HAS_GRAYSCALE_TEXTURE_JSON_NAME, textures, 1);
        BSShader_Util_SetJSONTextureName(root, ENVIRONMENT_MAP_TEXTURE_JSON_NAME, HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME, textures, 2);
        BSShader_Util_SetJSONTextureName(root, NORMAL_TEXTURE_JSON_NAME, HAS_NORMAL_TEXTURE_JSON_NAME, textures, 3);
        BSShader_Util_SetJSONTextureName(root, ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME, HAS_ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME, textures, 4);
    } else {
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, BASE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, GRAYSCALE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVIRONMENT_MAP_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, NORMAL_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVIRONMENT_MAP_MASK_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
    }
    BSShader_Util_BSShader_CollectValues(root, material);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, BLOOD_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material->bBloodEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, EFFECT_LIGHTING_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material->bEffectLightingEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FALLOFF_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material->bFalloffEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FALLOFF_COLOR_JSON_NAME), Json_Value_ctor_bool(&value, material->bFalloffColorEnabled));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, GRAYSCALE_TO_PALETTE_ALPHA_JSON_NAME), Json_Value_ctor_bool(&value, material->bGrayscaleToPaletteAlpha));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SOFT_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material->bSoftEnabled));
    FormatColor(color, material->baseColorRed, material->baseColorGreen, material->baseColorBlue);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, BASE_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, BASE_COLOR_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->fBaseColorScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FALLOFF_START_ANGLE_JSON_NAME), Json_Value_ctor_double(&value, acosf(material->fFalloffStartAngle) * RAD_TO_DEG_BSShaderData));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FALLOFF_STOP_ANGLE_JSON_NAME), Json_Value_ctor_double(&value, acosf(material->fFalloffStopAngle) * RAD_TO_DEG_BSShaderData));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FALLOFF_START_OPACITY_JSON_NAME), Json_Value_ctor_double(&value, material->fFalloffStartOpacity));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FALLOFF_STOP_OPACITY_JSON_NAME), Json_Value_ctor_double(&value, material->fFalloffStopOpacity));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, LIGHTING_INFLUENCE_JSON_NAME), Json_Value_ctor_double(&value, material->fLightingInfluence));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVMAP_MIN_LOD_JSON_NAME), Json_Value_ctor_int(&value, material->iEnvmapMinLOD));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SOFT_DEPTH_JSON_NAME), Json_Value_ctor_double(&value, material->fSoftDepth));
}
}   // namespace ns_BSShader_Util_BSEffectShader_CollectValues

// @f4 0x1427c88e0
namespace ns_BSShader_Util_BSLightingShader_CollectValues {
struct JsonValue
{
    uint64_t data;
    uint32_t kind;
    void* comments;
    intptr_t start;
    intptr_t limit;
};

struct MaterialTextureSet;
typedef const char* (*TexturePath)(MaterialTextureSet* textures, uint32_t slot);

struct MaterialTextureSet
{
    const TexturePath* vtable;
};

// Lighting shader material settings, as saved to a material (BGSM) file.
struct LightingMaterial
{
    uint8_t unmapped0[0x8];
    bool specularEnabled;
    uint8_t unmapped9[0x3];
    float specularRed;
    float specularGreen;
    float specularBlue;
    float specularMult;
    float emittanceRed;
    float emittanceGreen;
    float emittanceBlue;
    uint8_t unmapped28[0xc];
    float smoothness;
    float fresnelPower;
    float wetnessControlSpecScale;
    float wetnessControlSpecPowerScale;
    float wetnessControlSpecMin;
    float wetnessControlEnvMapScale;
    float wetnessControlFresnelPower;
    float wetnessControlMetalness;
    uint8_t unmapped54[0x4];
    BSFixedString rootMaterialPath;
    uint8_t unmapped60[0x4];
    float emittanceMult;
    float grayscaleToPaletteScale;
    bool emitEnabled;
    uint8_t unmapped6d[0x20];
    bool enableEditorAlphaRef;
    uint8_t unmapped8e[0x2];
    bool modelSpaceNormals;
    uint8_t unmapped91[0x1];
    bool externalEmittance;
    bool hideSecret;
    uint8_t unmapped94[0x2];
    bool facegen;
    bool skinTint;
    bool hair;
    uint8_t unmapped99[0x1];
    bool tree;
    uint8_t unmapped9b[0x3];
    bool castShadows;
    bool receiveShadows;
    bool dissolveFade;
    uint8_t unmappeda1[0x1];
    bool assumeShadowmask;
    uint8_t unmappeda3[0x3];
    bool tessellate;
    bool backLighting;
    bool subsurfaceLighting;
    bool rimLighting;
    uint8_t unmappedaa[0x2];
    float subsurfaceLightingRolloff;
    float rimPower;
    float backLightPower;
    bool anisoLighting;
    uint8_t unmappedb9[0x93];
    float parallaxOcclusionHeightScale;
    float parallaxOcclusionMaxPasses;
    float parallaxLayerThickness;
    float parallaxRefractionScale;
    float parallaxInnerLayerUScale;
    float parallaxInnerLayerVScale;
    uint8_t unmapped164[0x17];
    bool environmentMappingEye;
    bool environmentMappingWindow;
    uint8_t unmapped17d[0x43];
    float hairTintRed;
    float hairTintGreen;
    float hairTintBlue;
    uint8_t unmapped1cc[0x4];
    MaterialTextureSet* textureSet;
};

extern const char* DIFFUSE_TEXTURE_JSON_NAME;
extern const char* NORMAL_TEXTURE_JSON_NAME;
extern const char* SMOOTHSPEC_TEXTURE_JSON_NAME;
extern const char* ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* GLOW_TEXTURE_JSON_NAME;
extern const char* INNER_LAYER_TEXTURE_JSON_NAME;
extern const char* WRINKLES_TEXTURE_JSON_NAME;
extern const char* HAS_DIFFUSE_TEXTURE_JSON_NAME;
extern const char* HAS_NORMAL_TEXTURE_JSON_NAME;
extern const char* HAS_SMOOTHSPEC_TEXTURE_JSON_NAME;
extern const char* HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME;
extern const char* HAS_GLOW_TEXTURE_JSON_NAME;
extern const char* HAS_INNER_LAYER_TEXTURE_JSON_NAME;
extern const char* HAS_WRINKLES_TEXTURE_JSON_NAME;
extern const char* ENABLE_EDITOR_ALPHA_REF_JSON_NAME;
extern const char* RIM_LIGHTING_JSON_NAME;
extern const char* RIM_POWER_JSON_NAME;
extern const char* BACK_LIGHT_POWER_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_JSON_NAME;
extern const char* SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME;
extern const char* SPECULAR_ENABLED_JSON_NAME;
extern const char* SPECULAR_COLOR_JSON_NAME;
extern const char* SPECULAR_MULT_JSON_NAME;
extern const char* SMOOTHNESS_JSON_NAME;
extern const char* FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_SPEC_MIN_JSON_NAME;
extern const char* WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME;
extern const char* WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME;
extern const char* WETNESS_CONTROL_METALNESS_JSON_NAME;
extern const char* ANISO_LIGHTING_JSON_NAME;
extern const char* EMIT_ENABLED_JSON_NAME;
extern const char* EMIT_COLOR_JSON_NAME;
extern const char* EMITTANCE_MULT_JSON_NAME;
extern const char* MODEL_SPACE_NORMALS_JSON_NAME;
extern const char* EXTERNAL_EMITTANCE_JSON_NAME;
extern const char* BACK_LIGHTING_JSON_NAME;
extern const char* RECEIVE_SHADOWS_JSON_NAME;
extern const char* HIDE_SECRET_JSON_NAME;
extern const char* CAST_SHADOWS_JSON_NAME;
extern const char* DISSOLVE_FADE_JSON_NAME;
extern const char* ASSUME_SHADOWMASK_JSON_NAME;
extern const char* GLOWMAP_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME;
extern const char* PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_USCALE_JSON_NAME;
extern const char* PARALLAX_INNER_LAYER_VSCALE_JSON_NAME;
extern const char* PARALLAX_REFRACTION_SCALE_JSON_NAME;
extern const char* PARALLAX_LAYER_THICKNESS_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_WINDOW_JSON_NAME;
extern const char* ENVIRONMENT_MAPPING_EYE_JSON_NAME;
extern const char* HAIR_JSON_NAME;
extern const char* HAIR_TINT_COLOR_JSON_NAME;
extern const char* TREE_JSON_NAME;
extern const char* FACEGEN_JSON_NAME;
extern const char* SKINTINT_JSON_NAME;
extern const char* TESSELLATE_JSON_NAME;
extern const char* GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* HAS_GRAYSCALE_TEXTURE_JSON_NAME;
extern const char* DISPLACEMENT_TEXTURE_JSON_NAME;
extern const char* HAS_DISPLACEMENT_TEXTURE_JSON_NAME;
extern const char* ROOT_MATERIAL_PATH_JSON_NAME;
extern const char* GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME;

void BSShader_Util_BSShader_CollectValues(JsonValue* root);
void BSShader_Util_SetJSONTextureName(JsonValue* root, const char* textureKey, const char* enableKey, MaterialTextureSet* textures, int32_t slot);
JsonValue* Json_Value_ctor_char_jsoncpp_2(JsonValue* value, const char* text);
JsonValue* Json_Value_ctor_double(JsonValue* value, double number);
JsonValue* Json_Value_ctor_bool(JsonValue* value, bool flag);
JsonValue* Json_Value_operator_index_char_jsoncpp(JsonValue* object, const char* key);
JsonValue* Json_Value_operator_assign(JsonValue* value, const JsonValue* other);
const char* BSFixedString_QString(const BSFixedString* text);

// Writes a color as "#rrggbb".
static inline void FormatColor(char* text, float red, float green, float blue)
{
    text[0] = '#';
    text[7] = 0;
    const uint32_t redByte = static_cast<uint32_t>(red * 255.0f);
    text[1] = "0123456789abcdef"[(redByte >> 4) & 0xf];
    text[2] = "0123456789abcdef"[redByte & 0xf];
    const uint32_t greenByte = static_cast<uint32_t>(green * 255.0f);
    text[3] = "0123456789abcdef"[(greenByte >> 4) & 0xf];
    text[4] = "0123456789abcdef"[greenByte & 0xf];
    const uint32_t blueByte = static_cast<uint32_t>(blue * 255.0f);
    text[5] = "0123456789abcdef"[(blueByte >> 4) & 0xf];
    text[6] = "0123456789abcdef"[blueByte & 0xf];
}

// Saves the material settings into a JSON object, one key per setting; the key names are the extern strings.
void BSShader_Util_BSLightingShader_CollectValues(JsonValue* root, const LightingMaterial* material)
{
    BSShader_Util_BSShader_CollectValues(root);
    JsonValue value;
    char color[8];
    if (MaterialTextureSet* textures = material->textureSet)
    {
        BSShader_Util_SetJSONTextureName(root, DIFFUSE_TEXTURE_JSON_NAME, HAS_DIFFUSE_TEXTURE_JSON_NAME, textures, 0);
        BSShader_Util_SetJSONTextureName(root, NORMAL_TEXTURE_JSON_NAME, HAS_NORMAL_TEXTURE_JSON_NAME, textures, 1);
        BSShader_Util_SetJSONTextureName(root, SMOOTHSPEC_TEXTURE_JSON_NAME, HAS_SMOOTHSPEC_TEXTURE_JSON_NAME, textures, 7);
        BSShader_Util_SetJSONTextureName(root, GRAYSCALE_TEXTURE_JSON_NAME, HAS_GRAYSCALE_TEXTURE_JSON_NAME, textures, 3);
        BSShader_Util_SetJSONTextureName(root, ENVIRONMENT_MAP_TEXTURE_JSON_NAME, HAS_ENVIRONMENT_MAP_TEXTURE_JSON_NAME, textures, 4);
        BSShader_Util_SetJSONTextureName(root, GLOW_TEXTURE_JSON_NAME, HAS_GLOW_TEXTURE_JSON_NAME, textures, 2);
        BSShader_Util_SetJSONTextureName(root, INNER_LAYER_TEXTURE_JSON_NAME, HAS_INNER_LAYER_TEXTURE_JSON_NAME, textures, 6);
        BSShader_Util_SetJSONTextureName(root, WRINKLES_TEXTURE_JSON_NAME, HAS_WRINKLES_TEXTURE_JSON_NAME, textures, 5);
        BSShader_Util_SetJSONTextureName(root, DISPLACEMENT_TEXTURE_JSON_NAME, HAS_DISPLACEMENT_TEXTURE_JSON_NAME, textures, 8);
    }
    else
    {
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, DIFFUSE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, NORMAL_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SMOOTHSPEC_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, GRAYSCALE_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVIRONMENT_MAP_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, GLOW_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, INNER_LAYER_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WRINKLES_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
        Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, DISPLACEMENT_TEXTURE_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, ""));
    }

    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENABLE_EDITOR_ALPHA_REF_JSON_NAME), Json_Value_ctor_bool(&value, material->enableEditorAlphaRef));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, RIM_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material->rimLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, RIM_POWER_JSON_NAME), Json_Value_ctor_double(&value, material->rimPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, BACK_LIGHT_POWER_JSON_NAME), Json_Value_ctor_double(&value, material->backLightPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SUBSURFACE_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material->subsurfaceLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SUBSURFACE_LIGHTING_ROLLOFF_JSON_NAME), Json_Value_ctor_double(&value, material->subsurfaceLightingRolloff));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SPECULAR_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material->specularEnabled));
    FormatColor(color, material->specularRed, material->specularGreen, material->specularBlue);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SPECULAR_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SPECULAR_MULT_JSON_NAME), Json_Value_ctor_double(&value, material->specularMult));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SMOOTHNESS_JSON_NAME), Json_Value_ctor_double(&value, material->smoothness));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FRESNEL_POWER_JSON_NAME), Json_Value_ctor_double(&value, material->fresnelPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WETNESS_CONTROL_SPEC_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->wetnessControlSpecScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WETNESS_CONTROL_SPEC_POWER_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->wetnessControlSpecPowerScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WETNESS_CONTROL_SPEC_MIN_JSON_NAME), Json_Value_ctor_double(&value, material->wetnessControlSpecMin));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WETNESS_CONTROL_ENV_MAP_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->wetnessControlEnvMapScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WETNESS_CONTROL_FRESNEL_POWER_JSON_NAME), Json_Value_ctor_double(&value, material->wetnessControlFresnelPower));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, WETNESS_CONTROL_METALNESS_JSON_NAME), Json_Value_ctor_double(&value, material->wetnessControlMetalness));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ROOT_MATERIAL_PATH_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, BSFixedString_QString(&material->rootMaterialPath)));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ANISO_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material->anisoLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, EMIT_ENABLED_JSON_NAME), Json_Value_ctor_bool(&value, material->emitEnabled));
    FormatColor(color, material->emittanceRed, material->emittanceGreen, material->emittanceBlue);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, EMIT_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, EMITTANCE_MULT_JSON_NAME), Json_Value_ctor_double(&value, material->emittanceMult));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, MODEL_SPACE_NORMALS_JSON_NAME), Json_Value_ctor_bool(&value, material->modelSpaceNormals));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, EXTERNAL_EMITTANCE_JSON_NAME), Json_Value_ctor_bool(&value, material->externalEmittance));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, BACK_LIGHTING_JSON_NAME), Json_Value_ctor_bool(&value, material->backLighting));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, RECEIVE_SHADOWS_JSON_NAME), Json_Value_ctor_bool(&value, material->receiveShadows));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, HIDE_SECRET_JSON_NAME), Json_Value_ctor_bool(&value, material->hideSecret));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, CAST_SHADOWS_JSON_NAME), Json_Value_ctor_bool(&value, material->castShadows));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, DISSOLVE_FADE_JSON_NAME), Json_Value_ctor_bool(&value, material->dissolveFade));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ASSUME_SHADOWMASK_JSON_NAME), Json_Value_ctor_bool(&value, material->assumeShadowmask));
    // Texture slot 2 holds the glow map.
    MaterialTextureSet* textures = material->textureSet;
    const char* glowPath = textures ? textures->vtable[41](textures, 2) : 0;
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, GLOWMAP_JSON_NAME), Json_Value_ctor_bool(&value, glowPath && *glowPath));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, PARALLAX_OCCLUSION_HEIGHT_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->parallaxOcclusionHeightScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, PARALLAX_OCCLUSION_MAX_PASSES_JSON_NAME), Json_Value_ctor_double(&value, material->parallaxOcclusionMaxPasses));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, PARALLAX_INNER_LAYER_USCALE_JSON_NAME), Json_Value_ctor_double(&value, material->parallaxInnerLayerUScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, PARALLAX_INNER_LAYER_VSCALE_JSON_NAME), Json_Value_ctor_double(&value, material->parallaxInnerLayerVScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, PARALLAX_REFRACTION_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->parallaxRefractionScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, PARALLAX_LAYER_THICKNESS_JSON_NAME), Json_Value_ctor_double(&value, material->parallaxLayerThickness));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVIRONMENT_MAPPING_WINDOW_JSON_NAME), Json_Value_ctor_bool(&value, material->environmentMappingWindow));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, ENVIRONMENT_MAPPING_EYE_JSON_NAME), Json_Value_ctor_bool(&value, material->environmentMappingEye));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, HAIR_JSON_NAME), Json_Value_ctor_bool(&value, material->hair));
    FormatColor(color, material->hairTintRed, material->hairTintGreen, material->hairTintBlue);
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, HAIR_TINT_COLOR_JSON_NAME), Json_Value_ctor_char_jsoncpp_2(&value, color));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, GRAYSCALE_TO_PALETTE_SCALE_JSON_NAME), Json_Value_ctor_double(&value, material->grayscaleToPaletteScale));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, TREE_JSON_NAME), Json_Value_ctor_bool(&value, material->tree));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, FACEGEN_JSON_NAME), Json_Value_ctor_bool(&value, material->facegen));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, SKINTINT_JSON_NAME), Json_Value_ctor_bool(&value, material->skinTint));
    Json_Value_operator_assign(Json_Value_operator_index_char_jsoncpp(root, TESSELLATE_JSON_NAME), Json_Value_ctor_bool(&value, material->tessellate));
}
}   // namespace ns_BSShader_Util_BSLightingShader_CollectValues

// @f4 0x1427c9620
namespace ns_LoadJSONTexture {
namespace Json {
class Value {
public:
    bool isMember(const char* key) const;
    const Value& operator[](const char* key) const;
    const char* asCString() const;
};
}

class BSShaderProperty {
public:
    enum TextureTypeEnum {
        kTextureType_Diffuse = 0
    };
};

class BSShaderTextureSet {
public:
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void V10() = 0;
    virtual void V11() = 0;
    virtual void V12() = 0;
    virtual void V13() = 0;
    virtual void V14() = 0;
    virtual void V15() = 0;
    virtual void V16() = 0;
    virtual void V17() = 0;
    virtual void V18() = 0;
    virtual void V19() = 0;
    virtual void V20() = 0;
    virtual void V21() = 0;
    virtual void V22() = 0;
    virtual void V23() = 0;
    virtual void V24() = 0;
    virtual void V25() = 0;
    virtual void V26() = 0;
    virtual void V27() = 0;
    virtual void V28() = 0;
    virtual void V29() = 0;
    virtual void V30() = 0;
    virtual void V31() = 0;
    virtual void V32() = 0;
    virtual void V33() = 0;
    virtual void V34() = 0;
    virtual void V35() = 0;
    virtual void V36() = 0;
    virtual void V37() = 0;
    virtual void V38() = 0;
    virtual void V39() = 0;
    virtual void V40() = 0;
    virtual void V41() = 0;
    virtual void V42() = 0;
    virtual void V43() = 0;
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aeType, const char* apFilename) = 0;
};

// src: PC_PDB_2019 0x1427c9620
void LoadJSONTexture(
    const char* apFieldName,
    BSShaderProperty::TextureTypeEnum aeType,
    const Json::Value& arRoot,
    BSShaderTextureSet* aspTextureSet) {
    if (arRoot.isMember(apFieldName)) {
        const char* pPath = arRoot[apFieldName].asCString();
        if (pPath && *pPath != '\0') {
            if (*pPath == '\\' || *pPath == '/') {
                ++pPath;
            }
            char tempPath[260];
            char* pDst = tempPath;
            while (*pPath != '\0') {
                if (*pPath == '\\' && pPath[1] == '\\') {
                    *pDst++ = '\\';
                    pPath += 2;
                } else {
                    *pDst++ = *pPath++;
                }
            }
            *pDst = '\0';
            aspTextureSet->SetTextureFilename(aeType, tempPath);
        } else {
            aspTextureSet->SetTextureFilename(aeType, "");
        }
    }
}
}   // namespace ns_LoadJSONTexture

// @f4 0x1427c9700
namespace ns_BSShaderData_lambda_5c5aac7f_operator_call {
// Heap string: text pointer and lengths.
struct PathString
{
    char* text;
    uint16_t length;
    uint16_t capacity;

    void BSFixedString_ctor();                             // empty string
    uint32_t BSFixedString_QLength() const;                   // length
    const char* BSFixedString_QString() const;                // text
    void BSFixedString_operator_shl(const char* other);            // assign text
    void BSFixedString_operator_assign(const PathString& other);      // assign string
};

struct PathUtility
{
    PathString BSShaderData_lambda_5c5aac7f_operator_call(const PathString& path);
};

// Returns the path without a leading slash or backslash.
PathString PathUtility::BSShaderData_lambda_5c5aac7f_operator_call(const PathString& path)
{
    PathString result;
    result.BSFixedString_ctor();
    if (path.BSFixedString_QLength() && (path.BSFixedString_QString()[0] == '\\' || path.BSFixedString_QString()[0] == '/'))
        result.BSFixedString_operator_shl(path.BSFixedString_QString() + 1);
    else
        result.BSFixedString_operator_assign(path);
    return result;
}
}   // namespace ns_BSShaderData_lambda_5c5aac7f_operator_call

// @f4 0x1427c9780
namespace ns_BSShaderData_lambda_5c5aac7f_helper_func_cdecl {
void BSShaderData_lambda_5c5aac7f_operator_call(int, void*, void*);

void* BSShaderData_lambda_5c5aac7f_helper_func_cdecl(void* apArg1, void* apArg2)
{
    BSShaderData_lambda_5c5aac7f_operator_call(0, apArg1, apArg2);
    return apArg1;
}
}   // namespace ns_BSShaderData_lambda_5c5aac7f_helper_func_cdecl

// @f4 0x1427c97c0
// src: PC_PDB_2019 <lambda_7c49c534e887e60561c30b4c17d33e30>::operator() (bsshaderdata.cpp:2610)
namespace ns_BSShaderData_lambda_7c49c534_operator_call {
void BSShaderData_LoadAndApplyMaterialData(void*, void*);

int BSShaderData_lambda_7c49c534_operator_call(void* apArg1, void* apArg2)
{
    BSShaderData_LoadAndApplyMaterialData(apArg2, apArg2);
    return 0;
}
}   // namespace ns_BSShaderData_lambda_7c49c534_operator_call

// @f4 0x1427c97e0
// src: PC_PDB_2019 <lambda_7c49c534e887e60561c30b4c17d33e30>::<helper_func_cdecl> (bsshaderdata.cpp:2610)
namespace ns_BSShaderData_lambda_7c49c534_helper_func_cdecl {
void BSShaderData_LoadAndApplyMaterialData();

int BSShaderData_lambda_7c49c534_helper_func_cdecl()
{
    BSShaderData_LoadAndApplyMaterialData();
    return 0;
}
}   // namespace ns_BSShaderData_lambda_7c49c534_helper_func_cdecl

// @f4 0x1427c9820
namespace ns_BSShaderData_lambda_dd84045e_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSShaderData_lambda_dd84045e_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSShaderData_lambda_dd84045e_operator_call

// @f4 0x1427c98a0
namespace ns_BSShaderData_lambda_46d5e3f6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool BSShaderData_lambda_46d5e3f6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSShaderData_lambda_46d5e3f6_operator_call

// @f4 0x1427c9930
namespace ns_BSShaderData_lambda_c5905188_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderData_lambda_c5905188_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSShaderData_lambda_c5905188_operator_call

// @f4 0x1427c9950
namespace ns_BSShaderData_lambda_c5905188_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderData_lambda_c5905188_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSShaderData_lambda_c5905188_helper_func_cdecl

// @f4 0x1427c99a0
namespace ns_BSShaderData_lambda_45173be8_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool BSShaderData_lambda_45173be8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_BSShaderData_lambda_45173be8_operator_call

// @f4 0x1427c99c0
namespace ns_BSShaderData_lambda_45173be8_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool BSShaderData_lambda_45173be8_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, item);
    return true;
}
}   // namespace ns_BSShaderData_lambda_45173be8_helper_func_cdecl

// @f4 0x1427c99f0
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor {
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

struct MaterialColor {
  float red, green, blue;
};

// src: the lighting material reader uses this routine to deserialize its
// specular RGB color.
MaterialReader &ReadMaterialColor(MaterialReader &reader,
                                  MaterialColor &color) {
  uint8_t *destination = reinterpret_cast<uint8_t *>(&color);
  for (uint32_t i = 0; i < sizeof(color); ++i) {
    *destination++ = *reader.cursor;
    ++reader.cursor;
  }
  return reader;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiColor

// @f4 0x1427c9a70
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty {
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

extern "C" void* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty_Struct* self, uint8_t* out)
{
    out[0] = *self->cursor;
    ++self->cursor;
    out[1] = *self->cursor;
    ++self->cursor;
    out[2] = *self->cursor;
    ++self->cursor;
    out[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_NiAlphaProperty

// @f4 0x1427c9ac0
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSGraphics {
// Stand-in for the byte-stream reader object. The read cursor lives at offset 0x10.
struct ByteStreamReader {
    uint64_t reserved00;
    uint64_t reserved08;
    uint8_t* cursor;
};

// Read four consecutive bytes from the stream into dst, advancing the cursor.
// src: reasoned name - byte-wise 4-byte read from a stream cursor
ByteStreamReader* ReadStreamBytes4(ByteStreamReader* self, uint8_t* dst)
{
    dst[0] = *self->cursor;
    ++self->cursor;
    dst[1] = *self->cursor;
    ++self->cursor;
    dst[2] = *self->cursor;
    ++self->cursor;
    dst[3] = *self->cursor;
    ++self->cursor;
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSGraphics

// @f4 0x1427c9b10
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char {
// Reasoned: a byte writer (write position at 0x10); appends one byte and returns itself.
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer
{
    BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer& BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char(char c);

    uint8_t unk00[0x10];
    char*   cursor; // 0x10
};

BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer& BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char_Writer::BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char(char c)
{
    *cursor = c;
    ++cursor;
    return *this;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_char

// @f4 0x1427c9b20
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiColor {
struct BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiColor(BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiPoint3_Struct* self, const uint8_t* src)
{
    const uint8_t* p = src + 2;
    uint64_t count = 2;
    do
    {
        self->unk10[0] = p[-2];
        ++self->unk10;
        self->unk10[0] = p[-1];
        ++self->unk10;
        self->unk10[0] = p[0];
        ++self->unk10;
        self->unk10[0] = p[1];
        ++self->unk10;
        self->unk10[0] = p[2];
        ++self->unk10;
        self->unk10[0] = p[3];
        ++self->unk10;
        p += 6;
        --count;
    } while (count != 0);
    return self;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_cast_NiColor

// @f4 0x1427c9ba0
namespace ns_BSStreamer_BaseT_operator_cast_enum_NiAlphaProperty_AlphaFunction {
struct ByteWriter
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

ByteWriter* BSStreamer_BaseT_operator_cast_enum_NiAlphaProperty_AlphaFunction(ByteWriter* writer, uint32_t value)
{
    uint8_t* bytes = (uint8_t*)&value;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace ns_BSStreamer_BaseT_operator_cast_enum_NiAlphaProperty_AlphaFunction

// @f4 0x1427c9be0
namespace ns_BSStreamer_BaseT_operator_cast_enum_BSGraphics_TextureAddressMode {
struct ByteWriter
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* cursor;
};

ByteWriter* BSStreamer_BaseT_operator_cast_enum_BSGraphics_TextureAddressMode(ByteWriter* writer, uint32_t value)
{
    uint8_t* bytes = (uint8_t*)&value;
    *writer->cursor++ = bytes[0];
    *writer->cursor++ = bytes[1];
    *writer->cursor++ = bytes[2];
    *writer->cursor++ = bytes[3];
    return writer;
}
}   // namespace ns_BSStreamer_BaseT_operator_cast_enum_BSGraphics_TextureAddressMode

// @f4 0x1427c9c20
// src: PC_PDB_2019 BSVisit::TraverseScenegraphGeometries<<lambda_7c49c534e887e60561c30b4c17d33e30> > (bsshaderdata.cpp)
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7c49c534 {
// src: Applies the named material at geometry leaves and visits each child of a node.
struct Node;
struct Leaf;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf* unk40();
};

struct Node {
    uint8_t unk00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

int BSShaderData_LoadAndApplyMaterialData(Leaf* leaf);

int TraverseScenegraphGeometries(Object* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf* leaf = object->unk40()) {
            BSShaderData_LoadAndApplyMaterialData(leaf);
        } else if (Node* node = object->unk20()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object* child = node->children[i];
                result = TraverseScenegraphGeometries(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_7c49c534

// @f4 0x1427c9ce0
namespace ns_BSTArray_ctor_BSEffectShaderPropertyColorController {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor_BSEffectShaderPropertyColorController(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSEffectShaderPropertyColorController

// @f4 0x1427c9d00
namespace ns_BSTArray_ctor_BSEffectShaderPropertyFloatController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSEffectShaderPropertyFloatController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSEffectShaderPropertyFloatController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSEffectShaderPropertyFloatController

// @f4 0x1427c9d20
namespace ns_BSTArray_ctor_BSLightingShaderPropertyColorController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSLightingShaderPropertyColorController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSLightingShaderPropertyColorController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSLightingShaderPropertyColorController

// @f4 0x1427c9d40
namespace ns_BSTArray_ctor_BSLightingShaderPropertyFloatController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSLightingShaderPropertyFloatController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSLightingShaderPropertyFloatController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSLightingShaderPropertyFloatController

// @f4 0x1427c9d60
namespace ns_BSTArray_ctor_BSLightingShaderPropertyUShortController {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSLightingShaderPropertyUShortController: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSLightingShaderPropertyUShortController(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSLightingShaderPropertyUShortController

// @f4 0x1427c9d80
namespace ns_BSLightingShaderMaterial_ctor {
// Base constructor of the object.
void BSLightingShaderMaterialBase_ctor(ConstructedObject* object);

extern const char BSLightingShaderMaterial_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSLightingShaderMaterial_ctor(ConstructedObject* object)
{
    BSLightingShaderMaterialBase_ctor(object);
    object->vtable = &BSLightingShaderMaterial_vftable;
    return object;
}
}   // namespace ns_BSLightingShaderMaterial_ctor

// @f4 0x1427c9dd0
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString {
struct StringPoolEntry;
struct MaterialPath {
  StringPoolEntry *entry;
};
MaterialPath *BSFixedString_ctor_char(MaterialPath *, const char *);
void BSFixedString_dtor(MaterialPath *);
MaterialPath *BSFixedString_operator_assign_2(MaterialPath *destination, MaterialPath *source);
struct MaterialReader {
  const uint8_t *begin;
  const uint8_t *end;
  const uint8_t *cursor;
};

// src: used to read the root material path from a length-prefixed material
// stream.
MaterialReader &ReadMaterialPath(MaterialReader &reader, MaterialPath &path) {
  uint32_t length;
  uint8_t *bytes = reinterpret_cast<uint8_t *>(&length);
  for (size_t i = 0; i < sizeof(length); ++i) {
    *bytes++ = *reader.cursor;
    ++reader.cursor;
  }
  if (length) {
    {
      MaterialPath temporary;
      MaterialPath *decoded = BSFixedString_ctor_char(
          &temporary, reinterpret_cast<const char *>(reader.cursor));
      BSFixedString_operator_assign_2(&path, decoded);
      BSFixedString_dtor(&temporary);
    }
    reader.cursor += length;
  }
  return reader;
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shr_BSFixedString

// @f4 0x1427c9e60
namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString {
// src: PC_PDB_2019 0x1427c9e60
// Writes a fixed string to the stream as a 32-bit length (including the terminator)
// followed by the characters and their terminating zero.

namespace BSStreamer
{
    class ScrapAllocator
    {
    };

    template <class Allocator>
    class BaseT
    {
    public:
        BaseT& operator<<(const BSFixedString& arString);

        void WriteBytes(const void* apSource, unsigned int auiCount)
        {
            const char* source = static_cast<const char*>(apSource);
            for (unsigned int i = 0; i < auiCount; ++i)
            {
                *pCursor = source[i];
                ++pCursor;
            }
        }

        char* pStart;
        char* pEnd;
        char* pCursor;
    };

    template <>
    BaseT<ScrapAllocator>& BaseT<ScrapAllocator>::operator<<(const BSFixedString& arString)
    {
        unsigned int uilen = arString.QLength() + 1;
        const char* text = arString.QString();
        WriteBytes(&uilen, sizeof(uilen));
        WriteBytes(text, uilen);
        return *this;
    }
}
}   // namespace ns_BSStreamer_BaseT_BSStreamer_ScrapAllocator_operator_shl_BSFixedString

// @f4 0x1427c9f70
namespace ns_BSLightingShaderMaterial_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSLightingShaderMaterialBase_dtor(void*, int);

void* BSLightingShaderMaterial_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSLightingShaderMaterialBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSLightingShaderMaterial_scalar_deleting_dtor

// @f4 0x1427c9ff0
namespace ns_BSLightingShaderMaterialBase_IsLightingShaderMaterialEnvmap {
class BSLightingShaderMaterial;

int BSLightingShaderMaterialBase_IsLightingShaderMaterialEnvmap(const BSLightingShaderMaterial*)
{
    return 0;
}
}   // namespace ns_BSLightingShaderMaterialBase_IsLightingShaderMaterialEnvmap

// @f4 0x1427ca000
namespace ns_BSLightingShaderProperty_SetBackLightPower {
// BSLightingShaderProperty_SetBackLightPower: sets the float at +0xB4 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint32_t unkB0;  // B0
    float    value;  // B4
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSLightingShaderProperty_SetBackLightPower(float a_value);
};

void Object::BSLightingShaderProperty_SetBackLightPower(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSLightingShaderProperty_SetBackLightPower

// @f4 0x1427ca010
namespace ns_BSEffectShaderProperty_SetBaseColor_NiColorA {
uint32_t BSEffectShaderProperty_SetBaseColor_NiColorA(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint32_t*>(value2 + 0x48) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x4c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x50) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x54) = value8;
    return value8;
}
}   // namespace ns_BSEffectShaderProperty_SetBaseColor_NiColorA

// @f4 0x1427ca030
namespace ns_BSEffectShaderProperty_SetBaseColorScale {
// BSEffectShaderProperty_SetBaseColorScale: sets the float at +0x84 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint32_t unk80;  // 80
    float    value;  // 84
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSEffectShaderProperty_SetBaseColorScale(float a_value);
};

void Object::BSEffectShaderProperty_SetBaseColorScale(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSEffectShaderProperty_SetBaseColorScale

// @f4 0x1427ca040
namespace ns_BSEffectShaderProperty_SetBaseTextureFilename {
struct Arr {
    char m_arr[0x89];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty_SetBaseTextureFilename(Obj* self) { BSFixedString_operator_assign(&self->m_p->m_arr[0x88]); }
}   // namespace ns_BSEffectShaderProperty_SetBaseTextureFilename

// @f4 0x1427ca050
namespace ns_BSLightingShaderProperty_SetClampNI {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedDwordAt58Offset70(uint32_t* const* fields, uint32_t value) {
    fields[11][28] = value;
}
}   // namespace ns_BSLightingShaderProperty_SetClampNI

// @f4 0x1427ca060
namespace ns_NiAlphaProperty_SetEnableEditorAlphaRef {
// NiAlphaProperty_SetEnableEditorAlphaRef: sets or clears flag 0x8000 of the 16-bit flags at +0x28.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t flags;  // 28

    void NiAlphaProperty_SetEnableEditorAlphaRef(bool a_set);
};

void Object::NiAlphaProperty_SetEnableEditorAlphaRef(bool a_set)
{
    if (a_set) {
        flags |= 0x8000;
    } else {
        flags &= ~0x8000;
    }
}
}   // namespace ns_NiAlphaProperty_SetEnableEditorAlphaRef

// @f4 0x1427ca080
namespace ns_BSEffectShaderProperty_SetEnvMapScale {
// BSEffectShaderProperty_SetEnvMapScale: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSEffectShaderProperty_SetEnvMapScale(float a_value);
};

void Object::BSEffectShaderProperty_SetEnvMapScale(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSEffectShaderProperty_SetEnvMapScale

// @f4 0x1427ca090
namespace ns_BSEffectShaderProperty_SetEnvmapMaskTextureFilename {
struct Arr {
    char m_arr[0xa1];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty_SetEnvmapMaskTextureFilename(Obj* self) { BSFixedString_operator_assign(&self->m_p->m_arr[0xa0]); }
}   // namespace ns_BSEffectShaderProperty_SetEnvmapMaskTextureFilename

// @f4 0x1427ca0a0
namespace ns_BSEffectShaderProperty_SetEnvmapMinLOD {
// src: REASONED writes the provided value through the stored pointer.
void SetNestedByteAt58OffsetB6(uint8_t* const* fields, uint8_t value) {
    fields[11][182] = value;
}
}   // namespace ns_BSEffectShaderProperty_SetEnvmapMinLOD

// @f4 0x1427ca0b0
namespace ns_BSEffectShaderProperty_SetEnvmapTextureFilename {
struct Arr {
    char m_arr[0x99];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty_SetEnvmapTextureFilename(Obj* self) { BSFixedString_operator_assign(&self->m_p->m_arr[0x98]); }
}   // namespace ns_BSEffectShaderProperty_SetEnvmapTextureFilename

// @f4 0x1427ca0c0
namespace ns_BSEffectShaderProperty_SetFalloffData {
uint32_t BSEffectShaderProperty_SetFalloffData(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    *reinterpret_cast<uint32_t*>(value2 + 0x38) = value1;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(value2 + 0x3c) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(value2 + 0x40) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(value2 + 0x44) = value8;
    return value8;
}
}   // namespace ns_BSEffectShaderProperty_SetFalloffData

// @f4 0x1427ca0e0
namespace ns_BSLightingShaderProperty_SetFresnelPower {
// BSLightingShaderProperty_SetFresnelPower: sets the float at +0x90 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    float    value;  // 90
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSLightingShaderProperty_SetFresnelPower(float a_value);
};

void Object::BSLightingShaderProperty_SetFresnelPower(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSLightingShaderProperty_SetFresnelPower

// @f4 0x1427ca0f0
namespace ns_BSEffectShaderProperty_SetGrayscaleTextureFilename {
struct Arr {
    char m_arr[0x91];
};
struct Obj {
    char m_pad_0[0x58];
    Arr* m_p;
};

extern "C" void BSFixedString_operator_assign(void*);
void BSEffectShaderProperty_SetGrayscaleTextureFilename(Obj* self) { BSFixedString_operator_assign(&self->m_p->m_arr[0x90]); }
}   // namespace ns_BSEffectShaderProperty_SetGrayscaleTextureFilename

// @f4 0x1427ca100
namespace ns_BSEffectShaderProperty_SetLightingInfluence {
struct Object;
struct Type1_58;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
};

struct Type1_58
{
	char pad00[0xb5];
	unsigned char ub5;
};

void BSEffectShaderProperty_SetLightingInfluence(Object* apThis, float afArg1)
{
	Type1_58* v0 = apThis->p58;
	apThis->p58->ub5 = (unsigned char)((__int64)(afArg1 * 255.0f));
}
}   // namespace ns_BSEffectShaderProperty_SetLightingInfluence

// @f4 0x1427ca120
namespace ns_NiAVObject_SetNoOcclusion {
struct Object {
    char pad00[0x108];
    uint64_t flags;  // 108
};

// Sets or clears bit 48 of the flags at +0x108.
void NiAVObject_SetNoOcclusion(Object* object, bool set)
{
    if (set) {
        object->flags |= 0x1000000000000ull;
    } else {
        object->flags &= ~0x1000000000000ull;
    }
}
}   // namespace ns_NiAVObject_SetNoOcclusion

// @f4 0x1427ca150
namespace ns_BSEffectShaderProperty_SetNormalTextureFilename {
void BSFixedString_operator_assign(void *adjusted);

void BSEffectShaderProperty_SetNormalTextureFilename(void *object) {
  char *nested = static_cast<char *>(
      *reinterpret_cast<void **>(static_cast<char *>(object) + 0x58));
  BSFixedString_operator_assign(nested + 0xa8);
}
}   // namespace ns_BSEffectShaderProperty_SetNormalTextureFilename

// @f4 0x1427ca1a0
namespace ns_BSLightingShaderProperty_SetRimLightPower {
// BSLightingShaderProperty_SetRimLightPower: sets the float at +0xB0 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    float    value;  // B0
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSLightingShaderProperty_SetRimLightPower(float a_value);
};

void Object::BSLightingShaderProperty_SetRimLightPower(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSLightingShaderProperty_SetRimLightPower

// @f4 0x1427ca1b0
namespace ns_BSLightingShaderProperty_SetRootName {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

void BSFixedString_operator_assign(void*);

void BSLightingShaderProperty_SetRootName(Object* apArg1)
{
    BSFixedString_operator_assign(&apArg1->mc0);
}
}   // namespace ns_BSLightingShaderProperty_SetRootName

// @f4 0x1427ca1c0
namespace ns_BSLightingShaderProperty_SetSmoothness {
// BSLightingShaderProperty_SetSmoothness: sets the float at +0x88 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    float    value;  // 88
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSLightingShaderProperty_SetSmoothness(float a_value);
};

void Object::BSLightingShaderProperty_SetSmoothness(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSLightingShaderProperty_SetSmoothness

// @f4 0x1427ca1d0
namespace ns_BSEffectShaderProperty_SetSoftFalloffDepth {
// BSEffectShaderProperty_SetSoftFalloffDepth: sets the float at +0x80 of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    float    value;  // 80
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSEffectShaderProperty_SetSoftFalloffDepth(float a_value);
};

void Object::BSEffectShaderProperty_SetSoftFalloffDepth(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSEffectShaderProperty_SetSoftFalloffDepth

// @f4 0x1427ca1e0
namespace ns_BSLightingShaderProperty_SetSpecularColor {
struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct DestStruct
{
    uint8_t unk00[0x58];
    void* target;
};

struct TargetStruct
{
    uint8_t unk00[0x38];
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" void BSLightingShaderProperty_SetSpecularColor(DestStruct* dest, SourceStruct* src)
{
    TargetStruct* target = *(TargetStruct**)((uint8_t*)dest + 0x58);

    target->unk38 = src->unk00;
    target->unk3c = src->unk04;
    target->unk40 = src->unk08;
}
}   // namespace ns_BSLightingShaderProperty_SetSpecularColor

// @f4 0x1427ca200
namespace ns_BSLightingShaderProperty_SetSpecularColorScale {
struct Settings {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint32_t unk88;
    float value;
};

struct Owner {
    void BSLightingShaderProperty_SetSpecularColorScale(float value);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Settings* settings;
};

// Stores the value in the owner's settings at 0x8C.
void Owner::BSLightingShaderProperty_SetSpecularColorScale(float value)
{
    settings->value = value;
}
}   // namespace ns_BSLightingShaderProperty_SetSpecularColorScale

// @f4 0x1427ca210
namespace ns_BSLightingShaderProperty_SetSubSurfaceLightRolloff {
// BSLightingShaderProperty_SetSubSurfaceLightRolloff: sets the float at +0xAC of the object held at +0x58.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint32_t unkA8;  // A8
    float    value;  // AC
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    Inner* inner;  // 58

    void BSLightingShaderProperty_SetSubSurfaceLightRolloff(float a_value);
};

void Object::BSLightingShaderProperty_SetSubSurfaceLightRolloff(float a_value)
{
    inner->value = a_value;
}
}   // namespace ns_BSLightingShaderProperty_SetSubSurfaceLightRolloff

// @f4 0x1427ca220
namespace ns_BSGrassShaderProperty_SetTextureFile {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    unsigned char me8; // +0xe8
};

void BSFixedString_operator_assign(void*);

void BSGrassShaderProperty_SetTextureFile(Object* apArg1)
{
    BSFixedString_operator_assign(&apArg1->me8);
}
}   // namespace ns_BSGrassShaderProperty_SetTextureFile

// @f4 0x1427ca230
namespace ns_BSLightingShaderProperty_SetTextureSet {
class RefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();  // slot 1
    volatile long refCount;     // 08
};
struct Data {
    char pad00[0x78];
    RefObject* object;  // 78
};
struct Owner {
    char pad00[0x58];
    Data* data;  // 58
};

// Sets the reference-counted object at +0x78 of the data.
void BSLightingShaderProperty_SetTextureSet(Owner* owner, RefObject* object)
{
    Data* data = owner->data;
    RefObject* old = data->object;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
        data->object = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}
}   // namespace ns_BSLightingShaderProperty_SetTextureSet

// @f4 0x1427ca260
namespace ns_NiAlphaProperty_SetUnique {
// An object with 16-bit flags at +0x28.
struct Flags
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	void* unk20;             // 20
	unsigned short m_flags;  // 28

	void NiAlphaProperty_SetUnique();
};

// Sets flag 0x4000.
void Flags::NiAlphaProperty_SetUnique()
{
	m_flags |= 0x4000;
}
}   // namespace ns_NiAlphaProperty_SetUnique

// @f4 0x1427ca2d0
namespace ns_BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection {
struct Target
{
    char pad[0xd5];
    uint8_t flag;            // 0xd5
};

struct Obj
{
    char pad[0x58];
    Target* target;   // 0x58

    void BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection(uint8_t value);
};

void Obj::BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection(uint8_t value)
{
    if (value == 1)
        target->flag = value;
}
}   // namespace ns_BSLightingShaderProperty_SetWetnessControl_ScreenSpaceReflection

// @f4 0x142b49bf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData

// @f4 0x142b49c00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData

// @f4 0x142b49c10
namespace ns_init_ALPHA_MODE_BLEND_NAMES {
extern void* BLEND_MODE_NONE;
extern void* BLEND_MODE_STANDARD;
extern void* BLEND_MODE_ADDITIVE;
extern void* BLEND_MODE_MULTIPLICATIVE;
extern void* ALPHA_MODE_BLEND_NAMES;
extern void* ALPHA_MODE_BLEND_NAMES_1;
extern void* ALPHA_MODE_BLEND_NAMES_2;
extern void* ALPHA_MODE_BLEND_NAMES_3;

void* init_ALPHA_MODE_BLEND_NAMES()
{
    ALPHA_MODE_BLEND_NAMES = BLEND_MODE_NONE;
    ALPHA_MODE_BLEND_NAMES_1 = BLEND_MODE_STANDARD;
    ALPHA_MODE_BLEND_NAMES_2 = BLEND_MODE_ADDITIVE;
    ALPHA_MODE_BLEND_NAMES_3 = BLEND_MODE_MULTIPLICATIVE;
    return BLEND_MODE_MULTIPLICATIVE;
}
}   // namespace ns_init_ALPHA_MODE_BLEND_NAMES

// @f4 0x142c07fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_BSShaderData

// @f4 0x142c07ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSShaderData
