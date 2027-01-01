// Functions of bsshader/BSShadowFrustumLight in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include <stddef.h>
#include <intrin.h>
#include <math.h>
#include "shared/NiFrustum.h"
#include "NiAVObject.h"
#include "shared/NiRect.h"
#include "types/BSGeometry.h"
#include "types/BSFadeNode.h"
#include "types/BSPortal.h"
#include "types/BSPortalGraph.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSLensFlareRenderData.h"
#include "types/NiNode.h"
#include "types/NiPlane.h"
#include "types/NiFrustumPlanes.h"

// @f4 0x1428d9280  bsshader/BSShadowFrustumLight.cpp:30
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSShadowFrustumLight_ctor {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// Saves the thread's memory context, sets a new one and puts the old one back at scope exit.
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) throw() : uiPrevious(etMemContextS) { etMemContextS = c; }
    ~MemoryContextScope() throw() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};

// src: RTTI
class NiCamera : public NiRefObject {
public:
    NiCamera() throw();  // Q14: Construction has no exception cleanup.
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0x10, true); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, true); }
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

class NiVisibleArray;
// src: RTTI
class BSPortalGraphEntry {
public:
    BSPortalGraphEntry() throw();  // Q14: Construction has no exception cleanup.
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

// src: RTTI
class BSCullingProcess {
public:
    BSCullingProcess(NiVisibleArray* apVisibleSet) throw();  // Q14: Construction has no exception cleanup.
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    const NiCamera* m_pkCamera;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint32_t : 32;
    uint16_t : 16;
    bool bIgnorePreprocess;
    uint8_t : 8;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    BSPortalGraphEntry* pPortalGraphEntry;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
};

namespace BSGraphics {
    // src: PC_PDB_2019 (only the member called here)
    class RenderTargetManager {
    public:
        unsigned int QShadowMapArrayDepthStencil() throw();
    };
}
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;

class NiLight;
class NiTexture;
class BSShaderAccumulator;




// src: PC_PDB_2019 BSLight (400 bytes)
class BSLight : public NiRefObject {
public:
    enum eShape { };

    virtual ~BSLight();
    void SetFrustumFOV(float afXFOV, float afYFOV, NiCamera* apCamera, float afNearClip, float afFarClip) throw();

    float fLODDimmer;                                  // +16
    float fLuminance;                                  // +20
    unsigned int usFrustumCull;                        // +24
    __declspec(align(16)) float kGoboProjection[4][4]; // +32 (DirectX::XMFLOAT4X4A)
    NiMatrix3 kShapeRotation;                          // +96
    NiPoint3A bPointPosition;                          // +144
    union {                                            // +160
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];                           // falloff power, cosine of the spot angle
    };
    NiPointer<NiLight> spLight;                        // +184
    void* lFadeNodeList[4];                            // +192 FadeNodeListT<NiPointer<BSFadeNode> > (32 bytes)
    BSSpinLock FadeNodeListLock;                       // +224
    void* kGeomListFence;                              // +232
    BSTArray<BSMultiBoundNode*, BSTArrayHeapAllocator> kMultiboundRooms;   // +240
    BSTArray<BSPortal*, BSTArrayHeapAllocator> kPortals;                   // +264
    BSTArray<NiNode*, BSTArrayHeapAllocator> kProcessedNodes;              // +288
    BSPortalGraph* pPortalGraph;                       // +312
    BSCullingProcess* pCullingProcess;                 // +320
    NiPointer<BSGeometry> spGeometry;                  // +328
    NiPointer<NiCamera> spCamera;                      // +336
    NiPointer<NiTexture> spGoboTexture;                // +344
    unsigned int uiAddFadeNodeLock;                    // +352
    unsigned int LensFlareLastFrame;
    unsigned int LensFlareFrameCount;
    unsigned int LensFlareIndex;
    bool bPointLight;                                  // +368
    bool bAmbientLight;
    bool bDynamicLight;
    bool bPortalStrict;
    bool bShowDebugTexture;
    bool bAffectLand;
    bool bAffectWater;
    bool bLODFade;
    bool bSpecular;
    bool bAttenuationOnly;
    bool bIgnoreRoughness;
    bool bIgnoreRim;
    bool bOccluded;
    bool bStencilVolume;
    bool bTemporary;
    eShape kShape;                                     // +384
    BSLensFlareRenderData* pLensFlare;                 // +392
};

// src: PC_PDB_2019 BSShadowLight (512 bytes)
class BSShadowLight : public BSLight {
public:
    // src: PC_PDB_2019 BSShadowLight::ShadowMapData (240 bytes)
    struct ShadowMapData {
        __declspec(align(16)) float kProjection[4][4]; // +0 (DirectX::XMFLOAT4X4A)
        NiPointer<NiCamera> spCamera;                  // +64
        NiPointer<BSShaderAccumulator> spAccumulator;  // +72
        int iShadowMap;                                // +80
        int iShadowMapIndex;                           // +84
        NiFrustumPlanes kClipPlanes;                   // +88
        float fUnitsPerTexel;                          // +200
        int iUnitsPerTexel;                            // +204
        NiRect<unsigned int> kShadowMapRect;           // +208
        BSCullingProcess* pCullingProcess;             // +224
        bool bVisible;                                 // +232
        bool bClearRenderTarget;
        bool bResolveRenderTarget;
    };

    BSShadowLight() throw();
    virtual ~BSShadowLight();
    virtual void SetShadowMapCount(unsigned int auiCount) throw();

    unsigned int uiShadowMapCount;                     // +400
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> lShadowMapData;          // +408
    unsigned int uiMaskIndex;                          // +432
    unsigned int uiAccumulationIndex;                  // +436
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kSceneAccumA;    // +440
    float fShadowBias;                                 // +464
    bool bVolumetricLight;                             // +468
    float fVolumetricLightIntensity;                   // +472
    bool bIsGodrayEmitter;                             // +476
    float fGodrayIntensity;                            // +480
    float fGodrayNearClipDistance;                     // +484
    unsigned int uiGodrayGridResolution;               // +488
    NiRect<unsigned int> kProjectedBoundingBox;        // +492
};

// src: PC_PDB_2019 BSShadowFrustumLight (528 bytes)
class BSShadowFrustumLight : public BSShadowLight {
public:
    BSShadowFrustumLight(float afXFOV, float afYFOV, float afFalloffPower, float afNearClip, float afFarClip) throw();
    virtual ~BSShadowFrustumLight();

    float fNearClip;                                   // +512
    float fFarClip;                                    // +516
    BSFadeNode* pFocusObject;                          // +520
};

static_assert(offsetof(BSLight, fSpotParam) == 160, "fSpotParam");
static_assert(offsetof(BSLight, pCullingProcess) == 320, "pCullingProcess");
static_assert(sizeof(BSLight) == 400, "BSLight");
static_assert(offsetof(BSShadowLight, lShadowMapData) == 408, "lShadowMapData");
static_assert(sizeof(BSShadowLight) == 512, "BSShadowLight");
static_assert(sizeof(BSShadowLight::ShadowMapData) == 240, "ShadowMapData");
static_assert(offsetof(BSShadowLight::ShadowMapData, iShadowMap) == 80, "iShadowMap");
static_assert(offsetof(BSShadowLight::ShadowMapData, pCullingProcess) == 224, "pCullingProcess");
static_assert(offsetof(BSShadowFrustumLight, pFocusObject) == 520, "pFocusObject");
static_assert(sizeof(BSShadowFrustumLight) == 528, "BSShadowFrustumLight");

// src: PC_PDB_2019 0x1428d9280
BSShadowFrustumLight::BSShadowFrustumLight(float afXFOV, float afYFOV, float afFalloffPower, float afNearClip, float afFarClip) throw()
{
    MemoryContextScope kScope(0x1b);
    BSShadowLight::SetShadowMapCount(1);
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->spCamera = new NiCamera;
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess = new BSCullingProcess(0);
    pCullingProcess = static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess;
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess->pPortalGraphEntry = new BSPortalGraphEntry;
    ShadowMapData* pShadowMaps = static_cast<ShadowMapData*>(lShadowMapData.QBuffer());
    pShadowMaps->pCullingProcess->m_pkCamera = pShadowMaps->spCamera;
    static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->pCullingProcess->bIgnorePreprocess = true;
    pShadowMaps = static_cast<ShadowMapData*>(lShadowMapData.QBuffer());
    pShadowMaps->iShadowMap = BSGraphics_gRenderTargetManager.QShadowMapArrayDepthStencil();
    float fFalloffPower = afFalloffPower < 1.0f ? 1.0f : afFalloffPower;
    // Q14: the second clamp is redundant; it is kept because it reproduces the original's
    // code shape (the clamped value is copied once more before the store).
    fSpotParam[0] = fFalloffPower < 1.0f ? 1.0f : fFalloffPower;
    fNearClip = afNearClip;
    fFarClip = afFarClip;
    SetFrustumFOV(afXFOV, afYFOV, static_cast<ShadowMapData*>(lShadowMapData.QBuffer())->spCamera, fNearClip, fFarClip);
    pFocusObject = 0;
}
}   // namespace ns_BSShadowFrustumLight_ctor
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1428d9e40  bsshader/BSShadowFrustumLight.cpp:76
namespace ns_BSShadowFrustumLight_UpdateCamerasI {
extern "C" float powf(float, float);

struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
struct NiPoint4 {
  float x, y, z, w;
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  NiPoint4 &operator=(const NiPoint4 &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
struct __declspec(align(16)) NiMatrix3 {
  NiPoint4 m_pEntry[3];
};
class NiVisibleArray;
class NiCamera;
class BSFadeNode;

extern unsigned BSShadowLight_uiPrimaryResolution;
extern float BSShadowLight_fFadeDistanceSquared;
extern float flocalShadowMapHalveEveryXUnit_uValue_str;
class ShadowSceneNode;
extern ShadowSceneNode *BSShaderManager_St;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment,
                           bool abAlignmentRequired) throw();
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};

class NiMemObject {
public:
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
  }
};

class NiRefObject : public NiMemObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void DecRefCount() throw() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer &operator=(T *rhs) throw() {
    if (m_pObject != rhs) {
      T *old = m_pObject;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      m_pObject = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
};

class NiCamera;
class BSFadeNode;
class NiUpdateData {
public:
  float fTime;
  NiCamera *pCamera;
  unsigned long long flags;
  unsigned FadeNodeDepth;
  NiUpdateData(float t, NiCamera *c, unsigned long long f)
      : fTime(t), pCamera(c), flags(f), FadeNodeDepth(0) {}
};
struct NiPoint3A;
struct NiTransform {
  NiPoint3A operator*(const NiPoint3 &p) const;
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiCamera {
public:
  char pad0[0x30];
  NiTransform m_kLocal;
  NiTransform m_kWorld;
  char pad1[0x160 - 0xb0];
  NiFrustum m_kViewFrustum;
  char pad2[0x184 - 0x17c];
  struct Rect {
    float m_left, m_right, m_top, m_bottom;
    Rect(float l, float r, float t, float b)
        : m_left(l), m_right(r), m_top(t), m_bottom(b) {}
  } m_kPort;
  float m_fLODAdjust;
};
class NiNode {
public:
  virtual void v0();
  virtual void DeleteThis();
  virtual void GetRTTI();
  virtual void v3();
  virtual void v4();
  virtual void IsSwitchNode();
  virtual BSFadeNode *AsFadeNode();
  char pad[0x108 - 8];
  unsigned long long m_uFlags;
  bool IsFadeNode() const { return (m_uFlags >> 14) & 1; }
};
class NiLight {
public:
  char pad0[0x28];
  NiNode *m_pkParent;
  char pad1[0x70 - 0x30];
  NiTransform m_kWorld;
  NiPoint3 m_kWorldBound_m_kCenter;
  float fBoundRadius;
  char pad3[0x108 - 0xc0];
  unsigned flags;
  char pad4[0x138 - 0x10c];
  float m_kSpec_r;
};
struct NiBound {
  NiPoint3 m_kCenter;
  union {
    float fRadius;
    int iRadius;
  };
};
struct FadeUpdateData {
  NiPoint3 Pos;
  float fFadeAdjust;
};
class BSFadeNode {
public:
  char pad[0x118];
  float fFadeAmount;
  char pad1[0x1a0 - 0x11c];
  float fCurrentFade;
};
extern void BSFadeNode_OnVisibleFrameOnly(BSFadeNode *self) throw();
extern bool BSFadeNode_UpdateFadeAmount(BSFadeNode *self, float afMaxAlpha,
                          const FadeUpdateData &arData);
extern void NiAVObject_Update(NiCamera *, NiUpdateData &) throw();
extern void NiCamera_SetViewFrustum(NiCamera *, const NiFrustum &) throw();
enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE) throw();
  char renderState[0x558 - 0x10];
  ShadowSceneNode *pActiveShadowSceneNode;
  unsigned eRenderMode;
  char tail[0x590 - 0x564];
};
struct NiRect {
  unsigned m_left, m_right, m_top, m_bottom;
};
struct ShadowMapData {
  float kProjection[4][4];
  NiCamera *spCamera;
  NiPointer<BSShaderAccumulator> spAccumulator;
  int iShadowMap, iShadowMapIndex;
  char kClipPlanes[0x70];
  float fUnitsPerTexel;
  int iUnitsPerTexel;
  NiRect kShadowMapRect;
  void *pCullingProcess;
  bool bVisible, bClearRenderTarget, bResolveRenderTarget;
};

struct BSGeometry {
  char geometryData[0x120];
  NiBound kModelBound;
};
class ShadowSceneNode {
public:
  char sceneState[0x300];
  NiPoint3 kEyePosition;
};
class BSShadowLight {
public:
  virtual void v0();
  virtual bool UpdateCamerasI(const NiCamera *apViewCamera) throw();
  char pad00[8];
  float fLODDimmer;
  char pad01[4];
  unsigned usFrustumCull;
  char pad0[0xb8 - 0x1c];
  NiLight *spLight;
  char pad1[0x148 - 0xc0];
  BSGeometry *spGeometry;
  char shadowState[0x172 - 0x150];
  bool bDynamicLight;
  char pad2[0x177 - 0x173];
  bool bLODFade;
  char pad3[0x190 - 0x178];
  unsigned uiShadowMapCount;
  ShadowMapData *lShadowMapData;
  char lightState[0x200 - 0x1a0];
  ShadowMapData &Map(unsigned i) { return lShadowMapData[i]; }
};

class BSShadowFrustumLight : public BSShadowLight {
protected:
  virtual bool UpdateCamerasI(const NiCamera *) throw();
  float fNearClip, fFarClip;
  BSFadeNode *pFocusObject;
};
extern bool BSLight_FrustumFrustumIntersection(BSShadowLight *, const NiCamera *,
                          NiCamera *) throw();
struct __declspec(align(16)) NiPoint3A {
  float x, y, z;
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3A operator*(float scale) const {
    NiPoint3A r;
    _mm_store_ps(&r.x, _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(scale)));
    return r;
  }
  NiPoint3A operator+(const NiPoint3A &p) const {
    NiPoint3A r;
    _mm_store_ps(&r.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&p.x)));
    return r;
  }
};
static inline NiPoint3A Rotate(const NiMatrix3 &rot, const NiPoint3 &p) {
  NiPoint3A r;
  r.x = p.x * rot.m_pEntry[0].x + p.y * rot.m_pEntry[1].x +
        p.z * rot.m_pEntry[2].x;
  r.y = p.x * rot.m_pEntry[0].y + p.y * rot.m_pEntry[1].y +
        p.z * rot.m_pEntry[2].y;
  r.z = p.x * rot.m_pEntry[0].z + p.y * rot.m_pEntry[1].z +
        p.z * rot.m_pEntry[2].z;
  return r;
}
inline NiPoint3A NiTransform::operator*(const NiPoint3 &p) const {
  return Rotate(m_Rotate, p) * m_fScale + NiPoint3A(m_Translate);
}
// src: PC_PDB_2019 0x1428d9e40
bool BSShadowFrustumLight::UpdateCamerasI(
    const NiCamera *apViewCamera) throw() {
  usFrustumCull = 0xff;
  if (!(spLight->flags & 1)) {
    NiCamera *pcamera = Map(0).spCamera;
    if (bDynamicLight) {
      pcamera->m_kLocal.m_Translate = spLight->m_kWorld.m_Translate;
      pcamera->m_kLocal.m_Rotate = spLight->m_kWorld.m_Rotate;
      NiFrustum kfrustum = pcamera->m_kViewFrustum;
      kfrustum.m_fFar = fFarClip > 0 ? fFarClip : spLight->m_kSpec_r;
      kfrustum.m_fNear = fNearClip;
      NiCamera_SetViewFrustum(pcamera, kfrustum);
    }
    if (!Map(0).spAccumulator.m_pObject) {
      MemoryContext context(0x1b);
      Map(0).spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
      Map(0).spAccumulator->eRenderMode = 15;
    }
    Map(0).spAccumulator->pActiveShadowSceneNode = BSShaderManager_St;
    unsigned uiMax = BSShadowLight_uiPrimaryResolution;
    NiBound lightbound;
    lightbound = spGeometry->kModelBound;
    NiTransform &transform = spLight->m_kWorld;
    NiPoint3A center = transform * lightbound.m_kCenter;
    NiPoint3 eye = BSShaderManager_St->kEyePosition;
    float dx = center.x - eye.x - apViewCamera->m_kWorld.m_Translate.x;
    float dy = center.y - eye.y - apViewCamera->m_kWorld.m_Translate.y;
    float dz = center.z - eye.z - apViewCamera->m_kWorld.m_Translate.z;
    float dist = (sqrtf(dx * dx + dy * dy + dz * dz) - lightbound.fRadius) /
                 flocalShadowMapHalveEveryXUnit_uValue_str;
    if (dist < 0)
      dist = 0;
    unsigned uiSize = (unsigned)((float)uiMax / powf(2.0f, dist));
    if (uiMax < uiSize)
      uiSize = uiMax;
    if (uiSize < 128)
      uiSize = 128;
    Map(0).kShadowMapRect.m_bottom = 0;
    Map(0).kShadowMapRect.m_right = uiSize;
    Map(0).kShadowMapRect.m_top = 0;
    Map(0).kShadowMapRect.m_top = uiSize;
    float ratio = (float)uiSize / (float)uiMax;
    float scale = ratio > 1.0f ? 1.0f : ratio;
    pcamera->m_kPort = NiCamera::Rect(0, scale, scale, 0);
    NiUpdateData kupdata(0, 0, 0);
    NiAVObject_Update(pcamera, kupdata);
    usFrustumCull = BSLight_FrustumFrustumIntersection(this, apViewCamera, pcamera) ? 0 : 0xff;
    float fnewLODdim = fLODDimmer;
    if (usFrustumCull != 0xff) {
      float x = center.x - apViewCamera->m_kWorld.m_Translate.x;
      float y = center.y - apViewCamera->m_kWorld.m_Translate.y;
      float z = center.z - apViewCamera->m_kWorld.m_Translate.z;
      if (!bLODFade ||
          (x * x + y * y + z * z - lightbound.fRadius * lightbound.fRadius) *
                  apViewCamera->m_fLODAdjust >=
              BSShadowLight_fFadeDistanceSquared) {
        fnewLODdim = 0;
        usFrustumCull = 0xff;
      } else {
        NiNode *parent = spLight->m_pkParent;
        if (parent && parent->IsFadeNode()) {
          BSFadeNode *pfadenode = parent->AsFadeNode();
          if (pfadenode) {
            if (usFrustumCull != 0xff)
              BSFadeNode_OnVisibleFrameOnly(pfadenode);
            FadeUpdateData udData;
            udData.Pos.x = apViewCamera->m_kWorld.m_Translate.x;
            udData.Pos.y = apViewCamera->m_kWorld.m_Translate.y;
            udData.Pos.z = apViewCamera->m_kWorld.m_Translate.z;
            udData.fFadeAdjust = apViewCamera->m_fLODAdjust;
            BSFadeNode_UpdateFadeAmount(pfadenode, pfadenode->fFadeAmount, udData);
            fnewLODdim = pfadenode->fCurrentFade;
          }
        }
      }
    }
    fLODDimmer = fnewLODdim;
  }
  return usFrustumCull != 0xff;
}
}   // namespace ns_BSShadowFrustumLight_UpdateCamerasI
