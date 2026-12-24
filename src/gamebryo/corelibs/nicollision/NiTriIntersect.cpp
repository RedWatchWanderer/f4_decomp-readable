// Functions of gamebryo/corelibs/nicollision/NiTriIntersect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <algorithm>
#include <array>
#include <string.h>
#include <windows.h>

// @f4 0x141bf3d70
namespace ns_NiTriIntersect_ctor {
struct Point3 {
    float x, y, z;
    Point3& operator=(const Point3& from) { x = from.x; y = from.y; z = from.z; return *this; }
    Point3 Difference(const Point3& origin) const {
        Point3 result = { x - origin.x, y - origin.y, z - origin.z };
        return result;
    }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};

extern const Point3 NiPoint3_ZERO;
struct TriangleMotion {
    const Point3* vertices[3];
    const Point3* velocity;
};
struct TriangleAxes {
    Point3 directions[6];
    float projections[7][3];
};
struct TriangleIntersection {
    TriangleMotion first, second;
    Point3 relativeOrigin, relativeVelocity, contactNormal;
    float contactTime;
    Point3 separatingAxes[4];
    float projections[6][3];
    TriangleAxes firstAxes, secondAxes;
    int contactSide;
    float firstProjection[3], secondProjection[3];
    unsigned firstOrder[3], secondOrder[3];
    float maxTime, firstContactTime;
    Point3 contactPosition;
};

template<class T, size_t N>
inline void ClearTriangle(T (&field)[N]) {
    std::fill_n(reinterpret_cast<unsigned char*>(field), sizeof(field), static_cast<unsigned char>(0));
}
TriangleIntersection* NiTriIntersect_ctor(TriangleIntersection* intersection, const Point3* const* firstVertices,
    const Point3* firstVelocity, const Point3* const* secondVertices, const Point3* secondVelocity)
{
    intersection->first.velocity = firstVelocity;
    intersection->second.velocity = secondVelocity;
    memcpy_s(intersection->first.vertices, sizeof(intersection->first.vertices), firstVertices, sizeof(intersection->first.vertices));
    memcpy_s(intersection->second.vertices, sizeof(intersection->second.vertices), secondVertices, sizeof(intersection->second.vertices));
    intersection->relativeVelocity = secondVelocity->Difference(*firstVelocity);
    intersection->firstAxes.directions[0] = intersection->first.vertices[1]->Difference(*intersection->first.vertices[0]);
    intersection->firstAxes.directions[1] = intersection->first.vertices[2]->Difference(*intersection->first.vertices[0]);
    intersection->secondAxes.directions[0] = intersection->second.vertices[1]->Difference(*intersection->second.vertices[0]);
    intersection->secondAxes.directions[1] = intersection->second.vertices[2]->Difference(*intersection->second.vertices[0]);
    intersection->relativeOrigin = intersection->second.vertices[0]->Difference(*intersection->first.vertices[0]);
    intersection->contactSide = 0;
    intersection->contactNormal = NiPoint3_ZERO;
    intersection->contactTime = 0.0f;
    intersection->separatingAxes[3] = NiPoint3_ZERO;
    intersection->separatingAxes[0] = intersection->separatingAxes[1] = intersection->separatingAxes[2] = intersection->separatingAxes[3];
    intersection->projections[0][0] = intersection->projections[0][1] = intersection->projections[0][2] = 0.0f;
    intersection->projections[1][0] = intersection->projections[1][1] = intersection->projections[1][2] = 0.0f;
    intersection->projections[2][0] = intersection->projections[2][1] = intersection->projections[2][2] = 0.0f;
    intersection->projections[3][0] = intersection->projections[3][1] = intersection->projections[3][2] = 0.0f;
    intersection->projections[4][0] = intersection->projections[4][1] = intersection->projections[4][2] = 0.0f;
    intersection->projections[5][0] = intersection->projections[5][1] = intersection->projections[5][2] = 0.0f;
    intersection->firstAxes.directions[5] = NiPoint3_ZERO;
    intersection->firstAxes.directions[0] = intersection->firstAxes.directions[1] = intersection->firstAxes.directions[2] = intersection->firstAxes.directions[3] = intersection->firstAxes.directions[4] = intersection->firstAxes.directions[5];
    intersection->firstAxes.projections[0][0] = intersection->firstAxes.projections[0][1] = intersection->firstAxes.projections[0][2] =
        intersection->firstAxes.projections[1][0] = intersection->firstAxes.projections[1][1] = intersection->firstAxes.projections[1][2] = 0.0f;
    intersection->firstAxes.projections[2][0] = intersection->firstAxes.projections[2][1] = intersection->firstAxes.projections[2][2] = 0.0f;
    intersection->firstAxes.projections[3][0] = intersection->firstAxes.projections[3][1] = intersection->firstAxes.projections[3][2] = 0.0f;
    intersection->firstAxes.projections[4][0] = intersection->firstAxes.projections[4][1] = intersection->firstAxes.projections[4][2] = 0.0f;
    intersection->firstAxes.projections[5][0] = intersection->firstAxes.projections[5][1] = intersection->firstAxes.projections[5][2] = 0.0f;
    intersection->firstAxes.projections[6][0] = intersection->firstAxes.projections[6][1] = intersection->firstAxes.projections[6][2] = 0.0f;
    intersection->secondAxes.directions[5] = NiPoint3_ZERO;
    intersection->secondAxes.directions[0] = intersection->secondAxes.directions[1] = intersection->secondAxes.directions[2] = intersection->secondAxes.directions[3] = intersection->secondAxes.directions[4] = intersection->secondAxes.directions[5];
    intersection->secondAxes.projections[0][0] = intersection->secondAxes.projections[0][1] = intersection->secondAxes.projections[0][2] =
        intersection->secondAxes.projections[1][0] = intersection->secondAxes.projections[1][1] = intersection->secondAxes.projections[1][2] = 0.0f;
    intersection->secondAxes.projections[2][0] = intersection->secondAxes.projections[2][1] = intersection->secondAxes.projections[2][2] = 0.0f;
    intersection->secondAxes.projections[3][0] = intersection->secondAxes.projections[3][1] = intersection->secondAxes.projections[3][2] = 0.0f;
    intersection->secondAxes.projections[4][0] = intersection->secondAxes.projections[4][1] = intersection->secondAxes.projections[4][2] = 0.0f;
    intersection->secondAxes.projections[5][0] = intersection->secondAxes.projections[5][1] = intersection->secondAxes.projections[5][2] = 0.0f;
    intersection->secondAxes.projections[6][0] = intersection->secondAxes.projections[6][1] = intersection->secondAxes.projections[6][2] = 0.0f;

    ClearTriangle(intersection->firstProjection);
    ClearTriangle(intersection->secondProjection);
    ClearTriangle(intersection->firstOrder);
    ClearTriangle(intersection->secondOrder);
    intersection->maxTime=0;
    intersection->firstContactTime=0;
    intersection->contactPosition = NiPoint3_ZERO;
    return intersection;
}
}   // namespace ns_NiTriIntersect_ctor

// @f4 0x141bf4ac0
namespace ns_NiTriIntersect_FindIntervals {
struct Vec3
{
    float x;
    float y;
    float z;
};

struct Tracker
{
    uint8_t  unk000[0x218];
    uint32_t unk218;
    uint8_t  unk21c[0xc];
    Vec3 unk228;
    Vec3 unk234;
    Vec3 unk240;
    float    unk24c;
    float    unk250;
};

bool NiTriIntersect_FindIntervals(Tracker* tracker, uint32_t id, Vec3* a, Vec3* b,
                   Vec3* c, Vec3* d, float deltaTime)
{
    float zA = a->z;
    float zC = c->x;

    if (zC > zA)
    {
        float reach = deltaTime * tracker->unk24c + zC;
        if (reach > zA)
            return false;

        float t = (zA - zC) / deltaTime;
        if (t > tracker->unk250)
        {
            tracker->unk218 = id;
            tracker->unk250 = t;
            memcpy_s(&tracker->unk21c, 0xc, a, 0xc);
            memcpy_s(&tracker->unk234, 0xc, b, 0xc);
            memcpy_s(&tracker->unk228, 0xc, c, 0xc);
            memcpy_s(&tracker->unk240, 0xc, d, 0xc);
        }
        return true;
    }

    float zC2 = c->z;
    float zA2 = a->x;
    if (zC2 >= zA2)
        return true;

    float reach = deltaTime * tracker->unk24c + zC2;
    if (reach >= zA2)
    {
        float t = (zA2 - zC2) / deltaTime;
        if (t > tracker->unk250)
        {
            tracker->unk218 = id;
            tracker->unk250 = t;
            memcpy_s(&tracker->unk21c, 0xc, a, 0xc);
            memcpy_s(&tracker->unk234, 0xc, b, 0xc);
            memcpy_s(&tracker->unk228, 0xc, c, 0xc);
            memcpy_s(&tracker->unk240, 0xc, d, 0xc);
        }
        return true;
    }

    return false;
}
}   // namespace ns_NiTriIntersect_FindIntervals

// @f4 0x141bf4bf0
namespace ns_NiTriIntersect_TestN {
struct Point3 {
    float x, y, z;

    Point3 Cross(const Point3& other) const {
        Point3 product = {y * other.z - z * other.y,
                          z * other.x - x * other.z,
                          x * other.y - y * other.x};
        return product;
    }

    float Dot(const Point3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct TriangleTest {
    unsigned char boxState[64];
    Point3 displacement;
    Point3 velocity;
    unsigned char triangleState[136];
    Point3 edge0, edge1;
    Point3 normal;
    unsigned char axisData[40];
    float projectedEdge0, projectedEdge1, projectedEdge2;
    float projectedBase, projectedVelocity;
    unsigned char intervalData[60];
    Point3 otherEdge0, otherEdge1;
    unsigned char motionData[184];
    float duration;
};

bool NiTriIntersect_TestN(TriangleTest* query)
{
    Point3 normal = query->edge0.Cross(query->edge1);
    query->normal = normal;
    query->projectedEdge0 = normal.Dot(query->otherEdge0);
    query->projectedEdge1 = query->normal.Dot(query->otherEdge1);
    query->projectedBase = query->normal.Dot(query->displacement);
    query->projectedVelocity = query->normal.Dot(query->velocity);

    float a = query->projectedBase;
    float b = a + query->projectedEdge0;
    float c = a + query->projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    if (low > 0.0f) {
        if (low + query->duration * query->projectedVelocity > 0.0f)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + query->duration * query->projectedVelocity >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestN

// @f4 0x141bf4e00
namespace ns_NiTriIntersect_TestM {
struct Point3 {
    float x, y, z;

    Point3 Cross(const Point3& other) const {
        Point3 product = {y * other.z - z * other.y,
                          z * other.x - x * other.z,
                          x * other.y - y * other.x};
        return product;
    }

    float Dot(const Point3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

// NiTriIntersect, as TestM reads it: the relative motion, the first triangle's edges, the pair of edges whose
// cross product is the test axis, that axis, and the projections onto it.
struct SweptTriangleEdgeQuery {
    unsigned char initialState[0x40];
    Point3 displacement, velocity;              // 0x40, 0x4c
    unsigned char firstTriangleState[0x88];
    Point3 edge0, edge1;                        // 0xe0, 0xec
    unsigned char secondTriangleState[0x84];
    Point3 edgeA, edgeB;                        // 0x17c, 0x188
    Point3 axis;                                // 0x194
    unsigned char axisState[0x28];
    float projectedEdge0, projectedEdge1;       // 0x1c8, 0x1cc
    float projectionPad;
    float projectedBase;                        // 0x1d4
    float projectedVelocity;                    // 0x1d8
    unsigned char intervalState[0x70];
    float duration;                             // 0x24c
};

// src: PC_PDB_2019 0x141bf4e00 (NiTriIntersect::TestM; the TestMxF1 sibling 0x141bf5bc0 also subtracts an extent)
bool NiTriIntersect_TestM(SweptTriangleEdgeQuery* query)
{
    Point3 normal = query->edgeA.Cross(query->edgeB);
    query->axis = normal;
    query->projectedEdge0 = normal.Dot(query->edge0);
    query->projectedEdge1 = query->axis.Dot(query->edge1);
    query->projectedBase = query->axis.Dot(query->displacement);
    query->projectedVelocity = query->axis.Dot(query->velocity);

    float a = 0.0f;
    float b = query->projectedEdge0;
    float c = query->projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float nearEnd = query->projectedBase;
    if (nearEnd > high) {
        if (nearEnd + query->duration * query->projectedVelocity > high)
            return false;
    } else if (!(query->projectedBase >= low)) {
        if (!(query->projectedBase + query->duration * query->projectedVelocity >= low))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestM

// @f4 0x141bf5830
namespace ns_NiTriIntersect_TestE2xF1 {
struct SweepTest
{
    uint8_t unk00[0x9c];
    float startX;
    uint8_t unkA0[0x8];
    float endX;
    uint8_t unkAC[0x8];
    float deltaX;
    uint8_t unkB8[0x8];
    float startY;
    uint8_t unkC4[0x8];
    float endY;
    uint8_t unkD0[0x8];
    float deltaY;
    uint8_t unkDC[0x54];
    float extent;
    uint8_t unk134[0x9c];
    float width;
    uint8_t unk1D4[0x78];
    float time;

    bool NiTriIntersect_TestE2xF1();
};

bool SweepTest::NiTriIntersect_TestE2xF1()
{
    deltaX = endX - startX;
    deltaY = endY - startY;
    float low;
    float high;
    if (extent >= 0.0f)
    {
        low = 0.0f;
        high = extent;
    }
    else
    {
        low = extent;
        high = 0.0f;
    }
    float first = deltaX;
    float second = deltaX - width;
    float nearest;
    float farthest;
    if (second >= first)
    {
        nearest = first;
        farthest = second;
    }
    else
    {
        nearest = second;
        farthest = first;
    }
    if (nearest > high)
    {
        if (deltaY * time + nearest > high)
            return false;
    }
    else if (!(farthest >= low))
    {
        if (!(deltaY * time + farthest >= low))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestE2xF1

// @f4 0x141bf5970
namespace ns_NiTriIntersect_TestMxF0 {
struct Point3 {
    float x, y, z;

    Point3 Cross(const Point3& other) const {
        Point3 product = {y * other.z - z * other.y,
                          z * other.x - x * other.z,
                          x * other.y - y * other.x};
        return product;
    }

    float Dot(const Point3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct SweptTriangleSideQuery {
    unsigned char initialState[0x40];
    Point3 displacement, velocity;
    unsigned char firstTriangleState[0x88];
    Point3 edge0, edge1;
    unsigned char secondTriangleState[0x84];
    Point3 otherEdge0, otherEdge1;
    Point3 faceNormal;
    Point3 sideAxes[3];
    float extent;
    float axisProducts[5];
    float projectedBase;
    float otherBaseProjections[2];
    float projectedVelocity;
    float otherVelocityProjections[2];
    float projectedEdge0, projectedEdge1;
    float otherProjections[2];
    unsigned char intervalState[0x48];
    float duration;
};

bool NiTriIntersect_TestMxF0(SweptTriangleSideQuery* query)
{
    query->extent = query->faceNormal.Dot(query->faceNormal);
    Point3 normal = query->faceNormal.Cross(query->otherEdge0);
    query->sideAxes[0] = normal;
    query->projectedEdge0 = normal.Dot(query->edge0);
    query->projectedEdge1 = query->sideAxes[0].Dot(query->edge1);
    query->projectedBase = query->sideAxes[0].Dot(query->displacement);
    query->projectedVelocity = query->sideAxes[0].Dot(query->velocity);

    float a = 0.0f;
    float b = query->projectedEdge0;
    float c = query->projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float nearEnd = query->projectedBase;
    float farEnd = nearEnd + query->extent;
    if (nearEnd > high) {
        if (nearEnd + query->duration * query->projectedVelocity > high)
            return false;
    } else if (!(farEnd >= low)) {
        if (!(farEnd + query->duration * query->projectedVelocity >= low))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestMxF0

// @f4 0x141bf5bc0
namespace ns_NiTriIntersect_TestMxF1 {
struct Point3 {
    float x, y, z;

    Point3 Cross(const Point3& other) const {
        Point3 product = {y * other.z - z * other.y,
                          z * other.x - x * other.z,
                          x * other.y - y * other.x};
        return product;
    }

    float Dot(const Point3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct SweptTriangleFaceQuery {
    unsigned char initialState[0x40];
    Point3 displacement, velocity;
    unsigned char firstTriangleState[0x88];
    Point3 edge0, edge1;
    unsigned char secondTriangleState[0x90];
    Point3 otherEdge0, otherEdge1;
    unsigned char otherEdgeState[0x0c];
    Point3 axis;
    unsigned char axisState[0x0c];
    float extent;
    unsigned char projectionState[0x18];
    float projectedBase;
    float otherBaseProjections[2];
    float projectedVelocity;
    float otherVelocityProjections[2];
    float triangleState[2];
    float projectedEdge0, projectedEdge1;
    unsigned char intervalState[0x44];
    float duration;
};

bool NiTriIntersect_TestMxF1(SweptTriangleFaceQuery* query)
{
    Point3 normal = query->otherEdge1.Cross(query->otherEdge0);
    query->axis = normal;
    query->projectedEdge0 = normal.Dot(query->edge0);
    query->projectedEdge1 = query->axis.Dot(query->edge1);
    query->projectedBase = query->axis.Dot(query->displacement);
    query->projectedVelocity = query->axis.Dot(query->velocity);

    float a = 0.0f;
    float b = query->projectedEdge0;
    float c = query->projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float nearEnd = query->projectedBase - query->extent;
    if (nearEnd > high) {
        if (nearEnd + query->duration * query->projectedVelocity > high)
            return false;
    } else if (!(query->projectedBase >= low)) {
        if (!(query->projectedBase + query->duration * query->projectedVelocity >= low))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestMxF1

// @f4 0x141bf5eb0
namespace ns_NiTriIntersect_TestNxE0 {
struct Point3 {
    float x, y, z;

    Point3 Cross(const Point3& other) const {
        Point3 product = {y * other.z - z * other.y,
                          z * other.x - x * other.z,
                          x * other.y - y * other.x};
        return product;
    }

    float Dot(const Point3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct TriangleFirstSideTest {
    unsigned char boxState[0x40];
    Point3 displacement, velocity;
    unsigned char triangleState[0x88];
    Point3 edge0, edge1, normal, sideAxes[3];
    float extent;
    unsigned char axisProjections[0x14];
    float projectedBase, otherBaseProjections[2];
    float projectedVelocity, otherVelocityProjections[2];
    float projectedEdge0, projectedEdge1;
    unsigned char otherSideProjections[0x1c];
    Point3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float duration;
};

bool NiTriIntersect_TestNxE0(TriangleFirstSideTest* query)
{
    query->extent = query->normal.Dot(query->normal);
    Point3 normal = query->normal.Cross(query->edge0);
    query->sideAxes[0] = normal;
    query->projectedEdge0 = normal.Dot(query->otherEdge0);
    query->projectedEdge1 = query->sideAxes[0].Dot(query->otherEdge1);
    query->projectedBase = query->sideAxes[0].Dot(query->displacement);
    query->projectedVelocity = query->sideAxes[0].Dot(query->velocity);

    float a = query->projectedBase;
    float b = a + query->projectedEdge0;
    float c = a + query->projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    if (low > query->extent) {
        if (low + query->duration * query->projectedVelocity > query->extent)
            return false;
    } else if (!(high >= 0.0f)) {
        if (!(high + query->duration * query->projectedVelocity >= 0.0f))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestNxE0

// @f4 0x141bf6100
namespace ns_NiTriIntersect_TestNxE1 {
struct Point3 {
    float x, y, z;

    Point3 Cross(const Point3& other) const {
        Point3 product = {y * other.z - z * other.y,
                          z * other.x - x * other.z,
                          x * other.y - y * other.x};
        return product;
    }

    float Dot(const Point3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }
};

struct TrianglePrismTest {
    unsigned char boxState[0x40];
    Point3 displacement, velocity;
    unsigned char triangleState[0x88];
    Point3 edge0, edge1, normal, sideAxes[3];
    float extent;
    unsigned char axisProjections[0x18];
    float projectedBase, otherBaseProjections[2];
    float projectedVelocity, otherVelocityProjections[2];
    float faceProjections[2];
    float projectedEdge0, projectedEdge1;
    unsigned char otherSideProjections[0x10];
    Point3 otherEdge0, otherEdge1;
    unsigned char motionData[0xb8];
    float duration;
};

bool NiTriIntersect_TestNxE1(TrianglePrismTest* query)
{
    Point3 normal = query->normal.Cross(query->edge1);
    query->sideAxes[1] = normal;
    query->projectedEdge0 = normal.Dot(query->otherEdge0);
    query->projectedEdge1 = query->sideAxes[1].Dot(query->otherEdge1);
    query->projectedBase = query->sideAxes[1].Dot(query->displacement);
    query->projectedVelocity = query->sideAxes[1].Dot(query->velocity);

    float a = query->projectedBase;
    float b = a + query->projectedEdge0;
    float c = a + query->projectedEdge1;
    float low, high;
    if (b <= c) {
        if (a <= b) {
            low = a;
            high = c;
        } else {
            low = b;
            high = a <= c ? c : a;
        }
    } else {
        if (a <= c) {
            low = a;
            high = b;
        } else {
            low = c;
            high = a <= b ? b : a;
        }
    }
    float lowerLimit = -query->extent;
    if (low > 0.0f) {
        if (low + query->duration * query->projectedVelocity > 0.0f)
            return false;
    } else if (!(high >= lowerLimit)) {
        if (!(high + query->duration * query->projectedVelocity >= lowerLimit))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestNxE1

// @f4 0x141bf6320
namespace ns_NiTriIntersect_TestNxE2 {
class NiTriIntersect {
public:
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    unsigned int m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int m_aiPIndex[3];
    int m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;
protected:
    bool TestNxE2();
};

// src: PC_PDB_2019 0x141bf6320
bool NiTriIntersect::TestNxE2()
{
    float fW = m_fNxE1dW - m_fNxE0dW;
    float fF0 = m_fNxE1dF0 - m_fNxE0dF0;
    float fF1 = m_fNxE1dF1 - m_fNxE0dF1;
    m_fNxE2dF0 = fF0;
    m_fNxE2dF1 = fF1;
    m_fNxE2dD = m_fNxE1dD - m_fNxE0dD;
    float fD = m_fNxE2dD;
    float fB = fD + fF1;
    float fA = fD + fF0;
    m_fNxE2dW = fW;

    float fMin, fMax;
    if (fB >= fA) {
        if (fA >= fD) {
            fMin = fD;
            fMax = fB;
        } else {
            fMin = fA;
            fMax = (fB >= fD) ? fB : fD;
        }
    } else {
        if (fB >= fD) {
            fMin = fD;
            fMax = fA;
        } else {
            fMin = fB;
            fMax = (fA >= fD) ? fA : fD;
        }
    }

    float fNegNdN = -m_fNdN;
    if (fMin > 0.0f) {
        if (fMin + fW * m_fTime > 0.0f)
            return false;
    } else if (!(fMax >= fNegNdN)) {
        if (!(fMax + fW * m_fTime >= fNegNdN))
            return false;
    }
    return true;
}
}   // namespace ns_NiTriIntersect_TestNxE2

// @f4 0x141bf6410
namespace ns_NiTriIntersect_FindN {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

bool NiTriIntersect_FindN(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->firstNormal = sweep->firstEdge.cross(sweep->otherFirstEdge);
    sweep->firstFaceEdgeDelta = sweep->firstNormal.dot(sweep->secondEdge);
    sweep->firstFaceOtherEdgeDelta = sweep->firstNormal.dot(sweep->otherSecondEdge);
    stationary[0] = 0;
    stationary[1] = 0;
    stationary[2] = 0;
    fixedOrder[0] = 0;
    fixedOrder[1] = 1;
    fixedOrder[2] = 2;
    sweep->firstFaceOrigin = sweep->firstNormal.dot(sweep->displacement);
    sweep->firstFaceSpeed = sweep->firstNormal.dot(sweep->relativeVelocity);
    const float a = sweep->firstFaceOrigin;
    const float b = a + sweep->firstFaceEdgeDelta;
    const float c = a + sweep->firstFaceOtherEdgeDelta;
    sortProjections(a, b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->firstFaceSpeed > stationary[2])
            return false;
        const float time = (-moving[0]) / sweep->firstFaceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(1, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->firstFaceSpeed >= stationary[0]))
            return false;
        const float distance = -moving[2];
        const float time = distance / sweep->firstFaceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(1, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindN

// @f4 0x141bf67a0
namespace ns_NiTriIntersect_FindM {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, faceDelta, faceOtherDelta, facePlane, faceOrigin, faceSpeed;
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestSecondTriangleFaceContact(TriangleSweep* sweep) {
    float movingValues[3];
    int movingIndices[3];
    float fixedValues[3];
    int fixedIndices[3];
    sweep->secondNormal = sweep->secondEdge.cross(sweep->otherSecondEdge);
    sweep->faceDelta = sweep->secondNormal.dot(sweep->firstEdge);
    sweep->faceOtherDelta = sweep->secondNormal.dot(sweep->otherFirstEdge);
    movingIndices[0] = 0;
    movingIndices[1] = 1;
    movingIndices[2] = 2;
    sweep->faceOrigin = sweep->secondNormal.dot(sweep->displacement);
    sweep->faceSpeed = sweep->secondNormal.dot(sweep->relativeVelocity);
    movingValues[0] = sweep->faceOrigin;
    movingValues[1] = sweep->faceOrigin;
    movingValues[2] = sweep->faceOrigin;
    const float a = 0.0f;
    const float b = sweep->faceDelta;
    const float c = sweep->faceOtherDelta;
    sortProjections(a, b, c, fixedValues, fixedIndices);
    if (movingValues[0] > fixedValues[2]) {
        if (movingValues[0] + sweep->duration * sweep->faceSpeed > fixedValues[2])
            return false;
        const float time = (fixedValues[2] - movingValues[0]) / sweep->faceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(2, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    } else if (!(movingValues[2] >= fixedValues[0])) {
        if (!(movingValues[2] + sweep->duration * sweep->faceSpeed >= fixedValues[0]))
            return false;
        const float distance = fixedValues[0] - movingValues[2];
        const float time = distance / sweep->faceSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(2, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindM

// @f4 0x141bf6b20
namespace ns_NiTriIntersect_FindE0xF0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the first edges of both triangles
bool TestFirstEdgePairContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[0] = sweep->firstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[0][0] = sweep->edgeAxes[0].dot(sweep->displacement);
    sweep->axisSpeeds[0][0] = sweep->edgeAxes[0].dot(sweep->relativeVelocity);
    sortProjections(0.0f, 0.0f, -sweep->firstFaceEdgeDelta, stationary, fixedOrder);
    const float& origin = sweep->axisOrigins[0][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[0], moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[0][0] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[0][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(4, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[0][0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[0][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(4, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE0xF0

// @f4 0x141bf6e10
namespace ns_NiTriIntersect_FindE0xF1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the first edge of one triangle and second edge of the other
bool TestFirstEdgeAgainstSecondEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[1] = sweep->firstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[0][1] = sweep->edgeAxes[1].dot(sweep->displacement);
    sweep->axisSpeeds[0][1] = sweep->edgeAxes[1].dot(sweep->relativeVelocity);
    sortProjections(0.0f, 0.0f, -sweep->firstFaceOtherEdgeDelta, stationary, fixedOrder);
    float origin = sweep->axisOrigins[0][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[0], origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[0][1] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[0][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(8, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[0][1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[0][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(8, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE0xF1

// @f4 0x141bf7330
namespace ns_NiTriIntersect_FindE1xF0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the second edge of one triangle and first edge of the other
bool TestSecondEdgeAgainstFirstEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[2] = sweep->otherFirstEdge.cross(sweep->secondEdge);
    sweep->axisOrigins[1][0] = sweep->edgeAxes[2].dot(sweep->displacement);
    sweep->axisSpeeds[1][0] = sweep->edgeAxes[2].dot(sweep->relativeVelocity);
    const float delta = sweep->firstFaceEdgeDelta;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            stationary[0] = 0.0f;
            stationary[1] = delta;
            stationary[2] = 0.0f;
            fixedOrder[0] = 0;
            fixedOrder[1] = 1;
            fixedOrder[2] = 2;
        } else {
            stationary[0] = delta;
            stationary[1] = 0.0f;
            stationary[2] = 0.0f;
            fixedOrder[0] = 1;
            fixedOrder[1] = 0;
            fixedOrder[2] = 2;
        }
    } else {
        stationary[0] = 0.0f;
        stationary[1] = 0.0f;
        stationary[2] = delta;
        fixedOrder[0] = 0;
        fixedOrder[1] = 2;
        fixedOrder[2] = 1;
    }
    const float& origin = sweep->axisOrigins[1][0];
    sortProjections(origin, origin, origin + sweep->secondFaceProjections[1], moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[1][0] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[1][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x20, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[1][0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[1][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x20, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE1xF0

// @f4 0x141bf7650
namespace ns_NiTriIntersect_FindE1xF1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the separating axis of the two second edges
bool TestSecondEdgePairContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->edgeAxes[3] = sweep->otherFirstEdge.cross(sweep->otherSecondEdge);
    sweep->axisOrigins[1][1] = sweep->edgeAxes[3].dot(sweep->displacement);
    sweep->axisSpeeds[1][1] = sweep->edgeAxes[3].dot(sweep->relativeVelocity);
    const float delta = sweep->firstFaceOtherEdgeDelta;
    if (!(delta > 0.0f)) {
        if (0.0f <= delta) {
            stationary[0] = 0.0f;
            stationary[1] = delta;
            stationary[2] = 0.0f;
            fixedOrder[0] = 0;
            fixedOrder[1] = 1;
            fixedOrder[2] = 2;
        } else {
            stationary[0] = delta;
            stationary[1] = 0.0f;
            stationary[2] = 0.0f;
            fixedOrder[0] = 1;
            fixedOrder[1] = 0;
            fixedOrder[2] = 2;
        }
    } else {
        stationary[0] = 0.0f;
        stationary[1] = 0.0f;
        stationary[2] = delta;
        fixedOrder[0] = 0;
        fixedOrder[1] = 2;
        fixedOrder[2] = 1;
    }
    float origin = sweep->axisOrigins[1][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[1], origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[1][1] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[1][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x40, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[1][1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[1][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x40, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE1xF1

// @f4 0x141bf7ba0
namespace ns_NiTriIntersect_FindE2xF0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (c >= a) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceFirstEdge, secondFaceOtherEdge, secondFaceThirdEdge, secondFaceOrigin, secondFaceSpeed;
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the projected third edge of the first triangle against the first edge of the second triangle
bool TestThirdEdgeAgainstFirstEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->axisOrigins[2][0] = sweep->axisOrigins[1][0] - sweep->axisOrigins[0][0];
    sweep->axisSpeeds[2][0] = sweep->axisSpeeds[1][0] - sweep->axisSpeeds[0][0];
    sweep->secondFaceThirdEdge = sweep->secondFaceOtherEdge - sweep->secondFaceFirstEdge;
    const float origin = sweep->axisOrigins[2][0];
    sortProjections(0.0f, sweep->firstFaceEdgeDelta, sweep->firstFaceEdgeDelta, stationary, fixedOrder);
    sortProjections(origin, origin, sweep->secondFaceThirdEdge + origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[2][0] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[2][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x100, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[2][0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[2][0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x100, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF0

// @f4 0x141bf7e20
namespace ns_NiTriIntersect_FindE2xF1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisOrigins[3][3], axisSpeeds[3][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceEdgeDelta, firstFaceOtherEdgeDelta, firstFaceProjection, firstFaceOrigin, firstFaceSpeed;
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the projected third edge of the first triangle against the second edge of the second triangle
bool TestThirdEdgeAgainstSecondEdgeContact(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->axisOrigins[2][1] = sweep->axisOrigins[1][1] - sweep->axisOrigins[0][1];
    sweep->axisSpeeds[2][1] = sweep->axisSpeeds[1][1] - sweep->axisSpeeds[0][1];
    sortProjections(0.0f, sweep->firstFaceOtherEdgeDelta, sweep->firstFaceOtherEdgeDelta, stationary, fixedOrder);
    float origin = sweep->axisOrigins[2][1];
    sortProjections(origin, origin - sweep->secondFaceProjections[2], origin, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->axisSpeeds[2][1] > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->axisSpeeds[2][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x200, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->axisSpeeds[2][1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->axisSpeeds[2][1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x200, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF1

// @f4 0x141bf80c0
namespace ns_NiTriIntersect_FindE2xF2 {
struct TriangleSweep {
    float geometry[44];
    float positionStart, positionEnd, positionDelta;
    float edgeProjections[6];
    float speedStart, speedEnd, speedDelta;
    float projectedAxes[21];
    float firstExtent;
    float edgeProducts[38];
    float secondExtent;
    float axisProducts[17];
    unsigned int contactAxis;
    float firstProjection[3], secondProjection[3];
    int firstOrder[3], secondOrder[3];
    float duration, contactTime;
};

static inline void sortProjection(float a, float b, float c, float* projection, int* order)
{
    if (b <= c) {
        if (a <= b) {
            projection[0] = a;
            projection[1] = b;
            projection[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            projection[0] = b;
            projection[1] = a;
            projection[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            projection[0] = b;
            projection[1] = c;
            projection[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            projection[0] = a;
            projection[1] = c;
            projection[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            projection[0] = c;
            projection[1] = a;
            projection[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            projection[0] = c;
            projection[1] = b;
            projection[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

static inline void saveProjections(TriangleSweep* sweep, const float (&first)[3],
                                   const int (&firstOrder)[3], const float (&second)[3],
                                   const int (&secondOrder)[3])
{
    sweep->contactAxis = 0x400;
    memcpy_s(sweep->firstProjection, sizeof(first), first, sizeof(first));
    memcpy_s(sweep->firstOrder, sizeof(firstOrder), firstOrder, sizeof(firstOrder));
    memcpy_s(sweep->secondProjection, sizeof(second), second, sizeof(second));
    memcpy_s(sweep->secondOrder, sizeof(secondOrder), secondOrder, sizeof(secondOrder));
}

bool NiTriIntersect_FindE2xF2(TriangleSweep* sweep)
{
    sweep->positionDelta = sweep->positionEnd - sweep->positionStart;
    sweep->speedDelta = sweep->speedEnd - sweep->speedStart;
    float first[3], second[3];
    int firstOrder[3], secondOrder[3];
    sortProjection(0.0f, sweep->firstExtent, sweep->firstExtent, first, firstOrder);
    const float base = sweep->positionDelta;
    const float other = base - sweep->secondExtent;
    if (base <= other) {
        second[0] = base;
        second[1] = other;
        second[2] = other;
        secondOrder[0] = 0;
        secondOrder[1] = 1;
        secondOrder[2] = 2;
    } else {
        second[0] = other;
        second[1] = other;
        second[2] = base;
        secondOrder[0] = 1;
        secondOrder[1] = 2;
        secondOrder[2] = 0;
    }
    if (second[0] > first[2]) {
        if (second[0] + sweep->duration * sweep->speedDelta > first[2])
            return false;
        const float time = (first[2] - second[0]) / sweep->speedDelta;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            saveProjections(sweep, first, firstOrder, second, secondOrder);
        }
    } else if (!(second[2] >= first[0])) {
        if (!(second[2] + sweep->duration * sweep->speedDelta >= first[0]))
            return false;
        const float time = (first[0] - second[2]) / sweep->speedDelta;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            saveProjections(sweep, first, firstOrder, second, secondOrder);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindE2xF2

// @f4 0x141bf82e0
namespace ns_NiTriIntersect_FindMxF0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestSecondTriangleNormalCrossEdge0(TriangleSweep* sweep) {
    float movingValues[3];
    int movingIndices[3];
    float fixedValues[3];
    int fixedIndices[3];
    sweep->secondNormalSquared = sweep->secondNormal.dot(sweep->secondNormal);
    sweep->secondSideAxis = sweep->secondNormal.cross(sweep->secondEdge);
    sweep->thirdEdgeDelta = sweep->secondSideAxis.dot(sweep->firstEdge);
    sweep->fourthEdgeDelta = sweep->secondSideAxis.dot(sweep->otherFirstEdge);
    movingIndices[0] = 0;
    movingIndices[1] = 1;
    movingIndices[2] = 2;
    sweep->secondOrigin = sweep->secondSideAxis.dot(sweep->displacement);
    sweep->secondSpeed = sweep->secondSideAxis.dot(sweep->relativeVelocity);
    movingValues[0] = sweep->secondOrigin;
    movingValues[1] = sweep->secondOrigin;
    movingValues[2] = sweep->secondOrigin + sweep->secondNormalSquared;
    const float a = 0.0f;
    const float b = sweep->thirdEdgeDelta;
    const float c = sweep->fourthEdgeDelta;
    sortProjections(a, b, c, fixedValues, fixedIndices);
    if (movingValues[0] > fixedValues[2]) {
        if (movingValues[0] + sweep->duration * sweep->secondSpeed > fixedValues[2])
            return false;
        const float time = (fixedValues[2] - movingValues[0]) / sweep->secondSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x4000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    } else if (!(movingValues[2] >= fixedValues[0])) {
        if (!(movingValues[2] + sweep->duration * sweep->secondSpeed >= fixedValues[0]))
            return false;
        const float distance = fixedValues[0] - movingValues[2];
        const float time = distance / sweep->secondSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x4000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindMxF0

// @f4 0x141bf86a0
namespace ns_NiTriIntersect_FindMxF1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

bool NiTriIntersect_FindMxF1(TriangleSweep* sweep) {
    float movingValues[3];
    int movingIndices[3];
    float fixedValues[3];
    int fixedIndices[3];
    sweep->otherSecondSideAxes[0] = sweep->secondNormal.cross(sweep->otherSecondEdge);
    sweep->otherSecondEdgeDeltas[1] = sweep->otherSecondSideAxes[0].dot(sweep->firstEdge);
    sweep->otherSecondEdgeDeltas[2] = sweep->otherSecondSideAxes[0].dot(sweep->otherFirstEdge);
    movingIndices[0] = 1;
    movingIndices[1] = 0;
    movingIndices[2] = 2;
    sweep->otherSecondOrigins[0] = sweep->otherSecondSideAxes[0].dot(sweep->displacement);
    sweep->otherSecondSpeeds[0] = sweep->otherSecondSideAxes[0].dot(sweep->relativeVelocity);
    movingValues[0] = sweep->otherSecondOrigins[0] - sweep->secondNormalSquared;
    movingValues[1] = sweep->otherSecondOrigins[0];
    movingValues[2] = sweep->otherSecondOrigins[0];
    const float a = 0.0f;
    const float b = sweep->otherSecondEdgeDeltas[1];
    const float c = sweep->otherSecondEdgeDeltas[2];
    sortProjections(a, b, c, fixedValues, fixedIndices);
    if (movingValues[0] > fixedValues[2]) {
        if (movingValues[0] + sweep->duration * sweep->otherSecondSpeeds[0] > fixedValues[2])
            return false;
        const float time = (fixedValues[2] - movingValues[0]) / sweep->otherSecondSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x8000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    } else if (!(movingValues[2] >= fixedValues[0])) {
        if (!(movingValues[2] + sweep->duration * sweep->otherSecondSpeeds[0] >= fixedValues[0]))
            return false;
        const float distance = fixedValues[0] - movingValues[2];
        const float time = distance / sweep->otherSecondSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x8000, fixedValues, fixedIndices, movingValues, movingIndices);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindMxF1

// @f4 0x141bf8a20
namespace ns_NiTriIntersect_FindMxF2 {
struct Vector3 {
  float x, y, z;
};

static inline void sortProjections(float a, float b, float c,
                                   float (&moving)[3], int (&order)[3]) {
  if (b <= c) {
    if (a <= b) {
      moving[0] = a;
      moving[1] = b;
      moving[2] = c;
      order[0] = 0;
      order[1] = 1;
      order[2] = 2;
    } else if (a <= c) {
      moving[0] = b;
      moving[1] = a;
      moving[2] = c;
      order[0] = 1;
      order[1] = 0;
      order[2] = 2;
    } else {
      moving[0] = b;
      moving[1] = c;
      moving[2] = a;
      order[0] = 1;
      order[1] = 2;
      order[2] = 0;
    }
  } else {
    if (a <= c) {
      moving[0] = a;
      moving[1] = c;
      moving[2] = b;
      order[0] = 0;
      order[1] = 2;
      order[2] = 1;
    } else if (a <= b) {
      moving[0] = c;
      moving[1] = a;
      moving[2] = b;
      order[0] = 2;
      order[1] = 0;
      order[2] = 1;
    } else {
      moving[0] = c;
      moving[1] = b;
      moving[2] = a;
      order[0] = 2;
      order[1] = 1;
      order[2] = 0;
    }
  }
}

struct TriangleSweep {
  const Vector3 *firstVertices[3];
  const Vector3 *firstVelocity;
  const Vector3 *secondVertices[3];
  const Vector3 *secondVelocity;
  Vector3 displacement, relativeVelocity, motionAxis;
  float motionProjection;
  Vector3 edgeAxes[4];
  float axisProjections[6][3];
  Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis,
      otherFirstSideAxes[2];
  float firstNormalSquared, firstFaceProjections[5];
  float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
  float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
  Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis,
      otherSecondSideAxes[2];
  float secondNormalSquared, secondFaceProjections[5];
  float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
  float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
  unsigned contact;
  float stationaryProjection[3], movingProjection[3];
  int stationaryOrder[3], movingOrder[3];
  float duration, contactTime;

  void recordContact(unsigned side, const float (&stationary)[3],
                     const int (&fixedOrder)[3], const float (&moving)[3],
                     const int (&order)[3]) {
    contact = side;
    memcpy_s(stationaryProjection, sizeof(stationary), stationary,
             sizeof(stationary));
    memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder,
             sizeof(fixedOrder));
    memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
    memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
  }
};

// src: adjacent second-triangle tests and the third edge projection
bool TestSecondTriangleNormalCrossEdge2(TriangleSweep *sweep) {
  float movingValues[3];
  int movingIndices[3];
  float fixedValues[3];
  int fixedIndices[3];
  sweep->otherSecondEdgeDeltas[4] =
      sweep->otherSecondEdgeDeltas[1] - sweep->thirdEdgeDelta;
  sweep->otherSecondEdgeDeltas[5] =
      sweep->otherSecondEdgeDeltas[2] - sweep->fourthEdgeDelta;
  sweep->otherSecondOrigins[1] =
      sweep->otherSecondOrigins[0] - sweep->secondOrigin;
  sweep->otherSecondSpeeds[1] =
      sweep->otherSecondSpeeds[0] - sweep->secondSpeed;
  movingValues[1] = movingValues[0] =
      sweep->otherSecondOrigins[1] - sweep->secondNormalSquared;
  movingValues[2] = sweep->otherSecondOrigins[1];
  movingIndices[0] = 1;
  movingIndices[1] = 2;
  movingIndices[2] = 0;
  const float a = 0.0f;
  const float b = sweep->otherSecondEdgeDeltas[4];
  const float c = sweep->otherSecondEdgeDeltas[5];
  sortProjections(a, b, c, fixedValues, fixedIndices);
  if (movingValues[0] > fixedValues[2]) {
    if (movingValues[0] + sweep->duration * sweep->otherSecondSpeeds[1] >
        fixedValues[2])
      return false;
    const float time =
        (fixedValues[2] - movingValues[0]) / sweep->otherSecondSpeeds[1];
    if (time > sweep->contactTime) {
      sweep->contactTime = time;
      sweep->recordContact(0x10000, fixedValues, fixedIndices, movingValues,
                           movingIndices);
    }
  } else if (!(movingValues[2] >= fixedValues[0])) {
    if (!(movingValues[2] + sweep->duration * sweep->otherSecondSpeeds[1] >=
          fixedValues[0]))
      return false;
    const float distance = fixedValues[0] - movingValues[2];
    const float time = distance / sweep->otherSecondSpeeds[1];
    if (time > sweep->contactTime) {
      sweep->contactTime = time;
      sweep->recordContact(0x10000, fixedValues, fixedIndices, movingValues,
                           movingIndices);
    }
  }
  return true;
}
}   // namespace ns_NiTriIntersect_FindMxF2

// @f4 0x141bf8c90
namespace ns_NiTriIntersect_FindNxE0 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge0(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->firstNormalSquared = sweep->firstNormal.dot(sweep->firstNormal);
    sweep->firstSideAxis = sweep->firstNormal.cross(sweep->firstEdge);
    sweep->firstEdgeDelta = sweep->firstSideAxis.dot(sweep->secondEdge);
    sweep->secondEdgeDelta = sweep->firstSideAxis.dot(sweep->otherSecondEdge);
    stationary[0] = stationary[1] = 0;
    fixedOrder[0] = 0;
    fixedOrder[1] = 1;
    fixedOrder[2] = 2;
    stationary[2] = sweep->firstNormalSquared;
    sweep->firstOrigin = sweep->firstSideAxis.dot(sweep->displacement);
    sweep->firstSpeed = sweep->firstSideAxis.dot(sweep->relativeVelocity);
    const float a = sweep->firstOrigin;
    const float b = a + sweep->firstEdgeDelta;
    const float c = a + sweep->secondEdgeDelta;
    sortProjections(a, b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->firstSpeed > stationary[2])
            return false;
        const float time = (stationary[2] - moving[0]) / sweep->firstSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x800, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->firstSpeed >= stationary[0]))
            return false;
        const float distance = -moving[2];
        const float time = distance / sweep->firstSpeed;
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x800, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE0

// @f4 0x141bf9050
namespace ns_NiTriIntersect_FindNxE1 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge1(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->otherFirstSideAxes[0] = sweep->firstNormal.cross(sweep->otherFirstEdge);
    sweep->otherFirstEdgeDeltas[1] = sweep->otherFirstSideAxes[0].dot(sweep->secondEdge);
    sweep->otherFirstEdgeDeltas[2] = sweep->otherFirstSideAxes[0].dot(sweep->otherSecondEdge);
    stationary[1] = stationary[2] = 0;
    fixedOrder[0] = 1;
    fixedOrder[1] = 0;
    fixedOrder[2] = 2;
    stationary[0] = -sweep->firstNormalSquared;
    sweep->otherFirstOrigins[0] = sweep->otherFirstSideAxes[0].dot(sweep->displacement);
    sweep->otherFirstSpeeds[0] = sweep->otherFirstSideAxes[0].dot(sweep->relativeVelocity);
    const float a = sweep->otherFirstOrigins[0];
    const float b = a + sweep->otherFirstEdgeDeltas[1];
    const float c = a + sweep->otherFirstEdgeDeltas[2];
    sortProjections(a, b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->otherFirstSpeeds[0] > stationary[2])
            return false;
        const float distance = -moving[0];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x1000, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->otherFirstSpeeds[0] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->otherFirstSpeeds[0];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x1000, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE1

// @f4 0x141bf93e0
namespace ns_NiTriIntersect_FindNxE2 {
struct Vector3 {
    float x, y, z;

    Vector3& operator=(const Vector3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }

    float dot(const Vector3& b) const {
        return x * b.x + y * b.y + z * b.z;
    }

    Vector3 cross(const Vector3& b) const {
        Vector3 result = {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
        return result;
    }
};

static inline void sortProjections(float a, float b, float c, float (&moving)[3], int (&order)[3]) {
    if (b <= c) {
        if (a <= b) {
            moving[0] = a;
            moving[1] = b;
            moving[2] = c;
            order[0] = 0;
            order[1] = 1;
            order[2] = 2;
        } else if (a <= c) {
            moving[0] = b;
            moving[1] = a;
            moving[2] = c;
            order[0] = 1;
            order[1] = 0;
            order[2] = 2;
        } else {
            moving[0] = b;
            moving[1] = c;
            moving[2] = a;
            order[0] = 1;
            order[1] = 2;
            order[2] = 0;
        }
    } else {
        if (a <= c) {
            moving[0] = a;
            moving[1] = c;
            moving[2] = b;
            order[0] = 0;
            order[1] = 2;
            order[2] = 1;
        } else if (a <= b) {
            moving[0] = c;
            moving[1] = a;
            moving[2] = b;
            order[0] = 2;
            order[1] = 0;
            order[2] = 1;
        } else {
            moving[0] = c;
            moving[1] = b;
            moving[2] = a;
            order[0] = 2;
            order[1] = 1;
            order[2] = 0;
        }
    }
}

struct TriangleSweep {
    const Vector3* firstVertices[3];
    const Vector3* firstVelocity;
    const Vector3* secondVertices[3];
    const Vector3* secondVelocity;
    Vector3 displacement, relativeVelocity, motionAxis;
    float motionProjection;
    Vector3 edgeAxes[4];
    float axisProjections[6][3];
    Vector3 firstEdge, otherFirstEdge, firstNormal, firstSideAxis, otherFirstSideAxes[2];
    float firstNormalSquared, firstFaceProjections[5];
    float firstOrigin, otherFirstOrigins[2], firstSpeed, otherFirstSpeeds[2];
    float firstEdgeDelta, secondEdgeDelta, otherFirstEdgeDeltas[7];
    Vector3 secondEdge, otherSecondEdge, secondNormal, secondSideAxis, otherSecondSideAxes[2];
    float secondNormalSquared, secondFaceProjections[5];
    float secondOrigin, otherSecondOrigins[2], secondSpeed, otherSecondSpeeds[2];
    float thirdEdgeDelta, fourthEdgeDelta, otherSecondEdgeDeltas[7];
    unsigned contact;
    float stationaryProjection[3], movingProjection[3];
    int stationaryOrder[3], movingOrder[3];
    float duration, contactTime;

    void recordContact(unsigned side, const float (&stationary)[3], const int (&fixedOrder)[3],
                       const float (&moving)[3], const int (&order)[3]) {
        contact = side;
        memcpy_s(stationaryProjection, sizeof(stationary), stationary, sizeof(stationary));
        memcpy_s(stationaryOrder, sizeof(fixedOrder), fixedOrder, sizeof(fixedOrder));
        memcpy_s(movingProjection, sizeof(moving), moving, sizeof(moving));
        memcpy_s(movingOrder, sizeof(order), order, sizeof(order));
    }
};

// src: REASONED from the cross product and interval test for the swept triangles
bool TestFirstTriangleNormalCrossEdge2(TriangleSweep* sweep) {
    float stationary[3];
    int fixedOrder[3];
    float moving[3];
    int order[3];
    sweep->otherFirstEdgeDeltas[4] = sweep->otherFirstEdgeDeltas[1] - sweep->firstEdgeDelta;
    sweep->otherFirstEdgeDeltas[5] = sweep->otherFirstEdgeDeltas[2] - sweep->secondEdgeDelta;
    sweep->otherFirstOrigins[1] = sweep->otherFirstOrigins[0] - sweep->firstOrigin;
    sweep->otherFirstSpeeds[1] = sweep->otherFirstSpeeds[0] - sweep->firstSpeed;
    stationary[1] = stationary[0] = -sweep->firstNormalSquared;
    stationary[2] = 0.0f;
    fixedOrder[0] = 1;
    fixedOrder[1] = 2;
    fixedOrder[2] = 0;
    const float c = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[5];
    const float b = sweep->otherFirstOrigins[1] + sweep->otherFirstEdgeDeltas[4];
    sortProjections(sweep->otherFirstOrigins[1], b, c, moving, order);
    if (moving[0] > stationary[2]) {
        if (moving[0] + sweep->duration * sweep->otherFirstSpeeds[1] > stationary[2])
            return false;
        const float distance = -moving[0];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x2000, stationary, fixedOrder, moving, order);
        }
    } else if (!(moving[2] >= stationary[0])) {
        if (!(moving[2] + sweep->duration * sweep->otherFirstSpeeds[1] >= stationary[0]))
            return false;
        const float distance = stationary[0] - moving[2];
        const float time = distance / sweep->otherFirstSpeeds[1];
        if (time > sweep->contactTime) {
            sweep->contactTime = time;
            sweep->recordContact(0x2000, stationary, fixedOrder, moving, order);
        }
    }
    return true;
}
}   // namespace ns_NiTriIntersect_FindNxE2
