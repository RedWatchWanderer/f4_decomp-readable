// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14098bc40
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Point {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Point

// @f4 0x14098bc70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Sphere

// @f4 0x14098bcb0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule

// @f4 0x14098be30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Point {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Point(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Point

// @f4 0x14098be70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere

// @f4 0x14098d080
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_28 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098d080
float CalculateDistanceDispatcher2<Sphere, SweptShape<Sphere> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule.axis, arShape2.baseShape.center);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_28

// @f4 0x14098d180
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB

// @f4 0x14098d1c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box

// @f4 0x14098d200
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule

// @f4 0x14098d260
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone

// @f4 0x14098eba0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_14 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(static_cast<unsigned char>(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType)), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);


template<>
// src: PC_PDB_2019 0x14098eba0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, SweptShape<Sphere> >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsules[2] = {
        Capsule(arShape2.baseShape, arShape2.sweep),
        Capsule(arShape1.baseShape, arShape1.sweep)
    };
    const Capsule& second = capsules[0];
    const Capsule& first = capsules[1];
    float secondRadius = second.radius;
    float firstRadius = first.radius;
    float distanceSquared = CalculateDistanceSquared(first.axis, second.axis);
    float radius = firstRadius + secondRadius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_14

// @f4 0x14098f760
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_30 {
extern "C" {
extern char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const float* ray, const float* target);
}

// A capsule query: start point, radius, and end point.
struct CapsuleQuery {
    uint64_t header;
    float startX;
    float startY;
    float startZ;
    float radius;
    float endX;
    float endY;
    float endZ;
};

struct TargetShape {
    float header;
    float values[7];
    float radius;
};

struct QueryData {
    uint16_t flags;
    uint8_t mode;
    uint8_t reserved;
    float origin[3];
    float direction[3];
    float directionLengthSquared;
    float radius;
};

// Swept capsule against a shape: returns the penetration depth past the
// combined radii, or zero when the shapes do not reach each other.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_30(const CapsuleQuery* capsule, const TargetShape* target)
{
    QueryData query;
    query.flags = 0;
    query.mode = CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
    query.reserved = 0;

    float x = capsule->startX;
    float y = capsule->startY;
    float z = capsule->startZ;

    float dx = (x + capsule->endX) - x;
    float dy = (y + capsule->endY) - y;
    float dz = (z + capsule->endZ) - z;
    float radius = capsule->radius;

    query.origin[0] = x;
    query.origin[1] = y;
    query.origin[2] = z;
    query.direction[0] = dx;
    query.direction[1] = dy;
    query.direction[2] = dz;
    query.directionLengthSquared = dy * dy + dx * dx + dz * dz;
    query.radius = radius;

    float distance = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(query.origin, target->values);
    float combined = radius + target->radius;
    if (distance <= combined * combined)
        return 0.0f;
    return sqrtf(distance) - combined;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_30

// @f4 0x14098f9b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_33 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CalculateDistanceSquared(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098f9b0
float CalculateDistanceDispatcher3<SweptShape<Sphere>, Point >::CalculateDistance(
    const SweptShape<Sphere>& arShape1, const Point& arShape2)
{
    Capsule capsule(arShape1.baseShape, arShape1.sweep);
    float radius = capsule.radius;
    float distanceSquared = CalculateDistanceSquared(capsule.axis, arShape2.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_33

// @f4 0x14098fa90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_AABB {
float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_AABB(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_AABB

// @f4 0x14098fc80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Point {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Point

// @f4 0x14098fcb0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_AABB_CombatMathUtilities_Sphere

// @f4 0x14098fec0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Point {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Point

// @f4 0x14098fef0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Box_CombatMathUtilities_Sphere

// @f4 0x14098ff30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const float* first, const float* second);  // squared distance between the two segments

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule(CapsuleShape* capsuleFirst, CapsuleShape* capsuleSecond)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(capsuleFirst->segment, capsuleSecond->segment);
    float radius = capsuleFirst->radius + capsuleSecond->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Capsule

// @f4 0x140990060
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_36 {
struct NiPoint3
{
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(float a_x, float a_y, float a_z) : x(a_x), y(a_y), z(a_z) {}
	NiPoint3 operator+(const NiPoint3& a_other) const { return NiPoint3(x + a_other.x, y + a_other.y, z + a_other.z); }
	NiPoint3 operator-(const NiPoint3& a_other) const { return NiPoint3(x - a_other.x, y - a_other.y, z - a_other.z); }
	float SqrLength() const { return x * x + y * y + z * z; }
};

// A line segment: start, direction (end - start) and the direction's squared length.
struct SegmentShape
{
	NiPoint3 m_start;
	NiPoint3 m_direction;
	float m_lengthSquared;

	SegmentShape(const NiPoint3& a_start, const NiPoint3& a_end)
	{
		m_direction = a_end - a_start;
		m_lengthSquared = m_direction.SqrLength();
		m_start = a_start;
	}
};

extern bool CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

// A shape header: kind, a flag from a global setting.
struct ShapeHeader
{
	unsigned short m_kind;
	bool m_flag;
	bool m_unk03;

	ShapeHeader() : m_kind(0), m_flag(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), m_unk03(false) {}
};

// A capsule built on the stack: the header, the segment and the radius.
struct CapsuleShape : ShapeHeader
{
	SegmentShape m_segment;
	float m_radius;

	CapsuleShape(const NiPoint3& a_start, const NiPoint3& a_end, float a_radius) :
		m_segment(a_start, a_end), m_radius(a_radius)
	{
	}
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const NiPoint3* a_point, const SegmentShape* a_segment);

// The capsule given as input: start at +8, radius at +0x14, the vector to the end at +0x18.
struct CapsuleInput
{
	void* m_unk00;
	NiPoint3 m_start;
	float m_radius;
	NiPoint3 m_toEnd;
};

// A sphere: centre at +4, radius at +0x20.
struct SphereShape
{
	int m_unk00;
	NiPoint3 m_centre;
	float m_unk10;
	float m_unk14;
	float m_unk18;
	float m_unk1C;
	float m_radius;

	float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_36(const CapsuleInput* a_capsule);
};

// The distance between the surfaces of this sphere and a capsule; 0 when they touch or overlap.
float SphereShape::CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_36(const CapsuleInput* a_capsule)
{
	float capsuleRadius = a_capsule->m_radius;
	NiPoint3 start = a_capsule->m_start;
	CapsuleShape capsule(start, start + a_capsule->m_toEnd, capsuleRadius);
	float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(&m_centre, &capsule.m_segment);
	float radius = capsuleRadius + m_radius;
	if (distanceSquared <= radius * radius)
		return 0.0f;
	return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_36

// @f4 0x140990190
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Point {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Point(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Point

// @f4 0x1409901d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Capsule_CombatMathUtilities_Sphere

// @f4 0x140990400
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Point {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Point

// @f4 0x140990430
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Sphere

// @f4 0x1409907b0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_39 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3() {}
  NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
  float LengthSquared() const { return x * x + y * y + z * z; }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
namespace CombatMathUtilities {
struct ShapeData {
  unsigned short type;
  unsigned char category, flags;
  ShapeData() : type(0), category(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), flags(0) {}
};
struct LineSegment {
  NiPoint3 start, direction;
  float lengthSquared;
  LineSegment(const NiPoint3 &from, const NiPoint3 &to)
      : start(from), direction(to - from), lengthSquared(direction.LengthSquared()) {}
};
class Sphere {
public:
  ShapeData shape;
  NiPoint3 center;
  float radius;
};
class Capsule {
public:
  ShapeData shape;
  LineSegment axis;
  float radius;
  Capsule(const Sphere& sphere, const NiPoint3& displacement)
      : axis(sphere.center, sphere.center + displacement), radius(sphere.radius) {}

};
template<class T> class SweptShape {
public:
  ShapeData shape;
  T baseShape;
  NiPoint3 sweep;
};
class Point {
public:
    ShapeData shape;
    NiPoint3 position;
};
template<class A, class B> class CalculateDistanceDispatcher3 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x1409907b0
float CalculateDistanceDispatcher3<Point, SweptShape<Sphere> >::CalculateDistance(
    const Point& arShape1, const SweptShape<Sphere>& arShape2)
{
    Capsule capsule(arShape2.baseShape, arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule.axis, arShape1.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_39

// @f4 0x140990890
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB

// @f4 0x1409908c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box

// @f4 0x1409908f0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule

// @f4 0x140990930
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone

// @f4 0x140990a50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB

// @f4 0x140990a90
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box

// @f4 0x140990ad0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule

// @f4 0x140990b30
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher3_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone

// @f4 0x14099ce70
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_295 {
float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB(const void* first, const void* second);  // squared distance between the two shapes

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_295(const void* shapeA, const void* shapeB)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_CombatMathUtilities_AABB(shapeA, shapeB);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_295

// @f4 0x14099cfc0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_314 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_314(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_314

// @f4 0x14099cff0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_315 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_315(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_315

// @f4 0x14099d160
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_335 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_335(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_335

// @f4 0x14099d190
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_336 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_336(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_336

// @f4 0x14099d1d0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_337 {
struct Vec3 {
    float x, y, z;
};

struct Sphere {
    uint32_t kind;      // 0x00
    Vec3 center;        // 0x04
    uint64_t unk10;     // 0x10
    uint64_t unk18;     // 0x18
    float radius;       // 0x20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const Vec3* a, const Vec3* b);

// src: reasoned name - gap between two bounding spheres (distance minus sum of radii), clamped to zero.
float ComputeSphereGap(const Sphere* a, const Sphere* b) {
    float distSq = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(&a->center, &b->center);
    float sum = a->radius + b->radius;
    float sumSq = sum * sum;
    if (distSq <= sumSq)
        return 0.0f;
    return sqrtf(distSq) - sum;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_337

// @f4 0x14099d350
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_356 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-distance template). The distance from the point to the capsule's
// surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_356(CapsuleShape* capsule, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_356

// @f4 0x14099d390
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_357 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the capsule and the sphere, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_357(CapsuleShape* capsule, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_357

// @f4 0x14099d520
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_377 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_377(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_377

// @f4 0x14099d550
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_378 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_378(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_378

// @f4 0x14099d700
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_399 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<HalfSpace, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float distance = halfSpace.normal.x * sphere.center.x + halfSpace.normal.y * sphere.center.y +
                           halfSpace.normal.z * sphere.center.z - halfSpace.distance;
    if (distance <= sphere.radius)
        return 0.0f;
    return distance - sphere.radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_399

// @f4 0x14099d840
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_415 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_415(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_415

// @f4 0x14099d870
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_416 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_416(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_416

// @f4 0x14099d8a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_417 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_417(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_417

// @f4 0x14099d8e0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_418 {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_418(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_418

// @f4 0x14099d950
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_420 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Point, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_420

// @f4 0x14099d9a0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_421 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Sphere>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Sphere& otherSphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = sphere.center.x - otherSphere.center.x;
    const float offsetY = sphere.center.y - otherSphere.center.y;
    const float offsetZ = sphere.center.z - otherSphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius + otherSphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_421

// @f4 0x14099dae0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_436 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_436(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_436

// @f4 0x14099db20
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_437 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_437(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_437

// @f4 0x14099db60
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_438 {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_438(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_438

// @f4 0x14099dbc0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_439 {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_439(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_439

// @f4 0x14099dc00
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_440 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, HalfSpace>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeB);
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const float distance = halfSpace.normal.Dot(sphere.center) - halfSpace.distance;
    const float radius = sphere.radius;
    if (distance <= radius)
        return 0.0f;
    return distance - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_440

// @f4 0x14099dc50
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_441 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CalculateDistanceDispatcher
{
public:
    static float CalculateDistance(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CalculateDistanceDispatcher<ShapeA, ShapeB>::CalculateDistance fill the same table; the pair follows from the entry)
template <>
float CalculateDistanceDispatcher<Sphere, Point>::CalculateDistance(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    if (distanceSquared <= radius * radius)
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}

}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher_CalculateDistance_CombatMathUtilities_441

// @f4 0x14099dcd0
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB

// @f4 0x14099dd00
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box

// @f4 0x14099dd30
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The distance from the point to the capsule's surface, or 0 when the point is inside.
float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point);
    float radius = capsule->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule

// @f4 0x14099dd70
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone

// @f4 0x14099de50
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_AABB

// @f4 0x14099de90
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Box

// @f4 0x14099ded0
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule {
// src: reasoned name. A segment with a radius (a capsule): the segment starts at +4, the radius is at +0x20.
struct CapsuleShape {
    uint32_t unk00;     // 00
    float segment[6];   // 04  start point and direction
    float unk1C;        // 1C
    float radius;       // 20
};

// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const float* segment, const float* point);  // squared distance from the point to the segment

// src: reasoned name (one instance of a shape-test template). The gap between the sphere and the capsule, or 0 when they overlap.
float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center);
    float radius = capsule->radius + sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule

// @f4 0x14099df30
namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone {
struct SphereBound {
    uint32_t type;
    float center[3];
    float radius;
};

extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* bound, const float* point);

float CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone(const SphereBound* sphere, const void* bound)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(bound, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistance_CombatMathUtilities_Sphere_CombatMathUtilities_Cone

// @f4 0x1409b17b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_314 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<AABB, Point>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const AABB& box = static_cast<const AABB&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    return point.position.x >= box.minimum.x && point.position.x <= box.maximum.x &&
           point.position.y >= box.minimum.y && point.position.y <= box.maximum.y &&
           point.position.z >= box.minimum.z && point.position.z <= box.maximum.z;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_314

// @f4 0x1409b1e00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_398 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<HalfSpace, Point>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    return halfSpace.normal.Dot(point.position) <= halfSpace.distance;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_398

// @f4 0x1409b1e30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_399 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x4];
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    float m10; // +0x10
};


bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_399(Object* apArg1, Object2* apArg2)
{
    return (((((apArg1->m8 * apArg2->m8) + (apArg1->m4 * apArg2->m4)) + (apArg1->mc * apArg2->mc)) - apArg1->m10) <= apArg2->m10);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_399

// @f4 0x1409b1f60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_415 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class AABB : public Shape
{
public:
    NiPoint3 minimum;
    NiPoint3 maximum;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, AABB>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const AABB& box = static_cast<const AABB&>(shapeB);
    return point.position.x >= box.minimum.x && point.position.x <= box.maximum.x &&
           point.position.y >= box.minimum.y && point.position.y <= box.maximum.y &&
           point.position.z >= box.minimum.z && point.position.z <= box.maximum.z;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_415

// @f4 0x1409b2000
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_419 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Point : public Shape
{
public:
    NiPoint3 position;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, HalfSpace>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeB);
    return halfSpace.normal.Dot(point.position) <= halfSpace.distance;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_419

// @f4 0x1409b2290
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_440 {
namespace CombatMathUtilities {

// A combat collision shape: a small header followed by the data of the concrete shape.
class Shape
{
public:
    uint16_t identifier;
    uint8_t type;    // index into the table of shape functions
    int8_t flags;
};

class Sphere : public Shape
{
public:
    NiPoint3 center;
    float radius;
};

class HalfSpace : public Shape
{
public:
    NiPoint3 normal;
    float distance;    // of the plane, along the normal
    NiPoint3 origin;

    float GetDistance(const NiPoint3& point) const { return normal.Dot(point) - distance; }
};

template <class ShapeA, class ShapeB>
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, HalfSpace>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const HalfSpace& halfSpace = static_cast<const HalfSpace&>(shapeB);
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    return halfSpace.GetDistance(sphere.center) <= sphere.radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_440
