// VelocityObstacle::MovingSphere: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Sphere.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
class NiPoint3;

namespace VelocityObstacle {
struct MovingSphere : public Sphere
{
public:
    MovingSphere(const VelocityObstacle::MovingSphere &);
    MovingSphere(const NiPoint3 &, float, const NiPoint3 &);
    MovingSphere();
    const VelocityObstacle::MovingSphere & operator=(const VelocityObstacle::MovingSphere &);
    void Write(BSPathingStreamWrite &) const;
    void Read(BSPathingStreamRead &);
    NiPoint3 Velocity;   // 0x10
};   // size 0x1c
}

static_assert(sizeof(VelocityObstacle::MovingSphere) == 0x1c, "sizeof(VelocityObstacle::MovingSphere)");
static_assert(offsetof(VelocityObstacle::MovingSphere, Velocity) == 0x10, "offsetof(VelocityObstacle::MovingSphere, Velocity)");
