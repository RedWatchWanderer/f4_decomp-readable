// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include <math.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSPathingLocation.h"
#include <float.h>
#include "shared/BSTSmallArrayHeapAllocatorCore.h"
#include "types/BSVirtualPathingNode.h"
#include "types/MovementMessage.h"
#include "types/BSPathingNode.h"
#include "types/BSNavmeshMath.h"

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
struct BSPathingSolution {
  void *owner;
  SmallPathNodes points;
  const PathNode &operator[](unsigned i) const { return points[i]; }
  float segmentLength(unsigned i, unsigned next) const {
    const PathNode &a = (*this)[i];
    const PathNode &b = (*this)[next];
    return (b.position - a.position).length();
  }
};

float BSPathingSolution_ComputeVirtualDistanceBetweenParameters(const BSPathingSolution &path, float start, float end) {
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

struct BSPathingSolution {
    unsigned char pathState[0x90];
    PathNodes CurrentPathingNodes;
    float ComputeDetailedPathLength() const;
};

float BSPathingSolution::ComputeDetailedPathLength() const {
    float length = 0.0f;
    for (unsigned i = 1; i < CurrentPathingNodes.size; ++i) {
        length += CurrentPathingNodes[i].position.distanceTo(CurrentPathingNodes[i - 1].position);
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

struct BSPathingSolution {
    unsigned char pathState[0x90];
    PathNodes nodes;
    float ComputeDistanceToNode(unsigned endIndex) const;
};

extern float BSPathingSolution_ComputeDetailedPathLength(const BSPathingSolution* path);

float BSPathingSolution::ComputeDistanceToNode(unsigned endIndex) const {
    if (!nodes.size)
        return 0.0f;
    if (endIndex >= nodes.size - 1)
        return BSPathingSolution_ComputeDetailedPathLength(this);
    float length = 0.0f;
    for (unsigned i = 0; i < endIndex; ++i) {
        length += nodes[i].position.distanceTo(nodes[i + 1].position);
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


class BSPathingNode {
public:
    NiPoint3 kPosition;
    char cData[0x48 - 0xc];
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

struct BSPathingSolution {
    Key* Get(uint32_t i) { return &((Key*)GetData())[i]; }
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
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

void BSPathingSolution::BSPathingSolution_GetPrevAndNextNodeIndex(float time, uint32_t* index, uint32_t* nextIndex)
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
    MovementMessage* pActionAtNode;   // 0x30  src: reasoned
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
struct NiPoint3 {
  float x, y, z;
  NiPoint3 operator-(const NiPoint3 &rhs) const {
    NiPoint3 result = *this;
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
struct BSPathingLocation {
  NiPoint3 Location;
  char locationData[0x30 - 12];
};
struct PathNode : BSPathingLocation {
  void *link;
  PathSurface *const &BSPathingLocation_GetCell() const;
  bool BSVirtualPathingNode_IsVirtualTeleportDoorNode() const;
};
extern BSPathingLocation *BSPathingLocation_ctor_NiPoint3(BSPathingLocation *, const NiPoint3 &,
                                   const BSPathingLocation &);
extern void BSPathingLocation_operator_assign(BSPathingLocation *, const BSPathingLocation &);
extern void BSPathingLocation_dtor(BSPathingLocation *);
struct BSPathingSolution {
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
                     float &outParameter, BSPathingLocation &out);
};
bool BSPathingSolution::BSPathingSolution_FindPointOnVirtualPath(float parameter, float distance,
                                   bool forward, float &outParameter,
                                   BSPathingLocation &out) {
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
      const NiPoint3 &origin = start.Location;
      const NiPoint3 &finish = end.Location;
      NiPoint3 delta = finish - origin;
      if (!forward)
        delta.scale(-1.0f);
      float remaining = delta.length() * (1.0f - fraction);
      if (remaining > distance) {
        float t = fraction + distance / remaining;
        NiPoint3 point = {origin.x + delta.x * t, origin.y + delta.y * t,
                           origin.z + delta.z * t};
        BSPathingLocation result;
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

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void FixupNumericID();
    virtual void IsEqual();
    virtual void GetSpace();
    virtual void GetBhkWorld();
    virtual void QValid();
    virtual void QAttached();
    virtual void QLoaded();
    virtual bool IsCompatible(const PathSpaceRef& other) const;
};

struct PathSpaceRef {
    BSPathingCell* object;

    BSPathingCell* operator->() const { return object; }
};

// A position on a path together with the space it lies in.
class BSNavmeshInfo;
struct BSPathingLocation {
    float x;
    float y;
    float z;
    float unk0C;
    BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    PathSpaceRef spCell;

    const PathSpaceRef& BSPathingLocation_GetCell() const;
};

struct DistanceFromPointToPathInfo {
    float x;
    float y;
    float z;
    float fDistanceToPath;
    float fDistanceToPathXY;
    float fDistanceToStart;
    float fDistanceToGoal;
};

struct PathLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t GetSize() const { return size; }
    const BSPathingLocation* GetData() const { return size == 0 ? 0 : static_cast<const BSPathingLocation*>(data); }
};

float FindClosestPointFunctor(const void* path, float parameter);

class BSPathingSolution {
public:
    bool BSPathingSolution_ComputeDistanceFromPathAndGoal(const BSPathingLocation& location, DistanceFromPointToPathInfo& projection);

    void BSPathingSolution_FindClosestPointOnPathImpl(float (*distance)(const void*, float), const BSPathingLocation& location, float start, float* parameter, DistanceFromPointToPathInfo& projection);
    float BSPathingSolution_ComputeDistanceBetweenParameters(float from, float to);

    PathLocationArray& GetLocations() { return *reinterpret_cast<PathLocationArray*>(reinterpret_cast<uint8_t*>(this) + 0x90); }
};

bool BSPathingSolution::BSPathingSolution_ComputeDistanceFromPathAndGoal(const BSPathingLocation& location, DistanceFromPointToPathInfo& projection) {
    if (GetLocations().size != 0) {
        BSPathingCell* space = location.BSPathingLocation_GetCell().object;
        const PathSpaceRef& other = GetLocations().GetData()->BSPathingLocation_GetCell();
        if (space->IsCompatible(other)) {
            float parameter = real_7f7fffff;
            BSPathingSolution_FindClosestPointOnPathImpl(FindClosestPointFunctor, location, 0.0f, &parameter, projection);
            float dx = projection.x - location.x;
            float dy = projection.y - location.y;
            float dz = projection.z - location.z;
            projection.fDistanceToPath = sqrtf(dx * dx + dy * dy + dz * dz);
            projection.fDistanceToPathXY = sqrtf(dx * dx + dy * dy);
            projection.fDistanceToStart = BSPathingSolution_ComputeDistanceBetweenParameters(0.0f, parameter);
            projection.fDistanceToGoal = BSPathingSolution_ComputeDistanceBetweenParameters(parameter, static_cast<float>(GetLocations().GetSize() - 1));
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathingSolution_ComputeDistanceFromPathAndGoal

// @f4 0x14249f470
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
struct NiPoint3 { float x, y, z; };
void BSNavmeshMath_ProjectPointOntoSegment_float(NiPoint3* a, NiPoint3* b, NiPoint3* c, float* t, NiPoint3* out);

bool FindClosestPointFunctor(NiPoint3* a, NiPoint3* b, NiPoint3* c, NiPoint3* closest, float* distance, float* t)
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
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424a0860 (function name and parameter names)
// src: PDB 1.10.155 (class and member names of the stand-in types)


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
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424a0c20
namespace ns_BSPathingSolution_FindClosestPointOnPathImpl {
struct NiPoint3
{
    float x, y, z;

    NiPoint3()
    {
    }
    NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z)
    {
    }

    NiPoint3 &operator=(const NiPoint3 &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;
extern const float real_41200000;
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

struct HermiteSegment;
void BSPathingSpline_SetKeys_NiPoint3(HermiteSegment &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                   const NiPoint3 &, bool);
struct HermiteSegment
{
    NiPoint3 cubic, quadratic, linear, origin, displacement;
    float inversePlanarLengthSquared;
    HermiteSegment()
        : cubic(NiPoint3_ZERO), quadratic(NiPoint3_ZERO), linear(NiPoint3_ZERO), origin(NiPoint3_ZERO),
          displacement(NiPoint3_ZERO), inversePlanarLengthSquared(FLT_MAX)
    {
    }
};

struct CurveKnot
{
    NiPoint3 position;
    unsigned char knotData[44];
    NiPoint3 tangent;
    float parameter;
};
struct BSPathingSolution
{
    unsigned char pathData[0x90];
    CurveKnot *CurrentPathingNodes_pBuffer;
    unsigned CurrentPathingNodes_iAllocSize;
    unsigned allocationState;
    unsigned CurrentPathingNodes_iSize;
};

typedef bool (*CurveTest)(void*, const NiPoint3&, const NiPoint3&, NiPoint3&, float&, float&);
void BSPathingSpline_FindClosestPointOnSpline(const HermiteSegment*, CurveTest, void*, float, unsigned, float&, NiPoint3&, float&);

void BSPathingSolution_FindClosestPointOnPathImpl(const BSPathingSolution* path, CurveTest test, NiPoint3& query, float start,
                   float& parameter, NiPoint3& point)
{
    unsigned count = path->CurrentPathingNodes_iSize;
    unsigned initial = static_cast<unsigned>(start);
    if (initial + 1 < count) {
        unsigned key = initial;
        float local = start - static_cast<float>(key);
        float bestParameter = 0.0f;
        NiPoint3 bestPoint = NiPoint3_INFINITY_POINT3;
        float bestDistance = FLT_MAX;
        bool searching = true;
        for (; key + 1 < count && searching; ++key) {
            HermiteSegment segment;
            const CurveKnot& a = path->CurrentPathingNodes_pBuffer[key];
            const CurveKnot& b = path->CurrentPathingNodes_pBuffer[key + 1];
            BSPathingSpline_SetKeys_NiPoint3(segment, a.position, a.tangent, b.position, b.tangent, false);
            float fraction = 0.0f;
            float distance = 0.0f;
            NiPoint3 hit;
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
        point = path->CurrentPathingNodes_pBuffer[count - 1].position;
    } else {
        parameter = 0.0f;
        point = query;
    }
}
}   // namespace ns_BSPathingSolution_FindClosestPointOnPathImpl

// @f4 0x1424a0f20
namespace ns_BSPathingSpline_FindClosestPointOnSpline {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }

    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
struct BSPathingSpline {
    NiPoint3 cubic, quadratic, linear, origin;
    NiPoint3 plane;
    float inverseNormal;

    void evaluate(float t, NiPoint3 &point) const {
        point = ((cubic * t + quadratic) * t + linear) * t;
        if (inverseNormal != FLT_MAX)
            point.z = (point.x * plane.x + point.y * plane.y) * plane.z * inverseNormal;
        point.x += origin.x;
        point.y += origin.y;
        point.z += origin.z;
    }
};
extern void BSPathingSpline_Interpolate(const BSPathingSpline *, float, NiPoint3 &);
typedef bool (*CurveTest)(void *, const NiPoint3 &, const NiPoint3 &, NiPoint3 &, float &, float &);

void BSPathingSpline_FindClosestPointOnSpline(const BSPathingSpline *path, CurveTest test, void *context, float start,
                   unsigned segments, float &parameter, NiPoint3 &point, float &distance) {
    float bestParameter = -1.0f;
    float bestDistance = FLT_MAX;
    NiPoint3 bestPoint = path->origin;
    if (segments < 1) segments = 1;
    else if (segments > 1000) segments = 1000;
    float step = 1.0f / segments;
    unsigned first = static_cast<unsigned>(start / step);
    NiPoint3 previous;
    BSPathingSpline_Interpolate(path, start, previous);
    float nextT = (first + 1.0f) * step;
    float span = nextT - start;
    for (unsigned i = first; i < segments; ++i) {
        NiPoint3 next;
        path->evaluate(nextT, next);
        NiPoint3 hit = previous;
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
