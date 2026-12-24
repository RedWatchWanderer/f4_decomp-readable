// Functions of bspathfinding/BSPathingSolution in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include <intrin.h>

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
extern PathLocation *BSPathingLocation_ctor_NiPoint3_BSPathingLocation(PathLocation *, const PathPoint &,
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
        BSPathingLocation_operator_assign(&out, *BSPathingLocation_ctor_NiPoint3_BSPathingLocation(&result, point, start));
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
