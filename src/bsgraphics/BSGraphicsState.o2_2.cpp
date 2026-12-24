// Functions of bsgraphics/BSGraphicsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141d21220
namespace ns_BSGraphics_State_ctor {
struct BSTArrayBase {
 struct IAllocatorFunctor {
  virtual bool Allocate(unsigned int count,unsigned int itemSize) const = 0;
  virtual bool Reallocate(unsigned int minCount,unsigned int frontCount,unsigned int shiftCount,unsigned int backCount,unsigned int itemSize) const = 0;
  virtual void Deallocate() const = 0;
  virtual ~IAllocatorFunctor() {}
 };
 unsigned int size;
};
template<class A> struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
 BSTArrayAllocatorFunctor(A* a) : allocator(a) {}
 bool Allocate(unsigned int count,unsigned int itemSize) const;
 bool Reallocate(unsigned int minCount,unsigned int frontCount,unsigned int shiftCount,unsigned int backCount,unsigned int itemSize) const;
 void Deallocate() const;
 A* allocator;
};
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
bool BSTArrayBase_SetAllocSize(BSTArrayBase*,const BSTArrayBase::IAllocatorFunctor&,unsigned int,unsigned int,unsigned int);
class NiTexture;
template<class T> class NiPointer { public: T* pObject; NiPointer():pObject(0) {} ~NiPointer(); };
class NiPoint2 { public: float x,y; };
class NiPoint4 { public: float x,y,z,w; };
class NiColor { public: float r,g,b; NiColor():r(0),g(0),b(0) {} };
template<class T> class NiRect { public: T left,right,top,bottom; NiRect() {} NiRect(T l,T r,T t,T b):left(l),right(r),top(t),bottom(b) {} };
namespace DirectX { struct XMMATRIX { __m128 r[4]; }; }
extern NiPoint2 NiPoint2_ZERO;
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
class GraphicsHeapAllocator : public BSTArrayHeapAllocator {
public: GraphicsHeapAllocator() { BSTArrayHeapAllocator_ctor(this); } ~GraphicsHeapAllocator() { BSTArrayHeapAllocator_dtor(this); }
};
template<class T> class GraphicsArray {
public:
 GraphicsHeapAllocator allocator;
 BSTArrayBase base;
 GraphicsArray() { BSTArrayBase_ctor(&base); }
 ~GraphicsArray() { BSTArrayBase_dtor(&base); }
 void Reserve(unsigned int n) { BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator); BSTArrayBase_SetAllocSize(&base,functor,allocator.capacity,n,sizeof(T)); }
};
namespace BSGraphics {
enum MultiSampleLevel { MS_NONE=0 };
enum TAA_STATE { TAA_DEFAULT=0 };
struct FogStateType {
 NiPoint4 RangeData;
 NiColor NearLowColor; float Power;
 NiColor NearHighColor; float Clamp;
 NiColor FarLowColor; float HighDensityScale;
 NiColor FarHighColor; float fpadding;
 NiPoint4 HighLowRangeData;
 FogStateType():Power(0),Clamp(0),HighDensityScale(0),fpadding(0) {}
};
struct __declspec(align(16)) ViewData {
 NiRect<float> kViewPort;
 NiPoint2 kViewDepthRange;
 __m128 kViewUp,kViewRight,kViewDir;
 DirectX::XMMATRIX kViewMat,kProjMat,kViewProjMat,kViewProjUnjittered,kCurrentViewProjUnjittered,kPreviousViewProjUnjittered,kInv1stPersonProjMat;
 ViewData():kViewPort(0,1,1,0),kViewDepthRange(NiPoint2_ZERO) {}
};
class NiCamera;
struct CameraStateData {
 ViewData CamViewData;
 NiPoint3 PosAdjust,CurrentPosAdjust,PreviousPosAdjust;
 const NiCamera* pReferenceCamera;
 bool UseJitter;
 CameraStateData():pReferenceCamera(0),UseJitter(true) {}
};
class Texture;
class State {
public:
 unsigned int iCurrentFrame; float fOffsetX,fOffsetY; unsigned int iCurrentFrameOffset,iPreviousFrameOffset;
 FogStateType FogState;
 MultiSampleLevel uiMultiSample;
 unsigned int uiBackBufferWidth,uiBackBufferHeight,uiScreenWidth,uiScreenHeight;
 NiRect<float> kFrameBufferViewport;
 unsigned int uiFrameCount,uiFrameID;
 bool bInsideFrame,bLetterbox,bAllowDepthBufferAsTexture,bShadows,bCompiledShaderThisFrame;
 TAA_STATE TaaState; unsigned int TaaDisableCounter,TrijuiceState;
 NiPointer<NiTexture> pDefaultTextureBlack,pDefaultTextureWhite,pDefaultTextureGrey,pDefaultHeightMap,pDefaultReflectionCubeMap,pDefaultFaceDetailMap,pDefaultHighFreqNormalMap,pDefaultTexEffectMap,pDefaultTextureWhiteNoiseMap,pDefaultTextureWhiteNoiseMapSmall,pDefaultTextureNormalMap,pDefaultTextureDiffuseMap,pDefaultSplineMap,pDefaultTextureDissolvePattern;
 Texture* pDefaultImagespaceLUT;
 NiPointer<NiTexture> pRotatedPoissonDiscLookupMap;
 unsigned int PresentImmediateThreshold,PresentFlag;
 GraphicsArray<CameraStateData> kCameraDataCacheA;
 CameraStateData CameraState;
 bool CommitTexturesOnCreation,ImmediateTextureLoads;
 State();
};
static_assert(sizeof(CameraStateData)==592,"camera layout");
static_assert(sizeof(State)==960,"state layout");
// src: PC_PDB_2019 0x141d21220
State::State():iCurrentFrame(0),fOffsetX(0),fOffsetY(0),iCurrentFrameOffset(0),iPreviousFrameOffset(0),
 uiMultiSample(MS_NONE),uiBackBufferWidth(0),uiBackBufferHeight(0),uiScreenWidth(0),uiScreenHeight(0),
 kFrameBufferViewport(0,0,0,0),uiFrameCount(0),uiFrameID(0),bInsideFrame(false),bLetterbox(false),bAllowDepthBufferAsTexture(false),bShadows(true),bCompiledShaderThisFrame(false),
 TaaState(TAA_DEFAULT),TaaDisableCounter(0),TrijuiceState(1),pDefaultImagespaceLUT(0),PresentImmediateThreshold(0),PresentFlag(0),CommitTexturesOnCreation(true),ImmediateTextureLoads(false)
{
 PresentImmediateThreshold=0;
 kCameraDataCacheA.Reserve(4);
}
}
}   // namespace ns_BSGraphics_State_ctor

// @f4 0x141d213e0
namespace ns_BSGraphics_State_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);            // BSTArrayBase::~BSTArrayBase // src: PDB 1.10.155
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator // src: PDB 1.10.155

namespace BSGraphics {

struct CameraStateData;

// A counted scene object: vtable, then the reference count. // src: PDB 1.10.155
class NiTexture {
public:
    virtual ~NiTexture();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// The counted pointer the state keeps to each default texture (NiPointer in
// the engine headers). // src: PDB 1.10.155
template <class T>
class SmartPointer {
public:
    T* m_pObject;

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    ~SmartPointer()
    {
        Release(m_pObject);
    }
};

// BSTArrayHeapAllocator with its out-of-line destructor. // src: PDB 1.10.155
struct HeapAllocator : BSTArrayHeapAllocator {
    ~HeapAllocator() { BSTArrayHeapAllocator_dtor(this); }
};

// BSTArrayBase with its out-of-line destructor. // src: PDB 1.10.155
struct ElementCount : BSTArrayBase {
    ~ElementCount() { BSTArrayBase_dtor(this); }
};

// BSTArray<CameraStateData, BSTArrayHeapAllocator>. // src: PDB 1.10.155
struct CameraDataCache {
    HeapAllocator allocator;   // +0x00
    ElementCount base;         // +0x10

    ~CameraDataCache()
    {
        if (allocator.data != nullptr)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

class State {
public:
    unsigned char unknown[0xB8];                            // fields the destructor does not touch
    SmartPointer<NiTexture> pDefaultTextureBlack;           // 0xB8
    SmartPointer<NiTexture> pDefaultTextureWhite;           // 0xC0
    SmartPointer<NiTexture> pDefaultTextureGrey;            // 0xC8
    SmartPointer<NiTexture> pDefaultHeightMap;              // 0xD0
    SmartPointer<NiTexture> pDefaultReflectionCubeMap;      // 0xD8
    SmartPointer<NiTexture> pDefaultFaceDetailMap;          // 0xE0
    SmartPointer<NiTexture> pDefaultHighFreqNormalMap;      // 0xE8
    SmartPointer<NiTexture> pDefaultTexEffectMap;           // 0xF0
    SmartPointer<NiTexture> pDefaultTextureWhiteNoiseMap;   // 0xF8
    SmartPointer<NiTexture> pDefaultTextureWhiteNoiseMapSmall; // 0x100
    SmartPointer<NiTexture> pDefaultTextureNormalMap;       // 0x108
    SmartPointer<NiTexture> pDefaultTextureDiffuseMap;      // 0x110
    SmartPointer<NiTexture> pDefaultSplineMap;              // 0x118
    SmartPointer<NiTexture> pDefaultTextureDissolvePattern; // 0x120
    NiTexture* pDefaultImagespaceLUT;                       // 0x128
    SmartPointer<NiTexture> pRotatedPoissonDiscLookupMap;   // 0x130
    unsigned int PresentImmediateThreshold;                 // 0x138
    unsigned int PresentFlag;                               // 0x13C
    CameraDataCache kCameraDataCacheA;                      // 0x140

    ~State();  // src: PC_PDB_2019 0x141d213e0
};

} // namespace BSGraphics

BSGraphics::State::~State()
{
}
}   // namespace ns_BSGraphics_State_dtor

// @f4 0x141d215c0
namespace ns_BSGraphics_State_SetCameraData {
template <class T>
class NiRect
{
public:
    T left, right, top, bottom;
};

class NiCamera
{
public:
    unsigned char unk000[0x184];
    NiRect<float> m_kPort;
};

extern bool BSGraphics_bEnableCameraCache_uValue_str;

namespace BSGraphics
{
    struct CameraStateData
    {
        unsigned char unk000[0x250];
    };

    class State
    {
    public:
        void SetCameraData(const NiCamera* apCamera, bool aAddJitter, float aDepthNear, float aDepthFar);
    private:
        CameraStateData* FindCameraStateData(const NiCamera*, bool);
        void BuildCameraStateData(CameraStateData&, const NiCamera*, bool);
        void ApplyCameraStateData(CameraStateData&, const NiRect<float>&, float, float);
        unsigned char unk000[0x160];
        CameraStateData CameraState;
    };
}

// src: PC_PDB_2019 0x141d215c0
void BSGraphics::State::SetCameraData(const NiCamera* apCamera, bool aAddJitter, float aDepthNear, float aDepthFar)
{
    CameraStateData* data = FindCameraStateData(apCamera, aAddJitter);
    if (!data) {
        data = &CameraState;
        BuildCameraStateData(*data, apCamera, aAddJitter);
    } else if (!BSGraphics_bEnableCameraCache_uValue_str) {
        BuildCameraStateData(*data, apCamera, aAddJitter);
    }
    ApplyCameraStateData(*data, apCamera->m_kPort, aDepthNear, aDepthFar);
}
}   // namespace ns_BSGraphics_State_SetCameraData

// @f4 0x141d21650
namespace ns_BSGraphics_State_CacheCameraData {
extern void BSGraphics_State_BuildCameraStateData(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t BSGraphics_State_FindCameraStateData(void);
extern uint64_t BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add(uint64_t);

void BSGraphics_State_CacheCameraData(int64_t argument1,uint64_t argument2,uint8_t argument3)
{
  uint32_t value1;
  int64_t value2;

  value2 = BSGraphics_State_FindCameraStateData();
  if (value2 == 0) {
    value1 = (uint32_t)(BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add((uint64_t)(argument1 + 0x140)));
    value2 = (uint64_t)value1 * 0x250 + *(int64_t *)(argument1 + 0x140);
  }
  BSGraphics_State_BuildCameraStateData((uint64_t)(argument1), (uint64_t)(value2), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_BSGraphics_State_CacheCameraData

// @f4 0x141d216c0
namespace ns_BSGraphics_State_UpdateAllPreviousFrameCameraData {
uint64_t BSTArray_ForEach_lambda_899f2f99(uint64_t, uint64_t);

uint64_t BSGraphics_State_UpdateAllPreviousFrameCameraData(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = BSTArray_ForEach_lambda_899f2f99((arg1 + 0x140), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_BSGraphics_State_UpdateAllPreviousFrameCameraData

// @f4 0x141d218d0
namespace ns_BSGraphics_State_SetScreenSpaceCameraData {
template <class T>
class NiRect
{
public:
    T m_left;
    T m_right;
    T m_top;
    T m_bottom;
};

namespace DirectX
{
    typedef __m128 XMVECTOR;

    struct __declspec(align(16)) XMMATRIX
    {
        union
        {
            XMVECTOR r[4];
            float m[4][4];
        };

        XMMATRIX& operator=(const XMMATRIX& M)
        {
            r[0] = M.r[0];
            r[1] = M.r[1];
            r[2] = M.r[2];
            r[3] = M.r[3];
            return *this;
        }
    };

    XMMATRIX __cdecl XMMatrixMultiply(const XMMATRIX& M1, const XMMATRIX& M2);
}

namespace BSGraphics
{
    struct RendererShadowState
    {
        unsigned char pad00[0x6f0];
        DirectX::XMVECTOR kViewUp;
        DirectX::XMVECTOR kViewRight;
        DirectX::XMVECTOR kViewForward;
        DirectX::XMMATRIX kViewMat;
        DirectX::XMMATRIX kProjMat;
        DirectX::XMMATRIX kViewProjMat;
    };

    struct RenderContext
    {
        unsigned char pad00[0x1b70];
        RendererShadowState kShadowState;
    };

    class Renderer
    {
    public:
        void SetPerFrameConstants();
    };

    class State
    {
    public:
        unsigned char pad00[0x78];
        unsigned int uiBackBufferWidth;
        unsigned int uiBackBufferHeight;

        void SetCameraViewPort(const NiRect<float>& arViewPort, float afMinDepth, float afMaxDepth);
        void SetScreenSpaceCameraData(const NiRect<float>* apViewPort);
    };
}

extern __declspec(thread) BSGraphics::RenderContext* BSGraphics_pCurContext;
extern BSGraphics::RenderContext* BSGraphics_pDefaultContext;
extern "C" BSGraphics::Renderer BSGraphics_gRenderer;

static inline BSGraphics::RendererShadowState* GetShadowState()
{
    BSGraphics::RenderContext* ctx = BSGraphics_pCurContext;
    if (ctx) {
        return &ctx->kShadowState;
    }
    return &BSGraphics_pDefaultContext->kShadowState;
}

// src: PC_PDB_2019 0x141d218d0
void BSGraphics::State::SetScreenSpaceCameraData(const NiRect<float>* apViewPort)
{
    float fWidth = static_cast<float>(uiBackBufferWidth);
    float fHeight = static_cast<float>(uiBackBufferHeight);

    RendererShadowState* pState = GetShadowState();

    pState->kViewMat.m[0][0] = 1.0f;
    pState->kViewMat.m[0][1] = 0.0f;
    pState->kViewMat.m[0][2] = 0.0f;
    pState->kViewMat.m[0][3] = 0.0f;
    pState->kViewMat.m[1][0] = 0.0f;
    pState->kViewMat.m[1][1] = -1.0f;
    pState->kViewMat.m[1][2] = 0.0f;
    pState->kViewMat.m[1][3] = 0.0f;
    pState->kViewMat.m[2][0] = 0.0f;
    pState->kViewMat.m[2][1] = 0.0f;
    pState->kViewMat.m[2][2] = 1.0f;
    pState->kViewMat.m[2][3] = 0.0f;
    pState->kViewMat.m[3][0] = -0.5f;
    pState->kViewMat.m[3][1] = 0.5f;
    pState->kViewMat.m[3][2] = 1.0f;
    pState->kViewMat.m[3][3] = 1.0f;

    pState->kViewUp = _mm_setr_ps(0.0f, -1.0f, 0.0f, 0.0f);
    pState->kViewRight = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);

    pState->kProjMat.m[0][0] = 2.0f;
    pState->kProjMat.m[1][0] = 0.0f;
    pState->kProjMat.m[2][0] = 0.0f;
    pState->kProjMat.m[3][0] = -1.0f / fWidth;

    pState->kProjMat.m[0][1] = 0.0f;
    pState->kProjMat.m[1][1] = 2.0f;
    pState->kProjMat.m[2][1] = 0.0f;
    pState->kProjMat.m[3][1] = 1.0f / fHeight;

    pState->kProjMat.m[0][2] = 0.0f;
    pState->kProjMat.m[1][2] = 0.0f;
    pState->kProjMat.m[2][2] = 1.0f / 9999.0f;
    pState->kProjMat.m[3][2] = -1.0f / 9999.0f;

    pState->kProjMat.m[0][3] = 0.0f;
    pState->kProjMat.m[1][3] = 0.0f;
    pState->kProjMat.m[2][3] = 0.0f;
    pState->kProjMat.m[3][3] = 1.0f;

    if (apViewPort) {
        SetCameraViewPort(*apViewPort, 0.0f, 1.0f);
    } else {
        NiRect<float> kDefaultPort;
        kDefaultPort.m_left = 0.0f;
        kDefaultPort.m_right = fWidth;
        kDefaultPort.m_top = 0.0f;
        kDefaultPort.m_bottom = fHeight;
        SetCameraViewPort(kDefaultPort, 0.0f, 1.0f);
    }

    pState->kViewProjMat = DirectX::XMMatrixMultiply(pState->kViewMat, pState->kProjMat);
    BSGraphics_gRenderer.SetPerFrameConstants();
}
}   // namespace ns_BSGraphics_State_SetScreenSpaceCameraData

// @f4 0x141d21ab0
namespace ns_BSGraphics_State_SetCameraViewPort {
struct NiRectFloat {
    float fLeft;
    float fRight;
    float fTop;
    float fBottom;
};

struct RendererShadowState {
    uint8_t ucPad00[0x98];
    float fWidth;
    float fHeight;
    uint8_t ucPadA0[0x630];
    NiRectFloat kViewPort;
    float fNearDepth;
    float fFarDepth;
};

struct RendererContext {
    uint8_t ucPad00[0x1b70];
    RendererShadowState kShadowState;
};

struct Renderer;

extern __declspec(thread) RendererContext* BSGraphics_pCurContext;
extern RendererContext* BSGraphics_pDefaultContext;
extern Renderer BSGraphics_gRenderer;

void BSGraphics_Renderer_UpdateViewPort(
    Renderer* apRenderer,
    RendererShadowState& arState,
    uint32_t auiWidth,
    uint32_t auiHeight,
    bool abForce);

inline RendererShadowState& GetShadowState() {
    if (BSGraphics_pCurContext) {
        return BSGraphics_pCurContext->kShadowState;
    }
    return BSGraphics_pDefaultContext->kShadowState;
}

struct GraphicsState {
    void BSGraphics_State_SetCameraViewPort(const NiRectFloat& arPort, float afNearDepth, float afFarDepth);
};

void GraphicsState::BSGraphics_State_SetCameraViewPort(
    const NiRectFloat& arPort,
    float afNearDepth,
    float afFarDepth) {
    RendererShadowState& rkState = GetShadowState();
    rkState.kViewPort = arPort;
    rkState.fNearDepth = afNearDepth;
    rkState.fFarDepth = afFarDepth;

    RendererShadowState& rkUpdateState = GetShadowState();
    BSGraphics_Renderer_UpdateViewPort(
        &BSGraphics_gRenderer,
        rkUpdateState,
        static_cast<uint32_t>(rkUpdateState.fWidth / (rkState.kViewPort.fRight - rkState.kViewPort.fLeft)),
        static_cast<uint32_t>(rkUpdateState.fHeight / (rkState.kViewPort.fTop - rkState.kViewPort.fBottom)),
        true);
}
}   // namespace ns_BSGraphics_State_SetCameraViewPort
