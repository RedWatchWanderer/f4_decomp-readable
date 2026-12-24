// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140fcada0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_Projectile_SetOriginAndDirection {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// Kit gap: NiPoint3A.h lacks __declspec(align(16)); PointA is our aligned stand-in.
class __declspec(align(16)) PointA : public NiPoint3 {
public:
  PointA() {}
  PointA(const NiPoint3 &p) : NiPoint3(p) {}
  PointA(const PointA &p) { _mm_store_ps(&x, p.vector()); }
  PointA operator-(const PointA &p) const {
    return PointA(_mm_sub_ps(vector(), p.vector()));
  }
  PointA operator*(float n) const {
    return PointA(_mm_mul_ps(_mm_set1_ps(n), vector()));
  }
  PointA(__m128 v) { _mm_store_ps(&x, v); }
  __m128 vector() const { return _mm_load_ps(&x); }
};
class NiMatrix3 {
public:
  PointA right, forward, up;
};
class NiAVObject : public NiRefObject {
public:
  char nodeData[0x60];
  NiMatrix3 rotate;
  PointA translate;
};
class NiNode : public NiAVObject {};
class BGSEquipIndex {
public:
  unsigned index;
};
class AIProcess;
class CombatController;
class TESObjectREFR;
struct ActorMethods {
  void *formVirtuals[139];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
  NiAVObject *(*getCurrent3D)(TESObjectREFR *);
  void *sceneMethod;
  bool (*isThirdPerson)(TESObjectREFR *);
  void *referenceVirtuals[18];
  void *(*getBiped)(TESObjectREFR *, bool);
  void *bipedMethod;
  void *(*getCurrentBiped)(TESObjectREFR *);
  void *actorVirtuals[35];
  float (*getHeading)(TESObjectREFR *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  // TESForm.h declares the virtual table only up to slot 73; the later
  // reference and actor slots this function calls are read from ActorMethods.
  ActorMethods *Virtuals() const {
    return *reinterpret_cast<ActorMethods *const *>(this);
  }
  char refState[0x90];
  PointA angle, location;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool
  GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                  NiPointer<T> &spSmartPointerOut) {
    return BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, spSmartPointerOut);
  }
};

// The lookup stays out of line; its body is visible so the caller keeps the
// looked-up pointer in a register, as the game does (library L0582).
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return static_cast<TESObjectREFR *>(spSmartPointerOut) != 0;
}

class Actor : public TESObjectREFR {
public:
  char actorState[0x220];
  AIProcess *currentProcess;
  char combatState[0x20];
  CombatController *combatController;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0x3f0];
  NiPoint3 bulletAutoAim;
  char controlState[0x6d2];
  unsigned char playerFlags;
};
class TESObjectWEAP {
public:
  char formState[0x14];
  unsigned formID;
  char instanceData[0x290];
  unsigned flags;
  char weaponData[0x23];
  unsigned char type;
};
class BGSProjectile {
public:
  char formState[0xc0];
  unsigned flags;
  float gravity, speed;
};
class ProjectileLaunchData {
public:
  NiPoint3 origin, contactNormal;
  BGSProjectile *projectileBase;
  TESObjectREFR *shooter;
  CombatController *shooterCombatController;
  TESObjectWEAP *fromWeapon;
  void *instanceData;
  void *fromAmmo;
  BGSEquipIndex equipIndex;
  float zAngle, xAngle;
};
class VATS {
public:
  char selectionData[0x40];
  unsigned mode;
};
class TESCamera;
class PlayerCamera;
extern Actor *TESObjectREFR_pPlayerRefr;
extern NiPointer<PlayerCharacter> pPlayer;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern VATS *BSTSingletonSDMBase_pinstanceS_57;
extern const NiPoint3 NiTransform_PlayerAdjust;
// Q14: 3-float ctor loads z,y,x right-to-left and operator-= subtracts x,y,z left-to-right (our helper name)
static __forceinline NiPoint3 SubPoint(const NiPoint3 &a, const NiPoint3 &b) {
  NiPoint3 r(a.x, a.y, a.z);
  r -= b;
  return r;
}
class Projectile {
public:
  static bool SetOriginAndDirection(ProjectileLaunchData &);
};
extern class NiAVObject *Actor_GetFireNode(Actor const *self,
                                       class BGSEquipIndex aEquipIndex);
extern class NiNode *AIProcess_GetWeaponBone(AIProcess *self, class Actor const &arActor,
                                   void *aspBiped,
                                   class BGSEquipIndex aEquipIndex);
extern class NiAVObject *TESObjectWEAP_GetFireNode(TESObjectWEAP const *self,
                                       class NiAVObject *apObject,
                                       class NiAVObject *apWeaponBone,
                                       bool abActorShooter);
extern bool PlayerCamera_GetCameraPosition(PlayerCamera *self, class NiPoint3 &arPosition,
                          bool abAddPlayerPos);
extern void VATS_SetProjectileLaunchData(VATS *self, class ProjectileLaunchData &arLaunchData,
                          class NiAVObject *apFireObject);
extern bool Actor_GetCurrentFireLocation(Actor const *self, class BGSEquipIndex aEquipIndex,
                          class NiPoint3 &arFireLocation);
extern float Actor_GetLooking(Actor const *self);
extern bool PlayerCamera_QFreeRotationMode(PlayerCamera const *self);
extern bool TESCamera_GetCameraRoot(TESCamera *self, void *aspRoot);
extern void CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(class NiPoint3 const &arVector,
                          float &arfHorizontalAngle,
                          float &arfVerticalAngle);
extern bool Actor_IsInActiveCombat(Actor const *self);
extern bool Actor_IsFleeing(Actor *self);
extern bool CombatController_GetAimLocation(CombatController const *self, unsigned int auiOwnerID,
                          class NiPoint3 &arAimLocation);
extern bool NiMatrix3_ToEulerAnglesZXY(NiMatrix3 const *self, float &rfZAngle,
                          float &rfXAngle, float &rfYAngle);
extern class NiPoint3 CombatUtilities_GetProjectedPointForTarget_NiPoint3_TESObjectREFR_float_float_ACTOR_LOS_LOCATION_bool(class NiPoint3 aStartLocation,
                                    class TESObjectREFR *apTarget,
                                    float afProjectileSpeed,
                                    float afProjectileGravity,
                                    int aeLOSLocation, bool abHighArc);
extern class NiPoint3 CombatUtilities_GetTargetAttackLocation(class TESObjectREFR *apTarget,
                                    int aeLOSLocation);
extern float NiPoint3_GetUnclampedZAngleFromVector(NiPoint3 const *self);
extern float NiASin_float(float fValue);
extern float Actor_GetAimHeading(Actor const *self);
extern float Actor_GetAimLooking(Actor const *self);
// src: PC_PDB_2019 (BSPointerHandleSmartPointer): a smart pointer that looks
// its object up from a handle when it is built.
template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
// Q14: The PDB has AIProcess::GetIdleTarget() returning the handle by value through a
// hidden result pointer (this in rcx, result in rdx, the result's address back in
// rax). AIProcess.h declares no methods and the kit's handle has no user copy
// constructor, so the call is spelled with that pointer made explicit.
extern ObjectRefHandle *AIProcess_GetTarget(AIProcess *self,
                                      ObjectRefHandle *apResult);
// src: PC_PDB_2019 0x140fcada0
bool Projectile::SetOriginAndDirection(ProjectileLaunchData &arLaunchData) {
  bool result = false;
  if (arLaunchData.shooter) {
    BGSProjectile *base = arLaunchData.projectileBase;
    Actor *actor = arLaunchData.shooter->cFormType == 65
                       ? static_cast<Actor *>(arLaunchData.shooter)
                       : 0;
    result = true;
    if (actor) {
      if (actor == TESObjectREFR_pPlayerRefr) {
        // Q14: Separate fireObj = 0 in player and non-player branches keeps 0 in r14 and base in r15
        NiAVObject *fireObj = 0;
        bool usedWeaponBone = false;
        if (arLaunchData.fromWeapon) {
          fireObj = Actor_GetFireNode(pPlayer, arLaunchData.equipIndex);
          if (!fireObj && !(pPlayer->playerFlags & 16)) {
            PlayerCharacter *player = pPlayer;
            AIProcess *process = player->currentProcess;
            if (process) {
              NiNode *bone = AIProcess_GetWeaponBone(
                  process, *player, player->Virtuals()->getBiped(player, false),
                  arLaunchData.equipIndex);
              if (bone) {
                TESObjectWEAP *weapon = arLaunchData.fromWeapon;
                fireObj = TESObjectWEAP_GetFireNode(
                    weapon, pPlayer->Virtuals()->get3D(pPlayer, false),
                    bone, true);
              } else
                fireObj = 0;
              if (fireObj)
                usedWeaponBone = true;
            }
          }
        } else {
          PlayerCharacter *player = pPlayer;
          AIProcess *process = player->currentProcess;
          if (process)
            fireObj = AIProcess_GetWeaponBone(process, *player,
                                    player->Virtuals()->getCurrentBiped(player),
                                    arLaunchData.equipIndex);
        }
        if (!fireObj) {
          PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_6, arLaunchData.origin, true);
        } else {
          arLaunchData.origin = fireObj->translate;
          if (!pPlayer->Virtuals()->isThirdPerson(pPlayer) &&
              !usedWeaponBone) {
            arLaunchData.origin.x += NiTransform_PlayerAdjust.x;
            arLaunchData.origin.y += NiTransform_PlayerAdjust.y;
            arLaunchData.origin.z += NiTransform_PlayerAdjust.z;
          }
        }
        if (BSTSingletonSDMBase_pinstanceS_57->mode == 1) {
          VATS_SetProjectileLaunchData(BSTSingletonSDMBase_pinstanceS_57, arLaunchData, fireObj);
        } else if (arLaunchData.fromWeapon &&
                   arLaunchData.fromWeapon->type == 10) {
          Actor_GetCurrentFireLocation(pPlayer, arLaunchData.equipIndex,
                        arLaunchData.origin);
          arLaunchData.zAngle =
              pPlayer->Virtuals()->getHeading(pPlayer);
          arLaunchData.xAngle = Actor_GetLooking(pPlayer);
        } else {
          NiPointer<NiNode> spcamRoot;
          if (arLaunchData.fromWeapon && fireObj &&
              ((static_cast<unsigned char>(arLaunchData.fromWeapon->flags >>
                                           19) &
                1) ||
               PlayerCamera_QFreeRotationMode(BSTSingletonSDMBase_pinstanceS_6))) {
            PointA projForward(fireObj->rotate.forward);
            CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(projForward, arLaunchData.zAngle,
                          arLaunchData.xAngle);
          } else if (TESCamera_GetCameraRoot(reinterpret_cast<TESCamera *>(BSTSingletonSDMBase_pinstanceS_6),
                                   &spcamRoot)) {
            PointA camForward(spcamRoot->rotate.forward);
            if (fireObj) {
              PointA fireObjToAimPos(pPlayer->bulletAutoAim -
                                     arLaunchData.origin);
              if (base && (base->flags & 0x7f0000) == 0x40000) {
                PointA projForward(fireObj->rotate.forward);
                PointA fireObjToPlayer(pPlayer->location -
                                       PointA(arLaunchData.origin));
                // Q14: fireObjToPlayer-first XY dot matches operand order
                PointA offset(projForward *
                              (fireObjToPlayer.x * projForward.x +
                               fireObjToPlayer.y * projForward.y));
                arLaunchData.origin.x += offset.x;
                arLaunchData.origin.y += offset.y;
                arLaunchData.origin.z += offset.z;
              }
              // Q14: Reassigned prod/yz statements match horizontal dot schedule
              __m128 prod =
                  _mm_mul_ps(fireObjToAimPos.vector(), camForward.vector());
              __m128 yz = _mm_shuffle_ps(prod, prod, 0x99);
              prod = _mm_add_ss(prod, yz);
              yz = _mm_shuffle_ps(yz, yz, 0x55);
              prod = _mm_add_ss(prod, yz);
              if (_mm_cvtss_f32(prod) > 0.f) {
                // Q14: Named NiPoint3 local gives 8-byte stack alignment matching original 0x170 frame
                NiPoint3 aimVec(pPlayer->bulletAutoAim - arLaunchData.origin);
                CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(aimVec, arLaunchData.zAngle, arLaunchData.xAngle);
              } else
                CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(camForward, arLaunchData.zAngle,
                              arLaunchData.xAngle);
            } else
              CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(camForward, arLaunchData.zAngle,
                            arLaunchData.xAngle);
          }
        }
      } else {
        NiAVObject *fireObj = 0;
        AIProcess *process = actor->currentProcess;
        if (arLaunchData.fromWeapon)
          fireObj = Actor_GetFireNode(actor, arLaunchData.equipIndex);
        else if (process)
          fireObj = AIProcess_GetWeaponBone(process, *actor,
                                  actor->Virtuals()->getCurrentBiped(actor),
                                  arLaunchData.equipIndex);
        if (fireObj)
          arLaunchData.origin = fireObj->translate;
        else if (!Actor_GetCurrentFireLocation(actor, arLaunchData.equipIndex,
                                arLaunchData.origin))
          arLaunchData.origin = actor->location;
        if (Actor_IsInActiveCombat(actor)) {
          if (!Actor_IsFleeing(actor)) {
            NiPoint3 targetedPoint;
            // Q14: Declaring id before eq sorts eq | id and loads equipIndex into edx before weapon test
            unsigned id = 0;
            unsigned eq = arLaunchData.equipIndex.index;
            if (arLaunchData.fromWeapon)
              id = arLaunchData.fromWeapon->formID << 8;
            if (!CombatController_GetAimLocation(actor->combatController, eq | id, targetedPoint))
              result = false;
            else if (base &&
                     (static_cast<unsigned char>(base->flags >> 10) & 1)) {
              if (fireObj) {
                float funused = 0;
                NiMatrix3_ToEulerAnglesZXY(&fireObj->rotate, arLaunchData.zAngle,
                              arLaunchData.xAngle, funused);
              }
            } else {
              // Q14: Named NiPoint3 local gives 8-byte stack alignment matching [rbp-0x70] and 0x170 frame
              NiPoint3 aimVec(targetedPoint - arLaunchData.origin);
              CombatUtilities_GetAimAnglesFromVector_NiPoint3_float_float(aimVec, arLaunchData.zAngle, arLaunchData.xAngle);
            }
          } else if (fireObj) {
            float funused = 0;
            NiMatrix3_ToEulerAnglesZXY(&fireObj->rotate, arLaunchData.zAngle,
                          arLaunchData.xAngle, funused);
          }
        } else if (process) {
          ObjectRefHandle hTarget;
          BSPointerHandleSmartPointer<
              BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
              spattackTarget(*AIProcess_GetTarget(process, &hTarget));
          if (spattackTarget) {
            NiPoint3 targetVector = SubPoint(
                base
                    ? CombatUtilities_GetProjectedPointForTarget_NiPoint3_TESObjectREFR_float_float_ACTOR_LOS_LOCATION_bool(
                          arLaunchData.origin, spattackTarget, base->speed,
                          (static_cast<unsigned char>(base->flags >> 17) & 1)
                              ? 1.f
                              : base->gravity,
                          3, false)
                    : CombatUtilities_GetTargetAttackLocation(spattackTarget, 3),
                arLaunchData.origin);
            arLaunchData.zAngle = NiPoint3_GetUnclampedZAngleFromVector(&targetVector);
            arLaunchData.xAngle =
                -NiASin_float(targetVector.z / targetVector.Length());
          } else {
            arLaunchData.zAngle = Actor_GetAimHeading(actor);
            arLaunchData.xAngle = Actor_GetAimLooking(actor);
          }
        }
      }
    } else {
      TESObjectWEAP *weapon = arLaunchData.fromWeapon;
      NiAVObject *node =
          weapon ? TESObjectWEAP_GetFireNode(weapon,
                                 arLaunchData.shooter->Virtuals()->getCurrent3D(
                                     arLaunchData.shooter),
                                 0, false)
                 : 0;
      if (node) {
        float unused;
        NiMatrix3_ToEulerAnglesZXY(&node->rotate, arLaunchData.zAngle, arLaunchData.xAngle,
                      unused);
        arLaunchData.origin = node->translate;
      } else {
        arLaunchData.xAngle = arLaunchData.shooter->angle.x;
        arLaunchData.zAngle = arLaunchData.shooter->angle.z;
        arLaunchData.origin = arLaunchData.shooter->location;
      }
    }
  }
  return result;
}
}   // namespace ns_Projectile_SetOriginAndDirection
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
