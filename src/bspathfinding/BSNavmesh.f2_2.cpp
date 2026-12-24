// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1424b5aa0
namespace ns_BSNavmesh_IsTriangleOverlapped {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
    NiPoint3 operator-(const NiPoint3& o) const { return NiPoint3(x - o.x, y - o.y, z - o.z); }
    NiPoint3& operator+=(const NiPoint3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    NiPoint3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& p) : NiPoint3(p) {}
    NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
    NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator+(const NiPoint3A& p) const { return _mm_add_ps(*this, p); }
    NiPoint3A operator-(const NiPoint3A& p) const { return _mm_sub_ps(*this, p); }
};

template <class T>
class NiPointer {
public:
    T* object;
    T* operator->() const { return object; }
};

class NiMatrix3 {
public:
    float entry[3][4];
    NiPoint3 operator*(const NiPoint3& v) const
    {
        float x = entry[0][0] * v.x + entry[0][1] * v.y + entry[0][2] * v.z;
        float y = entry[1][0] * v.x + entry[1][1] * v.y + entry[1][2] * v.z;
        float z = entry[2][0] * v.x + entry[2][1] * v.y + entry[2][2] * v.z;
        return NiPoint3(x, y, z);
    }
    NiPoint3A Inverse(const NiPoint3& v) const
    {
        return NiPoint3A(v.x * entry[0][0] + v.y * entry[1][0] + v.z * entry[2][0],
                         v.x * entry[0][1] + v.y * entry[1][1] + v.z * entry[2][1],
                         v.x * entry[0][2] + v.y * entry[1][2] + v.z * entry[2][2]);
    }
};

class BSNavmeshObstacleData {
public:
    char pad0[0x20];
    NiPoint3A position;
    char pad1[0x40];
    NiMatrix3 rotation;
    char pad2[0x20];
    NiPoint3A localMin;
    NiPoint3A localMax;
    NiPoint3A worldMin;
    NiPoint3A worldMax;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t triangles[3];
    float height;
    uint32_t triangleFlags;
    char traversalFlags;
    bool IsDeleted() const { return (triangleFlags >> 5) & 1; }
};

struct FindTriangleForLocationFilter {
    const void** methods;
    float epsilon;
    float range;
};

class BSPathing;
class BSNavmeshMath;

class BSNavmesh {
public:
    NiPoint3 GetTriangleCenter(uint16_t ausTriangleIndex) const
    {
        const BSNavmeshTriangle& t = Triangles[ausTriangleIndex];
        NiPoint3 centroid = Vertices[t.vertices[0]];
        centroid += Vertices[t.vertices[1]];
        centroid += Vertices[t.vertices[2]];
        centroid *= 0.333333f;
        return centroid;
    }
    bool IsTriangleOverlapped(uint16_t ausTriangleIndex, const NiPointer<BSNavmeshObstacleData>& arpObstacle, const NiPoint3& afFudge);

    char pad0[0x10];
    NiPoint3* Vertices;
    char pad1[0x10];
    BSNavmeshTriangle* Triangles;
};

extern bool BSPathing_DoAABBsOverlap(BSPathing const *self, class NiPoint3 const & bound1Min, class NiPoint3 const & bound1Max, class NiPoint3 const & bound2Min, class NiPoint3 const & bound2Max);
extern bool IsPointInBox_NiPoint3_NiPointer_BSNavmeshObstacleData_float_float(class NiPoint3 const & aPoint, NiPointer<BSNavmeshObstacleData> const & aBox, float afMaxHeightFromPointToBoxBottom, float afMaxHeightFromBoxTopToPoint);
extern bool BSNavmesh_IsPointInsideTriangle_u_short_NiPoint3_FindTriangleForLocationFilter_float(BSNavmesh const *self, unsigned short asTriangleIndex, class NiPoint3 const & arLocation, struct FindTriangleForLocationFilter & arFilter, float & arfRetZDiff);
extern bool BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3(class NiPoint3 const & arSegmentAStart, class NiPoint3 const & arSegmentAEnd, class NiPoint3 const & arSegmentBStart, class NiPoint3 const & arSegmentBEnd, class NiPoint3 * apOutIntersection);

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern float real_43000000;
static const float kObstacleTop = 16.0f;
extern const void* FindTriangleForLocationFilterCheckDeltaZ_vftable[];
extern const NiPoint3 NiPoint3_ZERO_2;

// src: PC_PDB_2019 0x1424b5aa0
bool BSNavmesh::IsTriangleOverlapped(uint16_t ausTriangleIndex, const NiPointer<BSNavmeshObstacleData>& arpObstacle, const NiPoint3& afFudge)
{
    bool bOverlapped = false;
    NiPoint3 cornersLocalSpace[4];
    cornersLocalSpace[0] = NiPoint3(arpObstacle->localMin.x - afFudge.x, arpObstacle->localMin.y - afFudge.y, arpObstacle->localMin.z);
    cornersLocalSpace[1] = NiPoint3(arpObstacle->localMin.x - afFudge.x, afFudge.y + arpObstacle->localMax.y, arpObstacle->localMin.z);
    cornersLocalSpace[2] = NiPoint3(afFudge.x + arpObstacle->localMax.x, afFudge.y + arpObstacle->localMax.y, arpObstacle->localMin.z);
    cornersLocalSpace[3] = NiPoint3(afFudge.x + arpObstacle->localMax.x, arpObstacle->localMin.y - afFudge.y, arpObstacle->localMin.z);

    for (int k = 0; k < 4; ++k)
        bOverlapped &= (k < ausTriangleIndex);
    const BSNavmeshTriangle* tri = &Triangles[ausTriangleIndex];
    if (!tri || tri->IsDeleted())
        return bOverlapped;
    {
        NiPoint3 wtriMin(FLT_MAX, FLT_MAX, FLT_MAX);
        NiPoint3 wtriMax(-FLT_MAX, -FLT_MAX, -FLT_MAX);
        for (int i = 0; i < 3; ++i) {
            const NiPoint3& v = Vertices[tri->vertices[i]];
            if (wtriMin.x >= v.x) wtriMin.x = v.x;
            if (wtriMin.y >= v.y) wtriMin.y = v.y;
            if (wtriMin.z >= v.z) wtriMin.z = v.z;
            if (wtriMax.x <= v.x) wtriMax.x = v.x;
            if (wtriMax.y <= v.y) wtriMax.y = v.y;
            if (wtriMax.z <= v.z) wtriMax.z = v.z;
        }
        wtriMin.z += -16.0f;
        wtriMax.z += real_43000000;

        bool aabb;
        {
            NiPoint3A fa(afFudge);
            NiPoint3A fb(afFudge);
            aabb = BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, arpObstacle->worldMin - fa, arpObstacle->worldMax + fb, wtriMin, wtriMax);
        }
        if (aabb) {
            FindTriangleForLocationFilter filter;
            filter.methods = FindTriangleForLocationFilterCheckDeltaZ_vftable;
            filter.epsilon = 128.0f;
            filter.range = 16.0f;
            float fdontCare;
            if (IsPointInBox_NiPoint3_NiPointer_BSNavmeshObstacleData_float_float(GetTriangleCenter(ausTriangleIndex), arpObstacle, 128.0f, 16.0f))
                return true;
            if (BSNavmesh_IsPointInsideTriangle_u_short_NiPoint3_FindTriangleForLocationFilter_float(this, ausTriangleIndex, arpObstacle->position, filter, fdontCare))
                return true;

            for (unsigned i = 0; i < 3 && !bOverlapped; ++i) {
                unsigned next = i + 1;
                if (next == 3)
                    next = 0;
                NiPoint3 vert1 = arpObstacle->rotation * (Vertices[tri->vertices[i]] - arpObstacle->position);
                NiPoint3 vert2 = arpObstacle->rotation * (Vertices[tri->vertices[next]] - arpObstacle->position);
                for (unsigned j = 0; j < 4 && !bOverlapped; ++j) {
                    unsigned jn = (j + 1 == 4) ? 0 : j + 1;
                    NiPoint3 intersectionPoint = NiPoint3_ZERO_2;
                    if (BSNavmeshMath_Find2DIntersection_NiPoint3_NiPoint3_NiPoint3_NiPoint3_NiPoint3(vert1, vert2, cornersLocalSpace[j], cornersLocalSpace[jn], &intersectionPoint)) {
                        NiPoint3A w = arpObstacle->position + arpObstacle->rotation.Inverse(intersectionPoint);
                        bOverlapped = !(w.z < arpObstacle->worldMin.z - real_43000000 - afFudge.z)
                                   && !(w.z > arpObstacle->worldMax.z + kObstacleTop + afFudge.z);
                    }
                }
            }
        }
    }
    return bOverlapped;
}
}   // namespace ns_BSNavmesh_IsTriangleOverlapped

// @f4 0x1424b6dd0
namespace ns_BSNavmesh_GetClosedDoorClosestToPoint {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float f) {
    x *= f;
    y *= f;
    z *= f;
    return *this;
  }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  float w;
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) : NiPoint3(p) {}
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  operator __m128() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &p) const { return _mm_sub_ps(*this, p); }
  float SqrLengthXY() const {
    __m128 v = *this;
    __m128 sq = _mm_mul_ss(v, v);
    v = _mm_shuffle_ps(v, v, 0x55);
    v = _mm_mul_ss(v, v);
    return _mm_cvtss_f32(_mm_add_ss(sq, v));
  }
};

class BSPathingDoor {
public:
  virtual ~BSPathingDoor();
  volatile long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(const BSTSmartPointer &other) {
    T *pOld = pPtr;
    T *pNew = other.pPtr;
    if (pNew != pOld) {
      if (pNew)
        _InterlockedIncrement(&pNew->refCount);
      pPtr = pNew;
      if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
        delete pOld;
    }
    return *this;
  }
  T *pPtr;
};

template <class T> class BSTHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t i) const { return static_cast<T *>(data)[i]; }
};

struct BSNavmeshVertex {
  NiPoint3 location;
};
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned triangleFlags;
  char traversalFlags[4];
};
struct BSNavmeshClosedDoorInfo {
  BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
  unsigned short iTriangleIndex;
};

class BSNavmesh {
public:
  bool GetClosedDoorClosestToPoint(const NiPoint3A &aTestPoint, float aMaxDistance,
                                   BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &arOutClosedDoor,
                                   NiPoint3 &arOutDoorLocation);
  void *vtable;
  char refCounted[8];
  BSTHeapArray<BSNavmeshVertex> Vertices;
  BSTHeapArray<BSNavmeshTriangle> Triangles;
  char ExtraEdgeInfo[0x18];
  char DoorPortals[0x18];
  BSTHeapArray<BSNavmeshClosedDoorInfo> ClosedDoors;
};

// src: PC_PDB_2019 0x1424b6dd0
bool BSNavmesh::GetClosedDoorClosestToPoint(
    const NiPoint3A &aTestPoint, float aMaxDistance,
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &arOutClosedDoor,
    NiPoint3 &arOutDoorLocation) {
  float fMaxDistanceSq = aMaxDistance * aMaxDistance;
  bool bFound = false;
  for (unsigned i = 0; i < ClosedDoors.size; ++i) {
    if (ClosedDoors[i].iTriangleIndex < Triangles.size) {
      const BSNavmeshTriangle &tri = Triangles[ClosedDoors[i].iTriangleIndex];
      NiPoint3A doorCenterLoc(Vertices[tri.vertices[0]].location);
      doorCenterLoc += Vertices[tri.vertices[1]].location;
      doorCenterLoc += Vertices[tri.vertices[2]].location;
      doorCenterLoc *= 0.333333f;
      NiPoint3A toDoorVec = aTestPoint - doorCenterLoc;
      float fDistanceSq = toDoorVec.SqrLengthXY();
      if (fDistanceSq < fMaxDistanceSq && toDoorVec.z < tri.height && toDoorVec.z > -64.0f) {
        arOutDoorLocation = doorCenterLoc;
        fMaxDistanceSq = fDistanceSq;
        arOutClosedDoor = ClosedDoors[i].spDoor;
        bFound = true;
      }
    }
  }
  return bFound;
}
}   // namespace ns_BSNavmesh_GetClosedDoorClosestToPoint
