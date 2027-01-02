// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <cmath>
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "Actor.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSTTuple3.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/BSPathingLOSMap.h"
#include "types/CombatPathingGoalPolicyFollow.h"
#include "enums/BSContainer.h"

// @f4 0x1411f9780  game/ai/combat/CombatPathUtilities.cpp:692
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatPathingSolution_FindClosestPoint {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

static const float kMaxFloat = FLT_MAX;
extern unsigned iCombatPathingSplineSubSegmentCount_uValue_str;

class BSPathingSpline {
  public:
    NiPoint3 cubic, quadratic, linear, origin, SplineDelta;
    float fOneOverDeltaSqrXYLength;
    BSPathingSpline()
        : cubic(NiPoint3::ZERO), quadratic(NiPoint3::ZERO), linear(NiPoint3::ZERO), origin(NiPoint3::ZERO),
          SplineDelta(NiPoint3::ZERO), fOneOverDeltaSqrXYLength(FLT_MAX) {}

    void Evaluate(float t, NiPoint3& point) const {
        point = ((cubic * t + quadratic) * t + linear) * t;
        if (fOneOverDeltaSqrXYLength != kMaxFloat) {
            point.z = (point.x * SplineDelta.x + point.y * SplineDelta.y) * SplineDelta.z *
                      fOneOverDeltaSqrXYLength;
        }
        point += origin;
    }
};

// SetKeys receives the spline as its first argument before the two position and tangent pairs.
// @f4-second-body 0x1400dce30
void BSPathingSpline_SetKeys_NiPoint3(BSPathingSpline* self, const NiPoint3& arLocation1, const NiPoint3& arTangent1,
                   const NiPoint3& arLocation2, const NiPoint3& arTangent2, bool ab3DSpace) {
    self->cubic = arLocation1 * 2.0f;
    self->cubic += arLocation2 * -2.0f;
    self->cubic += arTangent1 * 1.0f;
    self->cubic += arTangent2 * 1.0f;
    self->quadratic = arLocation1 * -3.0f;
    self->quadratic += arLocation2 * 3.0f;
    self->quadratic += arTangent1 * -2.0f;
    self->quadratic += arTangent2 * -1.0f;
    self->linear = arTangent1;
    self->origin = arLocation1;
    self->SplineDelta = arLocation2;
    self->SplineDelta -= arLocation1;

    if (ab3DSpace) {
        self->fOneOverDeltaSqrXYLength = FLT_MAX;
        return;
    }
    const float lengthSquared = self->SplineDelta.SqrXYLength();
    if (lengthSquared > 0.001f)
        self->fOneOverDeltaSqrXYLength = 1.0f / lengthSquared;
    else
        self->fOneOverDeltaSqrXYLength = FLT_MAX;
}

namespace CombatMathUtilities {
class LineSegment {
  public:
    NiPoint3 Start, Vector;
    float fSquaredLength;
    LineSegment(const NiPoint3& a, const NiPoint3& b)
        : Start(a), Vector(b - a), fSquaredLength(Vector.Dot(Vector)) {}
};
void CalculateClosestPoint(const LineSegment& arSegment, const NiPoint3& arPoint, NiPoint3& arClosestPoint);
}

struct CurveKnot {
    NiPoint3 position;
    unsigned char knotData[44];
    NiPoint3 tangent;
    float parameter;
};
struct BSPathingSolution {
    unsigned char pathData[0x90];
    CurveKnot* CurrentPathingNodes_pBuffer;
};
struct Segment {
    NiPoint3 Start, End;
    unsigned uiIndex;
    float fPosition;
};
static inline float Ceiling(float value) {
    float rounded = static_cast<float>(static_cast<int>(value));
    if (rounded - value < 0.0f)
        rounded += 1.0f;
    return rounded;
}

struct CombatPathingSolution {
    BSPathingSolution* spPath;
    float fPosition;
    NiPoint3 CombatPathingSolution_FindClosestPoint(const Segment& sample, const NiPoint3& query) const;
};

NiPoint3 CombatPathingSolution::CombatPathingSolution_FindClosestPoint(const Segment& arSegment, const NiPoint3& arLocation) const {
    BSPathingSpline spline;
    float bestDistanceSquared = kMaxFloat;
    NiPoint3 nearest = arSegment.End;
    const unsigned key = arSegment.uiIndex;
    const CurveKnot* knots = spPath->CurrentPathingNodes_pBuffer;
    const CurveKnot& a = knots[key];
    const CurveKnot& b = knots[key + 1];
    BSPathingSpline_SetKeys_NiPoint3(&spline, a.position, a.tangent, b.position, b.tangent, false);
    NiPoint3 previous;
    spline.Evaluate(arSegment.fPosition, previous);
    unsigned index;
    if (fPosition > 0.0f)
        index = static_cast<int>(Ceiling(fPosition));
    else
        index = 1;
    const float fpositionDelta = 1.0f / iCombatPathingSplineSubSegmentCount_uValue_str;
    for (; index <= iCombatPathingSplineSubSegmentCount_uValue_str; ++index) {
        float t = index * fpositionDelta;
        if (t >= 1.0f)
            t = 1.0f;
        NiPoint3 current;
        spline.Evaluate(t, current);
        CombatMathUtilities::LineSegment splineSegment(previous, current);
        NiPoint3 currentClosestPoint;
        CombatMathUtilities::CalculateClosestPoint(splineSegment, arLocation, currentClosestPoint);
        NiPoint3 diff = currentClosestPoint - arLocation;
        float distanceSquared = diff.Dot(diff);
        if (distanceSquared < bestDistanceSquared) {
            nearest = currentClosestPoint;
            bestDistanceSquared = distanceSquared;
        }
        previous = current;
    }
    return nearest;
}
}   // namespace ns_CombatPathingSolution_FindClosestPoint
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1411fabc0  game/ai/combat/CombatPathUtilities.cpp:1043
namespace ns_CombatPathingGoalPolicyRetreat_GetHeuristic {

struct NiPoint3
{
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& other) const
    {
        NiPoint3 difference = {x - other.x, y - other.y, z - other.z};
        return difference;
    }

    float Dot(const NiPoint3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    float SqrLength() const { return Dot(*this); }
};

class BSFastNavmeshTriLocation
{
public:
    unsigned char unk00[0x10];
    NiPoint3 location;
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {};
class CombatPathingGoalPolicyRetreat
{
public:
    unsigned char unk00[8];
    NiPoint3 Location;
    float fMinDistance;
    float GetHeuristic(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x1411fabc0
float CombatPathingGoalPolicyRetreat::GetHeuristic(const CombatNavmeshSearchNode& arNode)
{
    const float minimum = fMinDistance;
    const float minSquared = minimum * minimum;
    const float fsquaredDistance = (arNode.location - Location).SqrLength();
    float fheuristic = 0.0f;
    if (fsquaredDistance < minSquared)
        fheuristic = minimum - sqrtf(fsquaredDistance);
    return fheuristic;
}

}   // namespace ns_CombatPathingGoalPolicyRetreat_GetHeuristic

// @f4 0x1411fc370  game/ai/combat/CombatPathUtilities.cpp:607
namespace ns_CombatPathUtilities_lambda_3d75c1ac_operator_call {

struct PathLine {
  NiPoint3 origin, direction;
  float lengthSquared;
  PathLine(const NiPoint3 &a, const NiPoint3 &b)
      : origin(a), direction(b - a), lengthSquared(direction.SqrLength()) {}
  float project(const NiPoint3 &point) const {
    return direction.Dot(point - origin) / lengthSquared;
  }
};
struct CombatPathingSolution_Segment {
  NiPoint3 Start, End;
  unsigned uiIndex;
  float fPosition;
};
struct CurveSearch {
  NiPoint3 CombatPathingSolution_FindClosestPoint(const CombatPathingSolution_Segment &span, const NiPoint3 &query) const;
};
struct PathHit {
  NiPoint3 point;
  float distance;
  int compare(const PathHit &other) const {
    if (other.distance > distance)
      return 1;
    if (distance > other.distance)
      return -1;
    return 0;
  }
  PathHit(const NiPoint3 &p, float d) : point(p), distance(d) {}
};

class ScrapHeap;
bool BSTArrayBase_InsertUninitialized(BSTArrayBase &,
                   BSTArrayAllocatorFunctor<BSScrapArrayAllocator> &, void *,
                   unsigned, unsigned, unsigned);
struct PathHits : BSScrapArrayAllocator, BSTArrayBase {
  PathHit &at(unsigned i) { return static_cast<PathHit *>(data)[i]; }
  void find(const PathHit &hit, unsigned &result) {
    unsigned index = ~0u;
    int lo = 0;
    if (!size)
      index = 0;
    else {
      int hi = size - 1;
      while (lo <= hi && index == ~0u) {
        unsigned mid = lo + ((hi - lo) >> 1);
        int order = at(mid).compare(hit);
        if (order < 0)
          hi = mid - 1;
        else if (order > 0)
          lo = mid + 1;
        else
          index = mid;
      }
      if (index == ~0u)
        index = lo;
    }
    result = index;
  }
};
struct PathVisitor {
  const NiPoint3 &query;
  const CurveSearch &curve;
  float &limit;
  PathHits &hits;
};
int CombatPathUtilities_lambda_3d75c1ac_operator_call(PathVisitor &visitor, const CombatPathingSolution_Segment &arPathSegment) {
  NiPoint3 a = arPathSegment.Start;
  NiPoint3 b = arPathSegment.End;
  PathLine line(a, b);
  float t = line.project(visitor.query);
  if (t >= 0.0f) {
    NiPoint3 closestPoint =
        t >= 1.0f ? b : visitor.curve.CombatPathingSolution_FindClosestPoint(arPathSegment, visitor.query);
    float fdistanceSquared = (closestPoint - visitor.query).SqrLength();
    if (fdistanceSquared < visitor.limit) {
      PathHit hit(closestPoint, fdistanceSquared);
      PathHits &hits = visitor.hits;
      unsigned index;
      hits.find(hit, index);
      if (index != ~0u) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&hits);
        if (BSTArrayBase_InsertUninitialized(hits, allocator, hits.data, hits.capacity, index,
                          sizeof(PathHit)))
          new (static_cast<PathHit *>(hits.data) + index) PathHit(hit);
      }
    }
  } else {
    if (arPathSegment.fPosition > 0.0f) {
      float d = (a - visitor.query).SqrLength();
      visitor.limit = visitor.limit < d ? visitor.limit : d;
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_CombatPathUtilities_lambda_3d75c1ac_operator_call

// @f4 0x1411fd0f0  game/ai/combat/CombatUtilities.h:139
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(void* a, void* b); // squared distance

// Reasoned: the distance between this object's position (0x08) and another's.
struct CombatUtilities_CalculateDistance_Object
{
    float CombatUtilities_CalculateDistance(const CombatUtilities_CalculateDistance_Object* other) const;

    uint64_t spObject;
    void*    pObject; // 0x08
};

float CombatUtilities_CalculateDistance_Object::CombatUtilities_CalculateDistance(const CombatUtilities_CalculateDistance_Object* other) const
{
    return sqrtf(CombatUtilities_CalculateDistanceSquared_TESObjectREFR(pObject, other->pObject));
}

// @f4 0x141225420  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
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
extern int BSTArray_ForEach_lambda_32c8a2a2(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_32c8a2a2(this, visitor) == BSContainer::Continue;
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
class BSPathingLOSGridMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class CombatPathingSolution {
public:
  BSTSmartPointer<BSPathingSolution> spSolution;
};
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  BSPointerHandle<Actor> hFollowTarget;
  float fTargetDistance;
  float fPathingRadius;
  float fFollowDistance;
  BSTArray<BSTTuple3<unsigned int, float, NiPoint3> > PathPoints;
  int iStartIndex;
  int iEndIndex;
  CombatPathingSolution TargetPath;
  float fTargetPathDistance;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141225420
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFollow,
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x141225a10  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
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
extern int BSTArray_ForEach_lambda_32c8a2a2(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_32c8a2a2(this, visitor) == BSContainer::Continue;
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
class BSPathingLOSGridMap;
template <class T> class BSPointerHandle {
public:
  unsigned int uiHandle;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class CombatPathingSolution {
public:
  BSTSmartPointer<BSPathingSolution> spSolution;
};
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
  BSPointerHandle<Actor> hFollowTarget;
  float fTargetDistance;
  float fPathingRadius;
  float fFollowDistance;
  BSTArray<BSTTuple3<unsigned int, float, NiPoint3> > PathPoints;
  int iStartIndex;
  int iEndIndex;
  CombatPathingSolution TargetPath;
  float fTargetPathDistance;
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x141225a10
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFollow,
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard
