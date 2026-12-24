// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSPathingLocation.h"
#include <float.h>

// @f4 0x14249cbd0
namespace ns_BSPathingSolution_ComputeVirtualPathLength_uint {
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
}   // namespace ns_BSPathingSolution_ComputeVirtualPathLength_uint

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

// @f4 0x14249e820
namespace ns_BSPathingSolution_GetSplineParametersFromPercentage {
// src: PC_PDB_2019 0x14249e820


class BSVirtualPathingNode {
public:
    char cData[0x38];
};

class BSPathingNode {
public:
    NiPoint3 kPosition;
    char cData[0x48 - 0xc];
};

class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity;
};

template <uint32_t BYTES>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    union {
        void* pHeap;
        char cLocal[BYTES];
    };
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

extern const float real_3f800000;   // 1.0f

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    float GetSplineParametersFromPercentage(float afPathPercent, float afPathLength, unsigned int& ariOutNodeIndex) const;

    float GetSegmentLength(int aiIndex) const {
        if (aiIndex >= static_cast<int>(CurrentPathingNodes.GetSize()) - 1) {
            return 0.0f;
        }
        const NiPoint3& rStart = CurrentPathingNodes[aiIndex].kPosition;
        const NiPoint3& rEnd = CurrentPathingNodes[aiIndex + 1].kPosition;
        float fX = rStart.x - rEnd.x;
        float fY = rStart.y - rEnd.y;
        float fZ = rStart.z - rEnd.z;
        return sqrtf(fX * fX + fY * fY + fZ * fZ);
    }

    BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

float BSPathingSolution::GetSplineParametersFromPercentage(float afPathPercent, float afPathLength, unsigned int& ariOutNodeIndex) const {
    float fPercent = afPathPercent > 1.0f ? 1.0f : (afPathPercent >= 0.0f ? afPathPercent : 0.0f);
    float fTargetLength = fPercent * afPathLength;
    float fParameter;
    ariOutNodeIndex = 0;
    uint32_t uiNodeCount = CurrentPathingNodes.GetSize();
    float fLength = 0.0f;
    for (uint32_t i = 0; i < uiNodeCount - 1; ++i) {
        float fSegmentLength = GetSegmentLength(i);
        float fNewLength = fSegmentLength + fLength;
        if (fNewLength >= fTargetLength) {
            ariOutNodeIndex = i;
            if (fSegmentLength != 0.0f)
                fParameter = (fTargetLength - fLength) / fSegmentLength;
            else
                fParameter = 0.0f;
            goto Done;
        }
        fLength = fNewLength;
    }
    ariOutNodeIndex = uiNodeCount - 2;
    fParameter = 1.0f;
Done:
    return static_cast<float>(ariOutNodeIndex) + fParameter;
}
}   // namespace ns_BSPathingSolution_GetSplineParametersFromPercentage

// @f4 0x14249e930
namespace ns_BSPathingSolution_GetPrevAndNextNodeIndex {
struct Key { char data[0x38]; };

bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(Key* key);

struct KeyTrack {
    Key* Get(uint32_t i) { return &((Key*)GetData())[i]; }
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    void BSPathingSolution_GetPrevAndNextNodeIndex(float time, uint32_t* index, uint32_t* nextIndex);

    char pad00[8];
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    union {
        void* heap;
        char local[0x70];
    };                      // 0x10
    uint32_t size;          // 0x80
};

void KeyTrack::BSPathingSolution_GetPrevAndNextNodeIndex(float time, uint32_t* index, uint32_t* nextIndex)
{
    if (time == (float)(size - 1)) {
        *index = size - 2;
        *nextIndex = size - 1;
        return;
    }
    *index = (int)time;
    float fraction = time - (float)(int)*index;
    if (fraction == 0.0f) {
        if (BSVirtualPathingNode_IsVirtualTeleportDoorNode(Get(*index)))
            --*index;
    }
    *nextIndex = *index + 1;
}
}   // namespace ns_BSPathingSolution_GetPrevAndNextNodeIndex

// @f4 0x14249e9d0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSPathingSolution_ComputeApproxLocationForDistance {
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14249e9d0

extern const NiPoint3 NiPoint3_ZERO;   // all-zero point

// 0x48 bytes; the location at +0 (base) and the tangent at +0x38.
class BSPathingNode : public BSPathingLocation
{
public:
    void* pActionAtNode;   // 0x30  src: reasoned
    NiPoint3 Tangent;      // 0x38  src: reasoned
    float fUnknown44;      // 0x44  meaning unknown
};

// 0x40 bytes: four spline keys and the cached length.  src: reasoned (layout from the constructor 0x1400d23e0)
class BSPathingSpline
{
public:
    BSPathingSpline() : kStart(NiPoint3_ZERO), kStartTangent(NiPoint3_ZERO), kEnd(NiPoint3_ZERO), kEndTangent(NiPoint3_ZERO), kCoefficient(NiPoint3_ZERO), fLength(FLT_MAX)
    {
    }
    void SetKeys(const NiPoint3& arStart, const NiPoint3& arStartTangent, const NiPoint3& arEnd, const NiPoint3& arEndTangent, bool abNormalize);
    bool FindPointOnSpline(float afParameter, float afDistance, bool abForward, float& arfParameter, NiPoint3& arPoint, float afTolerance);
    float ApproxLength(float afStart, float afEnd, unsigned int auiSteps);

    NiPoint3 kStart;          // 0x00
    NiPoint3 kStartTangent;   // 0x0c
    NiPoint3 kEnd;            // 0x18
    NiPoint3 kEndTangent;     // 0x24
    NiPoint3 kCoefficient;    // 0x30
    float fLength;            // 0x3c
};

class BSPathingNodeArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    BSPathingNode& operator[](unsigned int auiIndex) const { return static_cast<BSPathingNode*>(data)[auiIndex]; }
    BSPathingNode& Last() const { return (*this)[size - 1]; }   // src: reasoned (the kept GetLastNode rereads the size here)
};

class BSPathingSolution
{
public:
    unsigned char kRefCountAndVirtualNodes[0x90];
    BSPathingNodeArray CurrentPathingNodes;   // 0x90

    // @f4-second-body 0x1424a3740
    const BSPathingNode* GetLastNode() const
    {
        if (CurrentPathingNodes.size == 0)
            return 0;
        return &CurrentPathingNodes.Last();
    }
    void ComputeApproxLocationForDistance(float afCurrentParameter, float afDistanceTraveled, float& arfNewParameter, NiPoint3& arRetPoint) const;
};

void BSPathingSolution::ComputeApproxLocationForDistance(float afCurrentParameter, float afDistanceTraveled, float& arfNewParameter, NiPoint3& arRetPoint) const
{
    if (afCurrentParameter >= (float)(CurrentPathingNodes.size - 1)) {
        arRetPoint = GetLastNode()->Location;
        arfNewParameter = (float)(CurrentPathingNodes.size - 1);
        return;
    }

    int iNode = (int)afCurrentParameter;
    unsigned int uiNextNode = iNode + 1;
    const BSPathingNode* pStartNode = &CurrentPathingNodes[iNode];
    const BSPathingNode* pEndNode = &CurrentPathingNodes[uiNextNode];
    afCurrentParameter -= (float)iNode;
    BSPathingSpline spline;
    spline.SetKeys(pStartNode->Location, pStartNode->Tangent, pEndNode->Location, pEndNode->Tangent, false);
    float fLength = spline.ApproxLength(afCurrentParameter, 1.0f, 2);
    while (iNode < (int)(CurrentPathingNodes.size - 2) && fLength < afDistanceTraveled) {
        afDistanceTraveled -= fLength;
        ++iNode;
        ++uiNextNode;
        pStartNode = pEndNode;
        pEndNode = &CurrentPathingNodes[uiNextNode];
        spline.SetKeys(pStartNode->Location, pStartNode->Tangent, pEndNode->Location, pEndNode->Tangent, false);
        afCurrentParameter = 0.0f;
        fLength = spline.ApproxLength(afCurrentParameter, 1.0f, 2);
    }

    if (fLength > afDistanceTraveled) {
        if (spline.FindPointOnSpline(afCurrentParameter, afDistanceTraveled, true, arfNewParameter, arRetPoint, 10.0f)) {
            arfNewParameter = (float)iNode + arfNewParameter;
        } else {
            arRetPoint = pEndNode->Location;
            arfNewParameter = (float)(iNode + 1);
        }
    } else {
        arRetPoint = GetLastNode()->Location;
        arfNewParameter = (float)(CurrentPathingNodes.size - 1);
    }
}
}   // namespace ns_BSPathingSolution_ComputeApproxLocationForDistance
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14249eed0
namespace ns_BSPathingSolution_FindPointOnVirtualPath {
struct PathSurface;
struct SurfaceMethods {
  void (*destroy)(PathSurface *, unsigned);
  void *queries[10];
  bool (*connected)(PathSurface *, PathSurface *const &);
};
struct PathSurface {
  SurfaceMethods *methods;
  long refs;
  void retain() { _InterlockedIncrement(&refs); }
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
struct PathPoint {
  float x, y, z;
  PathPoint operator-(const PathPoint &rhs) const {
    PathPoint result = *this;
    result.x -= rhs.x;
    result.y -= rhs.y;
    result.z -= rhs.z;
    return result;
  }
  void scale(float s) {
    x *= s;
    y *= s;
    z *= s;
  }
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct PathLocation {
  PathPoint point;
  char locationData[0x30 - 12];
};
struct PathNode : PathLocation {
  void *link;
  PathSurface *const &BSPathingLocation_GetCell() const;
  bool BSVirtualPathingNode_IsVirtualTeleportDoorNode() const;
};
extern PathLocation *BSPathingLocation_ctor_NiPoint3(PathLocation *, const PathPoint &,
                                   const PathLocation &);
extern void BSPathingLocation_operator_assign(PathLocation *, const PathLocation &);
extern void BSPathingLocation_dtor(PathLocation *);
struct NavigationPath {
  char pathHeader[8];
  unsigned flags;
  union {
    PathNode *allocated;
    PathNode inPlace[2];
  } storage;
  unsigned count;
  unsigned local() const { return flags >> 31; }
  PathNode &at(unsigned i) {
    return (local() ? storage.inPlace : storage.allocated)[i];
  }
  bool BSPathingSolution_FindPointOnVirtualPath(float parameter, float distance, bool forward,
                     float &outParameter, PathLocation &out);
};
bool NavigationPath::BSPathingSolution_FindPointOnVirtualPath(float parameter, float distance,
                                   bool forward, float &outParameter,
                                   PathLocation &out) {
  int first, second;
  if (parameter == float(count - 1)) {
    first = count - 2;
    second = count - 1;
  } else {
    first = int(parameter);
    if (parameter - float(first) == 0.0f && at(first).BSVirtualPathingNode_IsVirtualTeleportDoorNode())
      --first;
    second = first + 1;
  }
  float fraction =
      forward ? parameter - float(first) : float(second) - parameter;
  bool found = false;
  while (!found) {
    if (forward) {
      if (second >= int(count))
        break;
    } else if (second <= 0)
      break;
    PathNode &start = at(first), &end = at(second);
    PathSurface *left = start.BSPathingLocation_GetCell();
    if (left)
      left->retain();
    PathSurface *const &surface = end.BSPathingLocation_GetCell();
    PathSurface *right = surface;
    if (surface)
      surface->retain();
    if (left && right && left->methods->connected(left, right)) {
      const PathPoint &origin = start.point;
      const PathPoint &finish = end.point;
      PathPoint delta = finish - origin;
      if (!forward)
        delta.scale(-1.0f);
      float remaining = delta.length() * (1.0f - fraction);
      if (remaining > distance) {
        float t = fraction + distance / remaining;
        PathPoint point = {origin.x + delta.x * t, origin.y + delta.y * t,
                           origin.z + delta.z * t};
        PathLocation result;
        BSPathingLocation_operator_assign(&out, *BSPathingLocation_ctor_NiPoint3(&result, point, start));
        BSPathingLocation_dtor(&result);
        outParameter = float(first) + t;
        found = true;
      } else
        distance -= remaining;
    }
    fraction = 0.0f;
    if (forward) {
      ++second;
      ++first;
    } else {
      --second;
      --first;
    }
    if (right)
      right->release();
    if (left)
      left->release();
  }
  return found;
}
}   // namespace ns_BSPathingSolution_FindPointOnVirtualPath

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
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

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
    NiPoint3 tangentOnPath = NiPoint3_ZERO;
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
void BSNavmeshMath_ProjectPointOntoSegment_float(Vec3* a, Vec3* b, Vec3* c, float* t, Vec3* out);

bool FindClosestPointFunctor(Vec3* a, Vec3* b, Vec3* c, Vec3* closest, float* distance, float* t)
{
    BSNavmeshMath_ProjectPointOntoSegment_float(a, b, c, t, closest);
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

// @f4 0x1424a0860
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FindClosestXYPointFunctor {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424a0860 (function name and parameter names)
// src: PDB 1.10.155 (class and member names of the stand-in types)

// src: PDB 1.10.155 (class, ClosestPointBetweenSegments and its parameters)
class BSNavmeshMath
{
public:
    static void ClosestPointBetweenSegments(const NiPoint3& arSegment1Start, const NiPoint3& arSegment1End, const NiPoint3& arSegment2Start, const NiPoint3& arSegment2End, float& arfOutPointOnSegment1Param, NiPoint3& arRetPointOnSegment1, float& arfOutPointOnSegment2Param, NiPoint3& arRetPointOnSegment2);
};

namespace
{
    // src: PC_PDB_2019 0x1424a0860
    bool FindClosestXYPointFunctor(const NiPoint3& arPoint, const NiPoint3& arLastPointOnSpline, const NiPoint3& arNextPointOnSpline, NiPoint3& arOutClosestPoint, float& arfOutDistanceToSegment, float& arfOutPercentOnSegment)
    {
        NiPoint3 kVerticalHalfExtent = NiPoint3::UNIT_Z * 180.0f;  // Q14: the vertical half-extent of the segment, kept for the bytes (the PDB lists no such local); written inline in both arguments it is 315 B as well but 90 bytes differ in the register allocation
        NiPoint3 pointOnCylinder = arPoint;
        float fignorePoint2Param;
        BSNavmeshMath::ClosestPointBetweenSegments(arLastPointOnSpline, arNextPointOnSpline, arPoint - kVerticalHalfExtent, arPoint + kVerticalHalfExtent, arfOutPercentOnSegment, arOutClosestPoint, fignorePoint2Param, pointOnCylinder);
        arfOutDistanceToSegment = (arOutClosestPoint - pointOnCylinder).Length();
        return true;
    }
}
}   // namespace ns_FindClosestXYPointFunctor
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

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

extern const CurveVector NiPoint3_ZERO;
extern const float real_41200000;
extern const CurveVector NiPoint3_INFINITY_POINT3;

struct HermiteSegment;
void BSPathingSpline_SetKeys_NiPoint3(HermiteSegment &, const CurveVector &, const CurveVector &, const CurveVector &,
                   const CurveVector &, bool);
struct HermiteSegment
{
    CurveVector cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
    HermiteSegment()
        : cubic(NiPoint3_ZERO), quadratic(NiPoint3_ZERO), linear(NiPoint3_ZERO), origin(NiPoint3_ZERO),
          displacement(NiPoint3_ZERO), inversePlanarLengthSquared(FLT_MAX)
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
            BSPathingSpline_SetKeys_NiPoint3(segment, a.position, a.tangent, b.position, b.tangent, false);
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
