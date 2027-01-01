// Functions of game/ai/combat/CombatCoveredPath in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <atomic>
#include <math.h>
#include <intrin.h>
#include <new>
#include <cstdint>
#include <cmath>
#include "shared/AStarSearchBase.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "NiPointer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingGoalPolicyFindFlankCover.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "shared/CombatPathingGoalPolicyFlee.h"
#include "shared/CombatPathingGoalPolicyFindValidLocation.h"
#include "shared/CombatPathingGoalPolicyFindAttackLocation.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicyStandard.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "BSScrapArray.h"
#include "types/MovementMessage.h"
#include "shared/CombatPathController.h"
#include "types/CombatPathManager.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatPathingGoalPolicyCovered.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"

// @f4 0x1408ac420  game/ai/combat/CombatCoveredPath.cpp:208
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatCoveredPath_UpdateQueuedPath {
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct BSPathingNode {
  NiPoint3 Position;
  char locationData[0x24];
  MovementMessage* spActionAtNode;
  NiPoint3 Tangent;
};
struct BSPathingSolution {
  ~BSPathingSolution();
  static void operator delete(void *mem) {
    MemoryManager::Instance().Deallocate(mem, false);
  }
  long uiRefCount;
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
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  T *operator->() const { return pPtr; }
  operator T *() const { return pPtr; }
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
  CombatPathController* spPathController;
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
  NiPoint3 Start, Segment_Vector;
  float Segment_fSquaredLength, fRadius1, fRadius2;
  Cone(const NiPoint3 &start, const NiPoint3 &end, float radius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType) {
    Start.x = start.x;
    Start.y = start.y;
    Start.z = start.z;
    float dx = end.x - start.x;
    float dz = end.z - start.z;
    float dy = end.y - start.y;
    Segment_Vector.x = dx;
    Segment_Vector.y = dy;
    Segment_Vector.z = dz;
    Segment_fSquaredLength = Segment_Vector.x * Segment_Vector.x + Segment_Vector.y * Segment_Vector.y + Segment_Vector.z * Segment_Vector.z;
    fRadius1 = radius;
    fRadius2 = radius;
  }
};
} // namespace CombatMathUtilities
extern CombatPathManager *BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern float fCombatCoveredPathUpdatePathDistanceThreshold_uValue_str, fCombatCoveredPathCoverSearchRadius_uValue_str, fCombatCoveredPathUpdateStartDistanceThreshold_uValue_str;
extern int CombatPathManager_UpdatePath(CombatPathManager *, const CombatPath *);
extern bool CombatPathManager_GetPath(CombatPathManager *, const CombatPath *,
                          PathPointer &);
extern float CombatPath_GetPathDistance_CombatBehaviorChargingMovement(const CombatPath *);
extern bool CombatMathUtilities_CheckIntersection_Cone_Point(const CombatMathUtilities::Cone &,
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
  int enewState = eInternalState == ::CombatPath::REQUEUING ? 6 : CombatPathManager_UpdatePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this);
  if (enewState == 8) {
    PathPointer sppath;
    CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, sppath);
    unsigned segment = 0;
    if (spCoveredPath) {
      float distanceLimit;
      if (sppath && sppath->CurrentPathingNodes.size > 1 && spCoverLocation &&
          (distanceLimit = fCombatCoveredPathUpdatePathDistanceThreshold_uValue_str,
           !(CombatPath_GetPathDistance_CombatBehaviorChargingMovement(spCoveredPath) >= distanceLimit))) {
        for (unsigned i = 0;
             i < sppath->CurrentPathingNodes.size - 1 && !segment; ++i) {
          unsigned next = i + 1;
          CombatMathUtilities::Cone pathSegmentCylinder(
              sppath->Nodes()[i].Position, sppath->Nodes()[next].Position,
              fCombatCoveredPathCoverSearchRadius_uValue_str);
          segment = CombatMathUtilities_CheckIntersection_Cone_Point(pathSegmentCylinder,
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
    CombatPath_SetState(this, covered ? ::CombatPath::FOLLOWING : eState);
    eInternalState = covered ? ::CombatPath::FOLLOWING : ::CombatPath::BUILT;
    if (!sppath || (!spCoveredPath && !CombatCoveredPath_CreateCoveredPath(this, sppath)))
      CombatCoveredPath_BeginPath(this);
    BSPathingSolution *released = sppath;
    if (released && !_InterlockedDecrement(&released->uiRefCount)) {
      delete released;
    }
  } else if (enewState == 6)
    RetryPath();
}
}   // namespace ns_CombatCoveredPath_UpdateQueuedPath
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1408ad160  game/ai/combat/CombatCoveredPath.cpp:364
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual __int64 GetRequest();
};

extern unsigned char fCombatCoveredPathAimDistance_uValue_str[];
void CombatMathUtilities_CalculateClosestPoint_LineSegment(__int64, __int64, __int64);
void BSPathingSolution_ComputeApproxLocationForDistance(__int64, float, float, __int64, __int64);

struct U_lframe { __int64 q[6]; U_lframe() {} }; __int64 CombatCoveredPath_CalculateAimLocation(__int64 a0, __int64 a1, __int64 a2)
{
    float* vp9000;
    float* vp9001;
    U_lframe lframe;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1015;
    __int64 v1024;
    __int64 v1025;
    unsigned int v1026;
    unsigned int v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1031;
    unsigned int uipathNode;
    __int64 v1033;
    unsigned int v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    __int64 v1039;
    __int64 v1040;
    __int64 v1041;
    __int64 v1042;

    float v1044;
    float v1045;
    float v1046;
    float v1047;
    float v1048;
    float v1049;
    float v1050;
    float v1051;
    float v1052;
    float v1053;

    float v1055;


    float v1071;
    float v1072;
    float v1073;
    float v1074;
    float v1075;
    float v_lh0;


    float v1078;
    float v1079;
    float v1080;
    float v1081;
    float v1082;
    float v1083;
    float v1084;
    float v1085;
    float v1086;
    float v1087;
    float v1088;
    float v1089;
    float v1090;
    float v1091;
    __int64 v1092;
    __int64 v1093;
    float v1094;
    __int64 v1095;
    float v1096;
    float v1097;
    float v1098;
    float v1099;
    float v1100;
    float v1101;
    float v1102;
    float v1103;
    float v1104;


    unsigned char t2;
    __int64 t5;
    __int64 t6;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 72));
    v1008 = (__int64)((__int64)(a2));
    v1009 = (__int64)((__int64)(a1));
    v1010 = (__int64)(*(__int64*)((char*)(v1007)));
    v1015 = (__int64)((vc0*)(v1007))->GetRequest();
    v1024 = (__int64)(v1015);
    v1025 = (__int64)(*(__int64*)((char*)(v1015) + 360));
    v1026 = (unsigned int)(*(int*)((char*)(v1025) + 76));
    *(int*)((char*)(v1009)) = (int)(v1026);
    v1027 = (unsigned int)(*(int*)((char*)(v1025) + 80));
    *(int*)((char*)(v1009) + 4) = (int)(v1027);
    v1028 = (unsigned int)(*(int*)((char*)(v1025) + 84));
    *(int*)((char*)(v1009) + 8) = (int)(v1028);
    v1029 = (__int64)(*(__int64*)((char*)(v1015) + 360));
    v1030 = (unsigned int)(*(int*)((char*)(v1029) + 20));
    v1031 = (unsigned int)(v1030 >> (unsigned char)17);
    t2 = (unsigned char)((unsigned char)(v1031) & (unsigned char)1);
    if (t2 != (unsigned char)0) {
        uipathNode = (unsigned int)(*(int*)((char*)(v1015) + 392));
        if (uipathNode >= (unsigned int)(-1)) {
            v1033 = (__int64)(*(__int64*)((char*)(v1015) + 368));
            v1034 = (unsigned int)(*(int*)((char*)(v1033) + 160));
            uipathNode = (unsigned int)(v1034 - (unsigned int)1);
        }
        v1035 = (__int64)(*(__int64*)((char*)(v1024) + 368));
        v1037 = (__int64)(*(__int64*)((char*)(v1035) + 144));
        v1036 = (__int64)((__int64)&lframe + (__int64)16);
        v1038 = (unsigned int)(uipathNode + (unsigned int)(-1));
        t5 = (__int64)(v1038 << (int)3);
        v1039 = (__int64)(v1038 + t5);
        v1040 = (unsigned int)(uipathNode);
        v1041 = (__int64)((__int64)&lframe);
        t6 = (__int64)(v1040 << (int)3);
        v1042 = (__int64)(v1040 + t6);

        *(float*)((char*)((__int64)&lframe) + 16) = (float)(((float)(*(float*)((char*)(v1037) + (v1039)*8))));
        vp9000 = (float*)((char*)(v1037) + (v1039)*8 + 4);
        v1044 = (float)(*vp9000);
        *(float*)((char*)((__int64)&lframe) + 20) = (float)(v1044);
        vp9001 = (float*)((char*)(v1037) + (v1039)*8 + 8);
        v1045 = (float)(*vp9001);
        v1046 = (float)(*(float*)((char*)(v1037) + (v1042)*8 + 4));
        *(float*)((char*)((__int64)&lframe) + 24) = (float)(v1045);
        v1047 = (float)(*(float*)((char*)(v1037) + (v1042)*8));
        v1050 = (float)(*(float*)((char*)(v1037) + (v1042)*8 + 8));
        v1051 = (float)(v1050 - (float)*vp9001);
        v1049 = (float)(((float)(*(float*)((char*)(v1037) + (v1042)*8 + 4))) - (float)*vp9000);
        v1048 = (float)(v1047 - (float)*(float*)((char*)(v1037) + (v1039)*8));
        *(float*)((char*)((__int64)&lframe) + 28) = (float)(v1048);
        *(float*)(32 + (char*)((__int64)&lframe)) = (float)(v1049);
        v1052 = (float)(v1048 * v1048);
        v1053 = (float)(v1049 * v1049);

        *(float*)((char*)((__int64)&lframe) + 36) = (float)(v1051);
        v1055 = (float)(v1052 + v1053);


        *(float*)((char*)((__int64)&lframe) + 40) = (float)(((float)(v1055 + ((float)(v1051 * v1051)))));
        CombatMathUtilities_CalculateClosestPoint_LineSegment((__int64)(v1036), (__int64)(((__int64)(v1008))), (__int64)(v1041));
        v1071 = (float)((float)(*(float*)fCombatCoveredPathAimDistance_uValue_str));
        v1072 = (float)(*(float*)((char*)((__int64)&lframe)));
        v1073 = (float)((float)0);
        v1074 = (float)(*(float*)((char*)((__int64)&lframe) + 4));
        v1075 = (float)(*(float*)((char*)((__int64)&lframe) + 8));
        v_lh0 = (float)(v1073);


        v1078 = (float)(v1074);
        v1081 = (float)(((float)(v1072)) - (float)*(float*)((char*)(v1009)));
        v1079 = (float)(v1078 - (float)*(float*)((char*)(v1009) + 4));
        v1080 = (float)(((float)(v1075)) - (float)*(float*)((char*)(v1009) + 8));
        v1084 = (float)(v1081 * v1081);
        v1083 = (float)(v1079 * v1079);
        v1082 = (float)(v1080 * v1080);
        v1085 = (float)(v1083 + v1084);
        v1086 = (float)(v1085 + v1082);
        v1087 = (float)(v1071);
        v1088 = (float)(v1087 * v1071);
        if (!(v1086 >= v1088)) {
            v1090 = (float)(v1072 - (float)*(float*)((char*)(v1037) + (v1042)*8));
            v1089 = (float)(v1074 - (float)*(float*)((char*)(v1037) + (v1042)*8 + 4));
            v1091 = (float)(v1075 - (float)*(float*)((char*)(v1037) + (v1042)*8 + 8));
            v1092 = (unsigned int)(*(int*)((char*)(v1024) + 392));
            v1093 = (__int64)(*(__int64*)((char*)(v1024) + 368));
            v1094 = (float)((float)0);
            v1095 = (__int64)((__int64)&v_lh0);
            v1096 = (float)(v1089 * v1089);
            v1097 = (float)(v1090 * v1090);
            v1098 = (float)(v1091 * v1091);
            v1099 = (float)(v1096 + v1097);
            v1100 = (float)(v1092);
            v1101 = (float)(v1099 + v1098);
            v1102 = sqrtf(v1101);
            v1103 = (float)(v1071 - v1102);
            v1104 = (float)(v1103);
            BSPathingSolution_ComputeApproxLocationForDistance((__int64)(v1093), (float)(v1100), (float)(v1104), (__int64)(v1095), (__int64)(v1009));
        }

    }
    return v1009;
}

// @f4 0x1408af220  game/ai/combat/CombatCoveredPath.cpp:880
namespace ns_CombatPathingSearchPolicyCovered_CalculateCost {
// src: PC_PDB_2019 0x1408af220



struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 position;
    float reserved;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    char Flags;
};


class CombatPathingSearchPolicyStandard {
public:
    char reserved[24];

    float CalculateCost(CombatNavmeshSearchNode const& arStartLocation,
                        CombatNavmeshSearchNode const& arEndLocation,
                        BSFastNavmeshEdgeHandle const& arConnection,
                        float afDistance) const;
};

extern float GetAngleDelta(float afAngleA, float afAngleB);

extern "C" {
extern const float fCombatCoveredPathBacktrackDistance_uValue_str;
extern const float fCombatCoveredPathBacktrackAngle_uValue_str;
extern const float DEG_1_CombatCoveredPath;
}

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    NiPoint3 Start;
    float fDirection;

    float CalculateCost(CombatNavmeshSearchNode const& arStartLocation,
                        CombatNavmeshSearchNode const& arEndLocation,
                        BSFastNavmeshEdgeHandle const& arConnection,
                        float afDistance) const;
};

float CombatPathingSearchPolicyCovered::CalculateCost(
    CombatNavmeshSearchNode const& arStartLocation,
    CombatNavmeshSearchNode const& arEndLocation,
    BSFastNavmeshEdgeHandle const& arConnection,
    float afDistance) const
{
    float fcost = CombatPathingSearchPolicyStandard::CalculateCost(
        arStartLocation, arEndLocation, arConnection, afDistance);

    float fDeltaX = arStartLocation.position.x - Start.x;
    float fDeltaY = arStartLocation.position.y - Start.y;
    float fDeltaZ = arStartLocation.position.z - Start.z;
    float fDistSq = fDeltaX * fDeltaX;
    fDistSq += fDeltaY * fDeltaY;
    fDistSq += fDeltaZ * fDeltaZ;
    if (fDistSq > fCombatCoveredPathBacktrackDistance_uValue_str * fCombatCoveredPathBacktrackDistance_uValue_str) {
        NiPoint3 vec;
        vec.x = arEndLocation.position.x - arStartLocation.position.x;
        vec.z = arEndLocation.position.z - arStartLocation.position.z;
        vec.y = arEndLocation.position.y - arStartLocation.position.y;
        float fDelta = 0.0f;
        if (vec.x != 0.0f || vec.y != 0.0f)
            fDelta = GetAngleDelta(vec.GetZAngleFromVector(), fDirection);
        if (fabsf(fDelta) > DEG_1_CombatCoveredPath * fCombatCoveredPathBacktrackAngle_uValue_str)
            return FLT_MAX;
    }
    return fcost;
}
}   // namespace ns_CombatPathingSearchPolicyCovered_CalculateCost

// @f4 0x1408b4f90  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template<class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  AStarNode(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
class CombatPathingSearchPolicyStandard {
public:
  char state[0x18];

  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
  float tunnelCost;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const {
    if (edge.surface.triangle == 0xffff)
      return tunnelCost;
    return Base::price(parent, location, edge, length);
  }
};
class CombatPathingGoalPolicyCovered {
public:
  char state[16];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
class CombatNavmeshSearch {
public:
  virtual SearchNode *AddGoalNode(SearchNode &, const NiPoint3 &, unsigned short) = 0;
  char header[8];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
};
template<class Goal, class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
  virtual SearchNode *AddGoalNode(SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyStandard::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const CombatPathingGoalPolicyCovered &, const CombatNavmeshSearchNode &);
inline float CombatPathingGoalPolicyCovered::heuristic(const CombatNavmeshSearchNode &location) const {
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: PC_PDB_2019 0x1408b4f90
template<> SearchNode *CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddGoalNode(
    SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *goalNode = 0;
  TraversalFlags flags(arNode.NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.NodeData.depth;
  float lengthSoFar = arNode.NodeData.distance;
  Coverage covered = classify(*this->settings, arNode.NodeData.position);
  CombatNavmeshSearchNode location(arNode.NodeData);
  location.edge = ausUserData;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = arLocation;
  float scale = arNode.NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  float cost = this->heuristic(location) * scale;
  if (cost < real_7f7fffff) {
    SearchNode *previousNode = arNode.pParentAStarNode ? arNode.pParentAStarNode : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        this->price(previousNode->NodeData, location, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      location.distance = previousNode->NodeData.distance + length;
      ++location.depth;
      float accumulated = previousNode->fCost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) SearchNode(location);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode.ParentLink;
      goalNode = node;
    }
  }
  return goalNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b5230  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingSearchPolicyCovered {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  AStarNode(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
class CombatPathingSearchPolicyCovered {
public:
  char state[0x28];

  float price(const CombatNavmeshSearchNode &parent,
              const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
class CombatPathingGoalPolicyCovered {
public:
  char state[16];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
class CombatNavmeshSearch {
public:
  virtual SearchNode *AddGoalNode(SearchNode &, const NiPoint3 &,
                                  unsigned short) = 0;
  char header[8];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
};
template <class Goal, class Policy>
class CombatNavmeshSearchT : public CombatNavmeshSearch,
                             public Goal,
                             public Policy {
public:
  virtual SearchNode *AddGoalNode(SearchNode &arNode,
                                  const NiPoint3 &arLocation,
                                  unsigned short ausUserData);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyCovered_CalculateCost(const CombatPathingSearchPolicyCovered &,
                           const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float
CombatPathingSearchPolicyCovered::price(const CombatNavmeshSearchNode &parent,
                                        const CombatNavmeshSearchNode &location,
                                        const BSFastNavmeshEdgeHandle &edge,
                                        float length) const {
  return CombatPathingSearchPolicyCovered_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const CombatPathingGoalPolicyCovered &,
                           const CombatNavmeshSearchNode &);
inline float CombatPathingGoalPolicyCovered::heuristic(
    const CombatNavmeshSearchNode &location) const {
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: PC_PDB_2019 0x1408b5230
template <>
SearchNode *CombatNavmeshSearchT<
    CombatPathingGoalPolicyCovered,
    CombatPathingSearchPolicyCovered>::AddGoalNode(SearchNode &arNode,
                                                   const NiPoint3 &arLocation,
                                                   unsigned short ausUserData) {
  SearchNode *goalNode = 0;
  TraversalFlags flags(arNode.NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.NodeData.depth;
  float lengthSoFar = arNode.NodeData.distance;
  Coverage covered = classify(*this->settings, arNode.NodeData.position);
  CombatNavmeshSearchNode location(arNode.NodeData);
  location.edge = ausUserData;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = arLocation;
  float scale = arNode.NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  float cost = this->heuristic(location) * scale;
  if (cost < FLT_MAX) {
    SearchNode *previousNode = arNode.pParentAStarNode ? arNode.pParentAStarNode : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(previousNode->NodeData.position));
    float fgoalCost = this->price(previousNode->NodeData, location, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      location.distance = previousNode->NodeData.distance + length;
      ++location.depth;
      float accumulated = previousNode->fCost;
      SearchNode *node = ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) SearchNode(location);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode.ParentLink;
      goalNode = node;
    }
  }
  return goalNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingSearchPolicyCovered

// @f4 0x1408b54b0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template<class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  AStarNode(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
class CombatPathingSearchPolicyStandard {
public:
  char state[0x18];

  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};

class CombatPathingGoalPolicyCovered {
public:
  char state[16];
  float heuristic(const CombatNavmeshSearchNode &location) const;
};
class CombatNavmeshSearch {
public:
  virtual SearchNode *AddGoalNode(SearchNode &, const NiPoint3 &, unsigned short) = 0;
  char header[8];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *settings;
  char goalState[0x1d0 - 0x178];
};
template<class Goal, class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch, public Goal, public Policy {
public:
  virtual SearchNode *AddGoalNode(SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyStandard::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, SearchNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
extern float CombatPathingGoalPolicyFindCover_GetGoalHeuristic(const CombatPathingGoalPolicyCovered &, const CombatNavmeshSearchNode &);
inline float CombatPathingGoalPolicyCovered::heuristic(const CombatNavmeshSearchNode &location) const {
  return CombatPathingGoalPolicyFindCover_GetGoalHeuristic(*this, location);
}
// src: PC_PDB_2019 0x1408b54b0
template<> SearchNode *CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::AddGoalNode(
    SearchNode &arNode, const NiPoint3 &arLocation, unsigned short ausUserData) {
  SearchNode *goalNode = 0;
  TraversalFlags flags(arNode.NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.NodeData.depth;
  float lengthSoFar = arNode.NodeData.distance;
  Coverage covered = classify(*this->settings, arNode.NodeData.position);
  CombatNavmeshSearchNode location(arNode.NodeData);
  location.edge = ausUserData;
  location.depth = level;
  location.flags = covered.flag() | flags;
  location.distance = lengthSoFar;
  location.position = arLocation;
  float scale = arNode.NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  float cost = this->heuristic(location) * scale;
  if (cost < FLT_MAX) {
    SearchNode *previousNode = arNode.pParentAStarNode ? arNode.pParentAStarNode : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(location.position.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        this->price(previousNode->NodeData, location, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      location.distance = previousNode->NodeData.distance + length;
      ++location.depth;
      float accumulated = previousNode->fCost;
      SearchNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) SearchNode(location);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode.ParentLink;
      goalNode = node;
    }
  }
  return goalNode;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408b5730  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct CombatPathingSearchPolicyTunnel {
  char state[0x18];
  float fTunnelCost;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x1f8 - 0x178];
  CombatPathingSearchPolicyTunnel policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyTunnel &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyTunnel::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fTunnelCost;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the FlankDistant goal and Standard tunnel policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        search->policy.price(previousNode->NodeData, goalNode, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b59b0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct PathNodeLocation {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  PathNodeLocation(const PathNodeLocation &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  PathNodeLocation NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *parent;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *next;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const PathNodeLocation &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), parent(0), ppPrevNode(0),
        next(0) {}
};
struct CoverSet;
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
struct CombatPathingRequest {
  char parameters[0xc0];
  float ActorAttributes_fRadius;
  char filters[0x94];
  CoverSet *spSearchArea;
  Coverage coverageAt(const NiPoint3 &point) const {
    if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, point, ActorAttributes_fRadius))
      return Coverage(true);
    return Coverage(false);
  }
};
struct CombatPathingGoalPolicyStandard {
  char state[0x28];
};
struct CombatNavmeshSearch {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  CombatPathingRequest *settings;
  char searchState[0x58];
};
template <class GoalPolicy, class SearchPolicy>
struct CombatNavmeshSearchT : CombatNavmeshSearch, GoalPolicy, SearchPolicy {};
typedef CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,
                             CombatPathingSearchPolicyStandard>
    StandardNavmeshSearch;
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &,
                           const PathNodeLocation &, const PathNodeLocation &,
                           const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the Standard goal and Standard search policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(StandardNavmeshSearch *search,
                                       AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode,
                                       const NiPoint3 &arLocation,
                                       unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = search->settings->coverageAt(arNode->NodeData.position);
  PathNodeLocation goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->parent ? arNode->parent : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        CombatPathingSearchPolicyStandard_CalculateCost(*search, previousNode->NodeData, goalNode, segmentKey, length);
    if (fgoalCost < FLT_MAX) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->parent = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408b5c30  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};


template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    __forceinline float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                                      const BSFastNavmeshEdgeHandle& arEdge, float afDist) const {
        if (arEdge.usTriangle == 0xFFFF) {
            return fTunnelCost;
        }
        return BasePolicy::CalculateCost(arFrom, arTo, arEdge, afDist);
    }
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[0x10];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};
class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

// src: PC_PDB_2019 0x1408b5c30
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b5d70  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingSearchPolicyCovered {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};


class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[0x10];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};
class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

// src: PC_PDB_2019 0x1408b5d70
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingSearchPolicyCovered

// @f4 0x1408b5ea0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
    __forceinline NiPoint3 operator-(const NiPoint3& o) const {
        NiPoint3 r = { x - o.x, y - o.y, z - o.z };
        return r;
    }
    __forceinline float Length() const {
        float sq = x * x;
        sq += y * y;
        sq += z * z;
        return sqrtf(sq);
    }
    __forceinline float LengthSq() const {
        return y * y + x * x + z * z;
    }
    __forceinline bool operator==(const NiPoint3& o) const {
        return x == o.x && y == o.y && z == o.z;
    }
    __forceinline bool operator!=(const NiPoint3& o) const {
        return !(*this == o);
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    __forceinline BSFastNavmeshEdgeHandle& operator=(const BSFastNavmeshEdgeHandle& o) {
        pNavMesh = o.pNavMesh;
        usTriangle = o.usTriangle;
        iEdgeIndex = o.iEdgeIndex;
        return *this;
    }
};

class CombatNavmeshSearchNode {
public:
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    NiPoint3 Location;
    uint32_t unk1c;
};

template <class NodeT, class EdgeT>
class AStarNode {
public:
    float fCost;
    uint32_t fHeuristic;
    NodeT kNode;
    uint64_t unk28;
    EdgeT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
};

template <class NodeT, class EdgeT, uint32_t N>
class AStarSearch {
public:
    virtual ~AStarSearch();
    uint8_t unk00[0x1c8];
    AStarNode<NodeT, EdgeT>* AddNode(uint64_t auiKey, const NodeT& arNode, float afCost, float afHeuristic);
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x18];
    float CalculateCost(const CombatNavmeshSearchNode& arFrom, const CombatNavmeshSearchNode& arTo,
                        const BSFastNavmeshEdgeHandle& arEdge, float afDist) const;
};



template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    GoalPolicy kGoalPolicy;
    SearchPolicy kSearchPolicy;

    virtual AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddNode(
        const CombatNavmeshSearchNode& arNode,
        const BSFastNavmeshEdgeHandle& arEdge,
        AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParent,
        float afCostMultiplier);
};


class CombatPathingGoalPolicyFindCover {
public:
    uint8_t unk00[0x10];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;
};
class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

// src: PC_PDB_2019 0x1408b5ea0
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard >::AddNode(
    const CombatNavmeshSearchNode& arNode,
    const BSFastNavmeshEdgeHandle& arLink,
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apParentNode,
    float afCostMult)
{
    const CombatNavmeshSearchNode& parentNode = apParentNode->kNode;
    NiPoint3 diff = parentNode.Location - arNode.Location;
    float fCost = kSearchPolicy.CalculateCost(parentNode, arNode, arLink, diff.Length());
    if (fCost > 1073741824.0f) {
        fCost = 1073741824.0f;
    } else if (fCost < 0.0f) {
        fCost = 0.0f;
    }
    float fParentCost = apParentNode->fCost;
    uint32_t uikey = (arNode.pNavMesh->QNavmeshID() << 16) | arNode.usTriangle;
    float fHeur = kGoalPolicy.GetHeuristic(arNode);
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pnode =
        AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::AddNode(
            uikey, arNode, fCost * afCostMult + fParentCost, fHeur);
    if (pnode) {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink = arLink;
    }
    return pnode;
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408b5fd0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float fCombatPathingAddNodeMaxCost_uValue_str;

struct BSNavmesh
{
    virtual void Unk00();
    virtual int QNavmeshID();
};

struct CombatNavmeshSearchNode
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    float x, y, z;
};

struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    unsigned int iEdgeIndex;
};

struct Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel
{
    float fCost;
    CombatNavmeshSearchNode location;
};

struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
    char pad00[0x30];
    void* ParentLink_pNavMesh;
    unsigned short ParentLink_usTriangle;
    char pad3a[6];
    unsigned int ParentLink_iEdgeIndex;
    char pad44[0xc];
    Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel* pParentAStarNode;
};

struct CombatNavmeshSearchT;


struct Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel* policy, CombatNavmeshSearchNode* from, CombatNavmeshSearchNode* to, BSFastNavmeshEdgeHandle* edge, float distance);
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* search, unsigned int key, CombatNavmeshSearchNode* location, float cost, float distance);

struct CombatNavmeshSearchT
{
    char pad000[0x1e8];
    float Goal_Location_x, Goal_Location_y, Goal_Location_z;
    char pad1f4[0x4];
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel policy;
};

void CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, CombatNavmeshSearchNode* arNode, BSFastNavmeshEdgeHandle* arLink, Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel* apParentNode, float afCostMult)
{
    CombatNavmeshSearchNode* parentNode = &apParentNode->location;
    float dx = parentNode->x - arNode->x;
    float dy = parentNode->y - arNode->y;
    float dz = parentNode->z - arNode->z;
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel* policy = &self->policy;
    float cost;
    if (arLink->usTriangle == 0xffff)
        cost = policy->defaultCost;
    else
        cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, parentNode, arNode, arLink, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > fCombatPathingAddNodeMaxCost_uValue_str)
        cost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = apParentNode->fCost;
    unsigned int id = arNode->pNavMesh->QNavmeshID();
    unsigned int uikey = arNode->usTriangle | (id << 16);
    float gx = arNode->x - self->Goal_Location_x;
    float gy = arNode->y - self->Goal_Location_y;
    float gz = arNode->z - self->Goal_Location_z;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pnode = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(self, uikey, arNode, base + cost * afCostMult, sqrtf(gx * gx + gy * gy + gz * gz));
    if (pnode)
    {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink_pNavMesh = arLink->pNavMesh;
        pnode->ParentLink_usTriangle = arLink->usTriangle;
        pnode->ParentLink_iEdgeIndex = arLink->iEdgeIndex;
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b6130  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
// CombatNavmeshSearchT<goal policy, CombatPathingSearchPolicyStandard>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float fCombatPathingAddNodeMaxCost_uValue_str;

struct BSNavmesh
{
    virtual void Unk00();
    virtual int QNavmeshID();
};

struct CombatNavmeshSearchNode
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    float x, y, z;
};

struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    unsigned int iEdgeIndex;
};

struct Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard
{
    float fCost;
    CombatNavmeshSearchNode location;
};

struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
    char pad00[0x30];
    void* ParentLink_pNavMesh;
    unsigned short ParentLink_usTriangle;
    char pad3a[6];
    unsigned int ParentLink_iEdgeIndex;
    char pad44[0xc];
    Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard* pParentAStarNode;
};

struct CombatNavmeshSearchT;


struct Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard* policy, CombatNavmeshSearchNode* from, CombatNavmeshSearchNode* to, BSFastNavmeshEdgeHandle* edge, float distance);
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* search, unsigned int key, CombatNavmeshSearchNode* location, float cost, float distance);

struct CombatNavmeshSearchT
{
    char pad000[0x1e8];
    float Goal_Location_x, Goal_Location_y, Goal_Location_z;
    char pad1f4[0x4];
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard policy;
};

void CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* self, CombatNavmeshSearchNode* arNode, BSFastNavmeshEdgeHandle* arLink, Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard* apParentNode, float afCostMult)
{
    CombatNavmeshSearchNode* parentNode = &apParentNode->location;
    float dx = parentNode->x - arNode->x;
    float dy = parentNode->y - arNode->y;
    float dz = parentNode->z - arNode->z;
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard* policy = &self->policy;
    float cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, parentNode, arNode, arLink, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > fCombatPathingAddNodeMaxCost_uValue_str)
        cost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = apParentNode->fCost;
    unsigned int id = arNode->pNavMesh->QNavmeshID();
    unsigned int uikey = arNode->usTriangle | (id << 16);
    float gx = arNode->x - self->Goal_Location_x;
    float gy = arNode->y - self->Goal_Location_y;
    float gz = arNode->z - self->Goal_Location_z;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pnode = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(self, uikey, arNode, base + cost * afCostMult, sqrtf(gx * gx + gy * gy + gz * gz));
    if (pnode)
    {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink_pNavMesh = arLink->pNavMesh;
        pnode->ParentLink_usTriangle = arLink->usTriangle;
        pnode->ParentLink_iEdgeIndex = arLink->iEdgeIndex;
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408b6590  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
struct NiPoint3 { float x, y, z; };
struct LocalVt { void* f0; uint32_t (*QNavmeshID)(void*); };
struct Obj { LocalVt* vtbl; };
struct BSFastNavmeshTriLocation { Obj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    Obj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};
struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x70];
    NiPoint3 Goal_Location;
    void InitStartNode(BSFastNavmeshTriLocation* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* self, uint32_t packed, CombatNavmeshSearchNode* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT::InitStartNode(BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, &arStartNode->Location, sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    Obj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.usUserData = 0; node.ucGoalIndex = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.fDistance = 0.0f;
    node.Flags = fl;
    uint32_t hi = obj->vtbl->QNavmeshID(obj);
    uint32_t p = hi << 16;
    float dy = y - this->Goal_Location.y;
    float dx = x - this->Goal_Location.x;
    float dz = z - this->Goal_Location.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b66e0  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
struct NiPoint3 { float x, y, z; };
struct LocalVt { void* f0; uint32_t (*QNavmeshID)(void*); };
struct Obj { LocalVt* vtbl; };
struct BSFastNavmeshTriLocation { Obj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    Obj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};
struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x70];
    NiPoint3 Goal_Location;
    void InitStartNode(BSFastNavmeshTriLocation* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* self, uint32_t packed, CombatNavmeshSearchNode* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT::InitStartNode(BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, &arStartNode->Location, sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    Obj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.usUserData = 0; node.ucGoalIndex = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.fDistance = 0.0f;
    node.Flags = fl;
    uint32_t hi = obj->vtbl->QNavmeshID(obj);
    uint32_t p = hi << 16;
    float dy = y - this->Goal_Location.y;
    float dx = x - this->Goal_Location.x;
    float dz = z - this->Goal_Location.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408b7830  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CombatPathingSearchPolicyTunnel;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CombatPathingSearchPolicyTunnel &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CombatPathingSearchPolicyTunnel {
  void *context[3];
  float fTunnelCost;
  float evaluateCost(const CombatNavmeshSearchNode &start, const CombatNavmeshSearchNode &dest,
                     const BSFastNavmeshEdgeHandle &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fTunnelCost
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CoveredGoalPolicy {
  char state[0x10];
  float CombatPathingGoalPolicyFindCover_GetHeuristic(const CombatNavmeshSearchNode &dest) const;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x58];
  CoveredGoalPolicy heuristicPolicy;
  CombatPathingSearchPolicyTunnel policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic = search->heuristicPolicy.CombatPathingGoalPolicyFindCover_GetHeuristic(arNode);
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b7bc0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingSearchPolicyCovered {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyCovered_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[88];
  struct GoalPolicy {
    void *context[2];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(CombatNavmeshSearchT::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat navmesh search.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingSearchPolicyCovered(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyCovered_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, arNode);
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingSearchPolicyCovered

// @f4 0x1408b7f40  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CostPolicy {};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[88];
  struct GoalPolicy {
    void *context[2];
  } goal;

  CostPolicy policy;
};
extern float CombatPathingGoalPolicyFindCover_GetHeuristic(CombatNavmeshSearchT::GoalPolicy &,
                           const CombatNavmeshSearchNode &);
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI on the calling combat navmesh search.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (search->frontierState.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic = CombatPathingGoalPolicyFindCover_GetHeuristic(search->goal, arNode);
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408b82c0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
struct BSTBTreePolicy {
  unsigned uiActiveEntry;
  BSTBTreePolicy_Node *pRoot;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CombatPathingSearchPolicyTunnel {
  void *context[3];
  float fTunnelCost;
  float evaluateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                     const BSFastNavmeshEdgeHandle &, float);
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char frontier[0x110];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint Goal_Location;
  CombatPathingSearchPolicyTunnel policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyTunnel &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const PathTriangle &, float);
float CombatPathingSearchPolicyTunnel::evaluateCost(const CombatNavmeshSearchNode &start,
                               const CombatNavmeshSearchNode &dest, const BSFastNavmeshEdgeHandle &edge,
                               float length) {
  return edge.surface.triangle == 0xffff
             ? fTunnelCost
             : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge.surface, length);
}
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: mesh IDs, triangle indices, and linked frontier nodes in the path
// search.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            if (storage)
              node = ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle;
            else
              node = 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->Goal_Location));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408b8680  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy {
  void *context[3];
  float fallback;
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint Goal_Location;
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          BSTBTreePolicy &index = search->frontierState.index;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            if (storage)
              node = ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle;
            else
              node = 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->Goal_Location));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408b9630  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_2ebd2f63(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_2ebd2f63(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatCoverSearch;
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1408b9630
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyCovered,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408b9c20  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingSearchPolicyCovered {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const PathTriangle &t, const NiPoint3 &p,
                          signed char f)
      : surface(t), position(p), distance(0), edge(0), depth(0), flags(f) {}
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  AStarNode(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
  bool IsTunnel() const { return ((TriangleFlags >> 6) & 1) != 0; }
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_2ebd2f63(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_2ebd2f63(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
class CombatNavmeshSearch;
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *pBuilder;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>);
};
class CombatPathingGoalPolicyCovered {
  char policy[16];
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const;
};
class CombatPathingSearchPolicyCovered
    : public CombatPathingSearchPolicyStandard {
  NiPoint3 Start;
  float fDirection;
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &);
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *);
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  void ClearStorage() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle);
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = count.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingSearchPolicyCovered(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &);
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1408b9c20
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,
                          CombatPathingSearchPolicyCovered>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const CombatNavmeshSearchNode &location = apNode->NodeData;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = apNode->pParentAStarNode
                                     ? apNode->pParentAStarNode->NodeData.surface
                                     : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(location.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->pBuilder->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 delta = edgeVertexArray[1] - edgeVertexArray[0];
      float fvecSquaredLength = delta.dot(delta);
      float projection = (location.position - edgeVertexArray[0]).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      NiPoint3 point = edgeVertexArray[0];
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingSearchPolicyCovered(this, apNode, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  nodeArray.ClearStorage();
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingSearchPolicyCovered

// @f4 0x1408ba200  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_2ebd2f63(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_2ebd2f63(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicyCovered {
  char policy[16];
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1408ba200
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408ba7e0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_2ebd2f63(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_2ebd2f63(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1408ba7e0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyStandard,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyTunnel

// @f4 0x1408badd0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_2ebd2f63(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_2ebd2f63(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1408badd0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyStandard_CombatPathingSearchPolicyStandard

// @f4 0x1408bc1c0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel {
// src: PC_PDB_2019 0x1408bc1c0

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};


template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavMesh(arRhs.pNavMesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavMesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingSolution* spUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t GoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyCovered::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* goalNode = pLastSearchedNode;
        if (CombatPathingGoalPolicyCovered::RetryGoal(goalNode->NodeData, goalNode->fHeuristic)) {
            SearchQueue.AddNode(goalNode);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyTunnel

// @f4 0x1408bc280  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingSearchPolicyCovered {
// src: PC_PDB_2019 0x1408bc280

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};


template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID() const;
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    uint16_t usTriangle;

    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& arRhs)
        : pNavMesh(arRhs.pNavMesh), usTriangle(arRhs.usTriangle) {}

    __forceinline uint32_t GetKey() const {
        return (pNavMesh->GetID() << 16) | usTriangle;
    }
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    uint64_t aReqPrefix[23];
    BSPathingActorAttributes ActorAttributes;
    uint64_t aReqSuffix[12];
};

class BSPathingSolution;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingSolution* spUpdatingPath;
};

class CombatPathBuilder;

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};

class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aCovFields[2];
};

class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    uint64_t aChgFields[2];
};

class CombatPathingSearchPolicyFlank : public CombatPathingSearchPolicyStandard {
public:
    uint64_t uiFlankField;
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel : public BasePolicy {
public:
    float fTunnelCost;
    bool bTunneled;
};

class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};

class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    float fThreatHeading;

    bool CheckAngle(const NiPoint3& arLocation) const;
};

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t GoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public:
    uint64_t aRetreatFields[9];
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

class CombatPathingGoalPolicyFlee : public CombatPathingGoalPolicyRetreat {};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy {
public:
    NiPoint3 Location;
    bool bValid;
};

class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aAttackFields[18];

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float d = pSearch->pLastSearchedNode->fHeuristic;
        float h = (d > 0.0f) ? (d * 2.0f + 1024.0f) : 0.0f;
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatChargingSearchData> spSearchData;
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyCovered::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* goalNode = pLastSearchedNode;
        if (CombatPathingGoalPolicyCovered::RetryGoal(goalNode->NodeData, goalNode->fHeuristic)) {
            SearchQueue.AddNode(goalNode);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingSearchPolicyCovered

// @f4 0x1408bc340  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard {
// src: PC_PDB_2019 0x1408bc340

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* p;
};



template <class T>
class CombatFlagsT {
public:
    T Flags;
    CombatFlagsT() : Flags(0) {}
    __forceinline void Set(T aFlag, bool abVal) {
        if (abVal) {
            Flags |= aFlag;
        } else {
            Flags &= ~aFlag;
        }
    }
};

class BSFastNavmesh {
public:
    virtual ~BSFastNavmesh();
    virtual uint32_t GetID() const;
};


struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;

    BSFastNavmeshTriLocation() {}
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& arRhs)
        : BSFastNavmeshTriHandle(arRhs), Location(arRhs.Location) {}
};

struct BSFastNavmeshEdgeHandle {
    uint64_t uiEdgeData[3];
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    CombatFlagsT<char> Flags;

    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation& arLoc, bool abPreferred)
        : BSFastNavmeshTriLocation(arLoc), fDistance(0.0f), usUserData(0), ucGoalIndex(0) {
        Flags.Flags = abPreferred ? 4 : 0;
    }
};

template <class NodeT, class LinkT>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    NodeT NodeData;
    LinkT ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class NodeT, class LinkT>
class AStarQueue {
public:
    uint64_t aQueueFields[21];
    void AddNode(AStarNode<NodeT, LinkT>* apNode);
};

template <class NodeT, class LinkT, int N>
class AStarSearch : public AStarSearchBase {
public:
    typedef AStarNode<NodeT, LinkT> StarNode;
    virtual ~AStarSearch();
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);

    uint64_t aHeapAndMap[11];
    AStarQueue<NodeT, LinkT> SearchQueue;
    StarNode* pBestNodeSoFar;
    StarNode* pLastSearchedNode;
    StarNode* pStartAStarNode;
    uint64_t aTimersAndConn[7];
    bool bIsRunningInTasklet;

    StarNode* AddNode(uint64_t auiKey, const NodeT& arNodeData, float afCost, float afHeuristic);
    void BuildPathStart();
};

class CombatPathingSearchArea {
public:
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const;
};


class BSPathingCell;
class CombatPathingRequest : public BSPathingRequest {
public:
    uint32_t hActor;
    int32_t Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSPathingCell* pUpdatingPath;
};


class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    CombatPathBuilder* pBuilder;
    BSTSmartPointer<CombatPathingRequest> spRequest;
    uint64_t aArrays[9];
    const StarNode* pAlternateGoalNode;
    uint32_t eState;

protected:
    StarNode* AddWaypoint(const StarNode* apNode);
};


class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};





class CombatPathingGoalPolicy {
public:
    enum RESULT {
        RESULT_NONE = 0,
        RESULT_GOAL = 1,
        RESULT_ALTERNATE = 2,
        RESULT_RETRY = 3,
        RESULT_SKIP = 4,
        RESULT_WAYPOINT = 5
    };
    CombatNavmeshSearch* pSearch;
};

class CombatCoverSearch;

class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    NiPointer<CombatCoverSearch> spCoverSearch;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};

class CombatPathingGoalPolicyCovered : public CombatPathingGoalPolicyFindCover {};


class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover {
public:
    uint64_t GoalLocation[5];
    float fLOSDistance;

    RESULT IsGoal(const CombatNavmeshSearchNode& arNode) const;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode) const;

    __forceinline bool RetryGoal(CombatNavmeshSearchNode& arNode, float& arHeuristic) const {
        float h = (arNode.usUserData == 0xFFFF)
                      ? 1536.0f
                      : CombatPathingGoalPolicyFindCover::GetGoalHeuristic(arNode);
        if (h < 3.402823466e+38f) {
            arHeuristic = h;
            ++arNode.ucGoalIndex;
            return true;
        }
        return false;
    }
};





struct CombatDirectionalSearchData {
    uint64_t aPrefix[11];
    uint32_t uiGoalIndex;
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy {
public:
    uint64_t aStdFields[4];
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;

    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

class CombatChargingSearchData : public CombatDirectionalSearchData {};
class CombatFlankingSearchData : public CombatDirectionalSearchData {};


class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation {
public:
    NiPointer<CombatFlankingSearchData> spSearchData;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual StarNode* AddStartNode(const BSFastNavmeshTriLocation& arStartNode, float afCost);
    virtual bool IsGoalNode(const StarNode* apNode);
};

template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::IsGoalNode(
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode) {
    CombatPathingGoalPolicy::RESULT res = CombatPathingGoalPolicyCovered::IsGoal(apNode->NodeData);
    if (res == CombatPathingGoalPolicy::RESULT_WAYPOINT) {
        AddWaypoint(apNode);
        BuildPathStart();
    } else if (res == CombatPathingGoalPolicy::RESULT_ALTERNATE) {
        pAlternateGoalNode = apNode;
    } else if (res == CombatPathingGoalPolicy::RESULT_RETRY) {
        StarNode* goalNode = pLastSearchedNode;
        if (CombatPathingGoalPolicyCovered::RetryGoal(goalNode->NodeData, goalNode->fHeuristic)) {
            SearchQueue.AddNode(goalNode);
        }
    }
    return res == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCovered_CombatPathingSearchPolicyStandard

// @f4 0x1408be350  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyCovered {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCovered(void* self);
}


struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* Vertices_pBuffer;
    uint8_t pad18[0x10];
    BSNavmeshTriangle* Triangles_pBuffer;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x3c];
    uint8_t bTunneled;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int eresult = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyCovered(this);
    if (this->bTunneled) {
        Array<Item24>* linkArray = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(linkArray, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const BSNavmeshTriangle& tri = mesh->Triangles_pBuffer[arr[idx].usTriangle];
            const NiPoint3* verts = mesh->Vertices_pBuffer;
            NiPoint3 s = verts[tri.Vertices[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.Vertices[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.usTriangle = arr[0].usTriangle;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.iEdgeIndex = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(linkArray, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return eresult;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyCovered

// @f4 0x1408be5a0  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyStandard {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyStandard(void* self);
}

struct NiPoint3 {
    float x;
    float y;
    float z;
    NiPoint3& operator+=(const NiPoint3& o) {
        x += o.x;
        y += o.y;
        z += o.z;
        return *this;
    }
};

struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* Vertices_pBuffer;
    uint8_t pad18[0x10];
    BSNavmeshTriangle* Triangles_pBuffer;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct Item24 {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<Item24>* arr, uint32_t idx, const Item24* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<Item24> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x54];
    uint8_t bTunneled;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<Item24>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int eresult = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyStandard(this);
    if (this->bTunneled) {
        Array<Item24>* linkArray = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(linkArray, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const BSNavmeshTriangle& tri = mesh->Triangles_pBuffer[arr[idx].usTriangle];
            const NiPoint3* verts = mesh->Vertices_pBuffer;
            NiPoint3 s = verts[tri.Vertices[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.Vertices[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.usTriangle = arr[0].usTriangle;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    Item24 tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.iEdgeIndex = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(linkArray, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return eresult;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyStandard
