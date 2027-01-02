// VelocityObstacle::ObstacleMovingSphere: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/VelocityObstacle_MovingSphere.h"

class BSGeometryConstructor;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiColorA;
class NiPoint3;
namespace VelocityObstacle { struct MovingSphere; }

namespace VelocityObstacle {
class ObstacleMovingSphere
{
public:
    ObstacleMovingSphere();
    ~ObstacleMovingSphere();
    bool CheckVelocity(const NiPoint3 &, const NiPoint3 &, float &, float &) const;
    void CreateDebugGeometry(BSGeometryConstructor &, const NiColorA &) const;
    void SetMovingSphere(const VelocityObstacle::MovingSphere &);
    const VelocityObstacle::MovingSphere & QSphereData() const;
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
    VelocityObstacle::MovingSphere SphereData;   // 0x0
};   // size 0x1c
}

static_assert(sizeof(VelocityObstacle::ObstacleMovingSphere) == 0x1c, "sizeof(VelocityObstacle::ObstacleMovingSphere)");
static_assert(offsetof(VelocityObstacle::ObstacleMovingSphere, SphereData) == 0x0, "offsetof(VelocityObstacle::ObstacleMovingSphere, SphereData)");
