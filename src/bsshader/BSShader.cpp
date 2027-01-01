// Functions of bsshader/BSShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/OwnedObject.h"
#include "shared/HashTable.h"
#include "shared/HashEntry.h"
#include "shared/MapEntry.h"
#include "types/BSReloadShaderI.h"
#include "types/BSShaderProperty.h"
#include "types/NiAlphaProperty.h"
#include "types/BSMergeInstancedTriShape.h"
#include "types/ID3D11InputLayout.h"
#include "enums/BSContainer.h"

// @f4 0x142890be0  bsshader/BSShader.cpp:386
namespace ns_BSShader_SetupMaterial {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSShader_SetupMaterial

// @f4 0x142890bf0  bsshader/BSShader.cpp:396
namespace ns_BSShader_RestoreMaterial {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RestoreMaterial(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RestoreMaterial(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSShader_RestoreMaterial

// @f4 0x142890c00  bsshader/BSShader.cpp:406
namespace ns_BSShader_SetupMaterialSecondary {
class BSShaderMaterial;

class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void SetupMaterialSecondary(const BSShaderMaterial* material);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::SetupMaterialSecondary(const BSShaderMaterial* material)
{
}
}   // namespace ns_BSShader_SetupMaterialSecondary

// @f4 0x142890c10  bsshader/BSShader.cpp:184
namespace ns_BSShader_ctor {
// src: PC_PDB_2019 0x142890c10
// BSShader::BSShader(const char*) (BSShader/BSShader.cpp): empty technique -> shader maps, and the shader registers
// itself for reloading under its FXP file name.

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject live object count

// Scatter-table sentinels (0xdeadbeef), one per map instantiation
extern const unsigned int BSTScatterTableKernel_deadbeef_VertexShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_HullShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_DomainShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_PixelShader;
extern const unsigned int BSTScatterTableKernel_deadbeef_ComputeShader;

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;   // 08
};


namespace BSGraphics
{
    struct VertexShader;
    struct HullShader;
    struct DomainShader;
    struct PixelShader;
    struct ComputeShader;
}

namespace BSShaderTechniqueIDMap
{
    // src: PC_PDB_2019 (BSShaderTechniqueIDMap::MapType<T>, a BSTHashMap<unsigned int, T>; reduced)
    template <class T>
    struct MapType
    {
        explicit MapType(const unsigned int* apSentinel) :
            uiCapacity(0),
            uiFree(0),
            uiGood(0),
            pSentinel(apSentinel),
            pEntries(0)
        {
        }

        unsigned __int64 uiPad00;       // 00
        unsigned int uiPad08;           // 08
        unsigned int uiCapacity;        // 0C
        unsigned int uiFree;            // 10
        unsigned int uiGood;            // 14
        const unsigned int* pSentinel;  // 18
        void* pAllocatorPad;            // 20
        void* pEntries;                 // 28
    };
}

// src: PC_PDB_2019 (BSShaderManager, reduced)
class BSShaderManager
{
public:
    static void RegisterShaderLoader(const char* apName, BSReloadShaderI* apLoader) throw();
};

// src: PC_PDB_2019 (BSShader, reduced)
class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    BSShader(const char* apFXPFilename);
    virtual ~BSShader();
    virtual void ReloadShaders(void* apStream);

    int iShaderType;                                                                  // 18
    BSShaderTechniqueIDMap::MapType<BSGraphics::VertexShader*> VertexShaderMap;       // 20
    BSShaderTechniqueIDMap::MapType<BSGraphics::HullShader*> HullShaderMap;           // 50
    BSShaderTechniqueIDMap::MapType<BSGraphics::DomainShader*> DomainShaderMap;       // 80
    BSShaderTechniqueIDMap::MapType<BSGraphics::PixelShader*> PixelShaderMap;         // B0
    BSShaderTechniqueIDMap::MapType<BSGraphics::ComputeShader*> ComputeShaderMap;     // E0
    const char* pFXPFilename;                                                         // 110
};

BSShader::BSShader(const char* apFXPFilename) :
    VertexShaderMap(&BSTScatterTableKernel_deadbeef_VertexShader),
    HullShaderMap(&BSTScatterTableKernel_deadbeef_HullShader),
    DomainShaderMap(&BSTScatterTableKernel_deadbeef_DomainShader),
    PixelShaderMap(&BSTScatterTableKernel_deadbeef_PixelShader),
    ComputeShaderMap(&BSTScatterTableKernel_deadbeef_ComputeShader),
    pFXPFilename(apFXPFilename)
{
    if (apFXPFilename)
    {
        BSShaderManager::RegisterShaderLoader(apFXPFilename, this);
    }
}
}   // namespace ns_BSShader_ctor

// @f4 0x142890d10  bsshader/BSShader.cpp:196
namespace ns_BSShader_dtor {
uint64_t BSShader_DeleteShaders(uint64_t);
uint64_t BSTScatterTableBase_dtor_ComputeShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_PixelShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_DomainShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_HullShader(uint64_t);
uint64_t BSTScatterTableBase_dtor_VertexShader(uint64_t);
uint64_t BSShaderManager_UnregisterShaderLoader(uint64_t);

extern unsigned char BSShader_vftable_NiRefObject[];
extern unsigned char BSShader_vftable_BSReloadShaderI[];
extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;

uint64_t BSShader_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSShader_vftable_NiRefObject);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSShader_vftable_BSReloadShaderI);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x110);
    if (value3 == 0) {
        const uint64_t callResult1 = BSShader_DeleteShaders(self);
        const uint64_t callResult2 = BSTScatterTableBase_dtor_ComputeShader(self + 0xe8);
        const uint64_t callResult3 = BSTScatterTableBase_dtor_PixelShader(self + 0xb8);
        const uint64_t callResult4 = BSTScatterTableBase_dtor_DomainShader(self + 0x88);
        const uint64_t callResult5 = BSTScatterTableBase_dtor_HullShader(self + 0x58);
        const uint64_t callResult6 = BSTScatterTableBase_dtor_VertexShader(self + 0x28);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
        _InterlockedDecrement(&NiRefObject_ms_uiObjects);
        return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    }
    const uint64_t callResult1 = BSShaderManager_UnregisterShaderLoader(value3);
    const uint64_t callResult2 = BSShader_DeleteShaders(self);
    const uint64_t callResult3 = BSTScatterTableBase_dtor_ComputeShader(self + 0xe8);
    const uint64_t callResult4 = BSTScatterTableBase_dtor_PixelShader(self + 0xb8);
    const uint64_t callResult5 = BSTScatterTableBase_dtor_DomainShader(self + 0x88);
    const uint64_t callResult6 = BSTScatterTableBase_dtor_HullShader(self + 0x58);
    BSTScatterTableBase_dtor_VertexShader(self + 0x28);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    return reinterpret_cast<uintptr_t>(NiRefObject_vftable);
}
}   // namespace ns_BSShader_dtor

// @f4 0x142890da0  bsshader/BSShader.cpp:209
namespace ns_BSShader_RecreateRendererData {
class BSImagespaceShaderVatsTargetDebug {
public:
    virtual void RecreateRendererData();
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderVatsTargetDebug::RecreateRendererData()
{
}
}   // namespace ns_BSShader_RecreateRendererData

// @f4 0x142890db0  bsshader/BSShader.cpp:218
namespace ns_BSShader_GetAlphaBlendMode {
class NiAlphaProperty {
public:
    enum AlphaFunction { One, Zero, SrcColor, InvSrcColor, DestColor, InvDestColor,
        SrcAlpha, InvSrcAlpha, DestAlpha, InvDestAlpha };
    unsigned char unk000[0x28];
    unsigned short m_uFlags;
    bool Blends() const { return (m_uFlags & 1) != 0; }
    unsigned short Source() const { return (m_uFlags >> 1) & 15; }
    unsigned short Destination() const { return (m_uFlags >> 5) & 15; }
};
namespace BSGraphics {
    enum AlphaBlendMode { BlendDisabled, ALPHA_BLEND_MODE_SRCALPHA_INVSRCALPHA, ALPHA_BLEND_MODE_SRCALPHA_ONE, ALPHA_BLEND_MODE_DEST_ZERO, ALPHA_BLEND_MODE_ONE_INVSRCALPHA };
}
class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890db0
BSGraphics::AlphaBlendMode BSShader::GetAlphaBlendMode(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    using namespace BSGraphics;
    typedef NiAlphaProperty A;
    AlphaBlendMode eret = BlendDisabled;
    bool blending = false;
    bool hasFactors = false;
    if (apAlpha && apAlpha->Blends()) {
        blending = true;
        hasFactors = true;
    }
    if (apShaderProperty->fAlpha < 1.0f || blending) {
        if (hasFactors) {
            if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvSrcAlpha)
                eret = ALPHA_BLEND_MODE_SRCALPHA_INVSRCALPHA;
            else if ((apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::One) || (apAlpha->Source() == A::One && apAlpha->Destination() == A::One))
                eret = ALPHA_BLEND_MODE_SRCALPHA_ONE;
            else if ((apAlpha->Source() == A::Zero && apAlpha->Destination() == A::SrcColor) || (apAlpha->Source() == A::DestColor && apAlpha->Destination() == A::Zero))
                eret = ALPHA_BLEND_MODE_DEST_ZERO;
            else if (apAlpha->Source() == A::SrcAlpha && apAlpha->Destination() == A::InvDestAlpha)
                eret = ALPHA_BLEND_MODE_SRCALPHA_ONE;
            else if (apAlpha->Source() == A::One && apAlpha->Destination() == A::InvSrcAlpha)
                eret = ALPHA_BLEND_MODE_ONE_INVSRCALPHA;
        } else {
            eret = ALPHA_BLEND_MODE_SRCALPHA_INVSRCALPHA;
        }
    }
    return eret;
}

}   // namespace ns_BSShader_GetAlphaBlendMode

// @f4 0x142890eb0  bsshader/BSShader.cpp:293

namespace BSGraphics {
    enum AlphaBlendMode : int;
    struct RendererShadowState {
        unsigned int uiDirty;
        unsigned char unk004[0xc4];
        AlphaBlendMode eAlphaBlendMode;
    };
    class Context {
    public:
        unsigned char unk000[0x1b70];
        RendererShadowState shadowState;
    };
}

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;

class BSShader {
public:
    BSGraphics::AlphaBlendMode GetAlphaBlendMode(const NiAlphaProperty*, BSShaderProperty*);
    void SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty);
};

// src: PC_PDB_2019 0x142890eb0
void BSShader::SetupGeometryAlphaBlending(const NiAlphaProperty* apAlpha, BSShaderProperty* apShaderProperty)
{
    const BSGraphics::AlphaBlendMode mode = GetAlphaBlendMode(apAlpha, apShaderProperty);
    BSGraphics::RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    if (state.eAlphaBlendMode != mode) {
        state.uiDirty |= 0x10;
        state.eAlphaBlendMode = mode;
    }
}

// @f4 0x142890f10  bsshader/BSShader.cpp:316
namespace ns_BSShader_SetupBoneMatrices {
class BSShader;
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Instance
{
    char pad00[0x38];
    uint32_t BoneTransA_iSize;             // 0x38
    char pad3c[0xa0 - 0x3c];
    void* pvBoneMatrices;                // 0xa0
    void* pvPrevBoneMatrices;               // 0xa8
};

struct BSGeometry
{
    char pad00[0x140];
    Instance* spSkinInstance; // 0x140
};

void BSGraphics_Utility_CalculateBoneMatrices(BSGeometry* owner) throw();

void BSShader_SetupBoneMatrices(BSShader* unused, BSGeometry* arGeometry, void* apDest, void* apPreviousBonesDest, uint32_t auiDestSize)
{
    ScopedMemoryContext memoryContext(0x18);
    Instance* pskin = arGeometry->spSkinInstance;
    if (pskin && pskin->BoneTransA_iSize != 0)
    {
        BSGraphics_Utility_CalculateBoneMatrices(arGeometry);
        void* pfPreviousBoneMatrices = pskin->pvPrevBoneMatrices;
        if (apDest)
        {
            memcpy_s(apDest, auiDestSize, pskin->pvBoneMatrices, auiDestSize);
            memcpy_s(apPreviousBonesDest, auiDestSize, pfPreviousBoneMatrices, auiDestSize);
        }
    }
}
}   // namespace ns_BSShader_SetupBoneMatrices

// @f4 0x1428911d0  bsshader/BSShader.cpp:303
class NiSkinInstance;
extern NiSkinInstance* pCurrentSkinInstance;

void BSShader_InvalidateSkinInstance()
{
    pCurrentSkinInstance = 0;
}

// @f4 0x1428911f0  bsshader/BSShader.cpp:948
namespace ns_BSShader_BuildCommandBuffer {
namespace BSSkin {
class Instance {
public:
  char objectAndBones[0x28];
  struct BoneTransformArray : BSTArrayHeapAllocator, BSTArrayBase {
  } BoneTransA;
};
} // namespace BSSkin
namespace BSGraphics {
class TriShape;
}
class BSGeometry {
public:
  // Virtual slot 63 receives the geometry as its first argument.
  struct Methods {
    void *baseMethods[63];
    BSMergeInstancedTriShape *(*IsBSMergeInstancedTriShape)(BSGeometry *);
  } *methods;
  char objectState[0x138];
  BSSkin::Instance *spSkinInstance;
  BSGraphics::TriShape *pRendererData;
  unsigned __int64 uiVertexDesc;
  unsigned char ucType;
  char shapeState[7];
};
class BSTriShape : public BSGeometry {
public:
  unsigned uiNumTriangles;
};
class BSMeshLODTriShape : public BSTriShape {
public:
  unsigned GetNumPrimitivesAtLodMode(unsigned auiLODMode) const;
};
struct DrawBuffer {
  unsigned constantBytes;
  unsigned char valid, textureCount, shaderResourceCount, flags;
  unsigned boneBytes, rasterMode, instanceCount, startIndex;
  char graphicsState[0x24];
  unsigned indexCount;
  char commands[0x28];
  BSTriShape *dynamicShape;
  unsigned __int64 instances;
  unsigned stencilRef, worldOffset, previousWorldOffset;
};

struct ID3D11BlendState;
namespace BSGraphics {
class VertexBuffer;
class IndexBuffer;
class VertexShader;
struct ImmutableConstantBuffer;
struct CommandBufferPlatform {
  ID3D11InputLayout *pIl;
  VertexBuffer *pVb;
  IndexBuffer *pIb;
  ImmutableConstantBuffer *pPSPerGeometryConstants;
  ID3D11BlendState *pBlend;
  unsigned uiStride;
};
struct CommandBufferTexture {
  void *pTexture;
  void *pSampler;
  unsigned uiSlot;
};
struct CommandBufferShaderResource {
  void *pResource;
  unsigned uiSlot;
};
enum AlphaBlendMode : int;
enum AlphaBlendWriteMode : int;
class Renderer {
public:
  void BuildDrawCommandBuffer(TriShape *, CommandBufferPlatform *, VertexShader *, AlphaBlendMode,
                              AlphaBlendWriteMode, const char *, unsigned, const char *, unsigned,
                              unsigned);
};
} // namespace BSGraphics
extern BSGraphics::Renderer BSGraphics_gRenderer;

class BSShader {
public:
  struct BuildCommandBufferParam {
    BSTriShape *pGeometry;
    unsigned uiVertexConstantCount, uiPixelConstantCount, uiTextureCount, uiShaderResourceCount,
        uiLODMode;
    const char *pVertexConstants, *pPixelConstants;
    BSGraphics::CommandBufferTexture *pTextures;
    BSGraphics::CommandBufferShaderResource *pShaderResources;
    BSGraphics::VertexShader *pVertexShader;
    BSGraphics::AlphaBlendMode eAlphaBlendMode;
    BSGraphics::AlphaBlendWriteMode eWriteMode;
    unsigned eRasterMode, uiStencilRef, uiWorldOffset, uiPreviousWorldOffset, uiInstanceCount;
    unsigned uiFlags;
  };
  void *BuildCommandBuffer(BuildCommandBufferParam &);
};

// src: PC_PDB_2019 0x1428911f0
void *BSShader::BuildCommandBuffer(BuildCommandBufferParam &aParam) {
  unsigned boneTransformBytes =
      aParam.pGeometry->spSkinInstance ? aParam.pGeometry->spSkinInstance->BoneTransA.size * 48 : 0;
  unsigned vertexBytes = aParam.uiVertexConstantCount * 16;
  unsigned pixelBytes = aParam.uiPixelConstantCount * 16;
  unsigned headerBytes =
      unsigned(sizeof(DrawBuffer) + sizeof(BSGraphics::CommandBufferPlatform)) + vertexBytes;
  unsigned tableBytes =
      2u * boneTransformBytes +
      unsigned(sizeof(BSGraphics::CommandBufferTexture)) * aParam.uiTextureCount +
      unsigned(sizeof(BSGraphics::CommandBufferShaderResource)) * aParam.uiShaderResourceCount;
  size_t commandBytes = headerBytes + tableBytes;
  DrawBuffer *pbuf = static_cast<DrawBuffer *>(
      MemoryManager::Instance().Allocate(static_cast<unsigned>(commandBytes), 0, false));
  char *pvcdata = reinterpret_cast<char *>(pbuf + 1) + 2 * boneTransformBytes;
  BSGraphics::CommandBufferTexture *ptexdata =
      reinterpret_cast<BSGraphics::CommandBufferTexture *>(pvcdata + vertexBytes);
  BSGraphics::CommandBufferShaderResource *psrdata =
      reinterpret_cast<BSGraphics::CommandBufferShaderResource *>(ptexdata + aParam.uiTextureCount);
  BSGraphics::CommandBufferPlatform *pplatdata = reinterpret_cast<BSGraphics::CommandBufferPlatform *>(
      psrdata + aParam.uiShaderResourceCount);
  BSTriShape *shape = aParam.pGeometry;
  BSMergeInstancedTriShape *pmergeinstancedtrishape = shape->methods->IsBSMergeInstancedTriShape(shape);
  pbuf->dynamicShape = aParam.pGeometry->ucType == 4 ? aParam.pGeometry : 0;
  pbuf->boneBytes = boneTransformBytes * 2;
  pbuf->constantBytes = vertexBytes;
  pbuf->textureCount = static_cast<unsigned char>(aParam.uiTextureCount);
  pbuf->shaderResourceCount = static_cast<unsigned char>(aParam.uiShaderResourceCount);
  pbuf->valid = 1;
  unsigned &rasterMode = pbuf->rasterMode;
  rasterMode = aParam.eRasterMode;
  pbuf->startIndex = 0;
  if (pmergeinstancedtrishape) {
    unsigned &count = pbuf->indexCount;
    count = aParam.pGeometry->ucType == 5 ? pmergeinstancedtrishape->GetNumPrimitivesAtLodMode(aParam.uiLODMode) * 3
                                          : aParam.pGeometry->uiNumTriangles * 3;
  } else {
    unsigned &count = pbuf->indexCount;
    count = aParam.pGeometry->ucType == 5
                ? static_cast<const BSMeshLODTriShape *>(shape)->GetNumPrimitivesAtLodMode(
                      aParam.uiLODMode) *
                      3
                : aParam.pGeometry->uiNumTriangles * 3;
  }
  pbuf->instances = 0;
  pbuf->stencilRef = aParam.uiStencilRef;
  pbuf->worldOffset = aParam.uiWorldOffset;
  pbuf->previousWorldOffset = aParam.uiPreviousWorldOffset;
  pbuf->instanceCount = aParam.uiInstanceCount;
  pbuf->flags = static_cast<unsigned char>(aParam.uiFlags);
  memcpy(pvcdata, aParam.pVertexConstants, vertexBytes);
  memcpy(ptexdata, aParam.pTextures, aParam.uiTextureCount * sizeof(BSGraphics::CommandBufferTexture));
  memcpy(psrdata, aParam.pShaderResources,
         aParam.uiShaderResourceCount * sizeof(BSGraphics::CommandBufferShaderResource));
  BSGraphics_gRenderer.BuildDrawCommandBuffer(aParam.pGeometry->pRendererData, pplatdata, aParam.pVertexShader,
                                       aParam.eAlphaBlendMode, aParam.eWriteMode,
                                       aParam.pVertexConstants, aParam.uiVertexConstantCount * 16,
                                       aParam.pPixelConstants, pixelBytes, pbuf->boneBytes);
  return pbuf;
}
}   // namespace ns_BSShader_BuildCommandBuffer

// @f4 0x142891430  bsshader/BSShader.cpp:799
namespace ns_BSShader_ReloadShaders_bool {
void BSShader_DeleteShaders();

void BSShader_ReloadShaders(void)
{
    BSShader_DeleteShaders();
    return;
}
}   // namespace ns_BSShader_ReloadShaders_bool

// @f4 0x142891440  bsshader/BSShader.cpp:805
namespace ns_BSShader_ReloadShaders_BSIStream {
// src: PC_PDB_2019 0x142891440
class BSIStream;

class BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) = 0;
};

class BSShader : public NiRefObject, public BSReloadShaderI
{
public:
    virtual void ReloadShaders(BSIStream* apStream) override;
    void Load(BSIStream* apStream);
};

// src: PC_PDB_2019 0x142891440
void BSShader::ReloadShaders(BSIStream* apStream)
{
    Load(apStream);
}
}   // namespace ns_BSShader_ReloadShaders_BSIStream

// @f4 0x142891450  bsshader/BSShader.cpp:732
namespace ns_BSShader_Load {
struct KeyedObject
{
    uint32_t uiID;
};

// Entry that keys on the object's own id.
struct ObjectEntry
{
    KeyedObject* value;
    ObjectEntry* next;
};

// Entry that stores the id next to the object.
struct IdEntry
{
    uint32_t key;
    KeyedObject* value;
    IdEntry* next;
};

template <class E>
struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    E* sentinel;
    uint64_t pad18;
    E* entries;
    uint64_t pad28;
};

struct BSIStream
{
    uint64_t pad00;
    uint64_t spStream;
    bool bValid;
};

struct BSShader
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ScatterTable<ObjectEntry> mapA;
    ScatterTable<IdEntry> mapB;
    ScatterTable<IdEntry> mapC;
    ScatterTable<ObjectEntry> mapD;
    ScatterTable<ObjectEntry> mapE;

    void BSShader_Load(BSIStream* stream);
};

extern uint8_t BSGraphics_gRenderer;
extern void BSIOStreamTraits_Read(uint64_t* input, uint32_t* out, uint32_t size);
extern KeyedObject* BSGraphics_Renderer_CreateVertexShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateHullShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateDomainShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreatePixelShaderFromStream(void* registry, BSIStream* stream);
extern KeyedObject* BSGraphics_Renderer_CreateComputeShaderFromStream(void* registry, BSIStream* stream);
extern void BSTScatterTableBase_Rehash_VertexShader(ScatterTable<ObjectEntry>* table);
extern void BSTScatterTableBase_Rehash_HullShader(ScatterTable<IdEntry>* table);
extern void BSTScatterTableBase_Rehash_DomainShader(ScatterTable<IdEntry>* table);
extern void BSTScatterTableBase_Rehash_PixelShader(ScatterTable<ObjectEntry>* table);
extern void BSTScatterTableBase_Rehash_ComputeShader(ScatterTable<ObjectEntry>* table);

template <class E>
static inline E* FindFree(ScatterTable<E>* t, E* entries)
{
    E* freeEntry = 0;
    uint32_t freeCount = t->freeCount;
    if (freeCount) {
        do {
            t->freeCursor = (t->freeCursor - 1) & (t->capacity - 1);
            E* c = &entries[t->freeCursor];
            if (!c->next)
                freeEntry = c;
        } while (!freeEntry);
        t->freeCount = freeCount - 1;
    }
    return freeEntry;
}

// Reads five id-keyed object lists from a save stream into the five lookup maps.
void BSShader::BSShader_Load(BSIStream* stream)
{
    uint32_t uinumvs = 0;
    uint32_t uinumhs = 0;
    uint32_t uinumds = 0;
    uint32_t uinumps = 0;
    uint32_t uinumcs = 0;
    uint32_t key;
    if (stream->bValid) {
        BSIOStreamTraits_Read(&stream->spStream, &uinumvs, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumhs, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumds, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumps, 4);
        BSIOStreamTraits_Read(&stream->spStream, &uinumcs, 4);
        for (uint32_t i = 0; i < uinumvs; ++i) {
            KeyedObject* pshader = BSGraphics_Renderer_CreateVertexShaderFromStream(&BSGraphics_gRenderer, stream);
            if (pshader) {
                ScatterTable<ObjectEntry>* t = &mapA;
                key = pshader->uiID;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = pshader;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->uiID == key) {
                                e->value = pshader;
                                goto nextA;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->uiID & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = pshader;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = pshader;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_VertexShader(t);
                }
            }
        nextA:;
        }
        for (uint32_t i = 0; i < uinumhs; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateHullShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapB;
                key = obj->uiID;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextB;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_HullShader(t);
                }
            }
        nextB:;
        }
        for (uint32_t i = 0; i < uinumds; ++i) {
            KeyedObject* obj = BSGraphics_Renderer_CreateDomainShaderFromStream(&BSGraphics_gRenderer, stream);
            if (obj) {
                ScatterTable<IdEntry>* t = &mapC;
                key = obj->uiID;
                for (;;) {
                    IdEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        IdEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            IdEntry* end = t->sentinel;
                            bucket->key = key;
                            bucket->value = obj;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        IdEntry* e = bucket;
                        do {
                            if (e->key == key) {
                                e->value = obj;
                                goto nextC;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        IdEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            IdEntry* home = &entries[bucket->key & (t->capacity - 1)];
                            if (bucket == home) {
                                IdEntry* chain = bucket->next;
                                freeEntry->key = key;
                                freeEntry->value = obj;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(IdEntry), bucket, sizeof(IdEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->key = key;
                                bucket->value = obj;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_DomainShader(t);
                }
            }
        nextC:;
        }
        for (uint32_t i = 0; i < uinumps; ++i) {
            KeyedObject* pshader = BSGraphics_Renderer_CreatePixelShaderFromStream(&BSGraphics_gRenderer, stream);
            if (pshader) {
                ScatterTable<ObjectEntry>* t = &mapD;
                key = pshader->uiID;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = pshader;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->uiID == key) {
                                e->value = pshader;
                                goto nextD;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->uiID & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = pshader;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = pshader;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_PixelShader(t);
                }
            }
        nextD:;
        }
        for (uint32_t i = 0; i < uinumcs; ++i) {
            KeyedObject* pshader = BSGraphics_Renderer_CreateComputeShaderFromStream(&BSGraphics_gRenderer, stream);
            if (pshader) {
                ScatterTable<ObjectEntry>* t = &mapE;
                key = pshader->uiID;
                for (;;) {
                    ObjectEntry* entries = t->entries;
                    if (entries) {
                        uint32_t mask = t->capacity - 1;
                        ObjectEntry* bucket = &entries[key & mask];
                        if (!bucket->next) {
                            ObjectEntry* end = t->sentinel;
                            bucket->value = pshader;
                            bucket->next = end;
                            --t->freeCount;
                            break;
                        }
                        ObjectEntry* e = bucket;
                        do {
                            if (e->value->uiID == key) {
                                e->value = pshader;
                                goto nextE;
                            }
                            e = e->next;
                        } while (e != t->sentinel);
                        ObjectEntry* freeEntry = FindFree(t, entries);
                        if (freeEntry) {
                            ObjectEntry* home = &entries[bucket->value->uiID & (t->capacity - 1)];
                            if (bucket == home) {
                                ObjectEntry* chain = bucket->next;
                                freeEntry->value = pshader;
                                freeEntry->next = chain;
                                bucket->next = freeEntry;
                            } else {
                                while (home->next != bucket)
                                    home = home->next;
                                memcpy_s(freeEntry, sizeof(ObjectEntry), bucket, sizeof(ObjectEntry));
                                home->next = freeEntry;
                                bucket->next = t->sentinel;
                                bucket->value = pshader;
                            }
                            break;
                        }
                    }
                    BSTScatterTableBase_Rehash_ComputeShader(t);
                }
            }
        nextE:;
        }
    }
}
}   // namespace ns_BSShader_Load

// @f4 0x142891bf0  bsshader/BSShader.cpp:789
namespace ns_BSShader_DeleteShaders {
struct BSShader;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct BSShader
{
    uint8_t pad0[0x2c];
    int VertexShaderMap_uiSize;
    int VertexShaderMap_uiFree;
    int VertexShaderMap_uiLastFree;
    uint8_t pad38[0x10];
    Object2* VertexShaderMap_pTable;
    uint8_t pad50[0xc];
    int HullShaderMap_uiSize;
    int HullShaderMap_uiFree;
    int HullShaderMap_uiLastFree;
    uint8_t pad68[0x10];
    Object3* HullShaderMap_pTable;
    uint8_t pad80[0xc];
    int DomainShaderMap_uiSize;
    int DomainShaderMap_uiFree;
    int DomainShaderMap_uiLastFree;
    uint8_t pad98[0x10];
    Object4* DomainShaderMap_pTable;
    uint8_t padb0[0xc];
    int PixelShaderMap_uiSize;
    int PixelShaderMap_uiFree;
    int PixelShaderMap_uiLastFree;
    uint8_t padc8[0x10];
    Object5* PixelShaderMap_pTable;
    uint8_t pade0[0xc];
    int ComputeShaderMap_uiSize;
    int ComputeShaderMap_uiFree;
    int ComputeShaderMap_uiLastFree;
    uint8_t padf8[0x10];
    Object6* ComputeShaderMap_pTable;
    void DeleteShaders();
};

struct Object2
{
    void* Value;
    void* pNext;
};

struct Object3
{
    void* m0;
    void* m8;
};

struct Object4
{
    void* m0;
    void* m8;
};

struct Object5
{
    void* Value;
    void* pNext;
};

struct Object6
{
    void* Value;
    void* pNext;
};

extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" void BSGraphics_Renderer_DestroyShader_VertexShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_HullShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_DomainShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_PixelShader(void*, void*);
extern "C" void BSGraphics_Renderer_DestroyShader_ComputeShader(void*, void*);

void BSShader::DeleteShaders()
{
    Object2* value2 = VertexShaderMap_pTable;
    int value3 = 0;
    if (value2 != 0)
    {
        int value4 = VertexShaderMap_uiSize;
        if (value4 != 0)
        {
            do
            {
                value4--;
                if (value2->pNext != 0)
                {
                    BSGraphics_Renderer_DestroyShader_VertexShader(&BSGraphics_gRenderer, value2->Value);
                    (&value2->pNext)[0] = 0;
                }
                value2 = (Object2*)((uint8_t*)value2 + 0x10);
            } while (value4 != 0);
        }
    }
    else
    {
        (&VertexShaderMap_uiSize)[0] = value3;
    }
    int value5 = VertexShaderMap_uiSize;
    (&VertexShaderMap_uiFree)[0] = value5;
    (&VertexShaderMap_uiLastFree)[0] = value5;
    if (HullShaderMap_pTable != 0)
    {
        int value7 = HullShaderMap_uiSize;
        if (value7 != 0)
        {
            Object3* value6 = (Object3*)((uint8_t*)HullShaderMap_pTable + 0x10);
            do
            {
                value7--;
                if (((void**)value6)[0] != 0)
                {
                    BSGraphics_Renderer_DestroyShader_HullShader(&BSGraphics_gRenderer, ((void**)value6)[-1]);
                    ((void**)value6)[0] = 0;
                }
                value6 = (Object3*)((uint8_t*)value6 + 0x18);
            } while (value7 != 0);
        }
    }
    else
    {
        (&HullShaderMap_uiSize)[0] = value3;
    }
    int value8 = HullShaderMap_uiSize;
    (&HullShaderMap_uiFree)[0] = value8;
    (&HullShaderMap_uiLastFree)[0] = value8;
    if (DomainShaderMap_pTable != 0)
    {
        int value10 = DomainShaderMap_uiSize;
        if (value10 != 0)
        {
            Object4* value9 = (Object4*)((uint8_t*)DomainShaderMap_pTable + 0x10);
            do
            {
                value10--;
                if (((void**)value9)[0] != 0)
                {
                    BSGraphics_Renderer_DestroyShader_DomainShader(&BSGraphics_gRenderer, ((void**)value9)[-1]);
                    ((void**)value9)[0] = 0;
                }
                value9 = (Object4*)((uint8_t*)value9 + 0x18);
            } while (value10 != 0);
        }
    }
    else
    {
        (&DomainShaderMap_uiSize)[0] = value3;
    }
    int value11 = DomainShaderMap_uiSize;
    (&DomainShaderMap_uiFree)[0] = value11;
    (&DomainShaderMap_uiLastFree)[0] = value11;
    if (PixelShaderMap_pTable != 0)
    {
        int value13 = PixelShaderMap_uiSize;
        if (value13 != 0)
        {
            Object5* value12 = PixelShaderMap_pTable;
            do
            {
                value13--;
                if (value12->pNext != 0)
                {
                    BSGraphics_Renderer_DestroyShader_PixelShader(&BSGraphics_gRenderer, value12->Value);
                    (&value12->pNext)[0] = 0;
                }
                value12 = (Object5*)((uint8_t*)value12 + 0x10);
            } while (value13 != 0);
        }
    }
    else
    {
        (&PixelShaderMap_uiSize)[0] = value3;
    }
    int value14 = PixelShaderMap_uiSize;
    (&PixelShaderMap_uiFree)[0] = value14;
    (&PixelShaderMap_uiLastFree)[0] = value14;
    if (ComputeShaderMap_pTable != 0)
    {
        int value16 = ComputeShaderMap_uiSize;
        if (value16 != 0)
        {
            Object6* value15 = ComputeShaderMap_pTable;
            do
            {
                value16--;
                if (value15->pNext != 0)
                {
                    BSGraphics_Renderer_DestroyShader_ComputeShader(&BSGraphics_gRenderer, value15->Value);
                    (&value15->pNext)[0] = 0;
                }
                value15 = (Object6*)((uint8_t*)value15 + 0x10);
            } while (value16 != 0);
        }
    }
    else
    {
        (&ComputeShaderMap_uiSize)[0] = value3;
    }
    int value17 = ComputeShaderMap_uiSize;
    (&ComputeShaderMap_uiFree)[0] = value17;
    (&ComputeShaderMap_uiLastFree)[0] = value17;
}
}   // namespace ns_BSShader_DeleteShaders

// @f4 0x142891db0  bsshader/BSShader.cpp:811
namespace ns_BSShader_BeginTechnique {
extern unsigned char BSGraphics_gRenderer[];
extern unsigned char BSShader_pCurrentVertexShader[];
extern unsigned char BSShader_pCurrentHullShader[];
extern unsigned char BSShader_pCurrentDomainShader[];
extern unsigned char BSShader_pCurrentPixelShader[];
unsigned char BSGraphics_Renderer_SetShaders(__int64, __int64, __int64, __int64, __int64);

unsigned char BSShader_BeginTechnique(__int64 self, unsigned int auiVsID, unsigned int auiHsID, unsigned int auiDsID, unsigned int auiPsID)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    unsigned int v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1016;
    unsigned char v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    unsigned int v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    unsigned char v1040;
    __int64 v1041;
    __int64 v1044;
    __int64 v1045;
    __int64 v1046;
    unsigned char setShaders;
    unsigned char v1060;
    unsigned char v1062;
    __int64 t11;
    __int64 t12;
    __int64 t20;
    __int64 t21;
    uint64_t hsFound;
    uint64_t dsFound;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 72));
    v1006 = (unsigned int)((unsigned int)0);
    v1007 = (__int64)((__int64)(self));
    v1008 = (unsigned int)((unsigned int)(auiDsID));
    v1009 = (unsigned int)((unsigned int)(v1006));
    hsFound = v1006;
    dsFound = v1006;
    if (v1005 != (__int64)0) {
        v1010 = (unsigned int)(*(int*)((char*)(v1007) + 44));
        v1011 = (unsigned int)((unsigned int)(auiVsID));
        v1012 = (unsigned int)(v1010 - (unsigned int)1);
        v1013 = (__int64)(v1012 & v1011);
        v1014 = (__int64)(v1013 << (unsigned char)4);
        v1015 = (__int64)(v1014 + v1005);
        if (v1015 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1015) + 8) != v1009) {
                LocalL:;
                v1016 = (__int64)(*(__int64*)((char*)(v1015)));
                if ((int)*(int*)((char*)(v1016)) != (int)((unsigned int)(auiVsID))) {
                    v1015 = (__int64)(*(__int64*)((char*)(v1015) + 8));
                    if (v1015 != (__int64)0) {
                        if (v1015 != (__int64)*(__int64*)((char*)(v1007) + 56)) goto LocalL;
                    }
                } else {
                    v1009 = (__int64)(v1015);
                }
            }
        }
    }
    v1017 = (unsigned char)(v1009 != (__int64)0);
    if (v1017 != (unsigned char)0) {
        v1018 = (__int64)(*(__int64*)((char*)(v1009)));
        *(__int64*)BSShader_pCurrentVertexShader = (__int64)(v1018);
    } else {
        v1018 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentVertexShader));
    }
    if ((unsigned int)(auiHsID) != (unsigned int)0) {
        v1019 = (__int64)(*(__int64*)((char*)(v1007) + 120));
        if (v1019 != (__int64)0) {
            v1020 = (unsigned int)(*(int*)((char*)(v1007) + 92));
            v1021 = (unsigned int)((unsigned int)(auiHsID));
            v1022 = (unsigned int)(v1020 - (unsigned int)1);
            v1023 = (__int64)(v1022 & v1021);
            t11 = (__int64)(v1023 << (int)1);
            v1024 = (__int64)(v1023 + t11);
            t12 = (__int64)(v1024 << (int)3);
            v1009 = (__int64)(v1019 + t12);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    LType:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(auiHsID))) {
                        hsFound = v1009;
                        goto L142891f1c;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 104)) goto LType;
                    }
                }
            }
        }
    }
    L142891e78:;
    v1025 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentHullShader));
    L142891e7f:;
    if ((unsigned int)(v1008) != (unsigned int)0) {
        v1026 = (__int64)(*(__int64*)((char*)(v1007) + 168));
        if (v1026 != (__int64)0) {
            v1027 = (unsigned int)(*(int*)((char*)(v1007) + 140));
            v1028 = (unsigned int)(v1027 - (unsigned int)1);
            v1029 = (__int64)(v1028 & v1008);
            t20 = (__int64)(v1029 << (int)1);
            v1030 = (__int64)(v1029 + t20);
            t21 = (__int64)(v1030 << (int)3);
            v1009 = (__int64)(v1026 + t21);
            if (v1009 != (__int64)0) {
                if ((__int64)*(__int64*)((char*)(v1009) + 16) != v1006) {
                    L142891eb0:;
                    if ((int)*(int*)((char*)(v1009)) == (int)((unsigned int)(v1008))) {
                        dsFound = v1009;
                        goto L142891f35;
                    }
                    v1009 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                    if (v1009 != (__int64)0) {
                        if (v1009 != (__int64)*(__int64*)((char*)(v1007) + 152)) goto L142891eb0;
                    }
                }
            }
        }
    }
    L142891eca:;
    v1031 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentDomainShader));
    L142891ed1:;
    v1032 = (__int64)(*(__int64*)((char*)(v1007) + 216));
    if (v1032 == (__int64)0) goto L142891f4a;
    v1034 = (unsigned int)(*(int*)((char*)(v1007) + 188));
    v1035 = (unsigned int)((int)(auiPsID));
    v1036 = (unsigned int)(v1034 - (unsigned int)1);
    v1037 = (__int64)(v1036 & v1035);
    v1038 = (__int64)(v1037 << (unsigned char)4);
    v1009 = (__int64)(v1038 + v1032);
    if (v1009 == (__int64)0) goto L142891f4a;
    if ((__int64)*(__int64*)((char*)(v1009) + 8) == v1006) goto L142891f4a;
    do {
        v1039 = (__int64)(*(__int64*)((char*)(v1009)));
        if ((int)*(int*)((char*)(v1039)) == (int)((unsigned int)(v1035))) goto L142891f47;
        v1009 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        if (v1009 == (__int64)0) break;
    } while (v1009 != (__int64)*(__int64*)((char*)(v1007) + 200));
    goto L142891f4a;
    L142891f1c:;
    if ((uint64_t)hsFound > (uint64_t)0) {
        goto L142891f1b;
    }
    goto L142891e78;
    L142891f1b:;
    v1025 = (__int64)(*(__int64*)((char*)(hsFound) + 8));
    *(__int64*)BSShader_pCurrentHullShader = (__int64)(v1025);
    goto L142891e7f;
    L142891f35:;
    if ((uint64_t)dsFound > (uint64_t)0) {
        goto L142891f34;
    }
    goto L142891eca;
    L142891f34:;
    v1031 = (__int64)(*(__int64*)((char*)(dsFound) + 8));
    *(__int64*)BSShader_pCurrentDomainShader = (__int64)(v1031);
    goto L142891ed1;
    L142891f47:;
    v1006 = (__int64)(v1009);
    L142891f4a:;
    v1040 = (unsigned char)(v1006 != (__int64)0);
    if (v1040 != (unsigned char)0) {
        v1041 = (__int64)(*(__int64*)((char*)(v1006)));
        *(__int64*)BSShader_pCurrentPixelShader = (__int64)(v1041);
    } else {
        v1041 = (__int64)((__int64)(*(__int64*)BSShader_pCurrentPixelShader));
    }
    if (v1017 != (unsigned char)0) {
        if (v1040 != (unsigned char)0) {
            v1044 = (__int64)((__int64)BSGraphics_gRenderer);
            v1045 = (__int64)(v1025);
            v1046 = (__int64)(v1018);
            setShaders = (unsigned char)BSGraphics_Renderer_SetShaders((__int64)(v1044), (__int64)(v1046), (__int64)(v1045), (__int64)(v1031), (__int64)(v1041));
            v1060 = (unsigned char)((unsigned char)1);
            return (unsigned char)(v1060);
        }
    }
    v1062 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1062);
}
}   // namespace ns_BSShader_BeginTechnique

// @f4 0x142891fb0  bsshader/BSShader.cpp:913
namespace ns_BSShader_BeginTechniqueCS {
struct BSTScatterTableEntry {
    uint32_t* Value;
    BSTScatterTableEntry* pNext;
};

struct BSShader {
    uint8_t unk000[0xec];
    uint32_t ComputeShaderMap_uiSize;
    uint8_t unk0f0[0x08];
    BSTScatterTableEntry* ComputeShaderMap_pTerminator;
    uint8_t unk100[0x08];
    BSTScatterTableEntry* ComputeShaderMap_pTable;
    bool BeginTechniqueCS(uint32_t key);
};

extern uint32_t* BSShader_pCurrentComputeShader;

bool BSShader::BeginTechniqueCS(uint32_t auiCsID)
{
    BSTScatterTableEntry* found = 0;
    if (ComputeShaderMap_pTable != 0) {
        BSTScatterTableEntry* entry = &ComputeShaderMap_pTable[(ComputeShaderMap_uiSize - 1) & auiCsID];
        if (entry != 0 && entry->pNext != 0) {
            do {
                if (*entry->Value == auiCsID) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != 0 && entry != ComputeShaderMap_pTerminator);
        }
    }
    bool ok = found != 0;
    if (ok)
        BSShader_pCurrentComputeShader = found->Value;
    return ok;
}
}   // namespace ns_BSShader_BeginTechniqueCS

// @f4 0x142892020  bsshader/BSShader.cpp:938
namespace ns_BSShader_EndTechnique {
namespace BSGraphics { class VertexShader; }
extern BSGraphics::VertexShader* BSShader_pCurrentVertexShader;
namespace BSGraphics { class HullShader; }
extern BSGraphics::HullShader* BSShader_pCurrentHullShader;
namespace BSGraphics { class DomainShader; }
extern BSGraphics::DomainShader* BSShader_pCurrentDomainShader;
namespace BSGraphics { class PixelShader; }
extern BSGraphics::PixelShader* BSShader_pCurrentPixelShader;
namespace BSGraphics { class ComputeShader; }
extern BSGraphics::ComputeShader* BSShader_pCurrentComputeShader;

int BSShader_EndTechnique()
{
    BSShader_pCurrentVertexShader = 0;
    BSShader_pCurrentHullShader = 0;
    BSShader_pCurrentDomainShader = 0;
    BSShader_pCurrentPixelShader = 0;
    BSShader_pCurrentComputeShader = 0;
    return 0;
}
}   // namespace ns_BSShader_EndTechnique

// @f4 0x142892050  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_ComputeShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_ComputeShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_ComputeShader

// @f4 0x142892060  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_DomainShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_DomainShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_DomainShader

// @f4 0x142892070  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_HullShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_HullShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_HullShader

// @f4 0x142892080  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_PixelShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_PixelShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_PixelShader

// @f4 0x142892090  bscore/bsthashmap.h:304
namespace ns_BSTHashMapBase_ClearEach_VertexShader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(void*);

void BSTHashMapBase_ClearEach_VertexShader(Object* apArg1)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_ClearEach_VertexShader

// @f4 0x1428920a0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_ComputeShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_ComputeShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_ComputeShader

// @f4 0x1428920b0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_DomainShader {
// src: PC_PDB_2019 0x1428920b0
namespace BSGraphics {
    class DomainShader;
}

namespace BSContainer {
    template <class Key, class Value>
    class HashMapDeleter;
}

namespace BSShaderTechniqueIDMap {
    template <class Key, class Value>
    struct Traits;
}

template <class Traits>
class BSTScatterTableBase
{
protected:
    template <class Functor>
    void ClearEachImpl(Functor& aFunctor, bool abFreeMemory);

private:
    template <class Functor>
    void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x1428920b0
template <>
template <>
void BSTScatterTableBase<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::DomainShader*> >::
    ClearEachImpl<BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*> >(
        BSContainer::HashMapDeleter<unsigned int, BSGraphics::DomainShader*>& aFunctor, bool abFreeMemory)
{
    KillTable(aFunctor, abFreeMemory);
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_DomainShader

// @f4 0x1428920c0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_HullShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_HullShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_HullShader

// @f4 0x1428920d0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_PixelShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_PixelShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_PixelShader

// @f4 0x1428920e0  bscore/BSTScatterTable.h:1234
namespace ns_BSTScatterTableBase_ClearEachImpl_VertexShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer();

void BSTScatterTableBase_ClearEachImpl_VertexShader(void)
{
    BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer();
    return;
}
}   // namespace ns_BSTScatterTableBase_ClearEachImpl_VertexShader

// @f4 0x1428920f0  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_ComputeShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_ComputeShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_ComputeShader

// @f4 0x142892110  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_DomainShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_DomainShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_DomainShader

// @f4 0x142892130  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_HullShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_HullShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_HullShader

// @f4 0x142892150  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_PixelShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_PixelShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_PixelShader

// @f4 0x142892170  bscore/bsthashmaputils.h:49
namespace ns_BSContainer_ClearHashMap_VertexShader {
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(__int64, __int64, int);

static __forceinline void Help_1(unsigned int& v1001, unsigned char a1, __int64& v1002, __int64& v1003, __int64 a0)
{
    __int64 v_lh0;
    v1001 = (unsigned int)((unsigned char)(a1));
    v1002 = (__int64)((__int64)&v_lh0);
    v1003 = (__int64)((__int64)(a0) + (__int64)8);
}

void BSContainer_ClearHashMap_VertexShader(__int64 aHashMap, unsigned char abFreeMemory)
{
    unsigned int v1001;
    __int64 v1002;
    {
      __int64 v1003;
      Help_1(v1001, abFreeMemory, v1002, v1003, aHashMap);
      BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer((__int64)(v1003), (__int64)(v1002), (int)((int)(v1001)));
    }
    return;
}
}   // namespace ns_BSContainer_ClearHashMap_VertexShader

// @f4 0x142892190  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ComputeShader {
struct BSTScatterTableEntry {
    uint32_t* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

bool BSTScatterTableKernel_GetAt_ComputeShader(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, uint32_t* aKey, uint32_t** aValue)
{
    BSTScatterTableEntry* found = 0;
    if (apTable != 0) {
        BSTScatterTableEntry* entry = &apTable[(table->uiSize - 1) & auiHashValue];
        if (entry != 0 && entry->pNext != 0) {
            uint32_t wanted = *aKey;
            do {
                if (*entry->Value == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != 0 && entry != table->pTerminator);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->Value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ComputeShader

// @f4 0x1428921f0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pNext;
};

struct HashTable {
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* end;

    void Find(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr*& found, BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* buckets, uint32_t hash, const uint32_t& key) const
    {
        found = nullptr;
        if (buckets) {
            BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entry = buckets + (size_t(capacity - 1) & size_t(hash));
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != end);
            }
        }
    }

    bool BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* buckets, uint32_t hash, const uint32_t& key, void*& value) const;
};

bool HashTable::BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* apTable, uint32_t auiHashValue, const uint32_t& aKey, void*& aValue) const
{
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entry;
    Find(entry, apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found) {
        aValue = entry->Value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader

// @f4 0x142892260  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2 {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2

// @f4 0x1428922d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader {

// One chained hash-table slot.  src: reasoned name
struct BSTScatterTableEntry {
	uint32_t* Value;              // 00
	BSTScatterTableEntry* pNext;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	BSTScatterTableEntry* buckets; // 20
};

typedef void (*EntryCallback)(uint32_t* value, uint32_t** key);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader(HashTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
	BSTScatterTableEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t uisize = table->count;
		while (uisize != 0) {
			--uisize;
			if (entry->pNext != 0) {
				uint32_t* key = entry->Value;
				uint32_t value = *key;
				aFunctor(&value, &key);
				entry->pNext = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader

// @f4 0x142892390  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader

// @f4 0x142892450  bscore/BSTScatterTable.h:962
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                release(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}

// @f4 0x142892510  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader {

// One chained hash-table slot.  src: reasoned name
struct BSTScatterTableEntry {
	uint32_t* Value;              // 00
	BSTScatterTableEntry* pNext;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	BSTScatterTableEntry* buckets; // 20
};

typedef void (*EntryCallback)(uint32_t* value, uint32_t** key);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader(HashTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
	BSTScatterTableEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t uisize = table->count;
		while (uisize != 0) {
			--uisize;
			if (entry->pNext != 0) {
				uint32_t* key = entry->Value;
				uint32_t value = *key;
				aFunctor(&value, &key);
				entry->pNext = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader

// @f4 0x1428925d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader {

// One chained hash-table slot.  src: reasoned name
struct BSTScatterTableEntry {
	uint32_t* Value;              // 00
	BSTScatterTableEntry* pNext;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	BSTScatterTableEntry* buckets; // 20
};

typedef void (*EntryCallback)(uint32_t* value, uint32_t** key);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Runs the callback on every chained node, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader(HashTable* table, EntryCallback aFunctor, bool abFreeMemory)
{
	BSTScatterTableEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t uisize = table->count;
		while (uisize != 0) {
			--uisize;
			if (entry->pNext != 0) {
				uint32_t* key = entry->Value;
				uint32_t value = *key;
				aFunctor(&value, &key);
				entry->pNext = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader

// @f4 0x142892690  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer {
struct ResourceKey;
struct KeyPool;
extern KeyPool BSGraphics_gRenderer;
void BSGraphics_Renderer_DestroyShader_ComputeShader(KeyPool* pool, ResourceKey* key);

struct BSTScatterTableEntry
{
    ResourceKey* Value;
    void* pNext;

    void Clear()
    {
        if (pNext)
        {
            BSGraphics_Renderer_DestroyShader_ComputeShader(&BSGraphics_gRenderer, Value);
            pNext = 0;
        }
    }
};

struct ResourceTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t available;
    uint32_t nextFree;
    void* sentinel;
    void* allocator;
    BSTScatterTableEntry* entries;
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer(ResourceTable* table, void* aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry)
    {
        uint32_t uisize = table->capacity;
        if (uisize)
        {
            do
            {
                --uisize;
                pentry->Clear();
                ++pentry;
            }
            while (uisize);
        }

        if (abFreeMemory)
        {
            BSTScatterTableEntry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->available = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSContainer

// @f4 0x142892750  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer {

// One chained hash-table slot.
struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr {
	void* key;                  // 00
	void* Value;                // 08
	BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pNext;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_DomainShader(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entry = table->buckets;
	if (entry != 0) {
		uint32_t uisize = table->count;
		while (uisize != 0) {
			--uisize;
			if (entry->pNext != 0) {
				BSGraphics_Renderer_DestroyShader_DomainShader(&BSGraphics_gRenderer, entry->Value);
				entry->pNext = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSContainer

// @f4 0x142892810  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer {

// One chained hash-table slot.
struct BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr {
	void* key;                  // 00
	void* Value;                // 08
	BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pNext;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_HullShader(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* entry = table->buckets;
	if (entry != 0) {
		uint32_t uisize = table->count;
		while (uisize != 0) {
			--uisize;
			if (entry->pNext != 0) {
				BSGraphics_Renderer_DestroyShader_HullShader(&BSGraphics_gRenderer, entry->Value);
				entry->pNext = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSContainer

// @f4 0x1428928d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer {

// One chained hash-table slot.  src: reasoned name
struct BSTScatterTableEntry {
	void* Value;                  // 00
	BSTScatterTableEntry* pNext;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	BSTScatterTableEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_PixelShader(uint8_t* owner, void* key);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	BSTScatterTableEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t uisize = table->count;
		while (uisize != 0) {
			--uisize;
			if (entry->pNext != 0) {
				BSGraphics_Renderer_DestroyShader_PixelShader(&BSGraphics_gRenderer, entry->Value);
				entry->pNext = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSContainer

// @f4 0x142892990  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer {

// One chained hash-table slot.  src: reasoned name
struct BSTScatterTableEntry {
	void* Value;                  // 00
	BSTScatterTableEntry* pNext;  // 08
};

// The table: bucket array at 0x20.  src: reasoned name
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int m_version;
	BSTScatterTableEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t BSGraphics_gRenderer;

void BSGraphics_Renderer_DestroyShader_VertexShader(uint8_t* owner, void* key);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer(HashTable* table, void* aFunctor, bool abFreeMemory)
{
	BSTScatterTableEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t uisize = table->count;
		while (uisize != 0) {
			--uisize;
			if (entry->pNext != 0) {
				BSGraphics_Renderer_DestroyShader_VertexShader(&BSGraphics_gRenderer, entry->Value);
				entry->pNext = 0;
			}
			++entry;
		}
		if (abFreeMemory) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSContainer

// @f4 0x142892a50  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor {
struct BSGraphics_ComputeShader {
    uint32_t uiID;
};

struct BSTScatterTableEntry {
    BSGraphics_ComputeShader* Value;
    BSTScatterTableEntry* pNext;

    void Set(BSGraphics_ComputeShader* const& newValue, BSTScatterTableEntry* nextEntry) {
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ComputeShader(ScatterTable* table, BSTScatterTableEntry* entries);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, BSGraphics_ComputeShader* const* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, BSGraphics_ComputeShader* const* aValue) {
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry* phead = &apTable[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            phead->Set(*aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Value->uiID == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ComputeShader(this, apTable);
                if (freeEntry) {
                    BSTScatterTableEntry* pcoll = &apTable[phead->Value->uiID & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        phead->Set(*aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor

// @f4 0x142892bc0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr {
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pNext;
};

struct ScatterTable;
extern BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* BSTScatterTableKernel_GetNewEntry_DomainShader(ScatterTable* table, BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entries);

struct ScatterTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* sentinel;

    static void SetEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entry, const uint32_t* key, const uint64_t* value, BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* next) {
        entry->Key = *key;
        entry->Value = *value;
        entry->pNext = next;
    }

    bool InsertEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable::InsertEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* phead = &apTable[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            SetEntry(phead, aKey, aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_DomainShader(this, apTable);
                if (freeEntry) {
                    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* home = &apTable[phead->Key & (capacity - 1)];
                    if (phead == home) {
                        SetEntry(freeEntry, aKey, aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* prev = home;
                        while (prev->pNext != phead) {
                            prev = prev->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr), phead, sizeof(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr));
                        prev->pNext = freeEntry;
                        SetEntry(phead, aKey, aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor

// @f4 0x142892d30  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr {
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pNext;
};

struct ScatterTable;
extern BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* BSTScatterTableKernel_GetNewEntry_HullShader(ScatterTable* table, BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* entries);

struct ScatterTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* sentinel;

    static void SetEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* entry, const uint32_t* key, const uint64_t* value, BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* next) {
        entry->Key = *key;
        entry->Value = *value;
        entry->pNext = next;
    }

    bool InsertEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

// src: reasoned name (BSTScatterTable::InsertEntry identity-hash 24B entry)
bool ScatterTable::InsertEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* apTable, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* phead = &apTable[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            SetEntry(phead, aKey, aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* freeEntry = BSTScatterTableKernel_GetNewEntry_HullShader(this, apTable);
                if (freeEntry) {
                    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* home = &apTable[phead->Key & (capacity - 1)];
                    if (phead == home) {
                        SetEntry(freeEntry, aKey, aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* prev = home;
                        while (prev->pNext != phead) {
                            prev = prev->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr), phead, sizeof(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr));
                        prev->pNext = freeEntry;
                        SetEntry(phead, aKey, aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor

// @f4 0x142892ea0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor {
struct BSGraphics_PixelShader {
    uint32_t uiID;
};

struct BSTScatterTableEntry {
    BSGraphics_PixelShader* Value;
    BSTScatterTableEntry* pNext;

    void Set(BSGraphics_PixelShader* const& newValue, BSTScatterTableEntry* nextEntry) {
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_PixelShader(ScatterTable* table, BSTScatterTableEntry* entries);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, BSGraphics_PixelShader* const* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, BSGraphics_PixelShader* const* aValue) {
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry* phead = &apTable[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            phead->Set(*aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Value->uiID == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_PixelShader(this, apTable);
                if (freeEntry) {
                    BSTScatterTableEntry* pcoll = &apTable[phead->Value->uiID & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        phead->Set(*aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor

// @f4 0x142893010  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor {
struct BSGraphics_VertexShader {
    uint32_t uiID;
};

struct BSTScatterTableEntry {
    BSGraphics_VertexShader* Value;
    BSTScatterTableEntry* pNext;

    void Set(BSGraphics_VertexShader* const& newValue, BSTScatterTableEntry* nextEntry) {
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_VertexShader(ScatterTable* table, BSTScatterTableEntry* entries);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, BSGraphics_VertexShader* const* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, BSGraphics_VertexShader* const* aValue) {
    bool result = false;
    if (apTable) {
        BSTScatterTableEntry* phead = &apTable[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            phead->Set(*aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Value->uiID == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_VertexShader(this, apTable);
                if (freeEntry) {
                    BSTScatterTableEntry* pcoll = &apTable[phead->Value->uiID & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        phead->Set(*aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor

// @f4 0x142893180  bscore/BSTScatterTable.h:1058
// Reasoned: a hash table that grows until an insert succeeds.
struct BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel_Table
{
    bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(void* entries, uint32_t hash, const uint32_t* key, void* value, void* extra); // tries to insert
    void BSTScatterTableBase_Rehash_ComputeShader();                                                                         // grows
    void BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel(const uint32_t* key, void* value, void* extra);

    uint8_t unk00[0x20];
    void*   pTable; // 0x20
};

void BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel_Table::BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSTScatterTableKernel(const uint32_t* key, void* value, void* extra)
{
    uint32_t uihash = *key;
    while (!BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(pTable, uihash, key, value, extra))
        BSTScatterTableBase_Rehash_ComputeShader();
}

// @f4 0x142893210  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSTScatterTableKernel {
struct BSTScatterTableBase
{
    uint8_t pad[0x20];
    void* pTable;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(BSTScatterTableBase* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_DomainShader(BSTScatterTableBase* table);

bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSTScatterTableKernel(BSTScatterTableBase* table, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t uihash = *aKey;
    bool bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    while (!bresult)
    {
        BSTScatterTableBase_Rehash_DomainShader(table);
        bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSTScatterTableKernel

// @f4 0x1428932a0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel {
struct BSTScatterTableBase {
    uint8_t unk_00[0x20];
    void* pTable;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(BSTScatterTableBase* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_HullShader(BSTScatterTableBase* table);

// BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel(BSTScatterTableBase* table, const int* aKey, void* aValue, void* arPreviousValue)
{
    unsigned int uihash = *aKey;
    bool bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    while (!bresult) {
        BSTScatterTableBase_Rehash_HullShader(table);
        bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSTScatterTableKernel

// @f4 0x142893330  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel {
struct BSTScatterTableBase {
    uint8_t unk_00[0x20];
    void* pTable;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(BSTScatterTableBase* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_PixelShader(BSTScatterTableBase* table);

// BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel(BSTScatterTableBase* table, const int* aKey, void* aValue, void* arPreviousValue)
{
    unsigned int uihash = *aKey;
    bool bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    while (!bresult) {
        BSTScatterTableBase_Rehash_PixelShader(table);
        bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSTScatterTableKernel

// @f4 0x1428933c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel {
struct BSTScatterTableBase {
    uint8_t unk_00[0x20];
    void* pTable;
};

bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(BSTScatterTableBase* table, void* entries, int key, const int* keyRef, void* first, void* second);
void BSTScatterTableBase_Rehash_VertexShader(BSTScatterTableBase* table);

// BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel: probes the table, refreshing it until the probe succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel(BSTScatterTableBase* table, const int* aKey, void* aValue, void* arPreviousValue)
{
    unsigned int uihash = *aKey;
    bool bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    while (!bresult) {
        BSTScatterTableBase_Rehash_VertexShader(table);
        bresult = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(table, table->pTable, uihash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSTScatterTableKernel

// @f4 0x1428939d0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ComputeShader {
extern "C" void BSTScatterTableKernel_NoOpFunctor_ComputeShader(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTScatterTableBase {
    uint8_t unk00[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x10];
    void* pTable;
};

struct Node {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor_ComputeShader(BSTScatterTableBase* self)
{
    Node* node = static_cast<Node*>(self->pTable);
    if (node != nullptr) {
        uint32_t count = self->uiSize;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    BSTScatterTableKernel_NoOpFunctor_ComputeShader(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->pTable;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ComputeShader

// @f4 0x142893a80  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_DomainShader {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_DomainShader(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_DomainShader(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_DomainShader(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_DomainShader

// @f4 0x142893b40  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_HullShader {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_HullShader(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_HullShader(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_HullShader(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_HullShader

// @f4 0x142893c00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_PixelShader {
extern "C" void BSTScatterTableKernel_NoOpFunctor_PixelShader(void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTScatterTableBase {
    uint8_t unk00[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x10];
    void* pTable;
};

struct Node {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableBase_dtor_PixelShader(BSTScatterTableBase* self)
{
    Node* node = static_cast<Node*>(self->pTable);
    if (node != nullptr) {
        uint32_t count = self->uiSize;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    BSTScatterTableKernel_NoOpFunctor_PixelShader(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->pTable;
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PixelShader

// @f4 0x142893cb0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_VertexShader {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct VertexShader
{
    uint32_t uiID;
};

struct BSTScatterTableEntry
{
    VertexShader* Value;     // 0x00
    void* pNext;            // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_VertexShader(VertexShader* copy, VertexShader** source);

struct BSTScatterTableBase
{
    char pad00[4];
    uint32_t uiSize;         // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    BSTScatterTableEntry* pTable;   // 0x20

    void BSTScatterTableBase_dtor_VertexShader();
};

void BSTScatterTableBase::BSTScatterTableBase_dtor_VertexShader()
{
    BSTScatterTableEntry* it = pTable;
    if (it)
    {
        uint32_t n = uiSize;
        while (n)
        {
            --n;
            if (it->pNext)
            {
                VertexShader* source = it->Value;
                VertexShader copy;
                copy.uiID = source->uiID;
                BSTScatterTableKernel_NoOpFunctor_VertexShader(&copy, &source);
                it->pNext = 0;
            }
            ++it;
        }
        BSTScatterTableEntry* block = pTable;
        Free(block);
        uiSize = 0;
        pad08 = 0;
        pTable = 0;
        pad0c = 0;
    }
    else
    {
        uiSize = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_VertexShader

// @f4 0x142893f40  bsshader/BSShader.cpp:724
namespace ns_BSContainer_HashMapDeleter_operator_call_ComputeShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_ComputeShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_ComputeShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_ComputeShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_ComputeShader

// @f4 0x142893f60  bsshader/BSShader.cpp:702
namespace ns_BSContainer_HashMapDeleter_operator_call_DomainShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_DomainShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_DomainShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_DomainShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_DomainShader

// @f4 0x142893f80  bsshader/BSShader.cpp:691
namespace ns_BSContainer_HashMapDeleter_operator_call_HullShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_HullShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_HullShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_HullShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_HullShader

// @f4 0x142893fa0  bsshader/BSShader.cpp:713
namespace ns_BSContainer_HashMapDeleter_operator_call_PixelShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_PixelShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_PixelShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_PixelShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_PixelShader

// @f4 0x142893fc0  bsshader/BSShader.cpp:680
namespace ns_BSContainer_HashMapDeleter_operator_call_VertexShader {
extern unsigned char BSGraphics_gRenderer[];
void BSGraphics_Renderer_DestroyShader_VertexShader(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_VertexShader(void* apArg1, void* apArg2, void* apItem)
{
    BSGraphics_Renderer_DestroyShader_VertexShader(BSGraphics_gRenderer, apItem, apItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_VertexShader

// @f4 0x142893fe0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ComputeShader {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ComputeShader(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ComputeShader

// @f4 0x142894030
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DomainShader {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr {
    void* vftable;  // 00
    char pad08[8];
    void* pNext;     // 10

    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* BSTScatterTableEntry_scalar_deleting_dtor_DomainShader(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr::BSTScatterTableEntry_scalar_deleting_dtor_DomainShader(uint32_t flags)
{
    pNext = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_DomainShader

// @f4 0x142894080
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HullShader {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_HullShader(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HullShader

// @f4 0x1428940d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PixelShader {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_PixelShader(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PixelShader

// @f4 0x142894120
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VertexShader {
struct MemoryManager;
struct BSTScatterTableEntry {
    void* Value;
    void* pNext;
};

extern "C" {
    extern int32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_VertexShader(BSTScatterTableEntry* link, unsigned flags)
{
    link->pNext = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, link, false);
    }
    return link;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_VertexShader

// @f4 0x142894170
namespace ns_BSShader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSShader_dtor(void*, int);

void* BSShader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSShader_scalar_deleting_dtor

// @f4 0x1428941d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ComputeShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ComputeShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ComputeShader

// @f4 0x142894220  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_DomainShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_DomainShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_DomainShader

// @f4 0x142894270  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_HullShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_HullShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_HullShader

// @f4 0x1428942c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_PixelShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PixelShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PixelShader

// @f4 0x142894310  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_VertexShader {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_VertexShader(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_VertexShader

// @f4 0x142894400  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ComputeShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ComputeShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ComputeShader

// @f4 0x142894440  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_DomainShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_DomainShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_DomainShader

// @f4 0x142894480  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_HullShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_HullShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_HullShader

// @f4 0x1428944c0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PixelShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PixelShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PixelShader

// @f4 0x142894500  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_VertexShader {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_VertexShader(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_VertexShader

// @f4 0x142894700  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3 {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3

// @f4 0x142894760  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4 {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pTerminator;

    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4

// @f4 0x1428948e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ComputeShader {
struct BSTScatterTableEntry
{
    uint64_t Value;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ComputeShader(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ComputeShader

// @f4 0x142894930  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_DomainShader {
// BSTScatterTableEntry<uint, BSGraphics::DomainShader*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::DomainShader*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_DomainShader

// @f4 0x142894990  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_HullShader {
// BSTScatterTableEntry<uint, BSGraphics::HullShader*>: one slot of the hash table.
struct BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pNext;
};

// BSTScatterTableKernel for keys uint and values BSGraphics::HullShader*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* GetNewEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* apTable)
{
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_HullShader

// @f4 0x1428949f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_PixelShader {
struct BSTScatterTableEntry
{
    void* Value;
    BSTScatterTableEntry* pNext;
};


BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_PixelShader(HashTable* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    uint32_t freeCount = table->freeCount;
    if (freeCount)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            BSTScatterTableEntry* pentry = &apTable[index];
            presult = pentry->pNext == 0 ? pentry : presult;
        }
        while (!presult);
        table->freeCount = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PixelShader

// @f4 0x142894a40  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_VertexShader {
struct BSTScatterTableEntry
{
    uint64_t Value;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_VertexShader(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_VertexShader

// @f4 0x142894a90  bsgraphics/win32/BSGraphicsRenderer.inl:1491
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    int uiID;
};

// Reads the value through the second argument.
int BSGraphics_Renderer_GetShaderID_ComputeShader(void*, Owner* apShader)
{
    return apShader->uiID;
}

// @f4 0x142894aa0  bsgraphics/win32/BSGraphicsRenderer.inl:1473
int BSGraphics_Renderer_GetShaderID_DomainShader(void* self, int* apShader)
{
    return *apShader;
}

// @f4 0x142894ab0  bsgraphics/win32/BSGraphicsRenderer.inl:1464
int BSGraphics_Renderer_GetShaderID_HullShader(void* self, int* apShader)
{
    return *apShader;
}

// @f4 0x142894ac0  bsshader/BSShader.h:97
void BSsprintf_char_uint64(void* buffer, uint32_t size, const char* format, uint32_t value);

// Writes "BSShader - Unspecified: <value>" into the buffer.
void BSShader_GetTechniqueName(void* unused, uint32_t auiTechniqueID, void* apBuffer, uint32_t auiBufferSize)
{
    BSsprintf_char_uint64(apBuffer, auiBufferSize, "BSShader - Unspecified: %u", auiTechniqueID);
}

// @f4 0x142894ae0  bscore/BSTScatterTable.h:217
void *BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader(const void *object, void *apTable, uint32_t auiHashValue) {
  const char *bytes = static_cast<const char *>(object);
  uint64_t index = (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & auiHashValue;
  return static_cast<char *>(apTable) + index * 16;
}

// @f4 0x142894b00  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_2(void* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x142894b20  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_3(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x142894b40  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_4(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x142894b60  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5 {
// Scatter table bookkeeping (BSTScatterTable layout).
struct BSTScatterTableKernel
{
    uint32_t pad;
    uint32_t uiSize;  // 0x04

    ScatterEntry* BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5(ScatterEntry* entries, uint32_t hash) const;
};

// The home slot of a hash.
ScatterEntry* BSTScatterTableKernel::BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5(ScatterEntry* apTable, uint32_t auiHashValue) const
{
    return &apTable[auiHashValue & (uiSize - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_5

// @f4 0x142894b80  bscore/BSTScatterTable.h:215
namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6 {

struct HashTable
{
    uint32_t size;
    uint32_t capacity;

    HashEntry* BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6(HashEntry* entries, uint32_t hash) const;
};

HashEntry* HashTable::BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6(HashEntry* apTable, uint32_t auiHashValue) const
{
    const size_t mask = capacity - 1;
    const size_t bucket = mask & static_cast<size_t>(auiHashValue);
    return &apTable[bucket];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSShaderTechniqueIDMap_Traits_BSGraphics_BSShader_6

// @f4 0x142894ba0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_PixelShader(void* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x142894bc0  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_VertexShader(void* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x142894be0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_ComputeShader(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x142894bf0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_DomainShader(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x142894c00  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_HullShader(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x142894c10  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_ComputeShader {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct BSTScatterTableEntry
{
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    if (apTable)
    {
        for (unsigned int uisize = table->uiSize; uisize != 0; --uisize, ++apTable)
            apTable->pNext = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_ComputeShader

// @f4 0x142894c30  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t uiSize;
};

void BSTScatterTableKernel_InitializeTable_DomainShader(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->uiSize == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    unsigned int uisize = obj->uiSize;
    while (uisize--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x142894c50  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_HullShader {
// BSTScatterTableKernel_InitializeTable_HullShader: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr {
    uint64_t unk00;  // 00
    uint64_t Value;  // 08
    void*    pNext;  // 10
};
struct BSTScatterTableKernel {
    uint32_t unk00;  // 00
    uint32_t uiSize;  // 04

    void BSTScatterTableKernel_InitializeTable_HullShader(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* a_entries);
};

void BSTScatterTableKernel::BSTScatterTableKernel_InitializeTable_HullShader(BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* apTable)
{
    if (apTable) {
        for (uint32_t uisize = uiSize; uisize; --uisize, ++apTable) {
            apTable->pNext = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_HullShader

// @f4 0x142894c70  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_PixelShader {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct BSTScatterTableEntry
{
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    if (apTable)
    {
        for (unsigned int uisize = table->uiSize; uisize != 0; --uisize, ++apTable)
            apTable->pNext = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_PixelShader

// @f4 0x142894c90  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_VertexShader {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct BSTScatterTableEntry
{
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    if (apTable)
    {
        for (unsigned int uisize = table->uiSize; uisize != 0; --uisize, ++apTable)
            apTable->pNext = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_VertexShader

// @f4 0x142894cb0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ComputeShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ComputeShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ComputeShader

// @f4 0x142894cc0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_DomainShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_DomainShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_DomainShader

// @f4 0x142894cd0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_HullShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_HullShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_HullShader

// @f4 0x142894ce0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_PixelShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_PixelShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_PixelShader

// @f4 0x142894cf0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_VertexShader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_VertexShader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_VertexShader

// @f4 0x142894d00  bscore/BSTScatterTable.h:1615
// BSTScatterTableDefaultKVStorage_QKey_BSGraphics: hands its argument back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSGraphics(void* self)
{
    return self;
}

// @f4 0x142894d10  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int_BSGraphics_HullShader_QKey(void* self) {
    return self;
}

// @f4 0x142894d20  bscore/BSTScatterTable.h:77
namespace ns_BSTScatterTableEntry_QKey_ComputeShader {
struct BSTScatterTableEntry {
    int* Value;
};

// src: reasoned - reads the dword behind the pointer field
int BSTScatterTableEntry_QKey_ComputeShader(BSTScatterTableEntry* self)
{
    return *self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_ComputeShader

// @f4 0x142894d30  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_DomainShader(void* self) {
    return self;
}

// @f4 0x142894d40  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_HullShader(void* self) {
    return self;
}

// @f4 0x142894d50  bsshader/bsshadertechniqueidmap.h:64
namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QKey {
struct BSShaderTechniqueIDMap_StoragePolicy {
    int* Value;
};

// src: reasoned - reads the dword behind the pointer field
int BSShaderTechniqueIDMap_StoragePolicy_QKey(BSShaderTechniqueIDMap_StoragePolicy* self)
{
    return *self->Value;
}
}   // namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QKey

// @f4 0x142894d60  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_ComputeShader {
extern char BSTScatterTableKernel_deadbeef_ComputeShader;

char *BSTScatterTableKernel_QTerminatorAddr_ComputeShader() { return &BSTScatterTableKernel_deadbeef_ComputeShader; }
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_ComputeShader

// @f4 0x142894d70  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_DomainShader {
extern char BSTScatterTableKernel_deadbeef_DomainShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_DomainShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_DomainShader() const
{
    return &BSTScatterTableKernel_deadbeef_DomainShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_DomainShader

// @f4 0x142894d80  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_HullShader {
extern char BSTScatterTableKernel_deadbeef_HullShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_HullShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_HullShader() const
{
    return &BSTScatterTableKernel_deadbeef_HullShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_HullShader

// @f4 0x142894d90  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_PixelShader {
extern char BSTScatterTableKernel_deadbeef_PixelShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_PixelShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_PixelShader() const
{
    return &BSTScatterTableKernel_deadbeef_PixelShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_PixelShader

// @f4 0x142894da0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_VertexShader {
extern char BSTScatterTableKernel_deadbeef_VertexShader;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_VertexShader() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_VertexShader() const
{
    return &BSTScatterTableKernel_deadbeef_VertexShader;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_VertexShader

// @f4 0x142894db0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_DomainShader {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_DomainShader(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_DomainShader

// @f4 0x142894dc0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_HullShader {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_HullShader(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_HullShader

// @f4 0x142894dd0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_ComputeShader {
struct BSTScatterTableEntry {
    void* Value;
};

void* BSTScatterTableEntry_QValue_ComputeShader(BSTScatterTableEntry* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_ComputeShader

// @f4 0x142894de0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_DomainShader {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_DomainShader(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_DomainShader

// @f4 0x142894df0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_HullShader {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_HullShader(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_HullShader

// @f4 0x142894e00  bsshader/bsshadertechniqueidmap.h:66
namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QValue {
struct BSShaderTechniqueIDMap_StoragePolicy {
    void* Value;
};

void* BSShaderTechniqueIDMap_StoragePolicy_QValue(BSShaderTechniqueIDMap_StoragePolicy* self) {
    return self->Value;
}
}   // namespace ns_BSShaderTechniqueIDMap_StoragePolicy_QValue

// @f4 0x142894e10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ComputeShader {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct ComputeShader {
    unsigned int uiID;
};

struct BSTScatterTableEntry {
    ComputeShader* Value;
    BSTScatterTableEntry* pNext;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct BSTScatterTableBase {
    char pad0000[4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;        // 0x0C
    char pad0010[0x10];
    BSTScatterTableEntry* pTable;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy(BSTScatterTableBase* self, BSTScatterTableEntry* table, unsigned int hash,
                    BSTScatterTableEntry* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_ComputeShader(BSTScatterTableBase* self)
{
    unsigned int uioldsize = self->uiSize;
    BSTScatterTableEntry* poldTable = self->pTable;
    unsigned int newCount;
    if (uioldsize != 0) {
        newCount = uioldsize + uioldsize;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    BSTScatterTableEntry* newTable = (BSTScatterTableEntry*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->uiSize = newCount;
    self->uiFree = newCount;
    self->pTable = newTable;
    self->uiLastFree = newCount;

    if (newTable != NULL && newCount != 0) {
        BSTScatterTableEntry* slot = newTable;
        do {
            slot->pNext = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (poldTable != NULL) {
        BSTScatterTableEntry* pentry = poldTable;
        if (uioldsize != 0) {
            while (uioldsize != 0) {
                --uioldsize;
                if (pentry->pNext != NULL) {
                    BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy(self, self->pTable, pentry->Value->uiID, pentry);
                }
                ++pentry;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ComputeShader

// @f4 0x142894f10  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_DomainShader {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr
{
    unsigned int Key;
    unsigned int pad04;
    void* Value[1];
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pNext;
};

struct Table_BSTScatterTableBase_Rehash_DomainShader
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entries;
};

void BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage(Table_BSTScatterTableBase_Rehash_DomainShader* table, BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entries, unsigned int hash, BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* source);

void BSTScatterTableBase_Rehash_DomainShader(Table_BSTScatterTableBase_Rehash_DomainShader* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* entries = (BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage(table, table->entries, pentry->Key, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_DomainShader

// @f4 0x142895010  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_HullShader {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Allocates memory from the game heap, setting the heap up first if needed.
inline void* GameHeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}


struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;    // 0x04
    uint32_t uiFree;   // 0x08
    uint32_t uiLastFree;  // 0x0c
    uint8_t pad10[0x10];
    MapEntry* pTable;    // 0x20

    void BSTScatterTableBase_Rehash_HullShader();
};

void BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage(BSTScatterTableBase* map, MapEntry* entries, uint32_t key, MapEntry* source);

// Doubles the table (eight slots to start) and re-inserts every used slot.
void BSTScatterTableBase::BSTScatterTableBase_Rehash_HullShader()
{
    uint32_t oldCapacity = uiSize;
    MapEntry* poldTable = pTable;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;

    MapEntry* newEntries = (MapEntry*)GameHeapAllocate(sizeof(MapEntry) * uinewsize);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries)
    {
        for (uint32_t i = uinewsize; i != 0; --i)
        {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (poldTable)
    {
        MapEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->next)
                BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage(this, pTable, pentry->key, pentry);
            ++pentry;
        }
        GameHeapFree(poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_HullShader

// @f4 0x142895110  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PixelShader {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct PixelShader {
    unsigned int uiID;
};

struct BSTScatterTableEntry {
    PixelShader* Value;
    BSTScatterTableEntry* pNext;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct BSTScatterTableBase {
    char pad0000[4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;        // 0x0C
    char pad0010[0x10];
    BSTScatterTableEntry* pTable;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(BSTScatterTableBase* self, BSTScatterTableEntry* table, unsigned int hash,
                    BSTScatterTableEntry* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_PixelShader(BSTScatterTableBase* self)
{
    unsigned int uioldsize = self->uiSize;
    BSTScatterTableEntry* poldTable = self->pTable;
    unsigned int newCount;
    if (uioldsize != 0) {
        newCount = uioldsize + uioldsize;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    BSTScatterTableEntry* newTable = (BSTScatterTableEntry*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->uiSize = newCount;
    self->uiFree = newCount;
    self->pTable = newTable;
    self->uiLastFree = newCount;

    if (newTable != NULL && newCount != 0) {
        BSTScatterTableEntry* slot = newTable;
        do {
            slot->pNext = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (poldTable != NULL) {
        BSTScatterTableEntry* pentry = poldTable;
        if (uioldsize != 0) {
            while (uioldsize != 0) {
                --uioldsize;
                if (pentry->pNext != NULL) {
                    BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(self, self->pTable, pentry->Value->uiID, pentry);
                }
                ++pentry;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PixelShader

// @f4 0x142895210  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_VertexShader {
extern unsigned int MemoryManager_Instance_uiinitFence;      // pool state word
extern unsigned char MemoryManager_Instance_cbuffer[];   // pool lock storage

// Private stand-ins (Q5 debt): intrusive hash chain cells.
struct VertexShader {
    unsigned int uiID;
};

struct BSTScatterTableEntry {
    VertexShader* Value;
    BSTScatterTableEntry* pNext;
};

// Private stand-in (Q5 debt): hash table header with the bucket array.
struct BSTScatterTableBase {
    char pad0000[4];
    unsigned int uiSize;   // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;        // 0x0C
    char pad0010[0x10];
    BSTScatterTableEntry* pTable;         // 0x20
};

void  MemoryManager_UpdateInitState(void* lock, void* state);
void* MemoryManager_Allocate(void* lock, unsigned long long size, void* a3, void* a4);
void  MemoryManager_Deallocate(void* lock, void* data, unsigned int flags);
void  BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(BSTScatterTableBase* self, BSTScatterTableEntry* table, unsigned int hash,
                    BSTScatterTableEntry* bucket);

// Doubles the bucket table (minimum 8 slots), taking it from the guarded
// pool, clears the chain links, re-inserts the still-linked buckets of the
// old table into the new one, then hands the old block back to the pool.
void BSTScatterTableBase_Rehash_VertexShader(BSTScatterTableBase* self)
{
    unsigned int uioldsize = self->uiSize;
    BSTScatterTableEntry* poldTable = self->pTable;
    unsigned int newCount;
    if (uioldsize != 0) {
        newCount = uioldsize + uioldsize;
    } else {
        newCount = 8;
    }

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    BSTScatterTableEntry* newTable = (BSTScatterTableEntry*)MemoryManager_Allocate(
        &MemoryManager_Instance_cbuffer, static_cast<unsigned long long>(newCount) << 4, NULL,
        NULL);

    self->uiSize = newCount;
    self->uiFree = newCount;
    self->pTable = newTable;
    self->uiLastFree = newCount;

    if (newTable != NULL && newCount != 0) {
        BSTScatterTableEntry* slot = newTable;
        do {
            slot->pNext = NULL;
            ++slot;
            --newCount;
        } while (newCount != 0);
    }

    if (poldTable != NULL) {
        BSTScatterTableEntry* pentry = poldTable;
        if (uioldsize != 0) {
            while (uioldsize != 0) {
                --uioldsize;
                if (pentry->pNext != NULL) {
                    BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(self, self->pTable, pentry->Value->uiID, pentry);
                }
                ++pentry;
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_VertexShader

// @f4 0x142895360  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy {
namespace BSGraphics
{
    class ComputeShader
    {
    public:
        uint32_t uiTechniqueID;     // 0x00: the map key
    };
}

namespace BSShaderTechniqueIDMap
{
    template <class K, class V>
    struct Traits
    {
    };

    struct StoragePolicy
    {
    };
}

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K GetKey() const { return value->uiTechniqueID; }

    V value;                        // 0x00
    BSTScatterTableEntry* pNext;    // 0x08: null when the slot is free
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef BSTScatterTableEntry<unsigned int, BSGraphics::ComputeShader*, BSShaderTechniqueIDMap::StoragePolicy> Entry;

    bool SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry);

    Entry* GetFreeEntry(Entry* apTable)
    {
        Entry* pFree = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                Entry* pEntry = &apTable[uiLastFree];
                if (!pEntry->pNext)
                    pFree = pEntry;
            } while (!pFree);
            --uiFree;
        }
        return pFree;
    }

    uint32_t uiPad00;           // 0x00
    uint32_t uiSize;            // 0x04
    uint32_t uiFree;            // 0x08
    uint32_t uiLastFree;        // 0x0c
    Entry* pEntryEnd;           // 0x10: chain terminator
};

// src: PC_PDB_2019 0x142895360
template <>
bool BSTScatterTableKernel<BSShaderTechniqueIDMap::Traits<unsigned int, BSGraphics::ComputeShader*> >::SetAt(Entry* apTable, unsigned int auiHashValue, Entry* apEntry)
{
    if (apTable)
    {
        Entry* phead = &apTable[auiHashValue & (uiSize - 1)];
        if (!phead->pNext)
        {
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = pEntryEnd;
            --uiFree;
            return true;
        }

        Entry* pFree = GetFreeEntry(apTable);
        Entry* pcoll = &apTable[phead->GetKey() & (uiSize - 1)];
        if (phead == pcoll)
        {
            memcpy_s(pFree, sizeof(Entry), apEntry, sizeof(Entry));
            pFree->pNext = phead->pNext;
            phead->pNext = pFree;
        }
        else
        {
            while (pcoll->pNext != phead)
                pcoll = pcoll->pNext;
            memcpy_s(pFree, sizeof(Entry), phead, sizeof(Entry));
            pcoll->pNext = pFree;
            memcpy_s(phead, sizeof(Entry), apEntry, sizeof(Entry));
            phead->pNext = pEntryEnd;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_StoragePolicy

// @f4 0x1428954f0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* BSTScatterTableKernel_GetNewEntry_DomainShader(BSTScatterTableKernel* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* apTable, uint32_t auiHashValue, const BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* apEntry)
{
    bool inserted = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* phead = &apTable[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->pNext = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pentry = BSTScatterTableKernel_GetNewEntry_DomainShader(table);
            BSTScatterTableEntry_unsigned_int_BSGraphics_DomainShader_ptr* pcoll = &apTable[size_t(phead->Key) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead)
                    pcoll = pcoll->pNext;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->pNext = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_BSTScatterTableDefaultKVStorage

// @f4 0x142895640  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage {
struct BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pTerminator;
};

extern BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* BSTScatterTableKernel_GetNewEntry_HullShader(BSTScatterTableKernel* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* apTable, uint32_t auiHashValue, const BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* apEntry)
{
    bool inserted = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* phead = &apTable[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->pNext = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pentry = BSTScatterTableKernel_GetNewEntry_HullShader(table);
            BSTScatterTableEntry_unsigned_int_BSGraphics_HullShader_ptr* pcoll = &apTable[size_t(phead->Key) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->pNext = phead->pNext;
                phead->pNext = pentry;
            } else {
                while (pcoll->pNext != phead)
                    pcoll = pcoll->pNext;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->pNext = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->pNext = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_BSTScatterTableDefaultKVStorage

// @f4 0x142895790  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy {
struct PixelShader
{
    uint32_t uiID;
};

struct BSTScatterTableEntry
{
    PixelShader* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;

    bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(BSTScatterTableEntry* entries, uint32_t hash, const BSTScatterTableEntry* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool BSTScatterTableKernel::BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (apTable)
    {
        uint32_t mask = uiSize - 1;
        BSTScatterTableEntry* phead = &apTable[auiHashValue & mask];
        if (!phead->pNext)
        {
            memcpy_s(phead, 0x10, apEntry, 0x10);
            phead->pNext = pTerminator;
            --uiFree;
            return true;
        }

        BSTScatterTableEntry* freeEntry = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & mask;
                BSTScatterTableEntry* candidate = &apTable[uiLastFree];
                if (!candidate->pNext)
                    freeEntry = candidate;
            } while (!freeEntry);
            --uiFree;
        }

        BSTScatterTableEntry* home = &apTable[phead->Value->uiID & mask];
        if (phead == home)
        {
            memcpy_s(freeEntry, 0x10, apEntry, 0x10);
            freeEntry->pNext = phead->pNext;
            phead->pNext = freeEntry;
        }
        else
        {
            BSTScatterTableEntry* prev = home;
            while (prev->pNext != phead)
                prev = prev->pNext;
            memcpy_s(freeEntry, 0x10, phead, 0x10);
            prev->pNext = freeEntry;
            memcpy_s(phead, 0x10, apEntry, 0x10);
            phead->pNext = pTerminator;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_StoragePolicy

// @f4 0x142895920  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy {
struct VertexShader
{
    uint32_t uiID;
};

struct BSTScatterTableEntry
{
    VertexShader* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;

    bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(BSTScatterTableEntry* entries, uint32_t hash, const BSTScatterTableEntry* value);
};

extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

bool BSTScatterTableKernel::BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy(BSTScatterTableEntry* apTable, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (apTable)
    {
        uint32_t mask = uiSize - 1;
        BSTScatterTableEntry* phead = &apTable[auiHashValue & mask];
        if (!phead->pNext)
        {
            memcpy_s(phead, 0x10, apEntry, 0x10);
            phead->pNext = pTerminator;
            --uiFree;
            return true;
        }

        BSTScatterTableEntry* freeEntry = 0;
        if (uiFree)
        {
            do
            {
                uiLastFree = (uiLastFree - 1) & mask;
                BSTScatterTableEntry* candidate = &apTable[uiLastFree];
                if (!candidate->pNext)
                    freeEntry = candidate;
            } while (!freeEntry);
            --uiFree;
        }

        BSTScatterTableEntry* home = &apTable[phead->Value->uiID & mask];
        if (phead == home)
        {
            memcpy_s(freeEntry, 0x10, apEntry, 0x10);
            freeEntry->pNext = phead->pNext;
            phead->pNext = freeEntry;
        }
        else
        {
            BSTScatterTableEntry* prev = home;
            while (prev->pNext != phead)
                prev = prev->pNext;
            memcpy_s(freeEntry, 0x10, phead, 0x10);
            prev->pNext = freeEntry;
            memcpy_s(phead, 0x10, apEntry, 0x10);
            phead->pNext = pTerminator;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_StoragePolicy

// @f4 0x142895ab0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader {
struct BSTScatterTableBase {
    char pad00[0x20];
    void* pTable;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_ComputeShader(BSTScatterTableBase* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_ComputeShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader(BSTScatterTableBase* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_ComputeShader_NoOpPreviousValueFunctor(map, map->pTable, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_ComputeShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_ComputeShader_BSShader

// @f4 0x142895b40  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader {
struct BSTScatterTableBase {
    char pad00[0x20];
    void* pTable;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_DomainShader(BSTScatterTableBase* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_DomainShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader(BSTScatterTableBase* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_DomainShader_NoOpPreviousValueFunctor(map, map->pTable, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_DomainShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_DomainShader_BSShader

// @f4 0x142895bd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader {
struct BSTScatterTableBase {
    char pad00[0x20];
    void* pTable;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_HullShader(BSTScatterTableBase* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_HullShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader(BSTScatterTableBase* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_HullShader_NoOpPreviousValueFunctor(map, map->pTable, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_HullShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_HullShader_BSShader

// @f4 0x142895c60  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader {
struct BSTScatterTableBase {
    char pad00[0x20];
    void* pTable;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_PixelShader(BSTScatterTableBase* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_PixelShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader(BSTScatterTableBase* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_PixelShader_NoOpPreviousValueFunctor(map, map->pTable, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_PixelShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_PixelShader_BSShader

// @f4 0x142895cf0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader {
struct BSTScatterTableBase {
    char pad00[0x20];
    void* pTable;  // 20
};
bool BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, void* value, void** result);
void BSTScatterTableBase_Rehash_VertexShader(BSTScatterTableBase* map);

// Inserts the value under the key, growing the map (BSTScatterTableBase_Rehash_VertexShader) until BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor succeeds.
bool BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader(BSTScatterTableBase* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = *aKey;
    void* result;
    bool inserted;
    while (!(inserted = BSTScatterTableKernel_SetAt_BSShaderTechniqueIDMap_Traits_BSGraphics_VertexShader_NoOpPreviousValueFunctor(map, map->pTable, hash, aKey, aValue, &result))) {
        BSTScatterTableBase_Rehash_VertexShader(map);
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSShaderTechniqueIDMap_Traits_uint_BSGraphics_VertexShader_BSShader
