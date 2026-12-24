// Functions of bsshader/BSLight in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <algorithm>

// @f4 0x14285d000
namespace ns_BSLight_UpdateGoboProjection {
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
  NiMatrix3 Copy() const { return *this; }
};
struct NiTransform {
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
};
class NiFrustum {
public:
  float left, right, top, bottom, nearClip, farClip;
  bool orthographic;
  void NiFrustum_ctor_bool(bool);
  NiFrustum() { NiFrustum_ctor_bool(false); }
};
class NiSceneObject {
public:
  virtual ~NiSceneObject();
  virtual void DeleteThis();
  long references;
  char localTransform[0x64];
  NiTransform world;
};
class NiLight : public NiSceneObject {};
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
class NiCamera : public NiSceneObject {
public:
  char cameraData[0xb0];
  NiFrustum frustum;
  char cameraState[0x24];
  NiCamera() throw();
  void SetViewFrustum(const NiFrustum &);
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),size,16,true);
  }
};
template<class T> struct NiPointer {
  T *ptr;
  T *operator->() const { return ptr; }
  void operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p) _InterlockedIncrement(&p->references);
      ptr = p;
      if (old) { long count = _InterlockedDecrement(&old->references); if (!count) old->DeleteThis(); }
    }
  }
};
namespace DirectX { struct __declspec(align(16)) XMFLOAT4X4A { float m[4][4]; }; }
class BSLight {
public:
  char lightState[0x20];
  DirectX::XMFLOAT4X4A kGoboProjection;
  NiMatrix3 kShapeRotation;
  char bPointPosition[16];
  float fSpotParam[2];
  char lightBounds[0x10];
  NiPointer<NiLight> spLight;
  char geometryState[0x90];
  NiPointer<NiCamera> spCamera;
  char projectionState[0x28];
  unsigned kShape;
  void SetFrustumFOV(float,float,NiCamera *,float,float);
  void ComputeProjection(DirectX::XMFLOAT4X4A &,const NiCamera *,const NiFrustum &,bool) const;
  void UpdateGoboProjection();
};
// src: PC_PDB_2019 0x14285d000
void BSLight::UpdateGoboProjection() {
  bool spot = kShape == 6;
  if (!spCamera.ptr) {
    spCamera = new NiCamera;
    if (spot) {
      float cosine = fSpotParam[1];
      float angle = (cosine > -1.0f ? (cosine < 1.0f ? acosf(cosine) : 0.0f) : 3.14159265f) * 2.0f;
      SetFrustumFOV(angle, angle, spCamera.ptr, 1.0f, 256.0f);
    } else {
      NiFrustum kfrustum;
      kfrustum.orthographic = true;
      kfrustum.left = -1; kfrustum.right = 1;
      kfrustum.bottom = -1; kfrustum.top = 1;
      kfrustum.nearClip = 0; kfrustum.farClip = 1;
      spCamera->SetViewFrustum(kfrustum);
    }
  }
  if (spot) {
    spCamera->world.translate = spLight->world.translate;
    spCamera->world.rotate = spLight->world.rotate;
  } else {
    spCamera->world.translate = spLight->world.translate;
    NiMatrix3 rotation = spLight->world.rotate.Copy();
    spCamera->world.rotate = rotation;
  }
  ComputeProjection(kGoboProjection, spCamera.ptr, spCamera->frustum, !spot);
}
}   // namespace ns_BSLight_UpdateGoboProjection

// @f4 0x14285d360
namespace ns_BSLight_CreateConeGeometry {
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long references;
};
class NiBound {
public:
  NiPoint3 kCenter;
  float fRadius;
};
struct NiColor {
  float r, g, b;
};
class __declspec(align(16)) NiLight : public NiAVObject {
public:
  char objectData[0x120 - 0x10];
  NiColor kAmb, kDiff, kSpec;
  float fDimmer;
  char reserved[8];
  NiBound ModelBound;
};
class BSGeometry : public NiAVObject {
public:
  char objectData[0x120 - 0x10];
  NiBound kModelBound;
};
class NiColorA {
public:
  float r, g, b, a;
};
class BSShaderUtil {
public:
  static BSGeometry *GenerateCone(float afRadiusNear, float afRadiusFar, float afLength,
                                  unsigned short aiSegments, NiColorA akConeColor,
                                  bool abWireframe);
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~NiPointer() {
    if (ptr) {
      long count = _InterlockedDecrement(&ptr->references);
      if (!count)
        ptr->DeleteThis();
    }
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        _InterlockedIncrement(&p->references);
      ptr = p;
      if (old) {
        long count = _InterlockedDecrement(&old->references);
        if (!count)
          old->DeleteThis();
      }
    }
  }
};
// Q14: the game's temporary smart pointer copy, spelled out so it lives in a register.
inline bool IsNull(BSGeometry *p) {
  if (p)
    _InterlockedIncrement(&p->references);
  bool bNull = p == 0;
  if (p) {
    long count = _InterlockedDecrement(&p->references);
    if (!count)
      p->DeleteThis();
  }
  return bNull;
}
extern float DEG_TO_RAD_BSLight;
extern const NiColorA NiColorA_WHITE;
class BSLight {
public:
  char lightState[0xa4];
  float fSpotCosine;
  char lightBounds[0xb8 - 0xa8];
  NiPointer<NiLight> spLight;
  char geometryState[0x148 - 0xc0];
  NiPointer<BSGeometry> spGeometry;
  __forceinline NiPointer<BSGeometry> GetGeometry() const { return spGeometry; }
  void CreateConeGeometry();
};
// src: PC_PDB_2019 0x14285d360
void BSLight::CreateConeGeometry() {
  if (IsNull(spGeometry.ptr)) {
    float fCosine = fSpotCosine;
    float fAngle = fCosine > -1.0f ? (!(fCosine >= 1.0f) ? acosf(fCosine) : 0.0f) : 3.14159265f;
    float fHalf = fAngle * 2.0f * 0.5f;
    float fMax = DEG_TO_RAD_BSLight * 160.0f;
    float fMin = fMax < fHalf ? fMax : fHalf;
    float fClamped = DEG_TO_RAD_BSLight > fMin ? DEG_TO_RAD_BSLight : fMin;
    float fTan = tanf(fClamped);
    float fLength = spLight->kSpec.r;
    float fRadiusNear = sqrtf(fTan * fTan * 2.0f) * 1.22077f;
    float fRadiusFar = fRadiusNear * fLength;
    spGeometry = BSShaderUtil::GenerateCone(fRadiusNear, fRadiusFar, fLength, 18,
                                            NiColorA_WHITE, false);
    NiBound &rSource = spGeometry->kModelBound;
    NiBound &rDest = spLight->ModelBound;
    float fBoundRadius = rSource.fRadius;
    rDest.kCenter = rSource.kCenter;
    rDest.fRadius = fBoundRadius;
  }
}
}   // namespace ns_BSLight_CreateConeGeometry

// @f4 0x14285d4f0
namespace ns_BSLight_ParseObjectAddRadiusRec {
// src: PC_PDB_2019 0x14285d4f0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and virtual
// slots of the stand-in types; untouched ranges are gaps named by their offset; the stand-ins' virtual lists are
// partial: only the slots this function and its helpers reach are declared)

class BSFadeNode;
class BSGeometry;
class BSMultiBoundRoom;
class NiCamera;
class NiLight;
class NiNode;
class NiSwitchNode;
class BSCullingProcess;
class BSPortalGraphEntry;
class BSCompoundFrustum;
class BSLight;

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignments, the conversion and the
// dereference, Acquire and Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject) apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject) apObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PDB 1.10.155 (members, the size, 0xc)
class NiColor
{
public:
    float r;
    float g;
    float b;
};

// src: PDB 1.10.155 (members, the size, 0x10)
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

// src: PDB 1.10.155 (members, the size, 0x10)
class NiBound
{
public:
    const NiBound& operator=(const NiBound& aRhs)
    {
        m_kCenter = aRhs.m_kCenter;
        m_fRadius = aRhs.m_fRadius;
        return *this;
    }

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

// src: PDB 1.10.155 (members, the size, 0x10)
class NiRTTI
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PDB 1.10.155 (virtual slots 0 and 2 to 6, the overload pair in descending slot order, the size, 0x10)
class NiObject : public NiRefObject
{
public:
    virtual ~NiObject();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

// src: PDB 1.10.155 (base, virtual slots 0 and 2 to 6, members at their offsets, the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    uint8_t unknown010[0x18];
};

// src: PDB 1.10.155 (the flags template: its member and GetBit, and its parameter)
template <class T, class TOwner>
class NiTFlags
{
public:
    bool GetBit(T aMask) const { return (Flags & aMask) != 0; }

    T Flags;
};

// src: PDB 1.10.155 (base, virtual slots 0 and 2 to 6, members at their offsets, the mask members the code
// uses, the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    static const unsigned __int64 APP_CULLED_MASK = 0x1;
    static const unsigned __int64 ALWAYS_DRAW = 0x800;
    static const unsigned __int64 TOP_FADENODE = 0x4000;
    static const unsigned __int64 ACCUMULATED = 0x40000000000ULL;

    uint8_t unknown028[0x88];
    NiBound m_kWorldBound;
    uint8_t unknown0c0[0x48];
    NiTFlags<unsigned __int64, NiAVObject> m_uFlags;
    uint8_t unknown110[0x10];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x170)
class NiLight : public NiAVObject
{
public:
    NiColor m_kAmb;
    NiColor m_kDiff;
    NiColor m_kSpec;
    float m_fDimmer;
    uint8_t unknown148[0x8];
    NiBound ModelBound;
    uint8_t unknown160[0x10];
};

// src: PDB 1.10.155 (base, member at its offset, the size, 0x160)
class BSGeometry : public NiAVObject
{
public:
    NiBound kModelBound;
    uint8_t unknown130[0x30];
};

// src: PDB 1.10.155 (the array interface template: its layout)
template <class TOwner>
class NiTNewInterface
{
};

// src: PDB 1.10.155 (base, members at their offsets, GetSize and GetEffectiveSize, the size, 0x18)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    unsigned int GetEffectiveSize() const { return m_usESize; }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (base, the size, 0x18)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, members at their offsets, GetAt and GetChildCount and their parameters, the size, 0x140)
class NiNode : public NiAVObject
{
public:
    NiAVObject* GetAt(unsigned int i) const { return m_kChildren.m_pBase[i]; }
    unsigned int GetChildCount() const { return m_kChildren.GetEffectiveSize(); }

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint8_t unknown138[0x8];
};

// src: PC_PDB_2019 0x141cbc2b0 (the method and its parameter)
class BSPortalGraphEntry : public NiRefObject
{
public:
    uint8_t unknown010[0x138];

    friend class BSLight;

protected:
    BSCompoundFrustum* GetVisibilityFromMap(const void* apSpace) const;
};

// src: PDB 1.10.155 (member at its offset, the size, 0x1a0)
class BSCullingProcess
{
public:
    uint8_t unknown000[0x150];
    BSPortalGraphEntry* pPortalGraphEntry;
    uint8_t unknown158[0x48];
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0x190)
class BSLight : public NiRefObject
{
public:
    uint8_t unknown010[0x90];
    union
    {
        float fCenterAndHalfExtents[6];
        float fRadius;
        float fSpotParam[2];
    };
    NiPointer<NiLight> spLight;
    uint8_t unknown0c0[0x88];
    NiPointer<BSGeometry> spGeometry;
    uint8_t unknown150[0x20];
    uint8_t unknown170[0x3];
    bool bPortalStrict;
    uint8_t unknown174[0x1c];

    bool BoundWithinLightRadius(const NiBound& apBound, NiLight* apLight, float afRadiusScale) const;
    void AddFadeNode(BSFadeNode* apFadeNode);

protected:
    void ParseObjectAddRadiusRec(NiAVObject* apObject, BSCullingProcess* apCullingProcess, bool abActiveOnly);
};

// src: PDB 1.10.155 (BSMultiBoundRoom::ms_RTTI)
extern const NiRTTI BSMultiBoundRoom_ms_RTTI;
// src: PDB 1.10.155 (BSPortalSharedNode::ms_RTTI)
extern const NiRTTI BSPortalSharedNode_ms_RTTI;
extern float real_3f800000;

// src: PC_PDB_2019 0x14285d4f0
void BSLight::ParseObjectAddRadiusRec(NiAVObject* apObject, BSCullingProcess* apCullingProcess, bool abActiveOnly)
{
    if (!apObject->m_uFlags.GetBit(NiAVObject::ALWAYS_DRAW))
    {
        if (!BoundWithinLightRadius(apObject->m_kWorldBound, spLight, real_3f800000))
            return;
    }

    NiNode* pkNode = apObject->IsNode();
    if (!pkNode)
        return;

    if (apCullingProcess && bPortalStrict)
    {
        if (pkNode->GetRTTI() == &BSMultiBoundRoom_ms_RTTI)
        {
            BSPortalGraphEntry* pkPortalEntry = apCullingProcess->pPortalGraphEntry; // Q14: the culling process's portal entry, kept for the bytes (the PDB lists no such local); 409 B with it, 413 B without
            if (pkPortalEntry->GetVisibilityFromMap(pkNode))
            {
                // Visible: fall through to the fade-node handling below.
            }
            else
            {
                return;
            }
        }
        else if (pkNode->GetRTTI() == &BSPortalSharedNode_ms_RTTI)
        {
            BSPortalGraphEntry* pkPortalEntry = apCullingProcess->pPortalGraphEntry; // Q14: the culling process's portal entry, kept for the bytes (the PDB lists no such local); 409 B with it, 413 B without
            if (!pkPortalEntry->GetVisibilityFromMap(pkNode))
                return;
        }
    }

    unsigned int uiIndex = 0;

    if (pkNode->m_uFlags.GetBit(NiAVObject::TOP_FADENODE))
    {
        BSFadeNode* pkFadeNode = pkNode->IsFadeNode();
        if (pkFadeNode)
        {
            AddFadeNode(pkFadeNode);
            return;
        }
    }

    for (; uiIndex < pkNode->m_kChildren.GetSize(); ++uiIndex)
    {
        NiAVObject* pkChild = pkNode->GetAt(uiIndex);
        if (!pkChild)
            continue;

        NiTFlags<unsigned __int64, NiAVObject> kChildFlags = pkChild->m_uFlags; // Q14: the child's flags, kept for the bytes (the PDB lists no such local); 409 B with it, 410 B without
        if (!kChildFlags.GetBit(NiAVObject::ALWAYS_DRAW) && 0.0f == pkChild->m_kWorldBound.m_fRadius)
            continue;

        if (kChildFlags.GetBit(NiAVObject::APP_CULLED_MASK))
            continue;

        if (abActiveOnly && !kChildFlags.GetBit(NiAVObject::ACCUMULATED) &&
            !kChildFlags.GetBit(NiAVObject::ALWAYS_DRAW))
            continue;

        ParseObjectAddRadiusRec(pkChild, apCullingProcess, abActiveOnly);
    }
}
}   // namespace ns_BSLight_ParseObjectAddRadiusRec
