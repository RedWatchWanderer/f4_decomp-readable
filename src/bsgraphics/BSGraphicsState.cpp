// Functions of bsgraphics/BSGraphicsState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <math.h>
#include <DirectXMath.h>
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint2.h"
#include "Setting.h"
#include <stdlib.h>
#include "shared/SettingLifetime.h"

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
uint64_t BSTArray_ForEach_CameraStateData(uint64_t, uint64_t);

uint64_t BSGraphics_State_UpdateAllPreviousFrameCameraData(uint64_t arg1)
{
    uint64_t outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = BSTArray_ForEach_CameraStateData((arg1 + 0x140), reinterpret_cast<uintptr_t>(&outputValue1));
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

// @f4 0x141d22770
namespace ns_BSGraphics_State_DestroyDefaultTextures {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xb8];
    Object2* mb8;
    Object2* mc0;
    Object2* mc8;
    Object2* md0;
    Object2* md8;
    Object2* me0;
    Object2* me8;
    Object2* mf0;
    Object2* mf8;
    Object2* m100;
    Object2* m108;
    Object2* m110;
    Object2* m118;
    Object2* m120;
    uint8_t pad128[0x8];
    Object2* m130;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

static inline void ReleasePtr(Object2*& ptr)
{
    if (ptr != 0)
    {
        Object2* value = ptr;
        ptr = 0;
        long r = _InterlockedDecrement((long*)&value->m8);
        if (r == 0)
        {
            value->vf1();
        }
    }
}

void BSGraphics_State_DestroyDefaultTextures(Object* apArg1)
{
    ReleasePtr(apArg1->mb8);
    ReleasePtr(apArg1->md0);
    ReleasePtr(apArg1->md8);
    ReleasePtr(apArg1->mc8);
    ReleasePtr(apArg1->me0);
    ReleasePtr(apArg1->me8);
    ReleasePtr(apArg1->mf0);
    ReleasePtr(apArg1->mc0);
    ReleasePtr(apArg1->mf8);
    ReleasePtr(apArg1->m100);
    ReleasePtr(apArg1->m108);
    ReleasePtr(apArg1->m130);
    ReleasePtr(apArg1->m118);
    ReleasePtr(apArg1->m110);
    ReleasePtr(apArg1->m120);
}
}   // namespace ns_BSGraphics_State_DestroyDefaultTextures

// @f4 0x141d22a10
namespace ns_BSGraphics_State_UpdateTemporalData {
namespace BSGraphics
{
    struct FogStateType
    {
        uint32_t uiField00;
        uint32_t uiField04;
        uint32_t uiField08;
        uint32_t uiField0C;
        uint32_t uiField10;
        uint32_t uiField14;
        uint32_t uiField18;
        uint32_t uiField1C;
        uint32_t uiField20;
        uint32_t uiField24;
        uint32_t uiField28;
        uint32_t uiField2C;
        uint32_t uiField30;
        uint32_t uiField34;
        uint32_t uiField38;
        uint32_t uiField3C;
        uint32_t uiField40;
        uint32_t uiField44;
        uint32_t uiField48;
        uint32_t uiField4C;
        uint32_t uiField50;
        uint32_t uiField54;
        uint32_t uiField58;
        uint32_t uiField5C;
    };

    struct ViewportRect
    {
        float fLeft;
        float fRight;
        float fTop;
        float fBottom;
    };

    class State
    {
    public:
        uint32_t iCurrentFrame;
        float fOffsetX;
        float fOffsetY;
        uint32_t iCurrentFrameOffset;
        uint32_t iPreviousFrameOffset;
        FogStateType FogState;
        uint32_t uiMultiSample;
        uint32_t uiBackBufferWidth;
        uint32_t uiBackBufferHeight;
        uint32_t uiScreenWidth;
        uint32_t uiScreenHeight;
        ViewportRect kFrameBufferViewport;
        uint32_t uiFrameCount;
        uint32_t uiFrameID;
        bool bInsideFrame;
        bool bLetterbox;
        bool bAllowDepthBufferAsTexture;
        bool bShadows;
        bool bCompiledShaderThisFrame;
        uint32_t TaaState;
        uint32_t TaaDisableCounter;

        static float Halton(float afBase, float afIndex)
        {
            float fResult = 0.0f;
            float fInvBase = 1.0f / afBase;
            float fFraction = fInvBase;
            while (afIndex > 0.0f)
            {
                fResult += fmodf(afIndex, afBase) * fFraction;
                afIndex = floorf(afIndex * fInvBase);
                fFraction *= fInvBase;
            }
            return fResult;
        }

        void UpdateTemporalData();
    };
}

// src: PC_PDB_2019 0x141d22a10
void BSGraphics::State::UpdateTemporalData()
{
    if (TaaState == 0 || TaaDisableCounter > 0)
    {
        fOffsetX = 0.0f;
        fOffsetY = 0.0f;
        return;
    }

    iCurrentFrame = (iCurrentFrame + 1) & 7;

    float fHaltonX = Halton(2.0f, static_cast<float>(iCurrentFrame + 1));
    fOffsetX = (fHaltonX * 2.0f - 1.0f) / static_cast<float>(uiBackBufferWidth);

    float fHaltonY = Halton(3.0f, static_cast<float>(iCurrentFrame + 1));
    fOffsetY = (fHaltonY * 2.0f - 1.0f) / static_cast<float>(uiBackBufferHeight);

    iCurrentFrameOffset = iCurrentFrame & 1;
    iPreviousFrameOffset = (iCurrentFrameOffset != 0) ? 1u : 0u;
}
}   // namespace ns_BSGraphics_State_UpdateTemporalData

// @f4 0x141d22f20
namespace ns_BSGraphics_State_ApplyCameraStateData {
template <class T>
struct NiRect;

namespace BSGraphics {

struct __declspec(align(16)) Matrix4 {
    __m128 row[4];
};

struct __declspec(align(16)) ViewData {
    float viewPort[4];
    float depthMin;
    float depthMax;
    float pad18[2];
    __m128 viewUp;
    __m128 viewRight;
    __m128 viewForward;
    Matrix4 viewMat;
    Matrix4 projMat;
    Matrix4 viewProjMat;
    Matrix4 viewProjUnjittered;
    Matrix4 currentViewProjUnjittered;
    Matrix4 previousViewProjMat;
    Matrix4 previousViewProjUnjittered;
};

struct __declspec(align(16)) CameraStateData {
    ViewData viewData;
    NiPoint3 posAdjust;
    NiPoint3 currentPosAdjust;
    NiPoint3 previousPosAdjust;
};

struct RendererShadowState {
    uint8_t pad0[0x6b0];
    NiPoint3 posAdjust;
    float pad6bc;
    NiPoint3 previousPosAdjust;
    float pad6cc;
    ViewData viewData;
};

struct Context {
    uint8_t pad0[0x1b70];
    RendererShadowState shadowState;
};

struct Renderer {
    // src: reasoned name (copies CameraStateData matrices and posAdjust into BSGraphics::Context shadow state, applies viewport/depth range, and commits state)
    void SetCameraState(const CameraStateData* cameraState, const NiRect<float>* viewport, float depthMin, float depthMax);
};

} // namespace BSGraphics

extern __declspec(thread) BSGraphics::Context* BSGraphics_pCurContext;
extern BSGraphics::Context* BSGraphics_pDefaultContext;
extern uint8_t BSGraphics_gRenderer[];

extern void BSGraphics_State_SetCameraViewPort(BSGraphics::Renderer* renderer, const NiRect<float>* viewport, float depthMin, float depthMax);
extern void BSGraphics_Renderer_SetPerFrameConstants(void* state);

static __forceinline BSGraphics::RendererShadowState* GetCurrentShadowState() {
    BSGraphics::Context* ctx = BSGraphics_pCurContext;
    return ctx ? &ctx->shadowState : &BSGraphics_pDefaultContext->shadowState;
}

void BSGraphics::Renderer::SetCameraState(
    const CameraStateData* cameraState,
    const NiRect<float>* viewport,
    float depthMin,
    float depthMax) {
    RendererShadowState* shadow = GetCurrentShadowState();
    shadow->viewData.viewMat = cameraState->viewData.viewMat;
    shadow->viewData.projMat = cameraState->viewData.projMat;
    shadow->viewData.viewProjMat = cameraState->viewData.viewProjMat;
    shadow->viewData.viewUp = cameraState->viewData.viewUp;
    shadow->viewData.viewRight = cameraState->viewData.viewRight;
    shadow->viewData.viewForward = cameraState->viewData.viewForward;
    shadow->viewData.previousViewProjMat = cameraState->viewData.previousViewProjMat;
    shadow->viewData.viewProjUnjittered = cameraState->viewData.viewProjUnjittered;

    RendererShadowState* shadowPrev = GetCurrentShadowState();
    shadowPrev->previousPosAdjust.x = cameraState->previousPosAdjust.x;
    shadowPrev->previousPosAdjust.y = cameraState->previousPosAdjust.y;
    shadowPrev->previousPosAdjust.z = cameraState->previousPosAdjust.z;

    RendererShadowState* shadowPos = GetCurrentShadowState();
    shadowPos->posAdjust.x = cameraState->posAdjust.x;
    shadowPos->posAdjust.y = cameraState->posAdjust.y;
    shadowPos->posAdjust.z = cameraState->posAdjust.z;

    BSGraphics_State_SetCameraViewPort(this, viewport, depthMin, depthMax);
    BSGraphics_Renderer_SetPerFrameConstants(BSGraphics_gRenderer);
}
}   // namespace ns_BSGraphics_State_ApplyCameraStateData

// @f4 0x141d23130
namespace ns_BSGraphics_State_UpdatePreviousFrameCameraData {
namespace BSGraphics {

struct Matrix4 {
    Matrix4& operator=(const Matrix4& m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; return *this; }
    __m128 r[4];
};

struct ViewData {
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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    Matrix4 ViewProjMat;                     // 110
    Matrix4 ViewProjMatrixUnjittered;        // 150
    Matrix4 PreviousViewProjMatrixUnjittered;   // 190
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
};

struct CameraStateData {
    ViewData CamViewData;          // 000
    NiPoint3 PosAdjust;            // 210
    NiPoint3 CurrentPosAdjust;     // 21c
    NiPoint3 PreviousPosAdjust;    // 228
    const void* pReferenceCamera;  // 238
    bool UseJitter;                // 240
};

class State {
public:
    void UpdatePreviousFrameCameraData(CameraStateData& arCameraStateData);
};

}

// src: PC_PDB_2019 0x141d23130
void BSGraphics::State::UpdatePreviousFrameCameraData(CameraStateData& arCameraStateData) {
    arCameraStateData.CamViewData.PreviousViewProjMatrixUnjittered = arCameraStateData.CamViewData.ViewProjMatrixUnjittered;
    arCameraStateData.CamViewData.ViewProjMatrixUnjittered = arCameraStateData.CamViewData.ViewProjMat;
    arCameraStateData.PreviousPosAdjust = arCameraStateData.CurrentPosAdjust;
    arCameraStateData.CurrentPosAdjust = arCameraStateData.PosAdjust;
}
}   // namespace ns_BSGraphics_State_UpdatePreviousFrameCameraData

// @f4 0x141d231f0
namespace ns_BSGraphics_State_FindCameraStateData {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T* get() const { return current; }
private:
    T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin();
    BSTArrayIterator<T> end();
};

class NiCamera;
namespace BSGraphics {
    struct __declspec(align(16)) CameraStateData {
        unsigned char unk000[0x238];
        const NiCamera* pReferenceCamera;
        bool UseJitter;
    };
    class State {
    private:
        CameraStateData* FindCameraStateData(const NiCamera* apCamera, bool aAddJitter);
        unsigned char unk000[0x140];
        BSTArray<CameraStateData, BSTArrayHeapAllocator> kCameraDataCacheA;
    };
}

// src: PC_PDB_2019 0x141d231f0
BSGraphics::CameraStateData* BSGraphics::State::FindCameraStateData(const NiCamera* apCamera, bool aAddJitter)
{
    const auto first = kCameraDataCacheA.begin();
    const auto end = kCameraDataCacheA.end();
    auto current = first.get();
    const auto last = end.get();
    for (; current != last; ++current) {
        CameraStateData& data = *current;
        if (data.pReferenceCamera == apCamera && data.UseJitter == aAddJitter)
            return &data;
    }
    return 0;
}
}   // namespace ns_BSGraphics_State_FindCameraStateData

// @f4 0x141d23290
namespace ns_BSGraphicsState_lambda_899f2f99_operator_call {
void BSGraphics_State_UpdatePreviousFrameCameraData(void* target);

int32_t BSGraphicsState_lambda_899f2f99_operator_call(void** owner)
{
    BSGraphics_State_UpdatePreviousFrameCameraData(*owner);
    return true;
}
}   // namespace ns_BSGraphicsState_lambda_899f2f99_operator_call

// @f4 0x141d23310
namespace ns_BSGraphics_CreateDefaultTexture {
// Creates a small texture filled with a solid colour, random grey noise or caller-supplied values.

// src: PC_PDB_2019
class BSFixedString
{
public:
    // src: PC_PDB_2019 0x141b41d40
    BSFixedString(const char* text);
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019
class MemoryManager
{
public:
    // src: PC_PDB_2019
    class AutoScrapBuffer
    {
    public:
        // src: PC_PDB_2019 0x141b0ecc0
        AutoScrapBuffer(size_t size, size_t alignment);
        // src: PC_PDB_2019 0x141b0ed40
        ~AutoScrapBuffer();

        void* data;
    };
};

// src: PC_PDB_2019
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12d20
    uint32_t UnsignedInt(uint32_t low, uint32_t high);
}

// src: PC_PDB_2019
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
        {
            DeleteThis();
        }
    }

    long refCount;
};

// src: PC_PDB_2019
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other)
        {
            if (other)
            {
                other->IncRefCount();
            }
            object = other;
            if (old)
            {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

class NiTexture;

// src: PC_PDB_2019
namespace BSGraphics
{
    class Texture;

    // src: PC_PDB_2019
    enum Usage
    {
        USAGE_DEFAULT = 0
    };

    // src: PC_PDB_2019
    enum Format
    {
        FORMAT_1C = 0x1C
    };

    // src: PC_PDB_2019
    class Renderer
    {
    public:
        // src: PC_PDB_2019 0x141d0ee30
        Texture* CreateTextureFromBuffer(uint32_t width, uint32_t height, char* buffer, bool unk4, bool unk5, Usage usage,
                                         Format format, bool unk8);
    };

    // src: PC_PDB_2019
    enum CreateDefaultTextureMode
    {
        CREATE_DEFAULT_TEXTURE_MODE_SOLID = 0,
        CREATE_DEFAULT_TEXTURE_MODE_RANDOM = 1,
        CREATE_DEFAULT_TEXTURE_MODE_VALUES = 2
    };

    void CreateDefaultTexture(NiPointer<NiTexture>& texture, const char* name, uint32_t width, uint32_t height,
                              CreateDefaultTextureMode mode, uint32_t red, uint32_t green, uint32_t blue, uint32_t alpha,
                              uint32_t* values);
}

extern BSGraphics::Renderer BSGraphics_gRenderer;

// src: PC_PDB_2019
class NiTexture : public NiRefObject
{
public:
    // src: PC_PDB_2019 0x141ba5220
    static NiTexture* CreateEmpty(const BSFixedString& name, bool unk2, bool unk3);

    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    BSGraphics::Texture* rendererTexture;
};

// src: PC_PDB_2019 0x141d23310
void BSGraphics::CreateDefaultTexture(NiPointer<NiTexture>& texture, const char* name, uint32_t width, uint32_t height,
                                      CreateDefaultTextureMode mode, uint32_t red, uint32_t green, uint32_t blue,
                                      uint32_t alpha, uint32_t* values)
{
    NiTexture* newTexture = NiTexture::CreateEmpty(BSFixedString(name), false, false);
    MemoryManager::AutoScrapBuffer buffer(width * height * 4, 8);
    uint8_t* pixel = static_cast<uint8_t*>(buffer.data);
    for (uint32_t y = 0; y < height; ++y)
    {
        for (uint32_t x = 0; x < width; ++x)
        {
            if (mode == CREATE_DEFAULT_TEXTURE_MODE_RANDOM)
            {
                red = green = blue = alpha = BSRandom::UnsignedInt(0, 256);
            }
            else if (mode == CREATE_DEFAULT_TEXTURE_MODE_VALUES)
            {
                red = green = blue = alpha = values[y * width + x];
            }
            pixel[0] = (uint8_t)red;
            pixel[1] = (uint8_t)green;
            pixel[2] = (uint8_t)blue;
            pixel[3] = (uint8_t)alpha;
            pixel += 4;
        }
    }
    newTexture->rendererTexture = BSGraphics_gRenderer.CreateTextureFromBuffer(width, height, static_cast<char*>(buffer.data),
                                                                        false, false, USAGE_DEFAULT, FORMAT_1C, false);
    texture = newTexture;
}
}   // namespace ns_BSGraphics_CreateDefaultTexture

// @f4 0x141d234a0
namespace ns_BSTArray_ForEach_lambda_7daeea06 {
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : current(item) {}
    T& operator*() const { return *current; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
private:
    T* current;
};

namespace BSContainer {
    enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin();
    BSTArrayIterator<T> end();
    template<class F> BSContainer::ForEachResult ForEach(const F& functor);
};

class NiCamera;
namespace BSGraphics {
    struct __declspec(align(16)) CameraStateData {
        unsigned char unk000[0x238];
        const NiCamera* pReferenceCamera;
        bool UseJitter;
    };
}

struct FindCameraState {
    const NiCamera* const& camera;
    const bool& addJitter;
    BSGraphics::CameraStateData*& found;

    BSContainer::ForEachResult operator()(BSGraphics::CameraStateData& data) const
    {
        if (data.pReferenceCamera == camera && data.UseJitter == addJitter) {
            found = &data;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x141d234a0
template<class T, class Allocator>
template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    auto& range = *this;
    const auto first = range.begin();
    const auto last = range.end();
    for (auto item = first; item != last; ++item) {
        if (functor(*item) == BSContainer::Stop)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

template BSContainer::ForEachResult BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::ForEach(const FindCameraState&);
}   // namespace ns_BSTArray_ForEach_lambda_7daeea06

// @f4 0x141d23530
namespace ns_BSTArray_ForEach_lambda_899f2f99 {
class NiCamera;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSGraphics {
typedef DirectX::XMMATRIX CameraMatrix;

struct CameraStateData
{
    unsigned char RenderTransforms[0x110];
    CameraMatrix ViewProjection;
    CameraMatrix PreviousViewProjection;
    CameraMatrix OlderViewProjection;
    unsigned char FrustumState[0x40];
    NiPoint3 Position;
    NiPoint3 PreviousPosition;
    NiPoint3 OlderPosition;
    const NiCamera* pCamera;
    bool bJittered;
};
}

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* item) : pItem(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return pItem != other.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }

private:
    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __declspec(noalias) BSTArrayIterator<T> begin();
    __declspec(noalias) BSTArrayIterator<T> end();

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

struct AdvanceCameraHistory
{
    void operator()(BSGraphics::CameraStateData& camera) const
    {
        camera.OlderViewProjection = camera.PreviousViewProjection;
        camera.PreviousViewProjection = camera.ViewProjection;
        // Q14: Copy the position components in order to retain the original loop cursor.
        camera.OlderPosition.x = camera.PreviousPosition.x;
        camera.OlderPosition.y = camera.PreviousPosition.y;
        camera.OlderPosition.z = camera.PreviousPosition.z;
        camera.PreviousPosition.x = camera.Position.x;
        camera.PreviousPosition.y = camera.Position.y;
        camera.PreviousPosition.z = camera.Position.z;
    }
};

// src: PC_PDB_2019 0x141d23530
template <>
template <>
BSContainer::ForEachResult BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::ForEach(
    const AdvanceCameraHistory& functor)
{
    for (BSGraphics::CameraStateData& camera : *this)
        functor(camera);

    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_899f2f99

// @f4 0x141d23650
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_ctor {
struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator
{
    BSTArrayHeapAllocator_ctor_();
    ~BSTArrayHeapAllocator_ctor_();
};

struct BSTArrayBase_ctor_ : BSTArrayBase
{
    BSTArrayBase_ctor_();
};

namespace BSGraphics
{
    struct CameraStateData;
}

template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray();
};

// src: PC_PDB_2019 0x141d23650
template <>
BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::BSTArray()
{
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_ctor

// @f4 0x141d236d0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x141d236d0


// BSTArray<T, BSTArrayHeapAllocator>::~BSTArray(): free the heap block (clearing the element
// count), destroy the shared element-count base, then destroy the allocator base.

void BSTArrayHeapAllocator_Deallocate(void* apAllocator);   // BSTArrayHeapAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase destructor
void BSTArrayHeapAllocator_dtor(void* apAllocator);   // BSTArrayHeapAllocator destructor

struct HeapAllocStub
{
	void BSTArrayHeapAllocator_Deallocate();
	void BSTArrayHeapAllocator_dtor();

	void*        m_pData;       // +0x00
	unsigned int m_iCapacity;   // +0x08
	unsigned int m_uiPad;       // +0x0c

	~HeapAllocStub() { BSTArrayHeapAllocator_dtor(); }
};

struct ArrayCountStub
{
	void BSTArrayBase_dtor();

	int m_iSize;      // +0x10
	int m_iCapacity;  // +0x14

	~ArrayCountStub() { BSTArrayBase_dtor(); }
};

class LocalBSTArray
{
public:
	~LocalBSTArray();

	HeapAllocStub  m_alloc;   // +0x00
	ArrayCountStub m_base;    // +0x10
};

LocalBSTArray::~LocalBSTArray()
{
	if (m_alloc.m_pData)
	{
		m_alloc.BSTArrayHeapAllocator_Deallocate();
		m_base.m_iSize = 0;
	}
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_dtor

// @f4 0x141d23770
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern unsigned char NiPoint2_ZERO[];
int BSTArrayBase_AddUninitialized(__int64, __int64, int, int);
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable_global[];

inline __int64 ehdtor(__int64 a0)
{
    __int64 v1001;
    v1001 = (__int64)((__int64)BSTArrayBase_IAllocatorFunctor_vftable_global);
    *(__int64*)((char*)((__int64)(a0))) = (__int64)(v1001);
    return (__int64)(v1001);
}
struct LFrame { __int64 q[3]; LFrame(__int64 table, __int64 allocator) { q[0] = table; q[1] = allocator; } ~LFrame() { ehdtor((__int64)this); } };

int BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add(__int64 a0)
{
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    __int64 v1007;
    unsigned int v1012;
    unsigned int v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    unsigned int v1027;
    v1002 = (__int64)((__int64)(a0));
    v1003 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    {
        LFrame lframe(v1003, (__int64)(a0));
        v1004 = (__int64)((__int64)(a0) + (__int64)16);
        v1005 = (unsigned int)((int)592);
        v1006 = (unsigned int)(*(int*)((char*)(v1002) + 8));
        v1007 = (__int64)((__int64)&lframe);
        v1012 = (int)BSTArrayBase_AddUninitialized((__int64)(v1004), (__int64)(v1007), (int)((int)(v1006)), (int)((int)(v1005)));
        v1021 = (unsigned int)(v1012);
    }
    if (v1012 != (unsigned int)(-1)) {
        v1022 = (unsigned int)(v1021);
        v1023 = (__int64)(v1022 * (__int64)592);
        v1024 = (__int64)(v1023 + (__int64)*(__int64*)((char*)(v1002)));
        if (v1024 != (__int64)0) {
            v1025 = (unsigned int)((unsigned int)0);
            *(int*)((char*)(v1024)) = (int)((unsigned int)(v1025));
            *(int*)((char*)(v1024) + 4) = (int)((int)1065353216);
            *(__int64*)((char*)(v1024) + 8) = (__int64)((__int64)1065353216);
            v1026 = (__int64)((__int64)(*(__int64*)NiPoint2_ZERO));
            *(__int64*)((char*)(v1024) + 16) = (__int64)(v1026);
            *(__int64*)((char*)(v1024) + 568) = (__int64)(v1025);
            *(unsigned char*)((char*)(v1024) + 576) = (unsigned char)((unsigned char)1);
        }
    }
    v1027 = (unsigned int)(v1021);
    return (int)((int)(v1027));
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Add

// @f4 0x141d23800
namespace ns_BSTArray_AddUninitialized_CameraStateData {
// src: PC_PDB_2019 0x141d23800
namespace BSGraphics { struct CameraStateData { char data[0x250]; }; }

extern void* BSTArrayBase_IAllocatorFunctor_vftable[]; // ??_7IAllocatorFunctor@BSTArrayBase@@6B@

template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : kFunctor(apAllocator) {}
    ~FunctorScope() { *(void***)&kFunctor = BSTArrayBase_IAllocatorFunctor_vftable; }
    BSTArrayAllocatorFunctor<A> kFunctor;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int AddUninitialized()
    {
        FunctorScope<Allocator> kScope(this);
        return BSTArrayBase::AddUninitialized(kScope.kFunctor, capacity, sizeof(T));
    }
};

template unsigned int BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_AddUninitialized_CameraStateData

// @f4 0x141d23840
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Clear {
struct BSGraphics_CameraStateData;  // BSGraphics::CameraStateData

// BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>
struct BSGraphics_CameraStateDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSGraphics_CameraStateDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_Clear

// @f4 0x141d238e0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize {
// bool BSTArray<BSGraphics::CameraStateData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x141d238e0
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor() { functor.allocator = 0; }
};

struct Array
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize);
};

bool Array::BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize(uint32_t allocSize)
{
    Functor f(&allocator);
    return BSTArrayBase_SetAllocSize(&base, f.functor, allocator.capacity, allocSize, 0x250);
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x141d239d0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_begin

// @f4 0x141d239f0
namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_end {
uint64_t BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_end(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!(value1 != 0)) {
        *reinterpret_cast<uint64_t*>(arg2) = 0;
        return arg2;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2) = ((static_cast<uint64_t>(value1) * 0x250) + value2);
    return arg2;
}
}   // namespace ns_BSTArray_BSGraphics_CameraStateData_BSTArrayHeapAllocator_end

// @f4 0x142af6830
namespace ns_init_BSGraphics_bAsyncResourceCopies {
// src: placeholder name init_BSGraphics_bAsyncResourceCopies (dynamic initializer for 'bAsyncResourceCopies', PC_PDB_2019 0x142af6830)

extern SettingT<INISettingCollection> BSGraphics_bAsyncResourceCopies;
extern void atexit_BSGraphics_bAsyncResourceCopies();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_bAsyncResourceCopies);
    }
};

int init_BSGraphics_bAsyncResourceCopies()
{
    reinterpret_cast<SettingInit &>(BSGraphics_bAsyncResourceCopies).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bAsyncResourceCopies);
}
}   // namespace ns_init_BSGraphics_bAsyncResourceCopies

// @f4 0x142af68a0
namespace ns_init_BSGraphics_bBorderless {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bBorderless (dynamic initializer for 'bBorderless', PC_PDB_2019 0x142af68a0)

extern SettingT<INIPrefSettingCollection> BSGraphics_bBorderless;
extern void atexit_BSGraphics_bBorderless();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_bBorderless()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bBorderless);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bBorderless).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bBorderless);
}
}   // namespace ns_init_BSGraphics_bBorderless

// @f4 0x142af6910
namespace ns_init_BSGraphics_bEnableCameraCache {
// src: placeholder name init_BSGraphics_bEnableCameraCache (dynamic initializer for 'bEnableCameraCache', PC_PDB_2019 0x142af6910)

extern SettingT<INISettingCollection> BSGraphics_bEnableCameraCache;
extern void atexit_BSGraphics_bEnableCameraCache();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_bEnableCameraCache);
    }
};

int init_BSGraphics_bEnableCameraCache()
{
    reinterpret_cast<SettingInit &>(BSGraphics_bEnableCameraCache).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bEnableCameraCache);
}
}   // namespace ns_init_BSGraphics_bEnableCameraCache

// @f4 0x142af6980
namespace ns_init_BSGraphics_bFullScreen {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bFullScreen (dynamic initializer for 'bFullScreen', PC_PDB_2019 0x142af6980)

extern SettingT<INIPrefSettingCollection> BSGraphics_bFullScreen;
extern void atexit_BSGraphics_bFullScreen();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_bFullScreen()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bFullScreen);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bFullScreen).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bFullScreen);
}
}   // namespace ns_init_BSGraphics_bFullScreen

// @f4 0x142af69f0
namespace ns_init_BSGraphics_bMaximizeWindow {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bMaximizeWindow (dynamic initializer for 'bMaximizeWindow', PC_PDB_2019 0x142af69f0)

extern SettingT<INIPrefSettingCollection> BSGraphics_bMaximizeWindow;
extern void atexit_BSGraphics_bMaximizeWindow();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_bMaximizeWindow()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bMaximizeWindow);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bMaximizeWindow).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bMaximizeWindow);
}
}   // namespace ns_init_BSGraphics_bMaximizeWindow

// @f4 0x142af6a60
namespace ns_init_BSGraphics_bTopMostWindow {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_bTopMostWindow (dynamic initializer for 'bTopMostWindow', PC_PDB_2019 0x142af6a60)

extern SettingT<INIPrefSettingCollection> BSGraphics_bTopMostWindow;
extern void atexit_BSGraphics_bTopMostWindow();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_bTopMostWindow()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_bTopMostWindow);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_bTopMostWindow).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_bTopMostWindow);
}
}   // namespace ns_init_BSGraphics_bTopMostWindow

// @f4 0x142af6ad0
namespace ns_init_BSGraphics_gState {
struct GlobalObject;
extern GlobalObject BSGraphics_gState;
void BSGraphics_State_ctor(GlobalObject* object);
void atexit_BSGraphics_gState();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_BSGraphics_gState()
{
    BSGraphics_State_ctor(&BSGraphics_gState);
    return atexit_atonexit(atexit_BSGraphics_gState);
}
}   // namespace ns_init_BSGraphics_gState

// @f4 0x142af6af0
namespace ns_init_BSGraphics_iINIScreenHeight {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_iINIScreenHeight (dynamic initializer for 'iINIScreenHeight', PC_PDB_2019 0x142af6af0)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenHeight;
extern void atexit_BSGraphics_iINIScreenHeight();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_iINIScreenHeight()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenHeight);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenHeight).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenHeight);
}
}   // namespace ns_init_BSGraphics_iINIScreenHeight

// @f4 0x142af6b60
namespace ns_init_BSGraphics_iINIScreenPosX {
// src: placeholder name init_BSGraphics_iINIScreenPosX (dynamic initializer for 'iINIScreenPosX', PC_PDB_2019 0x142af6b60)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosX;
extern void atexit_BSGraphics_iINIScreenPosX();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenPosX);
    }
};

int init_BSGraphics_iINIScreenPosX()
{
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenPosX).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenPosX);
}
}   // namespace ns_init_BSGraphics_iINIScreenPosX

// @f4 0x142af6bd0
namespace ns_init_BSGraphics_iINIScreenPosY {
// src: placeholder name init_BSGraphics_iINIScreenPosY (dynamic initializer for 'iINIScreenPosY', PC_PDB_2019 0x142af6bd0)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosY;
extern void atexit_BSGraphics_iINIScreenPosY();

struct IniSettingAccess : SettingT<INISettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

struct SettingLifetime {
    ~SettingLifetime();   // Setting::~Setting
};

struct SettingInit : SettingLifetime {
    __forceinline SettingInit()
    {
        ContextScope scope(99);
        IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenPosY);
    }
};

int init_BSGraphics_iINIScreenPosY()
{
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenPosY).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenPosY);
}
}   // namespace ns_init_BSGraphics_iINIScreenPosY

// @f4 0x142af6c40
namespace ns_init_BSGraphics_iINIScreenWidth {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_iINIScreenWidth (dynamic initializer for 'iINIScreenWidth', PC_PDB_2019 0x142af6c40)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenWidth;
extern void atexit_BSGraphics_iINIScreenWidth();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_iINIScreenWidth()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iINIScreenWidth);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iINIScreenWidth).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iINIScreenWidth);
}
}   // namespace ns_init_BSGraphics_iINIScreenWidth

// @f4 0x142af6cb0
namespace ns_init_BSGraphics_iPresentInterval {
// Setting::~Setting (0x141c91ef0) runs when the initializer is unwound.
struct SettingLifetime
{
    ~SettingLifetime();
};

// src: placeholder name init_BSGraphics_iPresentInterval (dynamic initializer for 'iPresentInterval', PC_PDB_2019 0x142af6cb0)

extern SettingT<INIPrefSettingCollection> BSGraphics_iPresentInterval;
extern void atexit_BSGraphics_iPresentInterval();

struct IniSettingAccess : SettingT<INIPrefSettingCollection> {
    static void AddToCollection(Setting *setting)
    {
        InitCollection();
        pCollection->Add(setting);
    }
};

struct ContextScope {
    uint32_t previous;
    ContextScope(uint32_t value) : previous(etMemContextS) { etMemContextS = value; }
    ~ContextScope() { etMemContextS = previous; }
};

int init_BSGraphics_iPresentInterval()
{
    struct SettingInit : SettingLifetime
    {
        __forceinline SettingInit()
        {
            ContextScope scope(99);
            IniSettingAccess::AddToCollection(&BSGraphics_iPresentInterval);
        }
    };
    reinterpret_cast<SettingInit &>(BSGraphics_iPresentInterval).SettingInit::SettingInit();
    return atexit(atexit_BSGraphics_iPresentInterval);
}
}   // namespace ns_init_BSGraphics_iPresentInterval

// @f4 0x142bff330
namespace ns_atexit_BSGraphics_bAsyncResourceCopies {
// src: PC_PDB_2019 0x142bff330
// BSGraphics::`dynamic atexit destructor for 'bAsyncResourceCopies''
// Exit-time destructor of the async resource copy setting: re-points the object at its own vtable and removes it
// from the INI setting collection before the base Setting is destroyed.

extern SettingT<INISettingCollection> BSGraphics_bAsyncResourceCopies;

void atexit_BSGraphics_bAsyncResourceCopies()
{
    BSGraphics_bAsyncResourceCopies.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_bAsyncResourceCopies

// @f4 0x142bff380
namespace ns_atexit_BSGraphics_bBorderless {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bBorderless;

void atexit_BSGraphics_bBorderless()
{
    BSGraphics_bBorderless.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bBorderless

// @f4 0x142bff3d0
namespace ns_atexit_BSGraphics_bEnableCameraCache {
extern SettingT<INISettingCollection> BSGraphics_bEnableCameraCache;

// src: PC_PDB_2019 0x142bff3d0
void atexit_BSGraphics_bEnableCameraCache()
{
    BSGraphics_bEnableCameraCache.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_bEnableCameraCache

// @f4 0x142bff420
namespace ns_atexit_BSGraphics_bFullScreen {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bFullScreen;

void atexit_BSGraphics_bFullScreen()
{
    BSGraphics_bFullScreen.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bFullScreen

// @f4 0x142bff470
namespace ns_atexit_BSGraphics_bMaximizeWindow {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bMaximizeWindow;

void atexit_BSGraphics_bMaximizeWindow()
{
    BSGraphics_bMaximizeWindow.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bMaximizeWindow

// @f4 0x142bff4c0
namespace ns_atexit_BSGraphics_bTopMostWindow {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_bTopMostWindow;

void atexit_BSGraphics_bTopMostWindow()
{
    BSGraphics_bTopMostWindow.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_bTopMostWindow

// @f4 0x142bff510
namespace ns_atexit_BSGraphics_gState {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSGraphics_gState;
void BSGraphics_State_dtor(void *object);

void atexit_BSGraphics_gState() { BSGraphics_State_dtor(&BSGraphics_gState); }
}   // namespace ns_atexit_BSGraphics_gState

// @f4 0x142bff520
namespace ns_atexit_BSGraphics_iINIScreenHeight {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenHeight;

void atexit_BSGraphics_iINIScreenHeight()
{
    BSGraphics_iINIScreenHeight.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenHeight

// @f4 0x142bff570
namespace ns_atexit_BSGraphics_iINIScreenPosX {
// src: placeholder name atexit_BSGraphics_iINIScreenPosX (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff570)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosX;

void atexit_BSGraphics_iINIScreenPosX()
{
    BSGraphics_iINIScreenPosX.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenPosX

// @f4 0x142bff5c0
namespace ns_atexit_BSGraphics_iINIScreenPosY {
// src: placeholder name atexit_BSGraphics_iINIScreenPosY (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff5c0)

extern SettingT<INISettingCollection> BSGraphics_iINIScreenPosY;

void atexit_BSGraphics_iINIScreenPosY()
{
    BSGraphics_iINIScreenPosY.~SettingT();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenPosY

// @f4 0x142bff610
namespace ns_atexit_BSGraphics_iINIScreenWidth {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_iINIScreenWidth;

void atexit_BSGraphics_iINIScreenWidth()
{
    BSGraphics_iINIScreenWidth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_iINIScreenWidth

// @f4 0x142bff660
namespace ns_atexit_BSGraphics_iPresentInterval {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> BSGraphics_iPresentInterval;

void atexit_BSGraphics_iPresentInterval()
{
    BSGraphics_iPresentInterval.~SettingT<INIPrefSettingCollection>();
}
}   // namespace ns_atexit_BSGraphics_iPresentInterval
