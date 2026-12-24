// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <xmmintrin.h>

// @f4 0x1408c9750
namespace ns_CombatMathUtilities_CreateBoundingBox_BSScrapArray_NiPoint3_float_NiPoint3_CombatMathUtilities_Box {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
  NiPoint3(const NiPoint3 &v) : x(v.x), y(v.y), z(v.z) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &v) {
    x -= v.x;
    y -= v.y;
    z -= v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3 operator+(const NiPoint3 &v) const {
    return NiPoint3(x + v.x, y + v.y, z + v.z);
  }
  NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
  NiPoint3 &operator+=(const NiPoint3 &v) {
    x += v.x;
    y += v.y;
    z += v.z;
    return *this;
  }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
  NiPoint3 cross(const NiPoint3 &v) const {
    return NiPoint3(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
  }
  NiPoint3 unit() const {
    NiPoint3 n(*this);
    float length = sqrtf(n.dot(n));
    if (length > 1.0e-6f) {
      float inverse = 1.0f / length;
      n.x *= inverse;
      n.y *= inverse;
      n.z *= inverse;
    } else {
      n.x = 0.0f;
      n.y = 0.0f;
      n.z = 0.0f;
    }
    return n;
  }
};

struct ScrapPointStorage {
  void *heap;
  NiPoint3 *data;
  unsigned int capacity;
};
struct ScrapPoints {
  ScrapPointStorage storage;
  BSTArrayBase items;
  unsigned int size() const { return items.size; }
  bool empty() const { return !items.size; }
  struct Iterator {
    const NiPoint3 *p;
    Iterator(const NiPoint3 *address) : p(address) {}
    const NiPoint3 &operator*() const { return *p; }
    Iterator &operator++() {
      ++p;
      return *this;
    }
    bool operator!=(const Iterator &other) const { return p != other.p; }
  };
  Iterator begin() const { return empty() ? 0 : storage.data; }
  Iterator end() const { return empty() ? 0 : storage.data + size(); }
};

extern const NiPoint3 NiPoint3_ZERO_2, NiPoint3_UNIT_Z;
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;
extern const __m128 DirectX_g_XMNegateX, DirectX_g_XMIdentityR2;
extern void BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int(const NiPoint3 &, float angle, NiPoint3 &result,
                          int axis);
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float angle);

struct BoxAttributes {
  unsigned short flags;
  unsigned char group, options;
  BoxAttributes() : flags(0), group(CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType), options(0) {}
};

struct BoxAxis {
  float x, y, z, w;
  BoxAxis &operator=(__m128 v) {
    x = v.m128_f32[0];
    y = v.m128_f32[1];
    z = v.m128_f32[2];
    w = v.m128_f32[3];
    return *this;
  }
  BoxAxis &operator=(const BoxAxis &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    w = v.w;
    return *this;
  }
};

struct OrientedBox {
  BoxAttributes attributes;
  __declspec(align(16)) BoxAxis axes[3];
  NiPoint3 center, extent;

  void setRotation(float angle) {
    float sine, cosine;
    DirectX_XMScalarSinCos(&sine, &cosine, angle);
    __m128 right = _mm_unpacklo_ps(_mm_set_ss(cosine), _mm_set_ss(sine));
    axes[0] = right;
    axes[1] = _mm_mul_ps(_mm_shuffle_ps(right, right, 0xe1), DirectX_g_XMNegateX);
    axes[2] = DirectX_g_XMIdentityR2;
  }
};

void CombatMathUtilities_CreateBoundingBox(const ScrapPoints &points, float angle,
                   const NiPoint3 &padding, OrientedBox &result) {
  NiPoint3 center = NiPoint3_ZERO_2;
  for (const NiPoint3 &point : points)
    center += point;
  center = center * (1.0f / points.items.size);

  NiPoint3 minimum = NiPoint3_ZERO_2, maximum = NiPoint3_ZERO_2;
  const NiPoint3 forward(sinf(angle), cosf(angle), 0.0f);
  const NiPoint3 right = forward.cross(NiPoint3_UNIT_Z).unit();
  for (const NiPoint3 &point : points) {
    const NiPoint3 offset = point - center;
    NiPoint3 local;
    local.x = offset.dot(right);
    local.y = offset.dot(forward);
    local.z = offset.z;
    minimum = NiPoint3(minimum.x < local.x ? minimum.x : local.x,
                       minimum.y < local.y ? minimum.y : local.y,
                       minimum.z < local.z ? minimum.z : local.z);
    maximum = NiPoint3(maximum.x > local.x ? maximum.x : local.x,
                       maximum.y > local.y ? maximum.y : local.y,
                       maximum.z > local.z ? maximum.z : local.z);
  }
  const NiPoint3 hi = maximum + padding;
  NiPoint3 lo = minimum;
  lo -= padding;
  OrientedBox box;
  const NiPoint3 span = hi - lo;
  box.extent.x = span.x * 0.5f;
  box.extent.y = span.y * 0.5f;
  box.extent.z = span.z * 0.5f;
  BSUtilities_RotateVector_NiPoint3_float_NiPoint3_u_int((lo + hi) * 0.5f, -angle, box.center, 2);
  const NiPoint3 worldCenter = box.center + center;
  box.setRotation(-angle);
  box.center = worldCenter;
  result = box;
}
}   // namespace ns_CombatMathUtilities_CreateBoundingBox_BSScrapArray_NiPoint3_float_NiPoint3_CombatMathUtilities_Box

// @f4 0x14098c000
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Point {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Point(const void* shape, PointShape* other)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Point

// @f4 0x14098c030
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Sphere {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The gap between the two shapes' surfaces, or 0 when they overlap.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Sphere(const void* shape, SphereShape* sphere)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, sphere->center);
    float radius = sphere->radius;
    if (!(distanceSquared > radius * radius)) {
        return 0.0f;
    }
    return sqrtf(distanceSquared) - radius;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Cone_CombatMathUtilities_Sphere

// @f4 0x14098c320
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_AABB

// @f4 0x14098c350
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Box

// @f4 0x14098c380
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule {
struct Point
{
    float x, y, z;
};

class Sphere
{
public:
    char pad[4];
    Point center;     // 0x04
    char pad10[0x20 - 0x10];
    float radius;               // 0x20
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const Point* a, const Point* b);

float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule(const Sphere* self, const Sphere* other)
{
    float distSq = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(&other->center, &self->center);
    float r = other->radius;
    if (distSq <= r * r)
        return 0.0f;
    return sqrtf(distSq) - r;
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Capsule

// @f4 0x14098c3c0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone {
// src: reasoned name. A shape whose point starts at +4.
struct PointShape {
    uint32_t unk00;  // 00
    float point[3];  // 04
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). The distance between the two shapes, or 0 when they touch.
float CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone(PointShape* other, const void* shape)
{
    float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(shape, other->point);
    return !(distanceSquared > 0.0f) ? 0.0f : sqrtf(distanceSquared);
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_Point_CombatMathUtilities_Cone

// @f4 0x14098ccc0
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_24 {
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
extern float CalculateDistanceSquared(const LineSegment& arSegment1, const LineSegment& arSegment2);

template<>
// src: PC_PDB_2019 0x14098ccc0
float CalculateDistanceDispatcher2<Sphere, SweptShape<Capsule> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Capsule>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    float radius = capsule.radius;
    float distanceSquared = CalculateDistanceSquared(capsule.axis, arShape2.baseShape.axis);
    radius += arShape2.baseShape.radius;
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return sqrtf(distanceSquared) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_24

// @f4 0x14098cf80
namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_27 {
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
template<class A, class B> class CalculateDistanceDispatcher2 {
public:
    static float CalculateDistance(const A&, const B&);
};
extern float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(const LineSegment& arSegment, const NiPoint3& arPoint);

template<>
// src: PC_PDB_2019 0x14098cf80
float CalculateDistanceDispatcher2<Sphere, SweptShape<Point> >::CalculateDistance(
    const Sphere& arShape1, const SweptShape<Point>& arShape2)
{
    Capsule capsule(arShape1, -arShape2.sweep);
    const float radius = capsule.radius;
    const float distanceSquared = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule.axis, arShape2.baseShape.position);
    if (!(distanceSquared > radius * radius))
        return 0.0f;
    return static_cast<float>(sqrt(static_cast<double>(distanceSquared))) - radius;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceDispatcher2_CalculateDistance_CombatMathUtilities_27
