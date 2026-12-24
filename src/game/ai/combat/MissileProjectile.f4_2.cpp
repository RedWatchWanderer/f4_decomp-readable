// Functions of game/ai/combat/MissileProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x140fc3220
namespace ns_MissileProjectile_ctor_ProjectileLaunchData {
struct ObjectRefHandle {
  unsigned int value;
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
class ProjectileLaunchData;
class Projectile : public TESObjectREFR {
public:
  char projectileState[0x9c];
  ObjectRefHandle hDesiredTarget;
  char remainingState[0xc0];

public:
  Projectile(const ProjectileLaunchData &);
};

struct __declspec(align(16)) NiMatrix3 {
  float rows[3][4];
  NiMatrix3();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
inline NiMatrix3::NiMatrix3() {
  _mm_store_ps(rows[0], _mm_load_ps(NiMatrix3_IDENTITY.rows[0]));
  _mm_store_ps(rows[1], _mm_load_ps(NiMatrix3_IDENTITY.rows[1]));
  _mm_store_ps(rows[2], _mm_load_ps(NiMatrix3_IDENTITY.rows[2]));
}
extern const NiPoint3 NiPoint3_ZERO_2;
class BGSProjectile {
  char formState[0xc0];

public:
  unsigned int flags;
  bool GetFlag(unsigned int bit) const { return (flags >> bit) & 1; }
};
class Actor : public TESObjectREFR {
  char actorState[0x270];

public:
  ObjectRefHandle hCurrentCombatTarget;
};
class ProjectileLaunchData {
public:
  char originAndAngles[24];
  BGSProjectile *pProjectileBase;
  TESObjectREFR *pShooter;
  char sourceState[48];
  TESObjectREFR *pDesiredTarget;
};
struct TargetingSystem {
  char targetingState[0xc68];
  ObjectRefHandle hTarget;
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern TargetingSystem *pPlayer_2;
extern BGSProjectile *Projectile_GetProjectileBase(Projectile const *self);
extern bool Actor_IsInActiveCombat(Actor const *self);

template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
class bhkNPCollisionObject;
class MissileProjectile : public Projectile {
  NiMatrix3 DismemberedLimbRotation;
  NiPoint3 DismemberedLimbOffset;
  NiPointer<bhkNPCollisionObject> spModelCollision;
  unsigned int eImpactResult;
  bool bWaitingToInitialize3D, bDeferProcessImpale;

public:
  MissileProjectile(const ProjectileLaunchData &);
  virtual ~MissileProjectile();
};

// src: PC_PDB_2019 0x140fc3220
MissileProjectile::MissileProjectile(const ProjectileLaunchData &arLaunchData)
    : Projectile(arLaunchData), DismemberedLimbOffset(NiPoint3_ZERO_2),
      spModelCollision(), bWaitingToInitialize3D(false),
      bDeferProcessImpale(false) {
  cFormType = 0x42;
  eImpactResult =
      arLaunchData.pProjectileBase && arLaunchData.pProjectileBase->GetFlag(6)
          ? 2
          : 0;
  if (!arLaunchData.pDesiredTarget && arLaunchData.pShooter &&
      Projectile_GetProjectileBase(this)->GetFlag(13)) {
    Actor *actor = arLaunchData.pShooter->cFormType == 0x41
                       ? static_cast<Actor *>(arLaunchData.pShooter)
                       : 0;
    ObjectRefHandle target;
    if (arLaunchData.pShooter == TESObjectREFR_pPlayerRefr)
      target = pPlayer_2->hTarget;
    else if (actor && Actor_IsInActiveCombat(actor))
      target = actor->hCurrentCombatTarget;
    else
      return;
    hDesiredTarget = target;
  }
}
}   // namespace ns_MissileProjectile_ctor_ProjectileLaunchData
