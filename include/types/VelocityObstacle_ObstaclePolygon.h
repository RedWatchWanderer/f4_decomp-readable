// VelocityObstacle::ObstaclePolygon: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/VelocityObstacle_Polygon.h"

class BSGeometryConstructor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiColorA;
class NiPoint3;
namespace VelocityObstacle { class Polygon; }

namespace VelocityObstacle {
class ObstaclePolygon
{
public:
    enum VO_TYPE
    {
        VO_TYPE_INVALID = -1,
        VO_TYPE_CLOSED = 0,
        VO_TYPE_OPEN = 1,
    };
    ObstaclePolygon();
    ~ObstaclePolygon();
    bool CheckVelocity(const NiPoint3 &, const NiPoint3 &, float &, float &) const;
    void CreateDebugGeometry(BSGeometryConstructor &, const NiColorA &) const;
    void ClosePolygon();
    void AddVertex(const NiPoint3 &);
    bool IsPointInside(const NiPoint3 &) const;
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
    void Invariant() const;
    const VelocityObstacle::Polygon & QPolygon() const;
    VelocityObstacle::ObstaclePolygon::VO_TYPE QPolygonType() const;
    VelocityObstacle::Polygon PolygonData;   // 0x0
    VelocityObstacle::ObstaclePolygon::VO_TYPE eType;   // 0xa0
};   // size 0xa8
}

static_assert(sizeof(VelocityObstacle::ObstaclePolygon) == 0xa8, "sizeof(VelocityObstacle::ObstaclePolygon)");
static_assert(offsetof(VelocityObstacle::ObstaclePolygon, PolygonData) == 0x0, "offsetof(VelocityObstacle::ObstaclePolygon, PolygonData)");
static_assert(offsetof(VelocityObstacle::ObstaclePolygon, eType) == 0xa0, "offsetof(VelocityObstacle::ObstaclePolygon, eType)");
