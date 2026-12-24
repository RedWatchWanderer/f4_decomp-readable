// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <xmmintrin.h>

// @f4 0x1410b6080
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CheckStraightPathObstacles {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

template <class T>
class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

static __forceinline NiPointer<Actor> LookupActor(const ActorHandle &arHandle) {
  ActorHandle ahActor = arHandle;
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
  return spActor;
}

// A resolved handle: the reference the lookup took, and the raw pointer.
struct ActorHandlePointer {
  NiPointer<Actor> spActor;
  Actor *pActor;
  __forceinline ActorHandlePointer(const ActorHandle &arHandle) : spActor(LookupActor(arHandle)), pActor(spActor.m_pObject) {}
};

class ProcessLists {
public:
  unsigned char pad_0000[0x40];
  BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray; // 0x40

  unsigned int GetHighActorCount() const { return HighActorHandleArray.size; }
  const ActorHandle &GetHighActor(unsigned int auiIndex) const { return static_cast<const ActorHandle *>(HighActorHandleArray.data)[auiIndex]; }
};

struct ActorMethods {
  void *baseMethods[192];
  bool (*IsDead)(Actor *, bool);
};

extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern const unsigned char CombatMathUtilities_ShapeT_uiShapeType;

namespace CombatMathUtilities {
class Shape {
public:
  unsigned short usID;
  unsigned char ucType;
  unsigned char Flags;
  Shape(unsigned char aucType, unsigned char aucFlags) : usID(0), ucType(aucType), Flags(aucFlags) {}
  Shape(const Shape &arShape) { *reinterpret_cast<unsigned int *>(this) = *reinterpret_cast<const unsigned int *>(&arShape); }
};

class Sphere : public Shape {
public:
  NiPoint3 Center;
  float fRadius;
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, 0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
  NiPoint3 Origin;
  NiPoint3 Axis;
  float fLengthSquared;
  float fRadius;
  Capsule(const NiPoint3 &arOrigin, const NiPoint3 &arAxis, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, 0), Origin(arOrigin), Axis(arAxis), fRadius(afRadius) {
    fLengthSquared = Axis.x * Axis.x + Axis.y * Axis.y + Axis.z * Axis.z;
  }
};

template <class T>
class SweptShape : public Shape {
public:
  T mShape;
  NiPoint3 Translation;
  SweptShape(const T &arShape, const NiPoint3 &arTranslation)
      : Shape(CombatMathUtilities_ShapeT_uiShapeType, 2), mShape(arShape), Translation(arTranslation) {}
};

bool CalculateIntersection(const SweptShape<Sphere> &arSweptSphere1, const SweptShape<Sphere> &arSweptSphere2, float &arfIntersection);
}

extern bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere(const CombatMathUtilities::Capsule &arCapsule, const CombatMathUtilities::Sphere &arSphere);
extern float Actor_GetWidth(const Actor *apActor);
extern float TESObjectREFR_GetModelBoundSize(const TESObjectREFR *apRef);
extern float Actor_GetRadius(const Actor *apActor);

struct ObstacleClosure {
  CombatMathUtilities::SweptShape<CombatMathUtilities::Sphere> &movingSphere;
  float &fminIntersectionMult;
  bool &bresult;
  float &afMinDistance;
  float &fdistance;
};

struct ForEachClosure {
  unsigned int *peResult;
  const ObstacleClosure *pFunctor;
};

struct StaticAvoidNodeMap {
  unsigned int pad_0000;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned char pad_000c[0x28 - 0xc];
  bool empty() const { return uiCapacity - uiFree == 0; }
};

extern void BSTScatterTableBase_ForEachImpl_lambda_89419d57(const StaticAvoidNodeMap *apThis, const ForEachClosure &arFunctor);

struct BSSafeSleep {
  unsigned uiAttempts;
  BSSafeSleep() : uiAttempts(0) {}
  void Wait() {
    if (uiAttempts < 10000) {
      ++uiAttempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

// BSSpinLock::Lock as the game inlines it here (BSSpinLock.h declares it out of line).
static __forceinline void LockInline(BSSpinLock &arLock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&arLock.lockCount;
  if (arLock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    BSSafeSleep sleeper;
    while (_InterlockedCompareExchange(count, 1, 0))
      sleeper.Wait();
    arLock.owningThread = thread;
    _mm_mfence();
  }
}

class StaticAvoidNodeManager {
public:
  unsigned char pad_0000[0x20];
  StaticAvoidNodeMap Map;  // 0x20
  BSSpinLock Lock;         // 0x48

  __forceinline void ForEach(const ObstacleClosure &arFunctor) {
    unsigned int eresult = 1;
    if (!Map.empty()) {
      LockInline(Lock);
      ForEachClosure functor = {&eresult, &arFunctor};
      BSTScatterTableBase_ForEachImpl_lambda_89419d57(&Map, functor);
      Lock.Unlock();
    }
  }
};

extern StaticAvoidNodeManager *BSTSingletonSDMBase_pinstanceS_115;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_15;
extern Actor *pPlayer_2;
extern SettingT<GameSettingCollection> fCombatPathingStraightPathCheckDistance;
extern const __m128 DirectX_g_XMInfinity;
extern const float real_7f7fffff;
extern const float real_3f000000;

static __forceinline float GetLength3(const NiPoint3A &arVector) {
  __m128 v = _mm_load_ps(&arVector.x);
  __m128 vLengthSq = _mm_mul_ps(v, v);
  __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, _MM_SHUFFLE(1, 2, 1, 2));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vLengthSq = _mm_add_ss(vLengthSq, vTemp);
  vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
  __m128 vLength = _mm_sqrt_ps(vLengthSq);
  __m128 vMask = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
  return _mm_cvtss_f32(_mm_and_ps(vMask, vLength));
}

static __forceinline float Dot3(const NiPoint3A &arA, const NiPoint3A &arB) {
  __m128 vDot = _mm_mul_ps(_mm_load_ps(&arA.x), _mm_load_ps(&arB.x));
  __m128 vTemp = _mm_shuffle_ps(vDot, vDot, _MM_SHUFFLE(2, 1, 2, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(1, 1, 1, 1));
  vDot = _mm_add_ss(vDot, vTemp);
  return _mm_cvtss_f32(vDot);
}

static __forceinline NiPoint3 Scale3(const NiPoint3A &arVector, float afScale) {
  __declspec(align(16)) NiPoint3A result;
  _mm_store_ps(&result.x, _mm_mul_ps(_mm_set_ps1(afScale), _mm_load_ps(&arVector.x)));
  return result;
}

class CombatUtilities {
public:
  static void CalculateAnticipatedLocation(TESObjectREFR *apRef, float afTime, NiPoint3 &arLocation);
  static bool CheckStraightPathObstacles(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed, float afMinDistance);
};

// src: PC_PDB_2019 0x1410b6080
bool CombatUtilities::CheckStraightPathObstacles(TESObjectREFR *apRef, const NiPoint3 &arStartLocation, NiPoint3 &arEndLocation, float afSpeed, float afMinDistance) {
  using namespace CombatMathUtilities;

  bool bresult = true;
  Actor *pactor = apRef->cFormType == 65 ? static_cast<Actor *>(apRef) : 0;
  float fwidth = pactor ? Actor_GetWidth(pactor) * real_3f000000 : TESObjectREFR_GetModelBoundSize(apRef);

  __declspec(align(16)) NiPoint3A moveVector;
  *static_cast<NiPoint3 *>(&moveVector) = arEndLocation - arStartLocation;
  float fdistance = GetLength3(moveVector);
  float ftime = fdistance / afSpeed;
  ftime = ftime < 10.0f ? ftime : 10.0f;

  Sphere sphere(arStartLocation, fwidth);
  SweptShape<Sphere> movingSphere(sphere, moveVector);
  Capsule movementCapsule(arStartLocation, moveVector, fwidth + fCombatPathingStraightPathCheckDistance.uValue.f);
  float fminIntersectionMult = real_7f7fffff;

  ProcessLists *pprocessLists = BSTSingletonSDMBase_pinstanceS_15;
  for (unsigned int i = 0; i < pprocessLists->GetHighActorCount() + 1 && bresult; ++i) {
    NiPointer<Actor> spactor(i < pprocessLists->GetHighActorCount() ? ActorHandlePointer(pprocessLists->GetHighActor(i)).pActor : pPlayer_2);
    Actor *pother = spactor.m_pObject;
    if (pother && pother != apRef && !(*reinterpret_cast<ActorMethods **>(pother))->IsDead(pother, true)) {
      __declspec(align(16)) NiPoint3A actorVec;
      _mm_store_ps(&actorVec.x, _mm_sub_ps(_mm_load_ps(&pother->data.Location.x), _mm_load_ps(&apRef->data.Location.x)));
      if (Dot3(actorVec, moveVector) > 0.0f) {
        Sphere actorSphere(pother->data.Location, Actor_GetRadius(pother));
        if (CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere(movementCapsule, actorSphere)) {
          NiPoint3 anticipatedLocation;
          CalculateAnticipatedLocation(pother, ftime, anticipatedLocation);
          float fintersectionMult = -1.0f;
          SweptShape<Sphere> actorMovingSphere(actorSphere, anticipatedLocation - actorSphere.Center);
          if (CalculateIntersection(movingSphere, actorMovingSphere, fintersectionMult)) {
            fminIntersectionMult = fminIntersectionMult < fintersectionMult ? fminIntersectionMult : fintersectionMult;
            bresult = afMinDistance >= 0.0f && fintersectionMult * fdistance >= afMinDistance;
          }
        }
      }
    }
  }

  if (bresult) {
    ObstacleClosure functor = {movingSphere, fminIntersectionMult, bresult, afMinDistance, fdistance};
    BSTSingletonSDMBase_pinstanceS_115->ForEach(functor);
  }

  if (bresult && fminIntersectionMult < real_7f7fffff)
    arEndLocation = Scale3(moveVector, fminIntersectionMult) + arStartLocation;
  return bresult;
}
}   // namespace ns_CombatUtilities_CheckStraightPathObstacles
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
