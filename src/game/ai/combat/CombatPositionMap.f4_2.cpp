// Functions of game/ai/combat/CombatPositionMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSTSingletonSDM.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"

// @f4 0x1408bfe00
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPositionMap_CheckLOF {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the handle and the output pointer by reference.
// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<Actor *>(entry.pObject);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class ResolvedActor {
public:
  NiPointer<Actor> owner;
  Actor *actor;
  explicit ResolvedActor(ActorHandle handle) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, owner);
    actor = owner;
  }
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern SettingT<GameSettingCollection> fCombatPositionRadiusBuffer_2;
// GetRadius and IsInCombatWithActor both take the actor as their first argument.
extern float Actor_GetRadius(const Actor *self);
extern bool Actor_IsInCombatWithActor(const Actor *self, Actor *apActor);

struct CombatPosition {
  NiPoint3 Location;
  float fRadius;
  void Copy(const CombatPosition &arOther) {
    Location.x = arOther.Location.x;
    Location.y = arOther.Location.y;
    Location.z = arOther.Location.z;
    fRadius = arOther.fRadius;
  }
};
struct PositionKey {
  ActorHandle hActor;
  unsigned int ePosition;
  PositionKey() : hActor(BSUntypedPointerHandle_21_5_hNull), ePosition(0) {}
  PositionKey &operator=(const PositionKey &other) {
    if (&other != this)
      hActor = other.hActor;
    ePosition = other.ePosition;
    return *this;
  }
};
struct PositionEntry {
  PositionKey key;
  CombatPosition value;
  PositionEntry *pNext;
};
struct PositionIterator {
  PositionEntry *pCurrent, *pLimit;
  PositionIterator(PositionEntry *apFirst, PositionEntry *apEnd) : pCurrent(apFirst), pLimit(apEnd) {}
  ~PositionIterator() {}
  bool IsEmpty() const { return pCurrent < pLimit && !pCurrent->pNext; }
  void SkipEmpty() {
    while (IsEmpty())
      ++pCurrent;
  }
  void Get(PositionKey &arKey, CombatPosition &arValue) const {
    if (pCurrent) {
      arKey = pCurrent->key;
      arValue.Copy(pCurrent->value);
    }
  }
  void Advance() {
    do {
      ++pCurrent;
    } while (pCurrent < pLimit && !pCurrent->pNext);
  }
  bool operator!=(const PositionIterator &arOther) const { return pCurrent != arOther.pCurrent; }
};
struct PositionTable {
  char allocatorAndPolicy[12];
  unsigned int uiCapacity;
  char allocationState[24];
  PositionEntry *pEntries;
  PositionIterator begin() const {
    PositionIterator it(0, 0);
    if (pEntries) {
      it.pCurrent = pEntries;
      it.pLimit = pEntries + uiCapacity;
      it.SkipEmpty();
    }
    return PositionIterator(it.pCurrent, it.pLimit);
  }
  PositionIterator end() const {
    PositionEntry *pFinish = pEntries ? pEntries + uiCapacity : 0;
    return PositionIterator(pFinish, pFinish);
  }
};
struct BSAutoReadLock {
  BSReadWriteLock *pLock;
  BSAutoReadLock(BSReadWriteLock &arLock);
  ~BSAutoReadLock();
};
inline BSAutoReadLock::BSAutoReadLock(BSReadWriteLock &arLock) : pLock(&arLock) {
  arLock.LockForRead();
}
inline BSAutoReadLock::~BSAutoReadLock() {
  if (pLock)
    pLock->UnlockRead();
}

extern unsigned CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
class Capsule {
public:
  unsigned short type;
  unsigned char category, flags;
  NiPoint3 origin, direction;
  float lengthSquared, radius;
  Capsule()
      : type(0), category(static_cast<unsigned char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType)), flags(0),
        lengthSquared(0), radius(0) {
    origin = NiPoint3::ZERO;
    direction = NiPoint3::ZERO;
  }
};
void CreateCapsule(Actor *, const NiPoint3 &, Capsule &, float);
} // namespace CombatMathUtilities
// CheckIntersection receives the two capsules by reference.
extern bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(const CombatMathUtilities::Capsule &,
                          const CombatMathUtilities::Capsule &);
class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
  PositionTable Map;
  mutable BSReadWriteLock Lock;

protected:
  bool CreateLOF(Actor *, const NiPoint3 &,
                 CombatMathUtilities::Capsule &) const;

public:
  bool CheckLOF(Actor *, const NiPoint3 &) const;
};

// src: PC_PDB_2019 0x1408bfe00
bool CombatPositionMap::CheckLOF(Actor *apActor,
                                     const NiPoint3 &arLocation) const {
  bool available = true;
  CombatPosition position;
  float actorRadius = Actor_GetRadius(apActor);
  position.Location = arLocation;
  position.fRadius = actorRadius + fCombatPositionRadiusBuffer_2.Float();
  CombatMathUtilities::Capsule actorCapsule, actorLOF;
  CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
  bool hasLOF = CreateLOF(apActor, arLocation, actorLOF);
  BSAutoReadLock guard(Lock);
  PositionIterator it = Map.begin();
  while (available && it != Map.end()) {
    PositionKey positionKey;
    CombatPosition reservedPosition;
    it.Get(positionKey, reservedPosition);
    it.Advance();
    ResolvedActor spreservedActor(positionKey.hActor);
    Actor *other = spreservedActor.actor;
    if (other && other != apActor && !Actor_IsInCombatWithActor(apActor, other)) {
      struct SphereOverlap {
        float distanceSquared;
        float combinedRadius;
      } overlap;
      float dx = reservedPosition.Location.x - position.Location.x;
      float dy = reservedPosition.Location.y - position.Location.y;
      float dz = reservedPosition.Location.z - position.Location.z;
      overlap.distanceSquared = dx * dx + dy * dy + dz * dz;
      overlap.combinedRadius = reservedPosition.fRadius + position.fRadius;
      if (!(overlap.distanceSquared >= overlap.combinedRadius * overlap.combinedRadius))
        available = false;
      else {
        CombatMathUtilities::Capsule reservedActorCapsule;
        CombatMathUtilities::CreateCapsule(other, reservedPosition.Location, reservedActorCapsule, 0.0f);
        if (hasLOF && CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(actorLOF, reservedActorCapsule))
          available = false;
        else {
          CombatMathUtilities::Capsule reservedActorLOF;
          if (CreateLOF(other, reservedPosition.Location, reservedActorLOF) &&
              CombatMathUtilities_CheckIntersection_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(reservedActorLOF, actorCapsule))
            available = false;
        }
      }
    }
  }
  return available;
}
}   // namespace ns_CombatPositionMap_CheckLOF
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
