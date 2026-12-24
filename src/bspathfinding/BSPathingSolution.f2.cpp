// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x14249cbd0
namespace ns_BSPathingSolution_ComputeVirtualPathLength_u_int_u_int {
class BSVirtualPathingNode
{
public:
	float x;
	float y;
	float z;
	unsigned int unk0C;
	unsigned int unk10;
	unsigned int unk14;
	unsigned int unk18;
	unsigned int unk1C;
	unsigned int unk20;
	unsigned int unk24;
	unsigned int unk28;
	unsigned int unk2C;
	unsigned int unk30;
	unsigned int unk34;

	bool IsVirtualTeleportDoorNode() const;
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
	unsigned int uiFlags;
	union
	{
		T* pHeap;
		char cLocal[sizeof(T) * N];
	};
	unsigned int uiSize;
	const T* GetData() const { return (uiFlags & 0x80000000) ? (const T*)cLocal : pHeap; }
	const T& operator[](unsigned int i) const { return GetData()[i]; }
};

class BSIntrusiveRefCounted
{
public:
	volatile unsigned int uiRefCount;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
	BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
	int iFirstLoadedVirtualNodeIndex;
	int iLastLoadedVirtualNodeIndex;

	float ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const;
};

// src: PC_PDB_2019 0x14249cbd0
float BSPathingSolution::ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const
{
	float fLength = 0.0f;
	for (unsigned int i = aiFirstNode + 1; i <= aiLastNode; ++i)
	{
		const BSVirtualPathingNode& kPrev = VirtualPathingNodes[i - 1];
		if (!kPrev.IsVirtualTeleportDoorNode())
		{
			const BSVirtualPathingNode& kCur = VirtualPathingNodes[i];
			float fDX = kCur.x - kPrev.x;
			float fDY = kCur.y - kPrev.y;
			fLength += sqrtf(fDX * fDX + fDY * fDY);
		}
	}
	return fLength;
}
}   // namespace ns_BSPathingSolution_ComputeVirtualPathLength_u_int_u_int

// @f4 0x14249ccb0
namespace ns_BSPathingSolution_ComputeVirtualDistanceBetweenParameters {
struct Point2 {
  float x, y;
  Point2(float a, float b) : x(a), y(b) {}
  Point2 operator-(const Point2 &b) const { return Point2(x - b.x, y - b.y); }
  float length() const { return sqrtf(x * x + y * y); }
};
struct PathNode {
  Point2 position;
  char pathState[48];
};

extern bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(const PathNode *node);

struct SmallPathNodes {
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    PathNode *heap;
    unsigned char local[sizeof(PathNode) * 2];
  } nodes;
  unsigned count;

  const PathNode *data() const {
    return local ? reinterpret_cast<const PathNode *>(nodes.local) : nodes.heap;
  }
  const PathNode &operator[](unsigned i) const { return data()[i]; }
};
struct Path {
  void *owner;
  SmallPathNodes points;
  const PathNode &operator[](unsigned i) const { return points[i]; }
  float segmentLength(unsigned i, unsigned next) const {
    const PathNode &a = (*this)[i];
    const PathNode &b = (*this)[next];
    return (b.position - a.position).length();
  }
};

float BSPathingSolution_ComputeVirtualDistanceBetweenParameters(const Path &path, float start, float end) {
  float total = 0.0f;
  if (path.points.count >= 2) {
    float span = end - start;
    if (span > 0.0001f) {
      unsigned first = static_cast<unsigned>(start);
      unsigned last = static_cast<unsigned>(end - 0.0001f);
      if (first == last) {

        const PathNode &a = path[first];
        const PathNode &b = path[first + 1];
        if (!BSVirtualPathingNode_IsVirtualTeleportDoorNode(&a)) {
          Point2 delta = b.position - a.position;
          total = delta.length() * span;
        }
      } else {
        float beginFraction = start - first;
        total = beginFraction * path.segmentLength(first, first + 1);
        float endFraction = end - last;
        total += endFraction * path.segmentLength(last, last + 1);
        for (unsigned i = first + 1; i < last; ++i)
          total += path.segmentLength(i, i + 1);
      }
    }
  }
  return total;
}
}   // namespace ns_BSPathingSolution_ComputeVirtualDistanceBetweenParameters

// @f4 0x14249d0b0
namespace ns_BSPathingSolution_ComputeDetailedPathLength {
struct PathPoint {
    float x, y, z;

    float distanceTo(const PathPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct PathNode {
    PathPoint position;
    unsigned char nodeData[60];
};

struct PathNodes : BSTArrayHeapAllocator, BSTArrayBase {
    const PathNode& operator[](unsigned index) const {
        return static_cast<const PathNode*>(data)[index];
    }
};

struct NavigationPath {
    unsigned char pathState[0x90];
    PathNodes nodes;
};

float BSPathingSolution_ComputeDetailedPathLength(const NavigationPath* path) {
    float length = 0.0f;
    for (unsigned i = 1; i < path->nodes.size; ++i) {
        length += path->nodes[i].position.distanceTo(path->nodes[i - 1].position);
    }
    return length;
}
}   // namespace ns_BSPathingSolution_ComputeDetailedPathLength

// @f4 0x14249d690
namespace ns_BSPathingSolution_ComputeDistanceToNode {
struct PathPoint {
    float x, y, z;

    float distanceTo(const PathPoint& other) const {
        const float dx = x - other.x;
        const float dy = y - other.y;
        const float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }
};

struct PathNode {
    PathPoint position;
    unsigned char nodeData[60];
};

struct PathNodes : BSTArrayHeapAllocator, BSTArrayBase {
    const PathNode& operator[](unsigned index) const {
        return static_cast<const PathNode*>(data)[index];
    }
};

struct NavigationPath {
    unsigned char pathState[0x90];
    PathNodes nodes;
};

extern float BSPathingSolution_ComputeDetailedPathLength(const NavigationPath* path);

float BSPathingSolution_ComputeDistanceToNode(const NavigationPath* path, unsigned endIndex) {
    if (!path->nodes.size)
        return 0.0f;
    if (endIndex >= path->nodes.size - 1)
        return BSPathingSolution_ComputeDetailedPathLength(path);
    float length = 0.0f;
    for (unsigned i = 0; i < endIndex; ++i) {
        length += path->nodes[i].position.distanceTo(path->nodes[i + 1].position);
    }
    return length;
}
}   // namespace ns_BSPathingSolution_ComputeDistanceToNode

// @f4 0x14249d8e0
namespace ns_BSPathingSolution_ComputeDistanceBetweenNodes {
struct CurveVector
{
    float x, y, z;

    CurveVector(float a, float b, float c) : x(a), y(b), z(c)
    {
    }
    CurveVector operator-(const CurveVector &other) const
    {
        return CurveVector(x - other.x, y - other.y, z - other.z);
    }
    float lengthSquared() const
    {
        return x * x + y * y + z * z;
    }
};

struct CurveKnot
{
    CurveVector position;
    unsigned char knotData[44];
    CurveVector tangent;
    float parameter;
};
struct KnotStorage
{
    CurveKnot *knots;
    unsigned capacity;
};
struct CurvePath
{
    unsigned char pathData[0x90];
    KnotStorage storage;
    unsigned count;
};

// src: reasoned from the waypoint range and accumulated segment lengths
float MeasurePathLength(const CurvePath &path, unsigned first, unsigned last)
{
    float distance = 0.0f;
    if (path.count) {
        unsigned end = last < path.count - 1 ? last : path.count - 1;
        for (unsigned i = first; i < end; ++i) {
            CurveVector delta = path.storage.knots[i].position - path.storage.knots[i + 1].position;
            distance += sqrtf(delta.lengthSquared());
        }
    }
    return distance;
}
}   // namespace ns_BSPathingSolution_ComputeDistanceBetweenNodes

// @f4 0x14249dde0
namespace ns_BSPathingSolution_ComputeLocationFromParameter {
class __declspec(align(16)) NiPoint3A : public NiPoint3 { public: void Set(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; } };
extern NiPoint3 NiPoint3_ZERO_2;
extern float real_7f7fffff;
class BSPathingSpline {
    NiPoint3 start,end,tangentA,tangentB,offset; float scale;
public:
    BSPathingSpline():start(NiPoint3_ZERO_2),end(NiPoint3_ZERO_2),tangentA(NiPoint3_ZERO_2),tangentB(NiPoint3_ZERO_2),offset(NiPoint3_ZERO_2),scale(real_7f7fffff) {}
    void SetKeys(const NiPoint3&,const NiPoint3&,const NiPoint3&,const NiPoint3&,bool);
    void Interpolate(float,NiPoint3&);
};
struct BSPathingNode { NiPoint3 position; char pathData[44]; NiPoint3 tangent; unsigned flags; };
class BSPathingSolution {
    char virtualNodes[144]; BSTArrayHeapAllocator currentNodes; BSTArrayBase nodeCount;
    const BSPathingNode& node(unsigned i) const { return static_cast<const BSPathingNode*>(currentNodes.data)[i]; }
public: bool ComputeLocationFromParameter(float,NiPoint3A&) const;
};
// src: PC_PDB_2019 0x14249dde0
bool BSPathingSolution::ComputeLocationFromParameter(float parameter,NiPoint3A& out) const {
    unsigned last = nodeCount.size - 1;
    int index = static_cast<int>(parameter);
    float fraction = parameter - index;
    bool valid = index >= 0;
    if (valid) {
        if (index < static_cast<int>(last)) {
            BSPathingSpline spline;
            const BSPathingNode& a = node(index);
            const BSPathingNode& b = node(index+1);
            spline.SetKeys(a.position,a.tangent,b.position,b.tangent,false);
            spline.Interpolate(fraction,out);
        } else {
            out.Set(node(last).position);
            valid = index == static_cast<int>(last) && fraction == 0.0f;
        }
    } else out.Set(node(last).position);
    return valid;
}
}   // namespace ns_BSPathingSolution_ComputeLocationFromParameter

// @f4 0x14249f330
namespace ns_BSPathingSolution_ComputeDistanceFromPathAndGoal {
extern const float real_7f7fffff;

struct PathSpaceRef;

class PathSpace {
public:
    virtual ~PathSpace();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual bool IsCompatible(const PathSpaceRef& other) const;
};

struct PathSpaceRef {
    PathSpace* object;

    PathSpace* operator->() const { return object; }
};

// A position on a path together with the space it lies in.
struct PathLocation {
    float x;
    float y;
    float z;
    float unk0C;
    void* unk10;
    void* unk18;
    PathSpaceRef space;

    const PathSpaceRef& BSPathingLocation_GetCell() const;
};

struct PathProjection {
    float x;
    float y;
    float z;
    float distance;
    float horizontalDistance;
    float distanceFromStart;
    float distanceToEnd;
};

struct PathLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const PathLocation* GetData() const { return size == 0 ? 0 : static_cast<const PathLocation*>(data); }
};

float FindClosestPointFunctor(const void* path, float parameter);

class PathFollower {
public:
    bool BSPathingSolution_ComputeDistanceFromPathAndGoal(const PathLocation& location, PathProjection& projection);

    void BSPathingSolution_FindClosestPointOnPathImpl(float (*distance)(const void*, float), const PathLocation& location, float start, float* parameter, PathProjection& projection);
    float BSPathingSolution_ComputeDistanceBetweenParameters(float from, float to);

    PathLocationArray& GetLocations() { return *reinterpret_cast<PathLocationArray*>(reinterpret_cast<uint8_t*>(this) + 0x90); }
};

bool PathFollower::BSPathingSolution_ComputeDistanceFromPathAndGoal(const PathLocation& location, PathProjection& projection) {
    if (GetLocations().size != 0) {
        PathSpace* space = location.BSPathingLocation_GetCell().object;
        const PathSpaceRef& other = GetLocations().GetData()->BSPathingLocation_GetCell();
        if (space->IsCompatible(other)) {
            float parameter = real_7f7fffff;
            BSPathingSolution_FindClosestPointOnPathImpl(FindClosestPointFunctor, location, 0.0f, &parameter, projection);
            float dx = projection.x - location.x;
            float dy = projection.y - location.y;
            float dz = projection.z - location.z;
            projection.distance = sqrtf(dx * dx + dy * dy + dz * dz);
            projection.horizontalDistance = sqrtf(dx * dx + dy * dy);
            projection.distanceFromStart = BSPathingSolution_ComputeDistanceBetweenParameters(0.0f, parameter);
            projection.distanceToEnd = BSPathingSolution_ComputeDistanceBetweenParameters(parameter, static_cast<float>(GetLocations().GetSize() - 1));
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathingSolution_ComputeDistanceFromPathAndGoal

// @f4 0x14249f470
namespace ns_BSPathingSolution_FindMaximumSpeedAtParameter {
// src: PC_PDB_2019 0x14249f470
class NiPoint3
{
public:
    float GetZAngleFromVector() const;
    float x, y, z;
};
extern const NiPoint3 NiPoint3_ZERO_2; // NiPoint3::ZERO

namespace MovementUtils
{
    float ComputeSpeedToReachMaxSpeedOnCurveAtDistance(float afA, float afB, float afC, float afDistance, float afAngle);
}

static inline float NormalizeAngle(float afAngle)
{
    if (afAngle > 3.14159265f)
        return fmodf(afAngle - -3.14159265f, 6.28318531f) - 3.14159265f;
    if (afAngle < -3.14159265f)
        return fmodf(afAngle - -3.14159265f, 6.28318531f) + 3.14159265f;
    return afAngle;
}

class BSPathingSolution
{
public:
    bool FindTangentOnPath(float afParameter, NiPoint3& arTangent) const;
    float FindMaximumSpeedAtParameter(float aCurrentYawAngleC, float aParameterC, float aParameterDistanceC, float afA, float afB, float afC) const;
};

float BSPathingSolution::FindMaximumSpeedAtParameter(float aCurrentYawAngleC, float aParameterC, float aParameterDistanceC, float afA, float afB, float afC) const
{
    float fSpeed = 3.402823466e+38f;
    NiPoint3 tangentOnPath = NiPoint3_ZERO_2;
    if (FindTangentOnPath(aParameterC, tangentOnPath) && (tangentOnPath.x != 0.0f || tangentOnPath.y != 0.0f))
    {
        float fAngle = NormalizeAngle(tangentOnPath.GetZAngleFromVector() - aCurrentYawAngleC);
        fSpeed = MovementUtils::ComputeSpeedToReachMaxSpeedOnCurveAtDistance(afA, afB, afC, aParameterDistanceC, fAngle);
    }
    return fSpeed;
}
}   // namespace ns_BSPathingSolution_FindMaximumSpeedAtParameter

// @f4 0x14249f590
namespace ns_BSPathingSolution_FindMaximumSpeedAtDistanceAheadOfParameter {
class NiPoint3 {
public:
    float GetZAngleFromVector() const;
    bool IsZeroXY() const { return x == 0.0f && y == 0.0f; }

    float x;
    float y;
    float z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSPathingNode;

class BSPathingSpline {
public:
    class SqrLengthFromPointFunctor {
    public:
        explicit SqrLengthFromPointFunctor(const NiPoint3& point) : point(&point) {}

    private:
        const NiPoint3* point;
    };
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingSolution {
public:
    bool ComputeLocationFromParameter(float parameter, NiPoint3A& location) const;
    bool FindTangentOnPath(float parameter, NiPoint3& tangent) const;
    float FindMaximumSpeedAtParameter(float heading, float parameter, float distance, float acceleration,
                                      float maxTurnRate, float maxSpeed);
    float FindMaximumSpeedAtDistanceAheadOfParameter(float parameter, float distance, float acceleration,
                                                     float maxTurnRate, float maxSpeed);


    bool FindPointOnPath(float parameter, float distance, bool forward, float& parameterOut,
                         NiPoint3A& locationOut, float tolerance) const
    {
        bool found = HasPath();
        if (found) {
            NiPoint3A location;
            ComputeLocationFromParameter(parameter, location);
            BSPathingSpline::SqrLengthFromPointFunctor distanceFromLocation(location);
            found = FindPointOnPathImpl(distanceFromLocation, parameter, distance, forward, parameterOut, locationOut,
                                        tolerance);
        }
        return found;
    }
private:
    template <class Functor>
    bool FindPointOnPathImpl(Functor& functor, float parameter, float distance, bool forward,
                             float& parameterOut, NiPoint3& locationOut, float tolerance) const;

    bool HasPath() const { return nodes.size > 0; }

    unsigned char pathState[0x90];
    BSTArray<BSPathingNode> nodes;
};

// src: PC_PDB_2019 0x14249f590
float BSPathingSolution::FindMaximumSpeedAtDistanceAheadOfParameter(float parameter, float distance,
                                                                   float acceleration, float maxTurnRate,
                                                                   float maxSpeed)
{
    float speed = FLT_MAX;
    float parameterAhead = parameter;
    NiPoint3 tangent;
    NiPoint3A locationAhead;
    if (FindPointOnPath(parameter, distance, true, parameterAhead, locationAhead, 1.0f) &&
        FindTangentOnPath(parameter, tangent) && !tangent.IsZeroXY()) {
        speed = FindMaximumSpeedAtParameter(tangent.GetZAngleFromVector(), parameterAhead, distance, acceleration,
                                            maxTurnRate, maxSpeed);
    }
    return speed;
}
}   // namespace ns_BSPathingSolution_FindMaximumSpeedAtDistanceAheadOfParameter

// @f4 0x1424a07f0
namespace ns_FindClosestPointFunctor {
struct Vec3 { float x, y, z; };
void BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_float_NiPoint3(Vec3* a, Vec3* b, Vec3* c, float* t, Vec3* out);

bool FindClosestPointFunctor(Vec3* a, Vec3* b, Vec3* c, Vec3* closest, float* distance, float* t)
{
    BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_float_NiPoint3(a, b, c, t, closest);
    float dx = a->x - closest->x;
    float dy = a->y - closest->y;
    float dz = a->z - closest->z;
    float d2 = dx*dx;
    d2 += dy*dy;
    d2 += dz*dz;
    *distance = sqrtf(d2);
    return true;
}
}   // namespace ns_FindClosestPointFunctor

// @f4 0x1424a0c20
namespace ns_BSPathingSolution_FindClosestPointOnPathImpl {
struct CurveVector
{
    float x, y, z;

    CurveVector()
    {
    }
    CurveVector(const CurveVector &other) : x(other.x), y(other.y), z(other.z)
    {
    }

    CurveVector &operator=(const CurveVector &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const CurveVector NiPoint3_ZERO_2;
extern const float real_41200000;
extern const CurveVector NiPoint3_INFINITY_POINT3;

struct HermiteSegment;
void BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool(HermiteSegment &, const CurveVector &, const CurveVector &, const CurveVector &,
                   const CurveVector &, bool);
struct HermiteSegment
{
    CurveVector cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
    HermiteSegment()
        : cubic(NiPoint3_ZERO_2), quadratic(NiPoint3_ZERO_2), linear(NiPoint3_ZERO_2), origin(NiPoint3_ZERO_2),
          displacement(NiPoint3_ZERO_2), inversePlanarLengthSquared(FLT_MAX)
    {
    }
};

struct CurveKnot
{
    CurveVector position;
    unsigned char knotData[44];
    CurveVector tangent;
    float parameter;
};
struct CurvePath
{
    unsigned char pathData[0x90];
    CurveKnot *knots;
    unsigned capacity;
    unsigned allocationState;
    unsigned count;
};

typedef bool (*CurveTest)(void*, const CurveVector&, const CurveVector&, CurveVector&, float&, float&);
void BSPathingSpline_FindClosestPointOnSpline(const HermiteSegment*, CurveTest, void*, float, unsigned, float&, CurveVector&, float&);

void BSPathingSolution_FindClosestPointOnPathImpl(const CurvePath* path, CurveTest test, CurveVector& query, float start,
                   float& parameter, CurveVector& point)
{
    unsigned count = path->count;
    unsigned initial = static_cast<unsigned>(start);
    if (initial + 1 < count) {
        unsigned key = initial;
        float local = start - static_cast<float>(key);
        float bestParameter = 0.0f;
        CurveVector bestPoint = NiPoint3_INFINITY_POINT3;
        float bestDistance = FLT_MAX;
        bool searching = true;
        for (; key + 1 < count && searching; ++key) {
            HermiteSegment segment;
            const CurveKnot& a = path->knots[key];
            const CurveKnot& b = path->knots[key + 1];
            BSPathingSpline_SetKeys_NiPoint3_NiPoint3_NiPoint3_NiPoint3_bool(segment, a.position, a.tangent, b.position, b.tangent, false);
            float fraction = 0.0f;
            float distance = 0.0f;
            CurveVector hit;
            BSPathingSpline_FindClosestPointOnSpline(&segment, test, &query, local, 10, fraction, hit, distance);
            if (distance <= bestDistance) {
                bestDistance = distance;
                bestParameter = static_cast<float>(key) + fraction;
                if (bestParameter > static_cast<float>(count - 1))
                    bestParameter = static_cast<float>(count - 1);
                else if (bestParameter < 0.0f)
                    bestParameter = 0.0f;
                bestPoint = hit;
                searching = distance >= real_41200000;
            }
            local = 0.0f;
        }
        parameter = bestParameter;
        point = bestPoint;
    } else if (count) {
        parameter = static_cast<float>(count - 1);
        point = path->knots[count - 1].position;
    } else {
        parameter = 0.0f;
        point = query;
    }
}
}   // namespace ns_BSPathingSolution_FindClosestPointOnPathImpl

// @f4 0x1424a0f20
namespace ns_BSPathingSpline_FindClosestPointOnSpline {
struct CurvePoint {
    float x, y, z;
    CurvePoint() {}
    CurvePoint(float a, float b, float c) : x(a), y(b), z(c) {}
    CurvePoint operator+(const CurvePoint &p) const { return CurvePoint(x + p.x, y + p.y, z + p.z); }
    CurvePoint operator*(float f) const { return CurvePoint(x * f, y * f, z * f); }

    CurvePoint(const CurvePoint &p) : x(p.x), y(p.y), z(p.z) {}
    CurvePoint &operator=(const CurvePoint &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct CubicPath {
    CurvePoint cubic, quadratic, linear, origin;
    CurvePoint plane;
    float inverseNormal;

    void evaluate(float t, CurvePoint &point) const {
        point = ((cubic * t + quadratic) * t + linear) * t;
        if (inverseNormal != FLT_MAX)
            point.z = (point.x * plane.x + point.y * plane.y) * plane.z * inverseNormal;
        point.x += origin.x;
        point.y += origin.y;
        point.z += origin.z;
    }
};
extern void BSPathingSpline_Interpolate(const CubicPath *, float, CurvePoint &);
typedef bool (*CurveTest)(void *, const CurvePoint &, const CurvePoint &, CurvePoint &, float &, float &);

void BSPathingSpline_FindClosestPointOnSpline(const CubicPath *path, CurveTest test, void *context, float start,
                   unsigned segments, float &parameter, CurvePoint &point, float &distance) {
    float bestParameter = -1.0f;
    float bestDistance = FLT_MAX;
    CurvePoint bestPoint = path->origin;
    if (segments < 1) segments = 1;
    else if (segments > 1000) segments = 1000;
    float step = 1.0f / segments;
    unsigned first = static_cast<unsigned>(start / step);
    CurvePoint previous;
    BSPathingSpline_Interpolate(path, start, previous);
    float nextT = (first + 1.0f) * step;
    float span = nextT - start;
    for (unsigned i = first; i < segments; ++i) {
        CurvePoint next;
        path->evaluate(nextT, next);
        CurvePoint hit = previous;
        float fraction = 0.0f, hitDistance = 0.0f;
        if (test(context, previous, next, hit, hitDistance, fraction) && hitDistance <= bestDistance) {
            bestDistance = hitDistance;
            bestParameter = start + fraction * span;
            if (bestParameter > 1.0f) bestParameter = 1.0f;
            else if (bestParameter < 0.0f) bestParameter = 0.0f;
            bestPoint = hit;
        }
        previous = next;
        start = nextT;
        span = step;
        nextT += step;
        if (nextT > 1.0f) nextT = 1.0f;
        else if (nextT < 0.0f) nextT = 0.0f;
    }
    parameter = bestParameter;
    point = bestPoint;
    distance = bestDistance;
}
}   // namespace ns_BSPathingSpline_FindClosestPointOnSpline
