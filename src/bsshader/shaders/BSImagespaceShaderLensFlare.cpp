// Functions of bsshader/shaders/BSImagespaceShaderLensFlare in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiPoint3.h"

// @f4 0x142818510
namespace ns_BSLensFlareSpriteRenderData_StartTextureLoad {
struct Object {
    char pad00[0x38];
    char name[8];     // 38
    char target[8];   // 40
};
const char* BSFixedString_QString(void* name);
void BSTextureDB_Request_char(const char* name, void* target, bool a, void* b, uint32_t c, uint32_t d, bool e, bool f, bool g);

// Runs BSTextureDB_Request_char for the object's name and target.
void BSLensFlareSpriteRenderData_StartTextureLoad(Object* object)
{
    BSTextureDB_Request_char(BSFixedString_QString(object->name), object->target, true, 0, 0, 0, false, true, false);
}
}   // namespace ns_BSLensFlareSpriteRenderData_StartTextureLoad

// @f4 0x142818560
namespace ns_BSLensFlareSpriteRenderData_FinishTextureLoad {
// src: PC_PDB_2019 0x142818560

class NiTexture;

// Reference-counted engine base; the deleting destructor sits at vtable slot +8.
class NiRefObject
{
public:
    virtual void DestroyObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // +0x08
};

class NiTexture : public NiRefObject
{
public:
    unsigned char name[8];  // +0x10
    unsigned int uiFlags;   // +0x18
};

// A counted pointer whose assignment adds a reference to the new object and
// releases the old one.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& other)
    {
        T* oldObject = m_pObject;
        if (oldObject != other.m_pObject)
        {
            if (other.m_pObject)
                _InterlockedIncrement((long*)&other.m_pObject->m_uiRefCount);
            m_pObject = other.m_pObject;
            if (oldObject && _InterlockedDecrement((long*)&oldObject->m_uiRefCount) == 0)
                oldObject->DeleteThis();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// The resource entry keeps the loaded texture in its Data member.
struct TextureEntry
{
    unsigned char nameId[0xC];      // +0x00
    unsigned int status;            // +0x0C
    void* stream;                   // +0x10
    TextureEntry* next;             // +0x18
    NiPointer<NiTexture> texture;   // +0x20
};

class BSLensFlareSpriteRenderData : public NiRefObject
{
public:
    void FinishTextureLoad();  // src: PC_PDB_2019 0x142818560

    unsigned char spriteData[0x28];        // +0x10
    unsigned char textureName[8];          // +0x38
    TextureEntry* volatile textureHandle;  // +0x40
    NiPointer<NiTexture> loadedTexture;    // +0x48
};

void BSLensFlareSpriteRenderData::FinishTextureLoad()
{
    TextureEntry* entry = textureHandle;
    unsigned int state = entry ? (entry->status & 0x70000000u) : 0;
    if (entry && (((state - 0x30000000u) & 0xEFFFFFFFu) == 0))
    {
        NiTexture* incoming = textureHandle->texture.m_pObject;
        NiTexture* outgoing = loadedTexture.m_pObject;
        if (outgoing != incoming)
        {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            loadedTexture.m_pObject = incoming;
            if (outgoing && _InterlockedDecrement((long*)&outgoing->m_uiRefCount) == 0)
                outgoing->DeleteThis();
        }
        loadedTexture.m_pObject->uiFlags &= ~0x40u;
    }
}
}   // namespace ns_BSLensFlareSpriteRenderData_FinishTextureLoad

// @f4 0x142819450
namespace ns_BSImagespaceShaderLensFlare_ShutdownLensFlare {
extern "C" {
extern unsigned __int64 BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern unsigned __int64 BSImagespaceShaderLensFlare_SceneLights;
extern unsigned BSImagespaceShaderLensFlare_SceneLights_iSize;
extern unsigned __int64 spLensFlareSprite;
void BSLensFlareRenderData_ClearTextures(unsigned __int64 p);
void BSTArrayHeapAllocator_Deallocate(void* p);
}

struct LensFlareRefObject {
    void* vtable;
    volatile long refCount;
};

// Releases the array, sprite handle and solar render data of the lens flare shader.
// BSImagespaceShaderLensFlare::ShutdownLensFlare  // src: PDB 1.10.155
void BSImagespaceShaderLensFlare_ShutdownLensFlare()
{
    unsigned __int64* pBuffer = (unsigned __int64*)BSImagespaceShaderLensFlare_SceneLights;
    if (pBuffer != nullptr)
    {
        unsigned int count = BSImagespaceShaderLensFlare_SceneLights_iSize;
        if (count != 0)
        {
            long long iSize = count;
            do
            {
                LensFlareRefObject* item = (LensFlareRefObject*)*pBuffer;
                if (item != nullptr)
                {
                    unsigned int newRefCount = _InterlockedDecrement(&item->refCount);
                    if (newRefCount == 0)
                        ((void (**)(LensFlareRefObject*))item->vtable)[1](item);
                }
                ++pBuffer;
            } while (--iSize != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&BSImagespaceShaderLensFlare_SceneLights);
        BSImagespaceShaderLensFlare_SceneLights_iSize = 0;
    }

    if (spLensFlareSprite != 0)
    {
        LensFlareRefObject* sprite = (LensFlareRefObject*)spLensFlareSprite;
        spLensFlareSprite = 0;
        unsigned int newRefCount = _InterlockedDecrement(&sprite->refCount);
        if (newRefCount == 0)
            ((void (**)(LensFlareRefObject*))sprite->vtable)[1](sprite);
    }

    if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO != 0)
    {
        BSLensFlareRenderData_ClearTextures(BSImagespaceShaderLensFlare_pSolarLensFlare_DO);
        BSImagespaceShaderLensFlare_pSolarLensFlare_DO = 0;
    }
}
}   // namespace ns_BSImagespaceShaderLensFlare_ShutdownLensFlare

// @f4 0x142819510
namespace ns_BSImagespaceShaderLensFlare_SetupStaticParameters {
extern "C" void ImageSpaceEffect_SetTexture(void* self, int a, void* b, int c);

extern "C" void BSImagespaceShaderLensFlare_SetupStaticParameters(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    ImageSpaceEffect_SetTexture(p + 0x118, 0, p + 0x2D0, 0);
    ImageSpaceEffect_SetTexture(p + 0x118, 2, p + 0x320, 0);
}
}   // namespace ns_BSImagespaceShaderLensFlare_SetupStaticParameters

// @f4 0x142819de0
namespace ns_BSImagespaceShaderLensFlare_RenderLensFlareSprite {
// src: PC_PDB_2019 0x142819de0
// BSImagespaceShaderLensFlare::RenderLensFlareSprite

struct NiCamera;
struct BSLensFlareSpriteData;

struct NiTexture
{
    void* vtable;
    volatile long refCount; // +0x08
};

template <class T>
struct NiPointer
{
    T* m_pObject;

    NiPointer(const NiPointer& other)
    {
        T* object = other.m_pObject;
        if (object)
            _InterlockedIncrement(&object->refCount);
        m_pObject = object;
    }
};

struct BSLensFlareSpriteRenderData
{
    void* vtable;
    void* spriteDataOwner;
    uint8_t spriteData; // +0x10, start of BSLensFlareSpriteData

    NiPointer<NiTexture>& GetLoadedTexture(); // GetLoadedTexture

    const BSLensFlareSpriteData& GetSpriteData() const
    {
        return reinterpret_cast<const BSLensFlareSpriteData&>(spriteData);
    }
};

template <class T>
struct HeapAllocator
{
    T* data;
    uint32_t capacity;
};

template <class T>
struct SpriteArray
{
    HeapAllocator<T> allocator; // +0x08 of the render data
    uint32_t size;              // +0x18

    struct iterator
    {
        T* current;
        iterator(T* p = 0) : current(p) {}
        T& operator*() const { return *current; }
        iterator& operator++() { ++current; return *this; }
        bool operator!=(const iterator& other) const { return current != other.current; }
    };

    iterator begin()
    {
        T* p = 0;
        if (size) p = allocator.data;
        return iterator(p);
    }
    iterator end()
    {
        T* p = 0;
        if (size) p = allocator.data + size;
        return iterator(p);
    }
};

struct BSLensFlareRenderData
{
    void* vtable;
    SpriteArray<BSLensFlareSpriteRenderData*> sprites; // +0x08
};

struct BSLight
{
    uint8_t lightData[0x168];
    uint32_t LensFlareFrameCount;     // +0x168
    uint32_t LensFlareIndex;          // +0x16c
    uint8_t flagsAndShape[0x18];
    BSLensFlareRenderData* pLensFlare; // +0x188
};

struct ImageSpaceEffectParamSink
{
    virtual void v0();
    virtual void Render(void* geometry, void* params); // +0x08
};

extern BSLensFlareRenderData* BSImagespaceShaderLensFlare_pSolarLensFlare_DO; // lens flare used when no light is given
extern uint32_t SunFrameCount;               // its frame count
extern uint32_t SunIndex;               // its index
extern void* spLensFlareSprite;

struct BSImagespaceShaderLensFlare
{
    uint8_t shaderData[0x118];
    ImageSpaceEffectParamSink renderer; // +0x118
    uint8_t moreShaderData[0x120];
    uint8_t Param;                      // +0x240

    bool SetupLensFlare(const NiCamera& camera, const BSLight* light); // SetupLensFlare
    void SetupLensFlareSprite(const BSLensFlareSpriteData& sprite, NiPointer<NiTexture> texture, bool defaultFlare,
                       uint32_t frameCount, uint32_t index); // SetupLensFlareSprite
    static void RenderLensFlareSprite(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader, const BSLight* apLight);
};

void BSImagespaceShaderLensFlare::RenderLensFlareSprite(const NiCamera& arCamera, BSImagespaceShaderLensFlare* pshader,
                                               const BSLight* apLight)
{
    if (!pshader->SetupLensFlare(arCamera, apLight))
        return;
    BSLensFlareRenderData* lensFlare = apLight ? apLight->pLensFlare : BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
    if (!lensFlare)
        return;
    for (SpriteArray<BSLensFlareSpriteRenderData*>::iterator it = lensFlare->sprites.begin(), end = lensFlare->sprites.end(); it != end; ++it)
    {
        SpriteArray<BSLensFlareSpriteRenderData*>::iterator& spriteIter = it;
        BSLensFlareSpriteRenderData*& sprite = *spriteIter;
        if (!sprite->GetLoadedTexture().m_pObject)
            continue;
        uint32_t frameCount;
        uint32_t index;
        if (apLight)
        {
            index = apLight->LensFlareIndex;
            frameCount = apLight->LensFlareFrameCount;
        }
        else
        {
            index = SunIndex;
            frameCount = SunFrameCount;
        }
        pshader->SetupLensFlareSprite(sprite->GetSpriteData(), sprite->GetLoadedTexture(),
                               lensFlare == BSImagespaceShaderLensFlare_pSolarLensFlare_DO, frameCount, index);
        pshader->renderer.Render(spLensFlareSprite, &pshader->Param);
    }
}
}   // namespace ns_BSImagespaceShaderLensFlare_RenderLensFlareSprite

// @f4 0x142819f40
namespace ns_BSImagespaceShaderLensFlare_SetupRenderState {
// Per-thread graphics state pointer (TLS offset 0xB20).  src: reasoned name
extern "C" __declspec(thread) void* BSGraphics_pCurContext;

// The process-wide state used when the calling thread has no state of its own.
// src: reasoned name
extern "C" void* BSGraphics_pDefaultContext;

// Read by the render-mode selection below.  src: reasoned name
extern "C" uint8_t bLensFlareAdditive;

// The settings block this routine refreshes.  src: reasoned name
struct RenderState
{
    uint32_t m_uFlags;         // 0x00
    uint8_t m_auGap04[0xb8];   // 0x04
    uint32_t m_uFieldBC;       // 0xbc
    uint32_t m_uGapC0;         // 0xc0
    uint32_t m_uGapC4;         // 0xc4
    uint32_t m_uFieldC8;       // 0xc8
    uint32_t m_uGapCC;         // 0xcc
    uint32_t m_uFieldD0;       // 0xd0
};

// The settings block of the calling thread, or of the process when the thread
// has none.  src: reasoned name
__forceinline RenderState* GetRenderState()
{
    void* base = BSGraphics_pCurContext;
    if (base != NULL)
        return (RenderState*)((char*)base + 0x1b70);
    return (RenderState*)((char*)BSGraphics_pDefaultContext + 0x1b70);
}

// Brings the per-thread settings block up to date with the current mode.
// src: reasoned name
void RefreshRenderState()
{
    RenderState* state = GetRenderState();
    if (state->m_uFieldD0 != 1)
    {
        state->m_uFlags |= 0x10;
        state->m_uFieldD0 = 1;
    }

    state = GetRenderState();
    if (state->m_uFieldBC != 0)
    {
        state->m_uFlags |= 8;
        state->m_uFieldBC = 0;
    }

    uint32_t mode = bLensFlareAdditive != 0 ? 5 : 0;

    state = GetRenderState();
    if (state->m_uFieldC8 != mode)
    {
        state->m_uFlags |= 0x10;
        state->m_uFieldC8 = mode;
    }
}
}   // namespace ns_BSImagespaceShaderLensFlare_SetupRenderState

// @f4 0x14281a010
namespace ns_BSImagespaceShaderLensFlare_RestoreRenderState {
namespace BSGraphics {
enum SetRenderTargetMode { kRestoreTarget = 3 };
enum AlphaBlendWriteMode { kDefaultColorWrites = 1 };
enum RasterStateCullMode { kDefaultCullMode = 1 };
enum AlphaBlendMode { kNoBlending = 0 };
enum ShadowStateDirtyFlags { kRasterStateDirty = 8, kAlphaBlendStateDirty = 16 };

class RenderTargetManager {
public:
    void SetCurrentRenderTarget(int slot, int target, SetRenderTargetMode mode);
    void SetCurrentViewportDefault();
};

struct RendererShadowState {
    unsigned int dirtyFlags;
    unsigned char stateBeforeCullMode[0xb8];
    RasterStateCullMode cullMode;
    unsigned char stateBeforeBlendMode[8];
    AlphaBlendMode blendMode;
    unsigned char stateBeforeColorWriteMode[4];
    AlphaBlendWriteMode colorWriteMode;
};

struct RendererContext {
    unsigned char stateBeforeShadowState[0x1b70];
    RendererShadowState shadowState;
};
}

extern "C" {
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern BSGraphics::RendererContext* BSGraphics_pDefaultContext;
extern __declspec(thread) BSGraphics::RendererContext* BSGraphics_pCurContext;
}

namespace BSGraphics {
inline RendererShadowState& GetShadowState()
{
    RendererContext* context = BSGraphics_pCurContext;
    return context ? context->shadowState : BSGraphics_pDefaultContext->shadowState;
}

class Renderer {
public:
    void AlphaBlendStateSetWriteMode(AlphaBlendWriteMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.colorWriteMode != mode) {
            state.dirtyFlags |= kAlphaBlendStateDirty;
            state.colorWriteMode = mode;
        }
    }

    void RasterStateSetCullMode(RasterStateCullMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.cullMode != mode) {
            state.dirtyFlags |= kRasterStateDirty;
            state.cullMode = mode;
        }
    }

    void AlphaBlendStateSetMode(AlphaBlendMode mode)
    {
        RendererShadowState& state = GetShadowState();
        if (state.blendMode != mode) {
            state.dirtyFlags |= kAlphaBlendStateDirty;
            state.blendMode = mode;
        }
    }
};
}

extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

class BSImagespaceShaderLensFlare {
    static void RestoreRenderState();
};

// src: PC_PDB_2019 0x14281a010
void BSImagespaceShaderLensFlare::RestoreRenderState()
{
    BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 1, BSGraphics::kRestoreTarget);
    BSGraphics_gRenderer.AlphaBlendStateSetWriteMode(BSGraphics::kDefaultColorWrites);
    BSGraphics_gRenderer.RasterStateSetCullMode(BSGraphics::kDefaultCullMode);
    BSGraphics_gRenderer.AlphaBlendStateSetMode(BSGraphics::kNoBlending);
    BSGraphics_gRenderTargetManager.SetCurrentViewportDefault();
}
}   // namespace ns_BSImagespaceShaderLensFlare_RestoreRenderState

// @f4 0x14281a100
namespace ns_BSImagespaceShaderLensFlareVisibility_ctor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x100];
	void** pVtable118;
	char pad120[0xa8];
	char* p1c8;
	char* p1d0;
	unsigned int u1d8;
};

extern char str_BSLensFlareVis[];
extern char str_LensFlare[];
extern char str_LensFlareVis[];
extern void* BSImagespaceShaderLensFlareVisibility_vftable_NiRefObject[];
extern void* BSImagespaceShaderLensFlareVisibility_vftable_BSReloadShaderI[];
extern void* BSImagespaceShaderLensFlareVisibility_vftable[];
void BSImagespaceShader_ctor(Object*, void*);
void BSImagespaceShader_Initialize(Object*);

Object* BSImagespaceShaderLensFlareVisibility_ctor(Object* apThis)
{
	BSImagespaceShader_ctor(apThis, str_LensFlareVis);
	apThis->pVtable = BSImagespaceShaderLensFlareVisibility_vftable_NiRefObject;
	apThis->u1d8 = 1;
	apThis->pVtable10 = BSImagespaceShaderLensFlareVisibility_vftable_BSReloadShaderI;
	apThis->pVtable118 = BSImagespaceShaderLensFlareVisibility_vftable;
	apThis->p1c8 = str_BSLensFlareVis;
	apThis->p1d0 = str_LensFlare;
	BSImagespaceShader_Initialize(apThis);
	return apThis;
}
}   // namespace ns_BSImagespaceShaderLensFlareVisibility_ctor

// @f4 0x14281a180
namespace ns_BSImagespaceShaderLensFlareVisibility_Render {
struct IUnknown {
  virtual long QueryInterface(const void *, void **) throw() = 0;
  virtual unsigned long AddRef() throw() = 0;
  virtual unsigned long Release() throw() = 0;
};
struct ID3D11Device : IUnknown {};
struct ID3D11DeviceChild : IUnknown {
  virtual void GetDevice(ID3D11Device **) throw() = 0;
  virtual long GetPrivateData(const void *, unsigned *, void *) throw() = 0;
  virtual long SetPrivateData(const void *, unsigned, const void *) throw() = 0;
  virtual long SetPrivateDataInterface(const void *,
                                       const IUnknown *) throw() = 0;
};
struct ID3D11Resource : ID3D11DeviceChild {
  void ReleaseReference() throw() { Release(); }
};
struct ID3D11Buffer : ID3D11Resource {};
struct ID3D11View : ID3D11DeviceChild {
  virtual void GetResource(ID3D11Resource **) throw() = 0;
};
struct ID3D11ShaderResourceView : ID3D11View {};
struct D3D11_MAPPED_SUBRESOURCE {
  void *pData;
  unsigned RowPitch, DepthPitch;
};
enum D3D11_MAP { D3D11_MAP_WRITE_DISCARD = 4 };
struct ID3D11DeviceContext : ID3D11DeviceChild {
  virtual void VSSetConstantBuffers(unsigned, unsigned,
                                    ID3D11Buffer *const *) throw() = 0;
  virtual void
  PSSetShaderResources(unsigned, unsigned,
                       ID3D11ShaderResourceView *const *) throw() = 0;
  virtual void PSSetShader(void *, void *const *, unsigned) throw() = 0;
  virtual void PSSetSamplers(unsigned, unsigned, void *const *) throw() = 0;
  virtual void VSSetShader(void *, void *const *, unsigned) throw() = 0;
  virtual void DrawIndexed(unsigned, unsigned, int) throw() = 0;
  virtual void Draw(unsigned, unsigned) throw() = 0;
  virtual long Map(ID3D11Resource *, unsigned, D3D11_MAP, unsigned,
                   D3D11_MAPPED_SUBRESOURCE *) throw() = 0;
  virtual void Unmap(ID3D11Resource *, unsigned) throw() = 0;
  virtual void PSSetConstantBuffers(unsigned, unsigned,
                                    ID3D11Buffer *const *) throw() = 0;
};
struct NV_GET_CURRENT_SLI_STATE {
  unsigned version, maxNumAFRGroups, numAFRGroups, currentAFRIndex,
      nextFrameAFRIndex, previousFrameAFRIndex, bIsCurAFRGroupNew;
};
typedef struct NvResourceHandle__ *NvResourceHandle;
extern "C" int NvAPI_D3D_GetCurrentSLIState(IUnknown *,
                                            NV_GET_CURRENT_SLI_STATE *) throw();
extern "C" int NvAPI_D3D_GetObjectHandleForResource(IUnknown *,
                                                    ID3D11Resource *,
                                                    NvResourceHandle *) throw();
extern "C" int NvAPI_D3D_BeginResourceRendering(IUnknown *, NvResourceHandle,
                                                unsigned) throw();
extern "C" int NvAPI_D3D_EndResourceRendering(IUnknown *, NvResourceHandle,
                                              unsigned) throw();
class BSShaderProperty;
class BSLight;
class BSGeometry {};
class BSTriShape : public BSGeometry {};
class ImageSpaceEffectParam;
class BSShader {
public:
  virtual ~BSShader();
  char shaderData[0x110];
};
class ImageSpaceEffect {
public:
  virtual ~ImageSpaceEffect();
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
class BSImagespaceShader : public BSShader, public ImageSpaceEffect {};
class BSImagespaceShaderLensFlareVisibility : public BSImagespaceShader {
public:
  virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
class BSRenderPass {
public:
  BSRenderPass(BSShader *, BSShaderProperty *, BSGeometry *, unsigned,
               unsigned char, BSLight **) throw();
  ~BSRenderPass() throw();
  char passData[96];
};
class BSBatchRenderer {
public:
  static bool RenderPassImmediately(BSRenderPass *, unsigned, bool) throw();
};
namespace BSGraphics {
enum SetRenderTargetMode { kRestore = 3 };
enum TextureAddressMode { kClamp = 0 };
class RenderTargetManager {
public:
  void SetCurrentRenderTarget(int, int, SetRenderTargetMode) throw();
  void SetCurrentDepthStencilTarget(int, SetRenderTargetMode, int,
                                    bool) throw();
  void SetTextureDepth(unsigned, int, TextureAddressMode) throw();
  void SetCurrentViewportForceToRenderTargetDimensions() throw();
};
void CheckCurrentThread() throw();
struct ShadowState {
  unsigned dirtyFlags;
  char rasterState[0x10];
  unsigned modifiedResources;
  char samplerState[0x10];
  unsigned char depthSlot;
  char buffersAndSamplers[0x3e0 - 0x29];
  ID3D11ShaderResourceView *depthView;
  char shaders[0x648 - 0x3e8];
  ID3D11Buffer *psConstantBuffer;
};
struct Context {
  char deviceState[0x88];
  ID3D11Buffer *lensBuffer;
  char resources[0x1b50 - 0x90];
  ID3D11Buffer *mappedBuffer;
  char constantGroups[0x18];
  ShadowState state;
};
} // namespace BSGraphics
extern unsigned BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(BSGraphics::RenderTargetManager *, int) throw();
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern bool BSGraphics_gRenderer_Data_bNVAPIEnabled;
extern ID3D11Device *BSGraphics_gRenderer_Data_pDevice;
struct RenderTarget {
  ID3D11View *view;
  void *otherViews[5];
};
extern RenderTarget BSGraphics_gRenderer_Data_pRenderTargetsA_0_pRTView[];
extern unsigned WriteMode, BSImagespaceShader_kAlphaBlendWriteMode;
extern __declspec(thread) ID3D11DeviceContext *BSGraphics_pContext;
extern __declspec(thread) BSGraphics::Context *BSGraphics_pCurContext;
extern BSGraphics::Context *BSGraphics_pDefaultContext;
struct NiColorA {
  float r, g, b, a;
};
extern NiColorA LightPosData[16];
// src: PC_PDB_2019 0x14281a180
void BSImagespaceShaderLensFlareVisibility::Render(BSTriShape *apGeometry,
                                                   ImageSpaceEffectParam *) {
  NvResourceHandle nvHandle = 0;
  ID3D11Resource *pLensFlareVisTexture = 0;
  if (BSGraphics_gRenderer_Data_bNVAPIEnabled) {
    NV_GET_CURRENT_SLI_STATE sliState;
    sliState.version = 0x10000 | sizeof(sliState);
    NvAPI_D3D_GetCurrentSLIState(BSGraphics_gRenderer_Data_pDevice, &sliState);
    if (sliState.numAFRGroups > 1) {
      unsigned index = BSGraphics_RenderTargetManager_GetPlatformTargetFromRenderTarget(&BSGraphics_gRenderTargetManager, 65);
      BSGraphics_gRenderer_Data_pRenderTargetsA_0_pRTView[index].view->GetResource(&pLensFlareVisTexture);
      NvAPI_D3D_GetObjectHandleForResource(BSGraphics_gRenderer_Data_pDevice, pLensFlareVisTexture,
                                           &nvHandle);
      NvAPI_D3D_BeginResourceRendering(BSGraphics_gRenderer_Data_pDevice, nvHandle, 2);
    }
  }
  if (!WriteMode)
    BSImagespaceShader_kAlphaBlendWriteMode = 5;
  else if (WriteMode == 1)
    BSImagespaceShader_kAlphaBlendWriteMode = 6;
  else if (WriteMode == 2)
    BSImagespaceShader_kAlphaBlendWriteMode = 7;
  else
    BSImagespaceShader_kAlphaBlendWriteMode = 8;
  using namespace BSGraphics;
  BSGraphics_gRenderTargetManager.SetCurrentRenderTarget(0, 65, kRestore);
  BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(0, kRestore, 0, false);
  BSGraphics_gRenderTargetManager.SetTextureDepth(0, 1, kClamp);
  BSGraphics_gRenderTargetManager.SetCurrentViewportForceToRenderTargetDimensions();
  CheckCurrentThread();
  ID3D11Buffer *&buffer = BSGraphics_pCurContext->mappedBuffer;
  buffer = BSGraphics_pCurContext->lensBuffer;
  {
    D3D11_MAPPED_SUBRESOURCE mapped;
    BSGraphics_pContext->Map(buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    memcpy_s(mapped.pData, sizeof(LightPosData), LightPosData,
             sizeof(LightPosData));
  }
  CheckCurrentThread();
  if (buffer)
    BSGraphics_pContext->Unmap(buffer, 0);
  CheckCurrentThread();
  ShadowState &state =
      (BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state);
  if (buffer != state.psConstantBuffer) {
    BSGraphics_pContext->PSSetConstantBuffers(2, 1, &buffer);
    state.psConstantBuffer = buffer;
  }
  BSRenderPass pass(this, 0, apGeometry, 0, 0, 0);
  BSBatchRenderer::RenderPassImmediately(&pass, 0, false);
  BSGraphics_gRenderTargetManager.SetCurrentDepthStencilTarget(1, kRestore, 0, false);
  ShadowState &after =
      (BSGraphics_pCurContext ? BSGraphics_pCurContext->state : BSGraphics_pDefaultContext->state);
  if (after.depthView) {
    after.modifiedResources |= 1;
    after.dirtyFlags |= 1;
    after.depthView = 0;
    after.depthSlot = 0;
  }
  BSImagespaceShader_kAlphaBlendWriteMode = 2;
  if (nvHandle) {
    NvAPI_D3D_EndResourceRendering(BSGraphics_gRenderer_Data_pDevice, nvHandle, 0);
    pLensFlareVisTexture->ReleaseReference();
  }
}
}   // namespace ns_BSImagespaceShaderLensFlareVisibility_Render

// @f4 0x14281a490
namespace ns_BSImagespaceShaderLensFlareVisibility_SetupGeometry {
class BSImagespaceShaderLensFlareVisibility;

void BSImagespaceShaderLensFlareVisibility_SetupGeometry(BSImagespaceShaderLensFlareVisibility*)
{
}
}   // namespace ns_BSImagespaceShaderLensFlareVisibility_SetupGeometry

// @f4 0x14281a4a0
namespace ns_BSImagespaceShaderLensFlareVisibility_RestoreGeometry {
class BSRenderPass;

class BSImagespaceShaderLensFlareVisibility {
public:
    virtual void RestoreGeometry(BSRenderPass* currentPass);
};

// src: RTTI identifies the owner. The modding community documents this BSShader slot.
void BSImagespaceShaderLensFlareVisibility::RestoreGeometry(BSRenderPass* currentPass)
{
}
}   // namespace ns_BSImagespaceShaderLensFlareVisibility_RestoreGeometry

// @f4 0x14281a4b0
namespace ns_BSImagespaceShaderLensFlare_lambda_35017239_ctor {
uint32_t *BSImagespaceShaderLensFlare_lambda_35017239_ctor(uint32_t *destination, const uint32_t *source) {
  *destination = *source;
  return destination;
}
}   // namespace ns_BSImagespaceShaderLensFlare_lambda_35017239_ctor

// @f4 0x14281a4c0
namespace ns_BSImagespaceShaderLensFlare_lambda_35017239_operator_call {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(__int64 aStreamer, __int64 aEntry, int aEntryId);  // src: PDB 1.10.155 (BSResource::Streamer<...>::RescheduleEntry)

// src: PDB 1.10.155 (<lambda_350172397d96f18c2ed4025254eb3e78>::operator())
bool BSImagespaceShaderLensFlare_lambda_35017239_operator_call(void* aHandle, void** aEntryOut)
{
    void* entry = *aEntryOut;
    if (entry != nullptr) {
        BSResource_Streamer_RescheduleEntry_NiTexture(
            (__int64)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200,
            (__int64)entry,
            *(int*)aHandle);
    }
    return false;
}
}   // namespace ns_BSImagespaceShaderLensFlare_lambda_35017239_operator_call

// @f4 0x14281a550
namespace ns_BSImagespaceShaderLensFlare_lambda_5e9e5dc8_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSImagespaceShaderLensFlare_lambda_5e9e5dc8_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSImagespaceShaderLensFlare_lambda_5e9e5dc8_operator_call

// @f4 0x14281a570
namespace ns_BSImagespaceShaderLensFlare_lambda_5e9e5dc8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSImagespaceShaderLensFlare_lambda_5e9e5dc8_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSImagespaceShaderLensFlare_lambda_5e9e5dc8_helper_func_cdecl

// @f4 0x14281a5a0
namespace ns_BSImagespaceShaderLensFlare_dtor {
struct Member240
{
	char data[0x90];
};

struct Member2d0
{
	char data[0x28];
};

struct Member2f8
{
	char data[0x28];
};

struct Member320
{
	char data[0x8];
};

struct Object
{
	char pad00[0x240];
	Member240 k240;
	Member2d0 k2d0;
	Member2f8 k2f8;
	Member320 k320;
};
void ImageSpaceTexture_dtor(void* apThis);
void ImageSpaceShaderParam_dtor(void* apThis);
void BSImagespaceShader_dtor(Object* apThis);

void BSImagespaceShaderLensFlare_dtor(Object* apThis)
{
	ImageSpaceTexture_dtor(&apThis->k320);
	ImageSpaceTexture_dtor(&apThis->k2f8);
	ImageSpaceTexture_dtor(&apThis->k2d0);
	ImageSpaceShaderParam_dtor(&apThis->k240);
	BSImagespaceShader_dtor(apThis);
}
}   // namespace ns_BSImagespaceShaderLensFlare_dtor

// @f4 0x14281a650
namespace ns_BSImagespaceShaderLensFlare_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// A render target slot held by the shader (0x28 bytes).
struct RenderTargetSlot
{
    uint8_t data[0x28];
};

// The shader's parameter table.
struct ShaderParameters
{
    uint8_t data[0x90];
};

// Image-space lens flare shader.
struct BSImagespaceShaderLensFlare
{
    uint8_t base[0x240];
    ShaderParameters parameters;   // 0x240
    RenderTargetSlot target0;  // 0x2d0
    RenderTargetSlot target1;  // 0x2f8
    RenderTargetSlot target2;   // 0x320

    BSImagespaceShaderLensFlare* BSImagespaceShaderLensFlare_scalar_deleting_dtor(uint32_t flags);
};

void ImageSpaceTexture_dtor(RenderTargetSlot* slot);
void ImageSpaceShaderParam_dtor(ShaderParameters* parameters);
void BSImagespaceShader_dtor(BSImagespaceShaderLensFlare* shader);

// Deleting destructor: destroys the members in reverse order, then the base, and frees the object when asked to.
BSImagespaceShaderLensFlare* BSImagespaceShaderLensFlare::BSImagespaceShaderLensFlare_scalar_deleting_dtor(uint32_t flags)
{
    ImageSpaceTexture_dtor(&target2);
    ImageSpaceTexture_dtor(&target1);
    ImageSpaceTexture_dtor(&target0);
    ImageSpaceShaderParam_dtor(&parameters);
    BSImagespaceShader_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSImagespaceShaderLensFlare_scalar_deleting_dtor

// @f4 0x14281a6e0
namespace ns_BSImagespaceShaderLensFlareVisibility_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSImagespaceShader_dtor(void*, int);

void* BSImagespaceShaderLensFlareVisibility_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSImagespaceShader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSImagespaceShaderLensFlareVisibility_scalar_deleting_dtor

// @f4 0x14281a740
namespace ns_BSImagespaceShaderLensFlareVisibility_GetImagespaceFXMacros {
struct Table;
extern const Table str_empty;

// What a describer fills in: a name, a table and two empty slots.  src: reasoned name
struct Descriptor {
    const char* name;
    const Table* table;
    void* first;
    void* second;
};

struct Describer;

// Describes the "VISIBILITY" entry.  src: STRING "VISIBILITY"
Descriptor* BSImagespaceShaderLensFlareVisibility_GetImagespaceFXMacros(Describer* describer, Descriptor* out)
{
    out->name = "VISIBILITY";
    out->table = &str_empty;
    out->first = 0;
    out->second = 0;
    return out;
}
}   // namespace ns_BSImagespaceShaderLensFlareVisibility_GetImagespaceFXMacros

// @f4 0x14281a770
namespace ns_BSLensFlareSpriteRenderData_GetLoadedTexture {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    bool pad0[0x40];
    Object2* m40;
    Object4* m48;
};

struct Object2
{
    uint8_t pad0[0xc];
    volatile int mc;
    uint8_t pad10[0x10];
    Object3* m20;
};

struct Object3
{
    bool pad0[0x8];
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1(void*);
    int32_t m8;
    uint8_t padc[0xc];
    int m18;
};

void* BSLensFlareSpriteRenderData_GetLoadedTexture(Object* apArg1)
{
    if (apArg1->m40 != 0)
    {
        int hoist0 = apArg1->m40->mc & 0x70000000;
        hoist0 = hoist0 + 0xd0000000;
        if ((hoist0 & 0xefffffff) == 0)
        {
            Object3* hoist1 = apArg1->m40->m20;
            if ((void*)apArg1->m48 != (void*)hoist1)
            {
                void* value4 = hoist1;
                __declspec(align(16)) Object4* value5 = apArg1->m48;
                if (hoist1 != 0)
                {
                    void* value2 = (&apArg1->m48)[0];
                    void* value3 = (&apArg1->m40->m20)[0];
                    _InterlockedIncrement((long*)&apArg1->m40->m20->m8);
                    value5 = (Object4*)value2;
                    value4 = value3;
                }
                (&apArg1->m48)[0] = (Object4*)value4;
                if (value5 != 0)
                {
                    if (_InterlockedDecrement((long*)&value5->m8) == 0)
                    {
                        value5->vf1(value4);
                    }
                }
            }
            (apArg1->m48->m18) &= -0x41;
            goto tail_p2;
        }
    }
    tail_p2:
    return &apArg1->m48;
}
}   // namespace ns_BSLensFlareSpriteRenderData_GetLoadedTexture

// @f4 0x142b4b650
namespace ns_init_BSImagespaceShaderLensFlare_SceneLights {
extern unsigned char BSImagespaceShaderLensFlare_SceneLights[];
extern unsigned char BSImagespaceShaderLensFlare_SceneLights_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BSImagespaceShaderLensFlare_SceneLights();

void init_BSImagespaceShaderLensFlare_SceneLights()
{
    BSTArrayHeapAllocator_ctor(BSImagespaceShaderLensFlare_SceneLights);
    BSTArrayBase_ctor(BSImagespaceShaderLensFlare_SceneLights_iSize);
    atexit_atonexit(atexit_BSImagespaceShaderLensFlare_SceneLights);
}
}   // namespace ns_init_BSImagespaceShaderLensFlare_SceneLights

// @f4 0x142b4b680
namespace ns_init_LightPosData {
extern uint64_t LightPosData_0_b;

void init_LightPosData()
{
    int i = 15;
    uint64_t* p = &LightPosData_0_b;
    for (; i >= 0; --i)
    {
        p[-1] = 0;
        p[0] = 0;
        p += 2;
    }
}
}   // namespace ns_init_LightPosData

// @f4 0x142b4b6b0
namespace ns_init_bLensFlare {
// The thread-local memory-context id the CRT guards around collection updates.
extern __declspec(thread) unsigned int etMemContextS;

// The preference-setting collection: its ensure-singleton helper, the singleton pointer,
// the setting object being registered, and the setting's atexit destructor.
void SettingT_INIPrefSettingCollection_InitCollection();
extern void* SettingT_INIPrefSettingCollection_pCollection;
extern unsigned char bLensFlare[];
void atexit_bLensFlare();
int atexit_atonexit(void (*fp)());

// The collection stand-in: the second dispatch-table slot adds a setting object.
struct PrefCollection {
    virtual void v0();
    virtual void Add(void* setting);
};

// Registers the static preference setting: the thread's memory context is guarded while the
// collection ensures its singleton and takes the setting, then the destructor is handed to
// atexit so the registration survives until the module unloads.
// src: STRING "bLensFlare:ImageSpace" (the setting's key, read from the object this registers)
int InitINIPrefSetting_bLensFlare_ImageSpace() {
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INIPrefSettingCollection_InitCollection();
    ((PrefCollection*)SettingT_INIPrefSettingCollection_pCollection)->Add(bLensFlare);
    etMemContextS = uiSaved;
    return atexit_atonexit(atexit_bLensFlare);
}
}   // namespace ns_init_bLensFlare

// @f4 0x142b4b780
namespace ns_init_spLensFlareSprite {
void atexit_atonexit(void (*)());
void atexit_spLensFlareSprite();

void init_spLensFlareSprite()
{
    atexit_atonexit(atexit_spLensFlareSprite);
}
}   // namespace ns_init_spLensFlareSprite

// @f4 0x142c09010
namespace ns_atexit_BSImagespaceShaderLensFlare_SceneLights {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int BSImagespaceShaderLensFlare_SceneLights_iSize;
extern void* BSImagespaceShaderLensFlare_SceneLights;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void atexit_BSImagespaceShaderLensFlare_SceneLights()
{
    Object* value7 = (Object*)BSImagespaceShaderLensFlare_SceneLights;
    if (BSImagespaceShaderLensFlare_SceneLights != 0)
    {
        Object* value6 = (Object*)BSImagespaceShaderLensFlare_SceneLights;
        if (BSImagespaceShaderLensFlare_SceneLights_iSize != 0)
        {
            void* value = BSImagespaceShaderLensFlare_SceneLights;
            int value2 = BSImagespaceShaderLensFlare_SceneLights_iSize;
            Object* cur = (Object*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value5 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value5->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&BSImagespaceShaderLensFlare_SceneLights);
        BSImagespaceShaderLensFlare_SceneLights_iSize = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&BSImagespaceShaderLensFlare_SceneLights_iSize);
    BSTArrayHeapAllocator_dtor(&BSImagespaceShaderLensFlare_SceneLights);
}
}   // namespace ns_atexit_BSImagespaceShaderLensFlare_SceneLights

// @f4 0x142c09090
namespace ns_atexit_bLensFlare {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* bLensFlare;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bLensFlare:ImageSpace" (the key of the setting at bLensFlare)
void DestroyINIPrefSetting_bLensFlare_ImageSpace()
{
	bLensFlare = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bLensFlare));
	Setting_dtor(&bLensFlare);
}
}   // namespace ns_atexit_bLensFlare

// @f4 0x142c09110
namespace ns_atexit_spLensFlareSprite {
struct RefObject
{
    virtual ~RefObject();
    virtual void DeleteThis();
    volatile long refs;
};
extern RefObject* spLensFlareSprite;

void atexit_spLensFlareSprite()
{
    RefObject* object = spLensFlareSprite;
    if (object && _InterlockedDecrement(&object->refs) == 0)
        object->DeleteThis();
}
}   // namespace ns_atexit_spLensFlareSprite
