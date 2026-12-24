// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <new>
#include "NiTransform.h"

// @f4 0x141d6d330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpBSWorld_activateBody {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdBaseDiscriminant;
struct hknpBroadPhaseIdDiscriminant;
typedef hkHandle<hkUint32, 0xffffffff, hknpBroadPhaseIdDiscriminant> hknpBroadPhaseId;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char m_data[0x10];
};

struct hknpBody
{
    char m_pad0[0x40];
    hkUint32 m_flags;
    char m_pad44[0x6c - 0x44];
    hknpBroadPhaseId m_broadPhaseId;
    char m_pad70[0x90 - 0x70];

    __forceinline bool isValid() const { return (m_flags & 3) != 0; }
    __forceinline bool isAddedToWorld() const { return m_broadPhaseId.value() + 1 != 0; }
};

struct ReadAccessGuard
{
    __forceinline ReadAccessGuard(hknpThreadSafetyCheck& c) : m_check(c) { m_check.acquireReadAccess(); }
    __forceinline ~ReadAccessGuard() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    void activateBody(hknpBodyId bodyId);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return bodyId.value() != 0x7fffffff && bodyId.value() < (hkUint32)m_bodies.getCapacity() &&
            m_bodies[bodyId.value()].isValid();
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId)
    {
        ReadAccessGuard guard(m_threadSafetyCheck);
        return isBodyValid(bodyId) && m_bodies[bodyId.value()].isAddedToWorld();
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    char m_pad6a0[0x6d0 - 0x6a0];
};

class hknpBSWorld : public hknpWorld
{
public:
    void activateBody(hknpBodyId aBodyId);
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);
};

// src: PC_PDB_2019 0x141d6d330
void hknpBSWorld::activateBody(hknpBodyId aBodyId)
{
    hkBool32 bAdded = isBodyAdded(aBodyId);
    if (bAdded)
        hknpWorld::activateBody(aBodyId);
    else
        deferActivationForPendingBody(aBodyId);
}
}   // namespace ns_hknpBSWorld_activateBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141d73bc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_lambda_298d2b16_operator_call {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace DirectX {
struct __declspec(align(16)) XMVECTORF32 {
  union {
    float f[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
struct __declspec(align(16)) XMVECTORI32 {
  union {
    int i[4];
    __m128 v;
  };
  operator __m128() const { return v; }
};
extern const XMVECTORF32 g_XMOne;
extern const XMVECTORF32 g_XMIdentityR3;
extern const XMVECTORI32 g_XMMask3;
} // namespace DirectX


static __forceinline __m128 TransformDirection(__m128 translation, __m128 x, __m128 y, __m128 z) {
    // Weight the rotation rows by the three translation components.
    translation = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0xaa), z),
                             _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(translation, translation, 0), x),
                                        _mm_mul_ps(_mm_shuffle_ps(translation, translation, 0x55), y)));
    return translation;
}

// Q14: Construct the inverse directly in the temporary used by the transform product.
struct InverseTransform : NiTransform {
    explicit InverseTransform(const NiTransform& source) {
        // The inverse starts with unit scale before the packed translation replaces it.
        m_fScale = 1.0f;
        __m128 x = _mm_load_ps(source.m_Rotate.m_pEntry[0].m_pt);
        __m128 y = _mm_load_ps(source.m_Rotate.m_pEntry[1].m_pt);
        __m128 z = _mm_load_ps(source.m_Rotate.m_pEntry[2].m_pt);
        __m128 w = DirectX::g_XMIdentityR3.v;
        const __m128 xy = _mm_shuffle_ps(x, y, 0x44);
        const __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        const __m128 zw = _mm_shuffle_ps(z, w, 0x44);
        __m128 translation = _mm_load_ps(&source.m_Translate.x);
        x = _mm_shuffle_ps(xy, zw, 0x88);
        y = _mm_shuffle_ps(xy, zw, 0xdd);
        const __m128 zwHigh = _mm_shuffle_ps(z, w, 0xee);
        z = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        __m128 scale = _mm_div_ps(DirectX::g_XMOne.v, _mm_shuffle_ps(translation, translation, 0xff));
        translation = _mm_sub_ps(_mm_setzero_ps(), translation);
        __m128 inv = _mm_mul_ps(TransformDirection(translation, x, y, z), scale);
        // Store the reciprocal scale in the W component.
        inv = _mm_shuffle_ps(inv, inv, 0x27);
        inv = _mm_move_ss(inv, scale);
        inv = _mm_shuffle_ps(inv, inv, 0x27);
        _mm_store_ps(m_Rotate.m_pEntry[0].m_pt, x);
        _mm_store_ps(m_Rotate.m_pEntry[1].m_pt, y);
        _mm_store_ps(m_Rotate.m_pEntry[2].m_pt, z);
        _mm_store_ps(&m_Translate.x, inv);
    }
};

struct hknpBodyId {
  unsigned int m_serialAndIndex;
  hknpBodyId() {}
};

namespace hknpActivationBehavior {
enum Enum { KEEP, ACTIVATE };
}

class hknpWorld {
public:
  void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                        hknpActivationBehavior::Enum activationBehavior);
};

class hknpBSWorld : public hknpWorld {};

class hknpApiCommand {
public:
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits;
  unsigned char m_primaryType;
  unsigned short m_secondaryType;

  __forceinline hknpApiCommand(unsigned short secondaryType,
                               unsigned short size)
      : m_sizePaddedTo16(size), m_filterBits(0), m_primaryType(1),
        m_secondaryType(secondaryType) {}
};

struct hknpSetBodyTransformCommand : hknpApiCommand {
  hknpBodyId m_bodyId;
  hknpActivationBehavior::Enum m_activationBehavior;
  hkTransformf m_transform;

  __forceinline hknpSetBodyTransformCommand(
      hknpBodyId bodyId, const hkTransformf &transform,
      hknpActivationBehavior::Enum activationBehavior)
      : hknpApiCommand(6, sizeof(hknpSetBodyTransformCommand)),
        m_bodyId(bodyId), m_activationBehavior(activationBehavior),
        m_transform(transform) {}
};

extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;

namespace DeferredPhysicsWorld {
void AddCommand(const hknpApiCommand &arNPCommand, hknpBSWorld *apPhysicsWorld);

static __forceinline void
SetBodyTransform(hknpBSWorld *apWorld, hknpBodyId aBodyId,
                 const hkTransformf &arTransform,
                 hknpActivationBehavior::Enum aeBehavior) {
  if (!hknpBSWorld_ShouldDeferCmds)
    apWorld->setBodyTransform(aBodyId, arTransform, aeBehavior);
  else
    AddCommand(hknpSetBodyTransformCommand(aBodyId, arTransform, aeBehavior),
               apWorld);
}
} // namespace DeferredPhysicsWorld

class NiCollisionObject;

class NiAVObject {
public:
  unsigned char pad_0000[0x70];
  NiTransform m_kWorld;
  unsigned char pad_00b0[0x50];
  NiCollisionObject *m_spCollisionObject;
  unsigned __int64 m_uFlags;

  void SetCollisionObject(NiCollisionObject *pkCollisionObject);

  __forceinline void SetBit(bool bValue, unsigned __int64 uMask) {
    m_uFlags = bValue ? (m_uFlags | uMask) : (m_uFlags & ~uMask);
  }
  void SetSelectiveUpdate(bool bValue) { SetBit(bValue, 0x2); }
  void SetSelectiveUpdateTransforms(bool bValue) { SetBit(bValue, 0x4); }
  void SetSelectiveUpdateRigid(bool bValue) { SetBit(bValue, 0x10); }
};

class NiCollisionObject : public NiObject {
public:
  virtual void vf40();
  virtual void vf41();
  virtual void vf42();
  virtual void vf43();
  NiAVObject *m_pkSceneObject;
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
  virtual void vf44();
  unsigned short m_uFlags;
};

class CFilter {
public:
  unsigned int uiFilter;
  CFilter() {}
  unsigned int GetSystemGroup() const { return uiFilter >> 16; }
  unsigned int GetCollisionLayer() const { return uiFilter & 0x7f; }
  void SetSystemGroup(unsigned int auiGroup) {
    uiFilter = (auiGroup << 16) | static_cast<unsigned short>(uiFilter);
  }
};

namespace hknpMotionPropertiesId {
enum Preset { STATIC, DYNAMIC, KEYFRAMED };
}

class hknpBody {
public:
  unsigned char pad_0000[0x40];
  unsigned int m_flags;
};

class bhkWorld {
public:
  unsigned char pad_0000[0x60];
  hknpBSWorld *spWorldNP;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
  virtual void CreateInstance(bhkWorld &arWorld);
  virtual void AddToWorld(bhkWorld &arWorld);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(CFilter auiFilterInfo);
  unsigned char pad_0020[0x10];

  hknpBodyId GetBodyId() const;
  hknpBody *AccessBody();
  void SetMotionType(hknpMotionPropertiesId::Preset aeType) const;
  CFilter GetCollisionFilterInfo() const;
  bool IsBodyStaticOrKeyframed() const;
  bool IsBodyConstrainedToWorld() const;
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {
public:
  bhkNPCollisionProxyObject(bhkNPCollisionObject &arColObj,
                            const NiTransform &arOffset);
  unsigned char pad_0020[0x50];
};

class bhkCollisionFilter {
public:
  unsigned char pad_0000[0x1c];
  unsigned int uiNextFreeSystemGroup;
  unsigned char pad_0020[0x80];
  unsigned int uiLayerSystemGroup[128];

  unsigned int GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (!uiNextFreeSystemGroup)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};

extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_53;
extern bool bhkWorld_bInitGroupDuringAdd;
extern const __m128 vBS2HkScaleSC_bhkWorld;

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, unsigned int N> class BSTObjectArena {
private:
  void *Reserve();

public:
  __forceinline void push_back(const T &arValue) {
    void *pSlot = Reserve();
    if (pSlot)
      new (pSlot) T(arValue);
  }
};

struct Closure {
  BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
      &arColObjs;
  bhkWorld *pWorld;
  unsigned int &uiSystemGroup;
  bool &bRootColObj;
  NiAVObject *&pRoot;
};

// The anonymous call operator receives its captures before the collision object.
// src: PC_PDB_2019 0x141d73bc0
int lambda_298d2b16_operator_call(Closure *self, bhkNPCollisionObject *apColObj) {
  self->arColObjs.push_back(apColObj);

  NiAVObject *pObject = apColObj->m_pkSceneObject;
  pObject->SetSelectiveUpdateRigid(false);
  pObject->SetSelectiveUpdate(true);
  pObject->SetSelectiveUpdateTransforms(true);
  apColObj->CreateInstance(*self->pWorld);

  hkTransformf worldTransfHk;
  worldTransfHk.getRotation().getColumn(0).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[0].m_pt),
      DirectX::g_XMMask3);
  worldTransfHk.getRotation().getColumn(1).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[1].m_pt),
      DirectX::g_XMMask3);
  worldTransfHk.getRotation().getColumn(2).m_quad = _mm_and_ps(
      _mm_load_ps(pObject->m_kWorld.m_Rotate.m_pEntry[2].m_pt),
      DirectX::g_XMMask3);
  __m128i kTranslation = _mm_or_si128(
      _mm_castps_si128(_mm_mul_ps(
          _mm_load_ps(&pObject->m_kWorld.m_Translate.x), vBS2HkScaleSC_bhkWorld)),
      _mm_castps_si128(DirectX::g_XMIdentityR3));
  worldTransfHk.getTranslation().m_quad =
      *reinterpret_cast<__m128 *>(&kTranslation);

  hknpBSWorld *pPhysicsWorld = self->pWorld->spWorldNP;
  DeferredPhysicsWorld::SetBodyTransform(
      pPhysicsWorld, apColObj->GetBodyId(), worldTransfHk,
      hknpActivationBehavior::ACTIVATE);

  hknpBody *pBody = apColObj->AccessBody();
  if (pBody && (pBody->m_flags & 0x10000)) {
    apColObj->SetMotionType(hknpMotionPropertiesId::KEYFRAMED);
    pBody->m_flags &= ~0x10000;
  }

  if (bhkWorld_bInitGroupDuringAdd) {
    CFilter colObjFilter = apColObj->GetCollisionFilterInfo();
    unsigned int uiGroup = colObjFilter.GetSystemGroup();
    if (!self->uiSystemGroup) {
      if (!uiGroup) {
        uiGroup = BSTSingletonSDMBase_pinstanceS_53
                      ->uiLayerSystemGroup[colObjFilter.GetCollisionLayer()];
        if (!uiGroup)
          uiGroup = BSTSingletonSDMBase_pinstanceS_53->GetNewSystemGroup();
        self->uiSystemGroup = uiGroup;
      } else {
        self->uiSystemGroup = uiGroup;
      }
    }
    colObjFilter.SetSystemGroup(self->uiSystemGroup);
    apColObj->SetCollisionFilterInfo(colObjFilter);
  }

  if (self->bRootColObj) {
    if (!apColObj->IsBodyStaticOrKeyframed() &&
        !apColObj->IsBodyConstrainedToWorld()) {
      if (self->pRoot->m_spCollisionObject != apColObj) {
        const NiTransform& world = apColObj->m_pkSceneObject->m_kWorld;
        NiTransform rootColOffset = InverseTransform(world) * self->pRoot->m_kWorld;
        bhkNPCollisionProxyObject *pProxy =
            new bhkNPCollisionProxyObject(*apColObj, rootColOffset);
        self->pRoot->SetCollisionObject(pProxy);
        pProxy->m_uFlags |= 0xc;
      } else {
        apColObj->m_uFlags |= 0xc;
      }
    }
    self->bRootColObj = false;
  }
  return 0;
}
}   // namespace ns_lambda_298d2b16_operator_call
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
