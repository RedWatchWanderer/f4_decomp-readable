// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include <float.h>
#include <new>
#include <stdlib.h>

// @f4 0x1403ba3c0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_EnumReferencesCloseToPointFromInterior {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class DoorTeleportData;
class TESWorldSpace;
typedef bool (*ReferenceVisitor)(TESObjectREFR *, __int64);

class TESObjectCELL {
public:
  char cellData[0xc0];
  BSSpinLock kSpinLock;

private:
  void CellRefLockEnter();

public:
  static bool EnumReferencesCloseToPointFromInterior(TESObjectCELL *,
                                                     const NiPoint3 &, float,
                                                     const NiPoint3 &, float,
                                                     ReferenceVisitor, __int64);
};
extern float TESObjectREFR_GetDistanceFromPoint(const TESObjectREFR *, const NiPoint3 &);
extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *);
class DoorTeleportData {
public:
  const NiPoint3 &GetTeleportPosition();
  TESObjectCELL *GetTeleportCell();
};
class TESWorldSpace {
public:
  void EnumReferencesCloseToPoint(const NiPoint3 &, float, const NiPoint3 &,
                                  float, ReferenceVisitor, __int64);
};
struct VisitedCells {
  struct Node {
    Node *next, *prev;
    TESObjectCELL *cell;
  };
  Node *head, *tail;
  unsigned count;
  VisitedCells() {
    count = 0;
    head = 0;
    tail = 0;
  }
  __forceinline void clear() {
    Node *node = head;
    while (node) {
      Node *old = node;
      node = node->next;
      old->cell = 0;
      MemoryManager::Instance().Deallocate(old, false);
    }
    count = 0;
    head = 0;
    tail = 0;
  }
  ~VisitedCells() { clear(); }
  __forceinline void append(TESObjectCELL *cell) {
    Node *node = static_cast<Node *>(
        MemoryManager::Instance().Allocate(sizeof(Node), 0, false));
    node->cell = cell;
    node->next = 0;
    node->prev = tail;
    if (tail)
      tail->next = node;
    else
      head = node;
    ++count;
    tail = node;
  }
};
struct TeleportDoors : BSScrapArrayAllocator, BSTArrayBase {
  ~TeleportDoors() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
struct BuildTeleportDoorsA {
  const NiPoint3 &origin, &destination;
  float originRadius, destinationRadius;
  float &bestRadius;
  TESWorldSpace *bestWorld;
  NiPoint3 &bestPosition;
  ReferenceVisitor visit;
  __int64 userData;
  bool stopped;
  TeleportDoors &doors;
  VisitedCells &visited;
};
extern int TESObjectCELL_ForEachReference_BuildTeleportDoorsA(TESObjectCELL *, BuildTeleportDoorsA &);
extern VisitedCells checkedcells;
extern NiPoint3 extcoord;
extern unsigned S22_TESObjectCELL;
extern void atexit_TESObjectCELL_EnumReferencesCloseToPointFromInterior_checkedcells();
extern unsigned icallsdeep;
extern TESWorldSpace *pextworld;
extern float fextdoordist;

bool TESObjectCELL::EnumReferencesCloseToPointFromInterior(
    TESObjectCELL *cell, const NiPoint3 &origin, float originRadius,
    const NiPoint3 &destination, float destinationRadius,
    ReferenceVisitor visit, __int64 userData) {
  if (cell)
    cell->CellRefLockEnter();
  if (!(S22_TESObjectCELL & 1)) {
    S22_TESObjectCELL |= 1;
    new (&checkedcells) VisitedCells;
    atexit(atexit_TESObjectCELL_EnumReferencesCloseToPointFromInterior_checkedcells);
  }
  if (!(S22_TESObjectCELL & 2)) {
    S22_TESObjectCELL |= 2;
    new (&extcoord) NiPoint3;
  }
  bool stopped = false;
  if (icallsdeep == 0) {
    pextworld = 0;
    fextdoordist = FLT_MAX;
    extcoord = NiPoint3::ZERO;
  }
  if (cell && visit) {
    ++icallsdeep;
    checkedcells.append(cell);
    TeleportDoors doors;
    BuildTeleportDoorsA build = {
        origin,        destination,   originRadius,  destinationRadius,
        fextdoordist, pextworld, extcoord, visit,
        userData,      false,         doors,         checkedcells};
    TESObjectCELL_ForEachReference_BuildTeleportDoorsA(cell, build);
    stopped = build.stopped;
    pextworld = build.bestWorld;
    for (unsigned i = 0; i < doors.size && !stopped; ++i) {
      TESObjectREFR *door = static_cast<TESObjectREFR **>(doors.data)[i];
      if (!door)
        continue;
      door->IncRefCount();
      float remaining = FLT_MAX;
      if (originRadius != FLT_MAX) {
        float distance = originRadius - TESObjectREFR_GetDistanceFromPoint(door, origin);
        if (distance < remaining)
          remaining = distance;
      }
      if (destinationRadius != FLT_MAX && destinationRadius != originRadius) {
        float distance = destinationRadius - TESObjectREFR_GetDistanceFromPoint(door, destination);
        if (distance < remaining)
          remaining = distance;
      }
      DoorTeleportData *teleport = TESObjectREFR_GetTeleport(door);
      const NiPoint3 &arrival = teleport->GetTeleportPosition();
      if (!EnumReferencesCloseToPointFromInterior(
              teleport->GetTeleportCell(), arrival, remaining, destination,
              FLT_MAX, visit, userData))
        stopped = true;
      door->DecRefCount();
    }
    --icallsdeep;
  }
  if (!icallsdeep) {
    checkedcells.clear();
    if (!stopped && pextworld) {
      pextworld->EnumReferencesCloseToPoint(
          extcoord, fextdoordist, destination, FLT_MAX, visit, userData);
      stopped = true;
    }
  }
  if (cell)
    cell->kSpinLock.Unlock();
  return !stopped;
}
}   // namespace ns_TESObjectCELL_EnumReferencesCloseToPointFromInterior
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
