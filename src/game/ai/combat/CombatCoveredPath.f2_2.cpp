// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>

// @f4 0x1408ac420
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatCoveredPath_UpdateQueuedPath {
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct BSPathingNode {
  NiPoint3 Position;
  char locationData[0x24];
  void *spActionAtNode;
  NiPoint3 Tangent;
};
struct BSPathingSolution {
  ~BSPathingSolution();
  static void operator delete(void *mem) {
    MemoryManager::Instance().Deallocate(mem, false);
  }
  long refCount;
  char virtualNodes[0x8c];
  BSTArrayHeapAllocator storage;
  BSTArrayBase CurrentPathingNodes;
  BSPathingNode *Nodes() { return static_cast<BSPathingNode *>(storage.data); }
  BSPathingNode *Begin() {
    if (CurrentPathingNodes.size == 0)
      return 0;
    return Nodes();
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class RefPolicy> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  T *operator->() const { return ptr; }
  operator T *() const { return ptr; }
};
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
    PathPointer;
struct CombatCoverLocation {
  char CoverEdgeData[0x80];
  NiPoint3 CoverLocation;
};
struct CombatPath : NiRefObject {
  unsigned hActor, eState, eLastState, eSpeed;
  float RetryTimer[2], WaitTimer[2];
  void *spPathController;
  unsigned Flags;
};
class CombatCoveredPath : public CombatPath {
  unsigned eInternalState;
  CombatPath *spCoveredPath;
  CombatCoverLocation *spCoverLocation;

protected:
  void UpdateQueuedPath();
  void RetryPath();
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;
namespace CombatMathUtilities {
struct Shape {
  unsigned short usID;
  unsigned char ucType, Flags;
  Shape(unsigned char type) : usID(0), ucType(type), Flags(0) {}
};
struct Point : Shape {
  NiPoint3 Position;
  Point(const NiPoint3 &pos) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType) {
    Position.x = pos.x;
    Position.y = pos.y;
    Position.z = pos.z;
  }
};
struct Cone : Shape {
  NiPoint3 Start, Axis;
  float lengthSquared, startRadius, endRadius;
  Cone(const NiPoint3 &start, const NiPoint3 &end, float radius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType) {
    Start.x = start.x;
    Start.y = start.y;
    Start.z = start.z;
    float dx = end.x - start.x;
    float dz = end.z - start.z;
    float dy = end.y - start.y;
    Axis.x = dx;
    Axis.y = dy;
    Axis.z = dz;
    lengthSquared = Axis.x * Axis.x + Axis.y * Axis.y + Axis.z * Axis.z;
    startRadius = radius;
    endRadius = radius;
  }
};
} // namespace CombatMathUtilities
class CombatPathManager;
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_112;
extern float fCombatCoveredPathUpdatePathDistanceThreshold_uValue_str, fCombatCoveredPathCoverSearchRadius_uValue_str, fCombatCoveredPathUpdateStartDistanceThreshold_uValue_str;
extern int CombatPathManager_UpdatePath(CombatPathManager *, const CombatPath *);
extern bool CombatPathManager_GetPath_CombatPath(CombatPathManager *, const CombatPath *,
                          PathPointer &);
extern float CombatPath_GetPathDistance_void(const CombatPath *);
extern bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point(const CombatMathUtilities::Cone &,
                          const CombatMathUtilities::Point &);
extern void CombatPath_Fail(CombatPath *);
extern void CombatPath_SetState(CombatPath *, unsigned);
extern bool CombatCoveredPath_CreateCoveredPath(CombatCoveredPath *, PathPointer &);
extern void CombatCoveredPath_BeginPath(CombatCoveredPath *);
extern void BSPathingSolution_dtor(BSPathingSolution *);
inline BSPathingSolution::~BSPathingSolution() { BSPathingSolution_dtor(this); }
inline float LengthSquared(const NiPoint3 &delta) {
  return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
}

// src: PC_PDB_2019 0x1408ac420
void CombatCoveredPath::UpdateQueuedPath() {
  int state = eInternalState == 9 ? 6 : CombatPathManager_UpdatePath(BSTSingletonSDMBase_pinstanceS_112, this);
  if (state == 8) {
    PathPointer sppath;
    CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, sppath);
    unsigned segment = 0;
    if (spCoveredPath) {
      float distanceLimit;
      if (sppath && sppath->CurrentPathingNodes.size > 1 && spCoverLocation &&
          (distanceLimit = fCombatCoveredPathUpdatePathDistanceThreshold_uValue_str,
           !(CombatPath_GetPathDistance_void(spCoveredPath) >= distanceLimit))) {
        for (unsigned i = 0;
             i < sppath->CurrentPathingNodes.size - 1 && !segment; ++i) {
          unsigned next = i + 1;
          CombatMathUtilities::Cone pathSegmentCylinder(
              sppath->Nodes()[i].Position, sppath->Nodes()[next].Position,
              fCombatCoveredPathCoverSearchRadius_uValue_str);
          segment = CombatMathUtilities_CheckIntersection_CombatMathUtilities_Cone_CombatMathUtilities_Point(pathSegmentCylinder,
                                  CombatMathUtilities::Point(
                                      spCoverLocation->CoverLocation))
                        ? next
                        : 0;
        }
        if (segment)
          goto updateState;
        const NiPoint3 &cover = spCoverLocation->CoverLocation;
        if (LengthSquared(sppath->Begin()->Position - cover) <
            fCombatCoveredPathUpdateStartDistanceThreshold_uValue_str * fCombatCoveredPathUpdateStartDistanceThreshold_uValue_str)
          goto updateState;
      }
      CombatPath_Fail(spCoveredPath);
      CombatPath *oldPath = spCoveredPath;
      if (oldPath) {
        spCoveredPath = 0;
        oldPath->DecRefCount();
      }
    }
  updateState:
    CombatPath *covered = spCoveredPath;
    RetryTimer[0] = -FLT_MAX;
    CombatPath_SetState(this, covered ? 2 : eState);
    eInternalState = covered ? 2 : 8;
    if (!sppath || (!spCoveredPath && !CombatCoveredPath_CreateCoveredPath(this, sppath)))
      CombatCoveredPath_BeginPath(this);
    BSPathingSolution *released = sppath;
    if (released && !_InterlockedDecrement(&released->refCount)) {
      delete released;
    }
  } else if (state == 6)
    RetryPath();
}
}   // namespace ns_CombatCoveredPath_UpdateQueuedPath
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
