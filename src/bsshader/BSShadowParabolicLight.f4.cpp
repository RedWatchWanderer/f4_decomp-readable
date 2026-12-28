// Functions of bsshader/BSShadowParabolicLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"

// @f4 0x1428da760
namespace ns_BSShadowParabolicLight_ctor {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned int BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(void *self);
namespace BSGraphics { class RenderTargetManager; }
extern BSGraphics::RenderTargetManager BSGraphics_gRenderTargetManager;
extern unsigned BSShadowLight_uiPrimaryResolution;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned category) : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() { etMemContextS = previous; }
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
  virtual void DeleteThis();
  volatile long refCount;
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&refCount);
    if (newRefCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *rhs) {
    if (ptr != rhs) {
      T *old = ptr;
      if (rhs)
        _InterlockedIncrement(&rhs->refCount);
      ptr = rhs;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return ptr; }
};

class NiFrustum {
public:
  float m_fLeft, m_fRight, m_fTop, m_fBottom, m_fNear, m_fFar;
  bool m_bOrtho;
  NiFrustum(bool abOrtho = false);
};

class NiCamera : public NiRefObject {
public:
  NiCamera();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 16, true);
  }
  void SetViewFrustum(const NiFrustum &kFrustum);
  char pad[0x184 - 0x10];
  struct Rect { float left, right, top, bottom; Rect(float l, float r, float t, float b) : left(l), right(r), top(t), bottom(b) {} } kPort;
  char tail[0x1a0 - 0x194];
};

enum BATCHRENDERER_CREATION_MODE { BCM_DEFAULT = 0x63 };
class BSShaderAccumulator : public NiRefObject {
public:
  BSShaderAccumulator(BATCHRENDERER_CREATION_MODE aeMode);
  char pad[0x560 - 0x10];
  unsigned field560;
  char pad2[0x580 - 0x564];
  unsigned field580;
  char tail[0x590 - 0x584];
};

class NiVisibleArray;
class BSPortalGraphEntry : public NiMemObject {
public:
  BSPortalGraphEntry();
  char pad[0x148];
};

class BSParabolicCullingProcess : public NiMemObject {
public:
  BSParabolicCullingProcess(NiVisibleArray *apVisibleSet = 0);
  char pad0[0x18];
  NiCamera *pCamera;
  char pad1[0x11e - 0x20];
  bool bFlag;
  char pad2[0x150 - 0x11f];
  BSPortalGraphEntry *pPortalGraphEntry;
  char tail[0x1e0 - 0x158];
};

struct NiRect {
  unsigned left, right, top, bottom;
};

struct ShadowMapData {
  float kProjection[4][4];
  NiPointer<NiCamera> spCamera;
  NiPointer<BSShaderAccumulator> spAccumulator;
  int iShadowMap, iShadowMapIndex;
  char kClipPlanes[0x70];
  float fUnitsPerTexel;
  int iUnitsPerTexel;
  NiRect kShadowMapRect;
  BSParabolicCullingProcess *pCullingProcess;
  bool bVisible, bClearRenderTarget, bResolveRenderTarget;
};

class BSShadowLight {
public:
  BSShadowLight();
  virtual void SetShadowMapCount(unsigned auiMapCount);
  char pad[0x140 - 8];
  BSParabolicCullingProcess *pCullingProcess;
  char pad1[0x190 - 0x148];
  unsigned uiShadowMapCount;
  ShadowMapData *pShadowMapData;
  ShadowMapData &Map(unsigned i) { return pShadowMapData[i]; }
};

class BSShadowParabolicLight : public BSShadowLight {
public:
  BSShadowParabolicLight(bool abOmni);
};

// src: PC_PDB_2019 0x1428da760
BSShadowParabolicLight::BSShadowParabolicLight(bool abOmni) {
  MemoryContext context(0x1b);
#ifdef __clang__
  // The partial base class omits virtual slots. The original calls this directly.
  BSShadowLight::SetShadowMapCount(abOmni ? 2 : 1);
#else
  SetShadowMapCount(abOmni ? 2 : 1);
#endif
  Map(0).spCamera = new NiCamera;
  Map(0).spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
  Map(0).spAccumulator->field560 = 0x11;
  unsigned size = BSShadowLight_uiPrimaryResolution;
  Map(0).kShadowMapRect.left = 0;
  Map(0).kShadowMapRect.right = size;
  Map(0).kShadowMapRect.bottom = 0;
  Map(0).kShadowMapRect.top = size;
  if (abOmni) {
    Map(0).bResolveRenderTarget = false;
    Map(1).kShadowMapRect.left = 0;
    Map(1).kShadowMapRect.right = size;
    Map(1).kShadowMapRect.bottom = 0;
    Map(1).kShadowMapRect.top = size;
    Map(0).iShadowMap = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
    Map(0).iShadowMapIndex = 0;
    Map(1).iShadowMap = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
    Map(1).iShadowMapIndex = 1;
    Map(1).spCamera = new NiCamera;
    Map(1).spAccumulator = new BSShaderAccumulator(BCM_DEFAULT);
    Map(1).spAccumulator->field560 = 0x11;
    Map(1).spAccumulator->field580 = 1;
    Map(1).bClearRenderTarget = false;
  } else {
    Map(0).iShadowMap = BSGraphics_RenderTargetManager_QShadowMapArrayDepthStencil(&BSGraphics_gRenderTargetManager);
    Map(0).iShadowMapIndex = 0;
  }
  for (unsigned i = 0; i < uiShadowMapCount; ++i) {
    float scale = 1.0f / (float)size;
    const NiRect &r = Map(i).kShadowMapRect;
    NiCamera::Rect port(0.0f, 0.0f, 0.0f, 0.0f);
    port.right = r.right * scale;
    port.bottom = r.bottom * scale;
    port.top = r.top * scale;
    Map(i).spCamera->kPort = port;
  }
  NiFrustum kfrustum(false);
  kfrustum.m_bOrtho = true;
  kfrustum.m_fLeft = -1.0f;
  kfrustum.m_fRight = 1.0f;
  kfrustum.m_fBottom = -1.0f;
  kfrustum.m_fTop = 1.0f;
  kfrustum.m_fNear = 0.0f;
  kfrustum.m_fFar = 1.0f;
  Map(0).spCamera->SetViewFrustum(kfrustum);
  BSPortalGraphEntry *pPortal = new BSPortalGraphEntry;
  BSParabolicCullingProcess *pProcess = new BSParabolicCullingProcess(0);
  Map(0).pCullingProcess = pProcess;
  Map(0).pCullingProcess->bFlag = true;
  Map(0).pCullingProcess->pCamera = Map(0).spCamera.ptr;
  Map(0).pCullingProcess->pPortalGraphEntry = pPortal;
  Map(0).pCullingProcess->bFlag = true;
  pCullingProcess = Map(0).pCullingProcess;
  if (abOmni) {
    Map(1).spCamera->SetViewFrustum(kfrustum);
    Map(1).pCullingProcess = Map(0).pCullingProcess;
  }
}
}   // namespace ns_BSShadowParabolicLight_ctor

// @f4 0x1428db460
namespace ns_BSShadowParabolicLight_Accumulate {
// src: PC_PDB_2019 0x1428db460

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const {
        return reinterpret_cast<const T*>(data)[index];
    }
    T& operator[](uint32_t index) {
        return reinterpret_cast<T*>(data)[index];
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* object = nullptr) {
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }
    NiPointer(const NiPointer& other) {
        T* object = other.m_pObject;
        if (object) {
            object->IncRefCount();
        }
        m_pObject = object;
    }
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiAVObject : public NiRefObject {
public:
    unsigned char pad_0010[0x100];
};

class NiCamera : public NiAVObject {
public:
    unsigned char pad_0110[0x30];
};

class NiAccumulator : public NiRefObject {
public:
};

class BSShaderAccumulator : public NiAccumulator {
public:
    void ClearDebugStats();
    unsigned char pad_0010[0x140];
    void* field_150;
};

class NiVisibleArray;

class BSCullingProcess {
public:
    void SetAccumulator(NiAccumulator* accumulator);

    void* vftable;
    unsigned char pad_0008[0x114];
    bool field_11c;
    bool field_11d;
    bool field_11e;
    bool field_11f;
    unsigned char pad_0120[0x30];
    void* field_150;
    unsigned int field_158;
    unsigned char pad_015c[0x2c];
    void* field_188;
    unsigned char pad_0190[0x18];
};

class BSParabolicCullingProcess : public BSCullingProcess {
public:
    BSParabolicCullingProcess(NiVisibleArray* visibleArray = nullptr);
    void SetCamera(NiCamera* camera, float radius, bool bUnknown);
    void SetBackAccumulator(NiAccumulator* accumulator);
    unsigned char pad_01a8[0x38];
};

class BSShaderUtil {
public:
    static void AccumulateScene(NiCamera* camera, NiAVObject* scene, BSCullingProcess& culler, bool bUnknown);
    static void AccumulateSceneArray(NiCamera* camera, const BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& objects, BSCullingProcess& culler, bool bUnknown);
};

class BSCullingGroup;

class BSLight : public NiRefObject {
public:
    unsigned char pad_0010[0xa8];
    struct LightData {
        unsigned char pad_0000[0x138];
        float fRadius;
    }* pLight;
    unsigned char pad_00c0[0x80];
    BSParabolicCullingProcess* pCullingProcess;
    unsigned char pad_0148[0x2b];
    bool field_173;
    unsigned char pad_0174[0x1c];
};

class BSShadowLight : public BSLight {
public:
    struct ShadowMapData {
        unsigned char pad_0000[0x40];
        NiPointer<NiCamera> spCamera;
        NiPointer<BSShaderAccumulator> spAccumulator;
        unsigned char pad_0050[0xa0];
    };

    unsigned int uiShadowMapCount;
    unsigned char pad_0194[0x4];
    BSTArray<ShadowMapData, BSTArrayHeapAllocator> aShadowMapData;
    unsigned char pad_01b0[0x8];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> aObjects;
    unsigned char pad_01d0[0x30];
};

class BSShadowParabolicLight : public BSShadowLight {
public:
    virtual void Accumulate(BSCullingGroup*);
};

struct SceneRootHolder {
    unsigned char pad_0000[0x128];
    struct Inner {
        unsigned char pad_0000[0x18];
        NiAVObject* pScene;
    }* pInner;
};

extern SceneRootHolder* BSShaderManager_St;
extern BSParabolicCullingProcess kpbculler;
extern unsigned int S19_BSShadowParabolicLight;
extern void __cdecl atexit_BSShadowParabolicLight_Accumulate_kpbculler();

void BSShadowParabolicLight::Accumulate(BSCullingGroup*) {
    aShadowMapData[0].spAccumulator->ClearDebugStats();
    if (uiShadowMapCount > 1) {
        aShadowMapData[1].spAccumulator->ClearDebugStats();
    }

    bool bHasObjects = aObjects.size != 0;
    NiPointer<BSShaderAccumulator> spAccumulator = aShadowMapData[0].spAccumulator;
    NiPointer<NiCamera> spCamera = aShadowMapData[0].spCamera;
    NiPointer<BSShaderAccumulator> spBackAccumulator = (uiShadowMapCount == 2) ? aShadowMapData[1].spAccumulator : NiPointer<BSShaderAccumulator>(nullptr);

    pCullingProcess->SetAccumulator(spAccumulator);
    if (spBackAccumulator) {
        pCullingProcess->SetBackAccumulator(spBackAccumulator);
    }

    if ((S19_BSShadowParabolicLight & 1) == 0) {
        S19_BSShadowParabolicLight |= 1;
        new (&kpbculler) BSParabolicCullingProcess(nullptr);
        atexit(atexit_BSShadowParabolicLight_Accumulate_kpbculler);
    }

    if (spAccumulator) {
        kpbculler.SetCamera(spCamera, pLight->fRadius, false);
        kpbculler.SetBackAccumulator(spBackAccumulator);
        kpbculler.SetAccumulator(spAccumulator);
        kpbculler.field_11e = true;
        kpbculler.field_158 = (field_173 != false) ? 4 : 3;
        kpbculler.field_188 = nullptr;
        kpbculler.field_11c = false;
        void* pCompoundFrustum = pCullingProcess ? pCullingProcess->field_150 : nullptr;
        kpbculler.field_150 = pCompoundFrustum;
        kpbculler.field_11f = false;
    }

    if (bHasObjects) {
        BSShaderUtil::AccumulateSceneArray(spCamera, aObjects, kpbculler, false);
    } else if (BSShaderManager_St->pInner->pScene) {
        BSShaderUtil::AccumulateScene(spCamera, BSShaderManager_St->pInner->pScene, kpbculler, false);
    }

    if (spAccumulator) {
        kpbculler.field_150 = nullptr;
    }
}
}   // namespace ns_BSShadowParabolicLight_Accumulate

// @f4 0x142c0bbd0
namespace ns_atexit_flocalShadowMapHalveEveryXUnit {
// src: PC_PDB_2019 0x142b50240: flocalShadowMapHalveEveryXUnit. One definition, two functions: its dynamic initializer 0x142b50240 and its atexit
// destructor 0x142c0bbd0.
SettingT<INIPrefSettingCollection> flocalShadowMapHalveEveryXUnit("flocalShadowMapHalveEveryXUnit:Display", 750.0f);
}   // namespace ns_atexit_flocalShadowMapHalveEveryXUnit
