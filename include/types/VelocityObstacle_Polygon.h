// VelocityObstacle::Polygon: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSTSmallArrayHeapAllocator_120.h"
#include "shared/BSTSmallArray.h"

class BSGeometryConstructor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiColorA;
class NiPoint3;

namespace VelocityObstacle {
class Polygon
{
public:
    struct CheckRayResult;
    struct CheckRayResult
    {
    public:
        float fRetFirstIntersection;   // 0x0
        float fRetLastIntersection;   // 0x4
        unsigned int uiRetFirstIntersectionEdge;   // 0x8
        unsigned int uiRetLastIntersectionEdge;   // 0xc
        bool bRetFirstIntersectionSign;   // 0x10
        bool bRetLastIntersectionSign;   // 0x11
    };   // size 0x14
    Polygon(const VelocityObstacle::Polygon &);
    Polygon();
    ~Polygon();
    const VelocityObstacle::Polygon & operator=(const VelocityObstacle::Polygon &);
    void AddVertex(const NiPoint3 &);
    unsigned int QCount() const;
    const NiPoint3 & QVert(unsigned int) const;
    const NiPoint3 & QBoundsMax() const;
    const NiPoint3 & QBoundsMin() const;
    bool GetSide(const NiPoint3 &) const;
    unsigned int CheckRay(const NiPoint3 &, const NiPoint3 &, bool, VelocityObstacle::Polygon::CheckRayResult &) const;
    unsigned int CheckRay(const NiPoint3 &, const NiPoint3 &) const;
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
    void CreateDebugGeometry(BSGeometryConstructor &, const NiColorA &) const;
    void Invariant() const;
    NiPoint3 BoundsMin;   // 0x0
    NiPoint3 BoundsMax;   // 0xc
    BSTSmallArray<NiPoint3,10> Vertices;   // 0x18
};   // size 0xa0
}

static_assert(sizeof(VelocityObstacle::Polygon) == 0xa0, "sizeof(VelocityObstacle::Polygon)");
static_assert(offsetof(VelocityObstacle::Polygon, BoundsMin) == 0x0, "offsetof(VelocityObstacle::Polygon, BoundsMin)");
static_assert(offsetof(VelocityObstacle::Polygon, BoundsMax) == 0xc, "offsetof(VelocityObstacle::Polygon, BoundsMax)");
static_assert(offsetof(VelocityObstacle::Polygon, Vertices) == 0x18, "offsetof(VelocityObstacle::Polygon, Vertices)");
