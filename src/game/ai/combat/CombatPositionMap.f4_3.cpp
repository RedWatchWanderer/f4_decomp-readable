// Functions of game/ai/combat/CombatPositionMap in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"

// @f4 0x1408bfa20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatPositionMap_CheckPosition_Actor_NiPoint3 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// Both actor calls pass the receiver first.
extern float Actor_GetRadius(const Actor *);
extern bool Actor_IsInCombatWithActor(const Actor *, Actor *);
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
extern float fCombatPositionRadiusBuffer_uValue_str;

struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x140023740
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned bits = aHandle.iBits;
  if (bits) {
    const unsigned index = bits & 0x1fffff;
    const unsigned age = bits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    BSHandleRefObject *object = entry.spPointer;
    spSmartPointerOut = static_cast<Actor *>(object);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class CombatActorPtr {
public:
  explicit CombatActorPtr(ActorHandle hActor) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(hActor, spHeld);
    pActor = spHeld;
  }
  Actor *Get() const { return pActor; }

private:
  NiPointer<Actor> spHeld;
  Actor *pActor;
};

struct CombatPosition {
  NiPoint3 location;
  float radius;
  void Copy(const CombatPosition &o) {
    location.x = o.location.x;
    location.y = o.location.y;
    location.z = o.location.z;
    radius = o.radius;
  }
};
struct PositionKey {
  ActorHandle actor;
  unsigned position;
  PositionKey() : actor(BSUntypedPointerHandle_21_5_hNull), position(0) {}
};
struct PositionEntry {
  PositionKey key;
  CombatPosition value;
  PositionEntry *next;
};
struct PositionIterator {
  PositionEntry *current, *limit;
  PositionIterator(PositionEntry *first, PositionEntry *end) : current(first), limit(end) {}
  ~PositionIterator() {}
  bool IsEmpty() const { return current < limit && !current->next; }
  void SkipEmpty() {
    while (IsEmpty())
      ++current;
  }
  void Get(PositionKey &key, CombatPosition &value) const {
    if (current) {
      if (&current->key.actor != &key.actor)
        key.actor = current->key.actor;
      value.Copy(current->value);
    }
  }
  void Advance() {
    do {
      ++current;
    } while (current < limit && !current->next);
  }
  bool operator!=(const PositionIterator &other) const { return current != other.current; }
};
struct PositionTable {
  char allocatorAndPolicy[12];
  unsigned capacity;
  char allocationState[24];
  PositionEntry *entries;
  PositionIterator begin() const {
    PositionIterator it(0, 0);
    if (entries) {
      it.current = entries;
      it.limit = entries + capacity;
      it.SkipEmpty();
    }
    return it;
  }
  PositionIterator end() const {
    PositionEntry *finish = entries ? entries + capacity : 0;
    return PositionIterator(finish, finish);
  }
};
struct ReadGuard {
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock &l) : lock(&l) { l.LockForRead(); }
  ~ReadGuard() {
    if (lock)
      lock->UnlockRead();
  }
};
class CombatPositionMap : public BSTSingletonSDM<CombatPositionMap, BSTSingletonSDMOpStaticBuffer> {
  PositionTable Map;
  mutable BSReadWriteLock Lock;

  __forceinline void ScanPositions(bool &available, PositionEntry *first, PositionEntry *limit,
                                   Actor *queryingActor, const CombatPosition &position) const {
    PositionIterator it(first, limit);
    while (available && it != Map.end()) {
      PositionKey positionKey;
      CombatPosition reservedPosition;
      it.Get(positionKey, reservedPosition);
      it.Advance();
      CombatActorPtr spreservedActor(positionKey.actor);
      Actor *other = spreservedActor.Get();
      if (other && other != queryingActor && !Actor_IsInCombatWithActor(queryingActor, other)) {
        struct SphereOverlap {
          float distanceSquared;
          float combinedRadius;
        } overlap;
        float dx = reservedPosition.location.x - position.location.x;
        float dy = reservedPosition.location.y - position.location.y;
        float dz = reservedPosition.location.z - position.location.z;
        overlap.distanceSquared = dx * dx + dy * dy + dz * dz;
        overlap.combinedRadius = reservedPosition.radius + position.radius;
        if (overlap.distanceSquared < overlap.combinedRadius * overlap.combinedRadius)
          available = false;
      }
    }
  }

public:
  bool CheckPosition(Actor *, const NiPoint3 &) const;
};
// src: PC_PDB_2019 0x1408bfa20
bool CombatPositionMap::CheckPosition(Actor *apActor, const NiPoint3 &arLocation) const {
  bool available = true;
  CombatPosition position;
  float actorRadius = Actor_GetRadius(apActor);
  position.location = arLocation;
  position.radius = actorRadius + fCombatPositionRadiusBuffer_uValue_str;
  ReadGuard guard(Lock);
  PositionIterator it = Map.begin();
  ScanPositions(available, it.current, it.limit, apActor, position);
  return available;
}
}   // namespace ns_CombatPositionMap_CheckPosition_Actor_NiPoint3
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
