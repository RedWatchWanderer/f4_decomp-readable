// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <cmath>

// @f4 0x1424b06b0
namespace ns_BSNavmesh_ComputeLogicalBounds {
struct BSNavmeshVertex {
    NiPoint3 location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    float fCeiling;
    unsigned char pad[8];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned int GetTriangleCount() const { return Triangles.size; }
    const BSNavmeshTriangle& GetTriangle(unsigned short aTriangle) const { return Triangles[aTriangle]; }
    const NiPoint3& GetVertexLocation(unsigned short aVertex) const { return Vertices[aVertex].location; }
    bool ComputeLogicalBounds(NiPoint3& arRetMin, NiPoint3& arRetMax);
};

// src: PC_PDB_2019 0x1424b06b0
// Q14: member-wise point copies (the game's NiPoint3 copies member by member here; the shared header's is trivial)
bool BSNavmesh::ComputeLogicalBounds(NiPoint3& arRetMin, NiPoint3& arRetMax) {
    if (GetTriangleCount()) {
        const NiPoint3& first = GetVertexLocation(GetTriangle(0).vertices[0]);
        NiPoint3 max; max.x = first.x; max.y = first.y; max.z = first.z;
        NiPoint3 min; min.x = max.x; min.y = max.y; min.z = max.z;
        for (unsigned int i = 0; i < GetTriangleCount(); ++i) {
            const BSNavmeshTriangle& tri = GetTriangle((unsigned short)i);
            for (int j = 0; j < 3; ++j) {
                const NiPoint3& loc = GetVertexLocation(tri.vertices[j]);
                NiPoint3 v; v.x = loc.x; v.y = loc.y; v.z = loc.z;
                float top = (tri.fCeiling == 3.402823466e+38f) ? 3.402823466e+38f : tri.fCeiling + v.z;
                if (!(v.x >= min.x)) min.x = v.x;
                if (!(v.y >= min.y)) min.y = v.y;
                if (!(v.z >= min.z)) min.z = v.z;
                if (v.x > max.x) max.x = v.x;
                if (v.y > max.y) max.y = v.y;
                if (top > max.z) max.z = top;
            }
        }
        arRetMin.x = min.x; arRetMin.y = min.y; arRetMin.z = min.z;
        arRetMax.x = max.x; arRetMax.y = max.y; arRetMax.z = max.z;
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmesh_ComputeLogicalBounds

// @f4 0x1424b1cd0
namespace ns_BSNavmesh_GetBounds {
extern float real_7f7fffff;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct Source {
    uint8_t unk00[0xd0];
    uint32_t flag;
    uint8_t unkD4[0x08];
    Vec3 position;
    Vec3 rotation;
};

bool BSNavmesh_GetBounds(Source* src, Vec3* outPos, Vec3* outRot)
{
    outPos->x = src->position.x;
    outPos->y = src->position.y;
    outPos->z = src->position.z;
    outRot->x = src->rotation.x;
    outRot->y = src->rotation.y;
    outRot->z = src->rotation.z;

    if (src->flag == 0 && real_7f7fffff == src->position.x)
        return false;

    return true;
}
}   // namespace ns_BSNavmesh_GetBounds

// @f4 0x1424b2700
namespace ns_BSNavmesh_FindTriangleForLocation_NiPoint3_FindTriangleForLocationFilter_float {
class NiPoint3;
struct FindTriangleForLocationFilter;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

struct BSNavmeshGrid {
    void GetTriangleData(const NiPoint3& location, const BSTArray<unsigned short>*& triangles) const;
};

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short neighbors[3];
    enum Flags : unsigned int {
        Disabled = 1
    };

    bool IsDisabled() const
    {
        return (flags & Disabled) != 0;
    }

    float planeData;
    unsigned int edgeFlags : 5;
    Flags flags : 27;
    unsigned char traversalData;
};

class BSNavmesh {
public:
    unsigned short FindTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const;
    bool IsPointInsideTriangle(unsigned short triangle, const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const;

private:
    unsigned char meshData[0x28];
    BSTArray<BSNavmeshTriangle> triangles;
    unsigned char pathingData[0x90];
    BSNavmeshGrid grid;
};

// src: reasoned name, confirmed by the registered symbol
unsigned short BSNavmesh::FindTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, float& distance) const
{
    const unsigned short invalidTriangle = 0xffff;
    unsigned short closestTriangle = invalidTriangle;
    float closestDistance = FLT_MAX;
    const BSTArray<unsigned short>* candidates = 0;
    grid.GetTriangleData(location, candidates);
    if (candidates) {
        const unsigned candidateCount = candidates->size;
        bool found = false;
        for (unsigned index = 0; index < candidateCount; ++index) {
            if (found) {
                break;
            }
            const unsigned short triangle = (*candidates)[index];
            float triangleDistance;
            const BSNavmeshTriangle& candidate = triangles[triangle];
            if (candidate.IsDisabled()) {
                continue;
            }
            if (IsPointInsideTriangle(triangle, location, filter, triangleDistance)) {
                triangleDistance = fabsf(triangleDistance);
                if (triangleDistance < closestDistance) {
                    closestTriangle = triangle;
                    closestDistance = triangleDistance;
                    found = triangleDistance < 1.0f;
                }
            }
        }
        if (closestTriangle != invalidTriangle) {
            distance = closestDistance;
        }
    }
    return closestTriangle;
}
}   // namespace ns_BSNavmesh_FindTriangleForLocation_NiPoint3_FindTriangleForLocationFilter_float

// @f4 0x1424b28d0
namespace ns_BSNavmesh_FindClosestTriangleForLocation_NiPoint3_FindTriangleForLocationFilter_u_short_bool_float {
class NiPoint3 {
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator+=(const NiPoint3& point)
    {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }

    NiPoint3& operator*=(float scale)
    {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const
    {
        return NiPoint3(x - point.x, y - point.y, z - point.z);
    }

    float SqrLength() const { return x * x + y * y + z * z; }

    float x;
    float y;
    float z;
};

class BSNavmesh;

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter();
    virtual bool operator()(const NiPoint3& location, const BSNavmesh& mesh, unsigned short triangle, const NiPoint3& closestPoint);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

struct BSNavmeshGrid {
    void GetTriangleData(const NiPoint3& location, const BSTArray<unsigned short>*& triangles) const;
};

class BSNavmeshVertex : public NiPoint3 {};

struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short neighbors[3];

    enum Flags : unsigned int {
        Disabled = 1
    };

    bool IsDisabled() const { return (flags & Disabled) != 0; }

    float planeData;
    unsigned int edgeFlags : 5;
    Flags flags : 27;
    unsigned char traversalData;
};

class BSNavmesh {
public:
    bool FindClosestTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter, unsigned short& outTriangle,
                                        bool& outInside, float* outZDiff) const;
    bool IsPointInsideTriangle(unsigned short triangle, const NiPoint3& location, FindTriangleForLocationFilter& filter,
                               float& outZDiff) const;

private:
    unsigned char refCountedBase[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned char extraPathingData[0x90];
    BSNavmeshGrid MeshGrid;
};

// src: reasoned name, confirmed by the registered symbol
bool BSNavmesh::FindClosestTriangleForLocation(const NiPoint3& location, FindTriangleForLocationFilter& filter,
                                               unsigned short& outTriangle, bool& outInside, float* outZDiff) const
{
    const unsigned short invalidTriangle = 0xffff;
    unsigned short closestTriangle = invalidTriangle;
    float closestDistance = FLT_MAX;
    float closestZDiff = FLT_MAX;
    const BSTArray<unsigned short>* candidates = 0;
    MeshGrid.GetTriangleData(location, candidates);
    if (candidates && candidates->size) {
        bool inside = false;
        const unsigned short candidateCount = static_cast<unsigned short>(candidates->size);
        bool closeEnough = false;
        for (unsigned short index = 0; index < candidateCount; ++index) {
            if (closeEnough) {
                break;
            }
            const unsigned short triangleIndex = (*candidates)[index];
            if (Triangles[triangleIndex].IsDisabled()) {
                continue;
            }
            float zDiff;
            if (IsPointInsideTriangle(triangleIndex, location, filter, zDiff)) {
                inside = true;
                zDiff = fabsf(zDiff);
                if (zDiff < closestZDiff) {
                    closestTriangle = triangleIndex;
                    closestZDiff = zDiff;
                    if (zDiff < 1.0f) {
                        closeEnough = true;
                    }
                }
                continue;
            }
            if (inside) {
                continue;
            }
            const BSNavmeshTriangle& triangle = Triangles[triangleIndex];
            NiPoint3 center(Vertices[triangle.vertices[0]]);
            center += Vertices[triangle.vertices[1]];
            center += Vertices[triangle.vertices[2]];
            center *= 0.333333f;
            const float distance = (center - location).SqrLength();
            if (distance < closestDistance && filter(location, *this, triangleIndex, center)) {
                closestTriangle = triangleIndex;
                closestDistance = distance;
            }
        }
        if (closestTriangle != invalidTriangle) {
            outTriangle = closestTriangle;
            outInside = inside;
        }
    } else {
        const unsigned short triangleCount = static_cast<unsigned short>(Triangles.size);
        for (unsigned short triangleIndex = 0; triangleIndex < triangleCount; ++triangleIndex) {
            const BSNavmeshTriangle& triangle = Triangles[triangleIndex];
            NiPoint3 center(Vertices[triangle.vertices[0]]);
            center += Vertices[triangle.vertices[1]];
            center += Vertices[triangle.vertices[2]];
            center *= 0.333333f;
            const float distance = (center - location).SqrLength();
            if (distance < closestDistance && filter(location, *this, triangleIndex, center)) {
                closestTriangle = triangleIndex;
                closestDistance = distance;
            }
        }
        if (closestTriangle != invalidTriangle) {
            outTriangle = closestTriangle;
            outInside = false;
        }
    }
    if (outZDiff) {
        *outZDiff = closestZDiff;
    }
    return closestTriangle != invalidTriangle;
}
}   // namespace ns_BSNavmesh_FindClosestTriangleForLocation_NiPoint3_FindTriangleForLocationFilter_u_short_bool_float

// @f4 0x1424b3360
namespace ns_BSNavmesh_ComputeTriangleZForLocation {
// A navmesh vertex: its position, 12 bytes (index * 3, then * 4 in the code).
struct BSNavmeshVertex { NiPoint3 Location; };

// A navmesh triangle: its three vertices, its three neighbours, 24 bytes (index * 3, then * 8).
struct BSNavmeshTriangle
{
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const;

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b3360
bool BSNavmesh::ComputeTriangleZForLocation(unsigned short ausTriangleIndex, const NiPoint3& arLocation, float& arfRetZCoord) const
{
    const BSNavmeshTriangle& tri = static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTriangleIndex];
    const BSNavmeshVertex* vertices = static_cast<const BSNavmeshVertex*>(Vertices.data);
    const NiPoint3& v0 = vertices[tri.Vertices[0]].Location;
    // Q14: the first vertex's y is read before the other two are bound: the order of these reads decides
    // which values the compiler keeps in callee-saved registers (the result pointer in rbx, the vertex 1 index in r9).
    const float y0 = v0.y;
    const NiPoint3& v1 = vertices[tri.Vertices[1]].Location;
    const NiPoint3& v2 = vertices[tri.Vertices[2]].Location;

    // Twice the signed xy area of the triangle.
    float det = (v1.x - v0.x) * (v2.y - y0) - (v2.x - v0.x) * (v1.y - y0);
    if (fabsf(det) > 0.01f) {
        float invDet = 1.0f / det;
        // Differences from the location, grouped by coordinate.
        float dx1 = v1.x - arLocation.x;
        float dx2 = v2.x - arLocation.x;
        float dy1 = v1.y - arLocation.y;
        float dy2 = v2.y - arLocation.y;
        float dx0 = v0.x - arLocation.x;
        float dy0 = y0 - arLocation.y;

        // Barycentric coordinates in the xy plane: the area opposite each vertex over the triangle's area.
        float w0 = (dx1 * dy2 - dx2 * dy1) * invDet;
        float w1 = (dx2 * dy0 - dx0 * dy2) * invDet;
        float w2 = (dx0 * dy1 - dx1 * dy0) * invDet;

        arfRetZCoord = w0 * v0.z + w1 * v1.z + w2 * v2.z;
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmesh_ComputeTriangleZForLocation

// @f4 0x1424b3720
namespace ns_BSNavmesh_FindRandomPointAroundRadius {
// src: PDB 1.10.155
class BSNavmesh
{
public:
    void *pVtbl; // 0
    bool FindRandomPointAroundRadius(const NiPoint3 &aStartLocation, float aRadius, NiPoint3 *apRet1);
};

// src: PDB 1.10.155
struct FindTriangleForLocationFilter
{
};

// src: PDB 1.10.155
struct BSPathing
{
    void *pVtbl;                                         // 0
    FindTriangleForLocationFilter DefaultTriangleFilter; // 8
};

extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;  // src: PDB 1.10.155
extern const float NiPoint3_ZERO_2; // NiPoint3::ZERO.x, src: PDB 1.10.155
extern const float NiPoint3_ZERO_y; // NiPoint3::ZERO.y
extern const float NiPoint3_ZERO_z; // NiPoint3::ZERO.z

unsigned int BSRandom_UnsignedInt_void();
float BSRandom_Float(float aMin, float aMax);
unsigned short BSNavmesh_FindTriangleForLocation_NiPoint3_FindTriangleForLocationFilter_float(BSNavmesh *pMesh, NiPoint3 &aLocation, FindTriangleForLocationFilter &aFilter, float &arOutZDiff);
NiPoint3 *BSNavmesh_MoveAwayFromEdge(BSNavmesh *pMesh, NiPoint3 &aLocation, NiPoint3 &aTarget, float aRadius);

// src: PC_PDB_2019 0x1424b3720
bool BSNavmesh::FindRandomPointAroundRadius(const NiPoint3 &aStartLocation, float aRadius, NiPoint3 *apRet1)
{
    float arfOutZDiff;
    NiPoint3 testpoint;
    testpoint.x = NiPoint3_ZERO_2;
    testpoint.y = NiPoint3_ZERO_y;
    testpoint.z = NiPoint3_ZERO_z;
    NiPoint3 arLocation;
    bool result = false;
    unsigned int iAttempt = 0;
    while (!result)
    {
        float fOffsetX = BSRandom_Float(-aRadius, aRadius);
        float fOffsetY = sqrtf(aRadius * aRadius - fOffsetX * fOffsetX);
        if (BSRandom_UnsignedInt_void() < 0x7FFFFFFF)
            fOffsetY = fOffsetY * -1.0f;
        testpoint.x = fOffsetX;
        testpoint.y = fOffsetY;
        arLocation.x = testpoint.x + aStartLocation.x;
        arLocation.y = testpoint.y + aStartLocation.y;
        arLocation.z = testpoint.z + aStartLocation.z;
        result = BSNavmesh_FindTriangleForLocation_NiPoint3_FindTriangleForLocationFilter_float(this, arLocation, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->DefaultTriangleFilter, arfOutZDiff) != 0xFFFF;
        if (++iAttempt < 8)
            continue;
        if (!result)
            return result;
        break;
    }
    testpoint.x = testpoint.x + aStartLocation.x;
    testpoint.y = testpoint.y + aStartLocation.y;
    testpoint.z = testpoint.z + aStartLocation.z;
    *apRet1 = *BSNavmesh_MoveAwayFromEdge(this, arLocation, testpoint, 64.0f);
    return true;
}
}   // namespace ns_BSNavmesh_FindRandomPointAroundRadius

// @f4 0x1424b3900
namespace ns_BSNavmesh_FindRandomPointWithinRadius {
class NiPoint3 {
public:
    NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
    NiPoint3 operator+(const NiPoint3& a_rhs) const { return NiPoint3(x + a_rhs.x, y + a_rhs.y, z + a_rhs.z); }
    NiPoint3& operator+=(const NiPoint3& a_rhs)
    {
        x += a_rhs.x;
        y += a_rhs.y;
        z += a_rhs.z;
        return *this;
    }
    NiPoint3& operator=(const NiPoint3& a_rhs)
    {
        x = a_rhs.x;
        y = a_rhs.y;
        z = a_rhs.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter();
};

struct FindTriangleForLocationFilterCheckDeltaZ : FindTriangleForLocationFilter {
    float maxDeltaUp;
    float maxDeltaDown;
};

class BSPathing {
public:
    virtual ~BSPathing();
    FindTriangleForLocationFilterCheckDeltaZ defaultFilter;
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern const NiPoint3 NiPoint3_ZERO_2;

namespace BSRandom {
    float Float(float a_min, float a_max);
}

class BSNavmesh {
public:
    bool FindRandomPointWithinRadius(const NiPoint3& a_center, float a_radius, NiPoint3* a_result);
    unsigned short FindTriangleForLocation(const NiPoint3& a_point, FindTriangleForLocationFilter& a_filter, float& a_height) const;
    NiPoint3 MoveAwayFromEdge(const NiPoint3& a_point, float a_distance);
};

// src: PC_PDB_2019 0x1424b3900
bool BSNavmesh::FindRandomPointWithinRadius(const NiPoint3& a_center, float a_radius, NiPoint3* a_result)
{
    bool found = false;
    NiPoint3 offset = NiPoint3_ZERO_2;
    for (unsigned int attempt = 0; attempt < 8 && !found; ++attempt) {
        const float x = BSRandom::Float(-a_radius, a_radius);
        const float maxY = sqrtf(a_radius * a_radius - x * x);
        const float y = BSRandom::Float(-maxY, maxY);
        offset.x = x;
        offset.y = y;
        float height;
        found = FindTriangleForLocation(offset + a_center, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->defaultFilter, height) != 0xffff;
    }
    if (found) {
        offset += a_center;
        *a_result = MoveAwayFromEdge(offset, 64.0f);
        return true;
    }
    return found;
}
}   // namespace ns_BSNavmesh_FindRandomPointWithinRadius

// @f4 0x1424b4a60
namespace ns_BSNavmesh_FindInterectingEdge2 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    bool operator==(const NiPoint3& point) const {
        return x == point.x && y == point.y && z == point.z;
    }
    bool operator!=(const NiPoint3& point) const { return !(*this == point); }

    float x, y, z;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t flags;
    uint32_t edgeFlags;
    uint32_t coverFlags;
};

namespace BSNavMeshInternal {
struct FIEResult {
    enum Type { kNone, kIntersection = 3 };
    Type type;
    int edge;
    NiPoint3 point;
};
}

class BSNavmeshMath {
public:
    static bool Find2DIntersectionStable(const NiPoint3& a, const NiPoint3& b, const NiPoint3& start,
                                         const NiPoint3& end, NiPoint3* point);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmesh {
public:
    void FindInterectingEdge2(BSNavMeshInternal::FIEResult& result, uint16_t triangleIndex, int ignoreEdge,
                               const NiPoint3& start, NiPoint3& end);

private:
    char meshBase[0x10];
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

// src: PC_PDB_2019 0x1424b4a60
void BSNavmesh::FindInterectingEdge2(BSNavMeshInternal::FIEResult& result, uint16_t triangleIndex,
                                    int ignoreEdge, const NiPoint3& start, NiPoint3& end) {
    using BSNavMeshInternal::FIEResult;
    result.edge = -1;
    result.type = FIEResult::kNone;

    NiPoint3 points[3];
    for (int corner = 0; corner < 3; ++corner)
        points[corner] = vertices[triangles[triangleIndex].vertices[corner]];

    for (int edge = 0; edge < 3 && result.type == FIEResult::kNone; ++edge) {
        const int next = (edge + 1) % 3;
        if (edge != ignoreEdge && points[edge] != points[next] &&
            BSNavmeshMath::Find2DIntersectionStable(points[edge], points[next], start, end, &result.point)) {
            result.type = FIEResult::kIntersection;
            result.edge = edge;
        }
    }
}
}   // namespace ns_BSNavmesh_FindInterectingEdge2

// @f4 0x1424b4c10
namespace ns_BSNavmesh_FindIntersectingEdgeFast {
namespace Edge2994 {
struct NiPoint3 { float x,y,z; NiPoint3(){} NiPoint3& operator=(const NiPoint3& p){x=p.x;y=p.y;z=p.z;return *this;} };
struct NavMeshTriangle {unsigned short indices[3];short neighbors[3];unsigned traversalData[3];unsigned short GetIndex(int i){return indices[i];}};
struct Mesh {unsigned char base[0x10];NiPoint3* vertices;unsigned char arrayState[0x10];NavMeshTriangle* triangles;
NavMeshTriangle* GetTriangle(unsigned short i){return triangles+i;}
const NiPoint3& GetVertex(unsigned short i){return vertices[i];}
int BSNavmesh_FindIntersectingEdgeFast(unsigned short,int,const NiPoint3*,const NiPoint3*);
};

int Mesh::BSNavmesh_FindIntersectingEdgeFast(unsigned short ausTri, int aIgnoreEdge, const NiPoint3* aStartPoint,
                                    const NiPoint3* aEndPoint)
{
    NiPoint3 edgeVerts[3];
    NavMeshTriangle* ptri = GetTriangle(ausTri);
    edgeVerts[0] = GetVertex(ptri->GetIndex(0));
    edgeVerts[1] = GetVertex(ptri->GetIndex(1));
    edgeVerts[2] = GetVertex(ptri->GetIndex(2));
    for (int i = 0; i < 3; i++)
    {
        if (i == aIgnoreEdge)
            continue;
        int j = i + 1;
        if (j == 3)
            j = 0;
        float fa1 = (edgeVerts[i].x - aEndPoint->x) * (edgeVerts[j].y - aEndPoint->y) -
                    (edgeVerts[i].y - aEndPoint->y) * (edgeVerts[j].x - aEndPoint->x);
        float fa2 = (edgeVerts[i].x - aStartPoint->x) * (edgeVerts[j].y - aStartPoint->y) -
                    (edgeVerts[i].y - aStartPoint->y) * (edgeVerts[j].x - aStartPoint->x);
        float fa3 = (aStartPoint->x - edgeVerts[i].x) * (aEndPoint->y - edgeVerts[i].y) -
                    (aStartPoint->y - edgeVerts[i].y) * (aEndPoint->x - edgeVerts[i].x);
        float fa4 = (aStartPoint->x - edgeVerts[j].x) * (aEndPoint->y - edgeVerts[j].y) -
                    (aStartPoint->y - edgeVerts[j].y) * (aEndPoint->x - edgeVerts[j].x);
        if (fa1 * fa2 <= 0.0 && fa3 * fa4 <= 0.0)
        {
            if (fa1 == 0.0)
                continue;
            if (fa4 == 0.0)
                continue;
            return i;
        }
    }
    return -1;
}

}
}   // namespace ns_BSNavmesh_FindIntersectingEdgeFast

// @f4 0x1424bfbe0
namespace ns_BSNavmeshGrid_GetGridIndex {
struct BSNavmeshGrid
{
public:
    unsigned int GetGridIndex(const NiPoint3& aLoc) const;
private:
    unsigned int iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
};

// src: PC_PDB_2019 0x1424bfbe0
unsigned int BSNavmeshGrid::GetGridIndex(const NiPoint3& aLoc) const
{
    const float x = (aLoc.x - GridBoundsMin.x) / fColumnSectionLen;
    const float y = (aLoc.y - GridBoundsMin.y) / fRowSectionLen;
    int column = static_cast<int>(floorf(x));
    const int maximum = iGridSize - 1;
    if (column > maximum)
        column = maximum;
    else if (column < 0)
        column = 0;

    int row = static_cast<int>(floorf(y));
    if (row > maximum)
        row = maximum;
    else if (row < 0)
        row = 0;
    return column + iGridSize * row;
}
}   // namespace ns_BSNavmeshGrid_GetGridIndex

// @f4 0x1424bfc90
namespace ns_BSNavmeshGrid_GetGridRowAndColumn {
struct Grid
{
    int count;
    float cellW;
    float cellH;
    float originX;
    float originY;

    void BSNavmeshGrid_GetGridRowAndColumn(const float* p, int* outY, int* outX) const;
};

void Grid::BSNavmeshGrid_GetGridRowAndColumn(const float* p, int* outY, int* outX) const
{
    float nx = (p[0] - originX) / cellW;
    float ny = (p[1] - originY) / cellH;
    int x = (int)(float)floor(nx);
    int cx = count - 1;
    if (x <= count - 1)
        cx = x < 0 ? 0 : x;
    *outX = cx;
    int y = (int)(float)floor(ny);
    int last = count - 1;
    if (y > last)
        *outY = last;
    else
        *outY = y < 0 ? 0 : y;
}
}   // namespace ns_BSNavmeshGrid_GetGridRowAndColumn

// @f4 0x1424c0050
namespace ns_BSNavmeshGrid_IsValid {
extern const float real_7f7fffff;  // a float constant

// Answers true unless the 32-bit mode in the first field is 0 and the float at +0xC equals real_7f7fffff.
bool BSNavmeshGrid_IsValid(const char* object)
{
    if (*reinterpret_cast<const uint32_t*>(object) == 0 && real_7f7fffff == *reinterpret_cast<const float*>(object + 0xC)) {
        return false;
    }
    return true;
}
}   // namespace ns_BSNavmeshGrid_IsValid
