// Functions of shared/pathfinding/searches/NavMeshSearchSLPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include "types/BSNavmeshTriangle.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"

// @f4 0x14078e040  shared/pathfinding/searches/NavMeshSearchSLPoint.cpp:118
namespace ns_NavMeshSearchSLPoint_IsGoalNode {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator+(const NiPoint3 &p) const {
    return NiPoint3(x + p.x, y + p.y, z + p.z);
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
  float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
  float Length() const { return sqrtf(Dot(*this)); }
  float DistanceSquared2D(const NiPoint3 &p) const {
    float dx = x - p.x, dy = y - p.y;
    return dx * dx + dy * dy;
  }
  float Unitize() {
    float length = Length();
    if (length > 1.0e-6f) {
      float factor = 1.0f / length;
      x *= factor;
      y *= factor;
      z *= factor;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
};
struct BSNavmeshVertex {
  NiPoint3 location;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  const T &operator[](unsigned i) const {
    return static_cast<const T *>(this->data)[i];
  }
};
class BSNavmesh {
public:
  char meshData[0x10];
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  void GetCircumCenter2D(unsigned short, NiPoint3 &) const;
  void GetTriangleVertices(unsigned short, const BSNavmeshVertex *&,
                           const BSNavmeshVertex *&,
                           const BSNavmeshVertex *&) const;
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
template <class Data, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  Data NodeData;
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;
class PathingRequestSafeStraightLine {
public:
  char requestData[0x58];
  NiPoint3 goalPosition;
  char pathingData[0xc0 - 0x64];
  float fRadius;
};
template <class T> class BSScrapArray;
class NavMeshSearchSLPoint {
public:
  virtual bool IsGoalNode(const Node *apNode);
  bool CheckPointOnGoalCircle(const NiPoint3 &, const NiPoint3 &, BSNavmesh *,
                              NiPoint3 &);
  char searchData[0x1b8 - 8];
  NiPoint3 GoalLocation, RightUnitVector, TestStartPoint;
  const PathingRequestSafeStraightLine &rCurrentRequest;
  const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  float fMinValidRadius, fMaxValidRadius;
};
// src: PC_PDB_2019 0x14078e040
bool NavMeshSearchSLPoint::IsGoalNode(const Node *apNode) {
  BSNavmesh *pmesh = apNode->NodeData.mesh;
  unsigned short itriIndex = apNode->NodeData.triangle;
  const NiPoint3 target = rCurrentRequest.goalPosition;
  NiPoint3 targetLoc = target;
  NiPoint3 circumCenter;
  pmesh->GetCircumCenter2D(itriIndex, circumCenter);
  float fdistanceSqr = target.DistanceSquared2D(circumCenter);
  const NiPoint3 &v =
      pmesh->Vertices[pmesh->Triangles[itriIndex].Vertices[0]].location;
  NiPoint3 circumCenterToVert0Vec = v;
  circumCenterToVert0Vec.x -= circumCenter.x;
  circumCenterToVert0Vec.y -= circumCenter.y;
  circumCenterToVert0Vec.z -= circumCenter.z;
  float radius = circumCenterToVert0Vec.Length();
  float outer = radius + fMaxValidRadius;
  if (fdistanceSqr <= outer * outer) {
    float inner = fMinValidRadius - radius;
    if (!(inner > 0.0f && fdistanceSqr < inner * inner)) {
      NiPoint3 validPoint;
      if (CheckPointOnGoalCircle(apNode->NodeData.Location, targetLoc, pmesh,
                                 validPoint)) {
        GoalLocation = validPoint;
        return true;
      }
      if (radius > rCurrentRequest.fRadius) {
        const BSNavmeshVertex *pverts[3];
        pmesh->GetTriangleVertices(itriIndex, pverts[0], pverts[1], pverts[2]);
        float maxProjection = RightUnitVector.Dot(pverts[0]->location - target);
        float minProjection = maxProjection;
        for (int i = 1; i < 3; ++i) {
          float projection = RightUnitVector.Dot(pverts[i]->location - target);
          if (projection > maxProjection)
            maxProjection = projection;
          else if (projection < minProjection)
            minProjection = projection;
        }
        if (minProjection < 0.0f && maxProjection > 0.0f) {
          NiPoint3 start = TestStartPoint + RightUnitVector * minProjection;
          NiPoint3 end = TestStartPoint + RightUnitVector * maxProjection;
          NiPoint3 translatedTestVec = end - start;
          float length = translatedTestVec.Unitize();
          float numSteps = ceilf(length / rCurrentRequest.fRadius);
          float step = length / numSteps;
          float fsamplePoint = step * 0.5f;
          NiPoint3 testPoint;
          for (int i = 0; i < (int)numSteps; ++i, fsamplePoint += step) {
            testPoint = start + translatedTestVec * fsamplePoint;
            if (CheckPointOnGoalCircle(testPoint, targetLoc, pmesh,
                                       validPoint)) {
              GoalLocation = validPoint;
              return true;
            }
          }
        }
      }
    }
  }
  return false;
}
}   // namespace ns_NavMeshSearchSLPoint_IsGoalNode
