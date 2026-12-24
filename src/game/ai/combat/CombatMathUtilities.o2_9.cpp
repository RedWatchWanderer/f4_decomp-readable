// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include "NiMatrix3.h"
#include <string.h>
#include <algorithm>

// @f4 0x1408c6f50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class template, from its instance CombatFlagsT<char> (the parameter names are ours), the constructor, parameter names, members at their offsets, the size, 0x1)
template <class T0>
class CombatFlagsT
{
public:
    CombatFlagsT(T0 aFlags);

    T0 Flags;
};

// src: PDB 1.10.155 (the constructor, parameter names, members at their offsets, the size, 0x4)
namespace CombatMathUtilities
{
    class Shape
    {
    public:
        Shape(unsigned int auiType);

        unsigned short usID;
        unsigned char ucType;
        CombatFlagsT<char> Flags;
    };
}

// src: PDB 1.10.155 (the class template, from its instance CombatMathUtilities::ShapeT<CombatMathUtilities::Box> (the parameter names are ours), base, the constructor, static members, the size, 0x4)
namespace CombatMathUtilities
{
    template <class T0>
    class ShapeT : public CombatMathUtilities::Shape
    {
    public:
        ShapeT();

        static unsigned int uiShapeType;
    };
}

// src: PDB 1.10.155 (the constructors, the copy assignment, parameter names, members at their offsets, static members, the size, 0x10)
class NiPoint4
{
public:
    struct NiPoint4Struct
    {
        float x;
        float y;
        float z;
        float w;
    };

    NiPoint4(const NiPoint4& arRhs);
    NiPoint4(__m128);
    NiPoint4(const NiPoint3& pt, float fW);
    NiPoint4(float fX, float fY, float fZ, float fW);
    NiPoint4();

    const NiPoint4& operator=(const NiPoint4& arRhs);

    static const NiPoint4 ZERO;

    union
    {
        NiPoint4::NiPoint4Struct v;
        float m_pt[4];
    };
};

// src: PDB 1.10.155 (the class, constructors with their parameter names, members at their offsets, static members, the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs);
    NiMatrix3(const __m128& col0, const __m128& col1, const __m128& col2);
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2);
    NiMatrix3(bool);
    NiMatrix3();

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint3 operator*(const NiPoint3& pt) const {
        NiPoint3 kRes;
        kRes.x = m_pEntry[0].m_pt[0] * pt.x + m_pEntry[0].m_pt[1] * pt.y;
        kRes.x += m_pEntry[0].m_pt[2] * pt.z;
        kRes.y = m_pEntry[1].m_pt[0] * pt.x;
        kRes.y += m_pEntry[1].m_pt[1] * pt.y;
        kRes.y += m_pEntry[1].m_pt[2] * pt.z;
        kRes.z = m_pEntry[2].m_pt[0] * pt.x;
        kRes.z += m_pEntry[2].m_pt[1] * pt.y;
        kRes.z += m_pEntry[2].m_pt[2] * pt.z;
        return kRes;
    }
    NiPoint4 m_pEntry[3];
};

namespace CombatMathUtilities
{
    class AABB;

// src: PDB 1.10.155 (base, the constructors with their parameter names, members at their offsets, the size, 0x60, gaps named by their offset)
    class Box : public CombatMathUtilities::ShapeT<CombatMathUtilities::Box>
    {
    public:
        Box(const NiPoint3& arPoint1, const NiPoint3& arPoint2, float afWidth, float afHeight);
        Box(const NiPoint3& arPoint, const NiPoint3& arMinOffset, const NiPoint3& arMaxOffset, float afRotation);
        Box(const NiPoint3& arCenter, const NiPoint3& arHalfExtents, const NiMatrix3& arOrientation);
        Box(const CombatMathUtilities::AABB& arAABB, const NiMatrix3& arOrientation);
        Box();

        unsigned char unknown004[0xc];
        NiMatrix3 Orientation;
        NiPoint3 Center;
        NiPoint3 HalfExtents;
        unsigned char unknown058[0x8];
    };
}

namespace CombatMathUtilities
{
static __forceinline float AxisDistSq(float fValue, float fMin, const float& fHalf) {
    if (!(fValue >= fMin))
        return (fMin - fValue) * (fMin - fValue);
    else if (fValue > fHalf)
        return (fValue - fHalf) * (fValue - fHalf);
    return 0.0f;
}

static __forceinline float SquareOuterAxis(float fValue, float fMin, const float& fHalf) {
    if (!(fValue >= fMin))
        return (fMin - fValue) * (fMin - fValue);
    else if (fValue > fHalf)
        return (fValue - _mm_cvtss_f32(_mm_load_ss(&fHalf))) * (fValue - _mm_cvtss_f32(_mm_load_ss(&fHalf)));
    return 0.0f;
}

// src: PC_PDB_2019 0x1408c6f50
float CalculateDistanceSquared(const Box& arBox, const NiPoint3& arPoint) {
    NiPoint3 kLocal = arBox.Orientation * (arPoint - arBox.Center);
    NiPoint3 kMin;
    kMin.x = -arBox.HalfExtents.x;
    kMin.y = -_mm_cvtss_f32(_mm_load_ss(&arBox.HalfExtents.y));
    kMin.z = -_mm_cvtss_f32(_mm_load_ss(&arBox.HalfExtents.z));
    float fDist = AxisDistSq(kLocal.x, kMin.x, arBox.HalfExtents.x);
    fDist += SquareOuterAxis(kLocal.y, kMin.y, arBox.HalfExtents.y);
    return SquareOuterAxis(kLocal.z, kMin.z, arBox.HalfExtents.z) + fDist;
}
}
}   // namespace ns_CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1408cd290
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_CreateRandomShape {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType, CombatMathUtilities_ShapeT_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_2, CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType, CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType, CombatMathUtilities_ShapeT_uiShapeType_4, CombatMathUtilities_ShapeT_uiShapeType_5;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_6, CombatMathUtilities_ShapeT_uiShapeType_7, CombatMathUtilities_ShapeT_uiShapeType_8;

namespace BSRandom {
unsigned int UnsignedInt(unsigned int auiMax);
float Float0To1();
float Float(float afMin, float afMax);
}

namespace CombatMathUtilities {

class Shape {
public:
  // The shape header contains a one-byte type followed by a signed flag byte.
  // Type and the separate initialization paths are inferred from the compiled code.
  struct Type {
    uint8_t value;
    Type() {}
    Type(uint8_t v) : value(v) {}
  };
  explicit Shape(uint32_t aeType) : usShapeID(0), ucType(static_cast<uint8_t>(aeType)), ucFlags(0) {}
  Shape(uint32_t aeType, char flags) : usShapeID(0), ucFlags(flags) {
    ucType.value = static_cast<uint8_t>(aeType);
  }
  explicit Shape(Type type) : ucType(type), ucFlags(0) {
    // Q14: clear the two bytes of the shape ID independently of the flag byte.
    // An ordinary zero assignment lets MSVC 2012 fold away the subsequent flag mask.
    // This spelling preserves the mask and the byte-wide clear. Original spelling unknown.
    unsigned char* bytes = reinterpret_cast<unsigned char*>(&usShapeID);
    std::fill(bytes, bytes + sizeof(usShapeID), 0);
  }
  void SetSwept(bool abSwept) {
    if (abSwept)
      ucFlags |= 2;
    else
      ucFlags &= ~2;
  }
  uint16_t usShapeID;
  Type ucType;
  char ucFlags;
};

class LineSegment {
public:
  static float SquaredLength(const NiPoint3& v) { const NiPoint3 d(v); return d.y*d.y + d.x*d.x + d.z*d.z; }
  LineSegment(const NiPoint3 &arStart, const NiPoint3 &arEnd)
      : kStart(arStart), kDirection(arEnd - arStart), fLengthSquared(SquaredLength(kDirection)) {}
  static LineSegment FromEndpoints(const NiPoint3& start, const NiPoint3& end) {
    const NiPoint3 dir = end - start;
    LineSegment seg;
    seg.kStart = start;
    seg.kDirection = dir;
    seg.fLengthSquared = dir.Dot(dir);
    return seg;
  }
  LineSegment() {}
  NiPoint3 kStart;
  NiPoint3 kDirection;
  float fLengthSquared;
};

class Point : public Shape {
public:
  explicit Point(const NiPoint3 &arPoint) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType), kPoint(arPoint) {}
  NiPoint3 kPoint;
};

class Sphere : public Shape {
public:
  Sphere(const NiPoint3 &arCenter, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), kCenter(arCenter), fRadius(afRadius) {}
  NiPoint3 kCenter;
  float fRadius;
};

class Capsule : public Shape {
public:
  Capsule(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), kSegment(arStart, arEnd), fRadius(afRadius) {}
  Capsule(const LineSegment &arSegment, float afRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), kSegment(arSegment), fRadius(afRadius) {}
  LineSegment kSegment;
  float fRadius;
};

class Cone : public Shape {
public:
  Cone(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afStartRadius, float afEndRadius)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType), kSegment(arStart, arEnd), fStartRadius(afStartRadius), fEndRadius(afEndRadius) {}
  Cone(const LineSegment &arSegment, float afStartRadius, float afEndRadius) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType), kSegment(arSegment), fStartRadius(afStartRadius), fEndRadius(afEndRadius) {}
  LineSegment kSegment;
  float fStartRadius;
  float fEndRadius;
};

// A swept cylinder reads the segment start at +4, the direction at +16 and the radius at +32.
// The non-swept shape is a cone with the same radius at both ends.
class Cylinder : public Cone {
public:
  Cylinder(const LineSegment& s, float r) : Cone(s, r, r) {}
  Cylinder(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afRadius)
      : Cone(arStart, arEnd, afRadius, afRadius) {}
};

class AABB : public Shape {
public:
  AABB(const NiPoint3 &arMin, const NiPoint3 &arMax) : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType), kMin(arMin), kMax(arMax) {}
  NiPoint3 kMin;
  NiPoint3 kMax;
};

class Box : public Shape {
public:
  Box(const NiPoint3 &arStart, const NiPoint3 &arEnd, float afWidth, float afHeight);
  NiMatrix3 kAxes;
  NiPoint3 kCenter;
  NiPoint3 kExtents;
};

class Plane {
public:
  Plane(const NiPoint3 &arPoint, const NiPoint3 &arNormal) : kNormal(arNormal) {
    kNormal.Unitize();
    fConstant = arPoint.Dot(kNormal);
  }
  NiPoint3 kNormal;
  float fConstant;
};

class HalfSpace : public Shape {
public:
  HalfSpace(const NiPoint3 &arPoint, const NiPoint3 &arNormal)
      : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType), kPlane(arPoint, arNormal), kPoint(arPoint) {}
  Plane kPlane;
  NiPoint3 kPoint;
};

template <class T> struct SweptShapeType;
template <> struct SweptShapeType<Point> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_6; } };
template <> struct SweptShapeType<Sphere> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType; } };
template <> struct SweptShapeType<Capsule> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_5; } };
template <> struct SweptShapeType<Cone> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_2; } };
template <> struct SweptShapeType<AABB> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_7; } };
template <> struct SweptShapeType<Box> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_4; } };
template <> struct SweptShapeType<HalfSpace> { static uint32_t Get() { return CombatMathUtilities_ShapeT_uiShapeType_8; } };

template <class T> class SweptShape : public Shape {
public:
  SweptShape(const T &arShape, const NiPoint3 &arSweep, bool abFlag)
      : Shape(SweptShapeType<T>::Get(), 0), kShape(arShape), kSweep(arSweep) {
    SetSwept(abFlag);
  }
  T kShape;
  NiPoint3 kSweep;
};

// Swept boxes clear the swept flag in both this function and distance dispatch.
// The box path initializes the type and flag before clearing the shape identifier.
template <> class SweptShape<Box> : public Shape {
public:
  SweptShape(const Box& arShape, const NiPoint3& arSweep, bool abFlag)
    : Shape(Type(static_cast<uint8_t>(SweptShapeType<Box>::Get()))), kShape(arShape), kSweep(arSweep) {
    SetSwept(abFlag);
  }
  Box kShape;
  NiPoint3 kSweep;
};

// A swept cylinder is stored as a swept cone with equal radii.
template <> class SweptShape<Cylinder> : public SweptShape<Cone> {
public:
  SweptShape(const Cylinder &arShape, const NiPoint3 &arSweep, bool abFlag)
      : SweptShape<Cone>(Cone(arShape.kSegment.kStart, arShape.kSegment.kDirection + arShape.kSegment.kStart, arShape.fStartRadius, arShape.fStartRadius),
                         arSweep, abFlag) {}
};

class GenericShape {
public:
  template <class T> GenericShape(const T &arShape) { memcpy_s(pBuffer, sizeof(pBuffer), &arShape, sizeof(T)); }
  unsigned char pBuffer[160];
};

void CreateRandomShape(GenericShape &arShape);

}

// src: PC_PDB_2019 0x1408cd290
void CombatMathUtilities::CreateRandomShape(CombatMathUtilities::GenericShape &arShape) {
  unsigned int uiType = BSRandom::UnsignedInt(8);
  bool bSwept = !(BSRandom::Float0To1() > 0.5f);
  // The box constructor takes references to the endpoints.
  const NiPoint3 kStart(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
  NiPoint3 randomPoint1(kStart);
  const NiPoint3 kEnd(BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f), BSRandom::Float(-100.0f, 100.0f));
  NiPoint3 randomPoint2(kEnd);
  NiPoint3 kSweep(BSRandom::Float(-50.0f, 50.0f), BSRandom::Float(-50.0f, 50.0f), BSRandom::Float(-50.0f, 50.0f));
  float fRadius1 = BSRandom::Float(1.0f, 33.0f);
  float fRadius2 = BSRandom::Float(0.0f, 33.0f);
  switch (uiType) {
  case 1:
    arShape = bSwept ? GenericShape(SweptShape<Sphere>(Sphere(kStart, fRadius1), kSweep, false))
                     : GenericShape(Sphere(kStart, fRadius1));
    break;
  case 2:
    arShape = bSwept ? GenericShape(SweptShape<Capsule>(Capsule(LineSegment::FromEndpoints(kStart, kEnd), fRadius1), kSweep, false))
                     : GenericShape(Capsule(kStart, kEnd, fRadius1));
    break;
  case 3:
    arShape = bSwept ? GenericShape(SweptShape<Cone>(Cone(LineSegment(kStart, kEnd), fRadius1, fRadius2), kSweep, false))
                     : GenericShape(Cone(kStart, kEnd, fRadius1, fRadius2));
    break;
  case 4:
    arShape = bSwept ? GenericShape(SweptShape<Cylinder>(Cylinder(LineSegment::FromEndpoints(kStart, kEnd), fRadius1), kSweep, false))
                     : GenericShape(Cone(kStart, kEnd, fRadius1, fRadius1));
    break;
  case 5:
    arShape = bSwept ? GenericShape(SweptShape<AABB>(AABB(NiPoint3(!(kStart.x >= kEnd.x) ? kStart.x : kEnd.x, !(kStart.y >= kEnd.y) ? kStart.y : kEnd.y, !(kStart.z >= kEnd.z) ? kStart.z : kEnd.z), NiPoint3(kStart.x > kEnd.x ? kStart.x : kEnd.x, kStart.y > kEnd.y ? kStart.y : kEnd.y, kStart.z > kEnd.z ? kStart.z : kEnd.z)), kSweep, false))
                     : GenericShape(AABB(NiPoint3(!(kStart.x >= kEnd.x) ? kStart.x : kEnd.x, !(kStart.y >= kEnd.y) ? kStart.y : kEnd.y, !(kStart.z >= kEnd.z) ? kStart.z : kEnd.z), NiPoint3(kStart.x > kEnd.x ? kStart.x : kEnd.x, kStart.y > kEnd.y ? kStart.y : kEnd.y, kStart.z > kEnd.z ? kStart.z : kEnd.z)));
    break;
  case 6:
    arShape = bSwept ? GenericShape(SweptShape<Box>(Box(randomPoint1, randomPoint2, fRadius1, fRadius2), kSweep, false))
                     : GenericShape(Box(randomPoint1, randomPoint2, fRadius1, fRadius2));
    break;
  case 7: {
    const NiPoint3 point(kStart), normal(kEnd), sweep(kSweep);
    arShape = bSwept ? GenericShape(SweptShape<HalfSpace>(HalfSpace(point, normal), sweep, false))
                     : GenericShape(HalfSpace(point, normal));
    break;
  }
  default:
    arShape = bSwept ? GenericShape(SweptShape<Point>(Point(kStart), kSweep, false)) : GenericShape(Point(kStart));
    break;
  }
}
}   // namespace ns_CombatMathUtilities_CreateRandomShape
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
