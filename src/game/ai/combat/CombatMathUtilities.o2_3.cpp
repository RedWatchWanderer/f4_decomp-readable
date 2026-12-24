// Functions of game/ai/combat/CombatMathUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1409abd70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_153 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409abd70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abd70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abd70_Vec3 pos;
};

struct _1409abd70_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409abd70_Vec3 pos;
};

struct _1409abd70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abd70_InnerA inner;
};

struct _1409abd70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abd70_InnerB inner;
};

struct _1409abd70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abd70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_159(_1409abd70_Query* q, const _1409abd70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_138(const _1409abd70_ShapeA* a, const _1409abd70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409abd70_ShapeA* a, const _1409abd70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abd70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abd70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_7;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_159(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_138(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_153

// @f4 0x1409abe40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_154 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409abe40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abe40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abe40_Vec3 pos;
};

struct _1409abe40_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409abe40_Vec3 pos;
};

struct _1409abe40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abe40_InnerA inner;
};

struct _1409abe40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abe40_InnerB inner;
};

struct _1409abe40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abe40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_160(_1409abe40_Query* q, const _1409abe40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_139(const _1409abe40_ShapeA* a, const _1409abe40_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409abe40_ShapeA* a, const _1409abe40_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abe40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abe40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_7;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_160(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_139(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_154

// @f4 0x1409abf10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_155 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409abf10_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abf10_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abf10_Vec3 pos;
};

struct _1409abf10_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409abf10_Vec3 pos;
};

struct _1409abf10_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abf10_InnerA inner;
};

struct _1409abf10_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409abf10_InnerB inner;
};

struct _1409abf10_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abf10_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_161(_1409abf10_Query* q, const _1409abf10_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_140(const _1409abf10_ShapeA* a, const _1409abf10_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409abf10_ShapeA* a, const _1409abf10_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abf10_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abf10_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_7;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_161(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_140(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_155

// @f4 0x1409abfe0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_156 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_7;

struct _1409abfe0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409abfe0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abfe0_Vec3 pos;
};

struct _1409abfe0_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409abfe0_Vec3 pos;
};

struct _1409abfe0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409abfe0_InnerA inner;
};

struct _1409abfe0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409abfe0_InnerB inner;
};

struct _1409abfe0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    _1409abfe0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_147(_1409abfe0_Query* q, const _1409abfe0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_141(const _1409abfe0_ShapeA* a, const _1409abfe0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409abfe0_ShapeA* a, const _1409abfe0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409abfe0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409abfe0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_7;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_147(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_141(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_156

// @f4 0x1409ae0e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_203 {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_5;

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    NiPoint3 operator+(const NiPoint3& other) const {
        return NiPoint3(x + other.x, y + other.y, z + other.z);
    }

    NiPoint3 operator-(const NiPoint3& other) const {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3 operator-() const {
        return NiPoint3(-x, -y, -z);
    }

    float SqrLength() const {
        return x * x + y * y + z * z;
    }
};

namespace CombatMathUtilities {

struct LineSegment {
    NiPoint3 Start;
    NiPoint3 Delta;
    float fLengthSquared;

    LineSegment() {}
    LineSegment(const NiPoint3& arStart, const NiPoint3& arEnd)
        : Start(arStart), Delta(arEnd - arStart), fLengthSquared(Delta.SqrLength()) {}
};

} // namespace CombatMathUtilities

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(const CombatMathUtilities::LineSegment& arSeg1, const CombatMathUtilities::LineSegment& arSeg2);

namespace CombatMathUtilities {

class Shape {
public:
    uint16_t usID;
    uint8_t ucType;
    int8_t Flags;

    Shape(uint8_t aucType) : usID(0), ucType(aucType), Flags(0) {}

    bool HasFlag(int aiFlag) const {
        return (static_cast<uint8_t>(static_cast<unsigned int>(static_cast<int>(Flags)) >> aiFlag) & 1) != 0;
    }
};

class Sphere : public Shape {
public:
    NiPoint3 Center;
    float fRadius;

    Sphere(const NiPoint3& arCenter, float afRadius)
        : Shape(0), Center(arCenter), fRadius(afRadius) {}
};

class Capsule : public Shape {
public:
    LineSegment Segment;
    float fRadius;

    Capsule(const NiPoint3& arStart, const NiPoint3& arEnd, float afRadius)
        : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType), Segment(arStart, arEnd), fRadius(afRadius) {}
};

template <class T>
class SweptShape : public Shape {
public:
    T InnerShape;
    NiPoint3 Velocity;

    SweptShape(const T& arShape, const NiPoint3& arVelocity)
        : Shape(CombatMathUtilities_ShapeT_uiShapeType_5), InnerShape(arShape), Velocity(arVelocity) {}
};

template <class T1, class T2>
struct CheckIntersectionDispatcher3 {
    static bool CheckIntersection(const T1& arShape1, const T2& arShape2);
};

template <class T1, class T2>
struct CheckIntersectionDispatcher {
    static bool CheckIntersection(const Shape& arShape1, const Shape& arShape2);
};

inline bool CheckCapCapRev(const Capsule& arCap2, const Capsule& arCap1) {
    float fRadiusSum = arCap1.fRadius + arCap2.fRadius;
    float fDistSq = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities(arCap1.Segment, arCap2.Segment);
    if (fDistSq <= fRadiusSum * fRadiusSum) {
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x1409ae0e0
template <>
bool CheckIntersectionDispatcher<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
    const Shape& arShape1,
    const Shape& arShape2) {
    const SweptShape<Capsule>& rSweptCapsule = static_cast<const SweptShape<Capsule>&>(arShape1);
    const SweptShape<Sphere>& rSweptSphere = static_cast<const SweptShape<Sphere>&>(arShape2);

    if (arShape1.HasFlag(1) && arShape2.HasFlag(1)) {
        NiPoint3 kRelVel = rSweptCapsule.Velocity - rSweptSphere.Velocity;
        return CheckCapCapRev(
            Capsule(rSweptSphere.InnerShape.Center, rSweptSphere.InnerShape.Center + (-kRelVel), rSweptSphere.InnerShape.fRadius),
            SweptShape<Capsule>(rSweptCapsule.InnerShape, kRelVel).InnerShape);
    }

    return CheckIntersectionDispatcher3<SweptShape<Capsule>, SweptShape<Sphere> >::CheckIntersection(
        rSweptCapsule,
        rSweptSphere);
}

} // namespace CombatMathUtilities
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_203

// @f4 0x1409ae290
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_204 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_183();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_204(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_183();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_204

// @f4 0x1409ae2a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_205 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_184();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_205(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_184();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_205

// @f4 0x1409ae2b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_206 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_206(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_206

// @f4 0x1409ae2c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_207 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_185();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_207(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_185();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_207

// @f4 0x1409ae2d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_208 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_186();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_208(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_186();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_208

// @f4 0x1409ae2e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_209 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_187();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_209(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_187();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_209

// @f4 0x1409ae2f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_210 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_10();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_210(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_10();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_210

// @f4 0x1409ae300
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_211 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409ae300_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae300_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae300_Vec3 pos;
};

struct _1409ae300_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409ae300_Vec3 pos;
};

struct _1409ae300_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae300_InnerA inner;
};

struct _1409ae300_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae300_InnerB inner;
};

struct _1409ae300_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae300_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_204(_1409ae300_Query* q, const _1409ae300_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_188(const _1409ae300_ShapeA* a, const _1409ae300_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ae300_ShapeA* a, const _1409ae300_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae300_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae300_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_204(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_188(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_211

// @f4 0x1409ae3f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_212 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409ae3f0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae3f0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae3f0_Vec3 pos;
};

struct _1409ae3f0_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409ae3f0_Vec3 pos;
};

struct _1409ae3f0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae3f0_InnerA inner;
};

struct _1409ae3f0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae3f0_InnerB inner;
};

struct _1409ae3f0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae3f0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_219(_1409ae3f0_Query* q, const _1409ae3f0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_189(const _1409ae3f0_ShapeA* a, const _1409ae3f0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ae3f0_ShapeA* a, const _1409ae3f0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae3f0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae3f0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_219(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_189(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_212

// @f4 0x1409ae4e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_213 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409ae4e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae4e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae4e0_Vec3 pos;
};

struct _1409ae4e0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409ae4e0_Vec3 pos;
};

struct _1409ae4e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae4e0_InnerA inner;
};

struct _1409ae4e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409ae4e0_InnerB inner;
};

struct _1409ae4e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae4e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_220(_1409ae4e0_Query* q, const _1409ae4e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_190(const _1409ae4e0_ShapeA* a, const _1409ae4e0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ae4e0_ShapeA* a, const _1409ae4e0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae4e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae4e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_220(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_190(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_213

// @f4 0x1409ae5e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_214 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409ae5e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae5e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae5e0_Vec3 pos;
};

struct _1409ae5e0_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409ae5e0_Vec3 pos;
};

struct _1409ae5e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae5e0_InnerA inner;
};

struct _1409ae5e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae5e0_InnerB inner;
};

struct _1409ae5e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae5e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_221(_1409ae5e0_Query* q, const _1409ae5e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_191(const _1409ae5e0_ShapeA* a, const _1409ae5e0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ae5e0_ShapeA* a, const _1409ae5e0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae5e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae5e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_221(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_191(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_214

// @f4 0x1409ae6d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_215 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409ae6d0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae6d0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae6d0_Vec3 pos;
};

struct _1409ae6d0_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409ae6d0_Vec3 pos;
};

struct _1409ae6d0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae6d0_InnerA inner;
};

struct _1409ae6d0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae6d0_InnerB inner;
};

struct _1409ae6d0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae6d0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_211(_1409ae6d0_Query* q, const _1409ae6d0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_192(const _1409ae6d0_ShapeA* a, const _1409ae6d0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ae6d0_ShapeA* a, const _1409ae6d0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae6d0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae6d0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_211(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_192(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_215

// @f4 0x1409ae7c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_216 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409ae7c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae7c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae7c0_Vec3 pos;
};

struct _1409ae7c0_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409ae7c0_Vec3 pos;
};

struct _1409ae7c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae7c0_InnerA inner;
};

struct _1409ae7c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae7c0_InnerB inner;
};

struct _1409ae7c0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae7c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_222(_1409ae7c0_Query* q, const _1409ae7c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_193(const _1409ae7c0_ShapeA* a, const _1409ae7c0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ae7c0_ShapeA* a, const _1409ae7c0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae7c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae7c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_222(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_193(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_216

// @f4 0x1409ae8b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_217 {
struct Point3
{
    float x, y, z;

    Point3 RelativeTo(const Point3& origin) const
    {
        const Point3 result = { x - origin.x, y - origin.y, z - origin.z };
        return result;
    }
};

struct ShapeHeader
{
    uint16_t category;
    uint8_t mode;
    int8_t flags;

    bool HasLocalOrigin() const { return (flags & 2) ? true : false; }
};

struct Basis
{
    float xx, xy, xz;
    float yx, yy, yz;
    float zx, zy, zz;

    void CopyFrom(const Basis& other)
    {
        xx = other.xx;
        xy = other.xy;
        xz = other.xz;
        yx = other.yx;
        yy = other.yy;
        yz = other.yz;
        zx = other.zx;
        zy = other.zy;
        zz = other.zz;
    }
};

struct Query
{
    ShapeHeader header;
    uint32_t filter;
    Basis basis;
    Point3 position;
};

struct TargetGeometry
{
    uint32_t filter;
    Point3 lower;
    Point3 upper;
    float radius;
    Point3 position;
};

struct Target
{
    ShapeHeader header;
    TargetGeometry geometry;
};

extern uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_194(const Query* query, const Target* target);
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_223(const Query* query, const TargetGeometry* target);

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_217(const Query* query, const Target* target)
{
    if (query->header.HasLocalOrigin() && target->header.HasLocalOrigin())
    {
        const TargetGeometry& targetGeometry = target->geometry;
        const Point3 relativePosition = query->position.RelativeTo(targetGeometry.position);
        Query localQuery;
        localQuery.header.category = 0;
        localQuery.header.mode = CombatMathUtilities_ShapeT_uiShapeType_2;
        localQuery.header.flags = 0;
        localQuery.filter = query->filter;
        localQuery.basis.CopyFrom(query->basis);
        localQuery.position = relativePosition;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_223(&localQuery, &targetGeometry);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_194(query, target);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_217

// @f4 0x1409ae9a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_218 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409ae9a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409ae9a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae9a0_Vec3 pos;
};

struct _1409ae9a0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409ae9a0_Vec3 pos;
};

struct _1409ae9a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae9a0_InnerA inner;
};

struct _1409ae9a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409ae9a0_InnerB inner;
};

struct _1409ae9a0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409ae9a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_224(_1409ae9a0_Query* q, const _1409ae9a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_195(const _1409ae9a0_ShapeA* a, const _1409ae9a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409ae9a0_ShapeA* a, const _1409ae9a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409ae9a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409ae9a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_224(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_195(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_218

// @f4 0x1409aea90
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_219 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409aea90_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aea90_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aea90_Vec3 pos;
};

struct _1409aea90_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409aea90_Vec3 pos;
};

struct _1409aea90_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aea90_InnerA inner;
};

struct _1409aea90_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aea90_InnerB inner;
};

struct _1409aea90_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aea90_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_201(_1409aea90_Query* q, const _1409aea90_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_196(const _1409aea90_ShapeA* a, const _1409aea90_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aea90_ShapeA* a, const _1409aea90_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aea90_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aea90_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_201(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_196(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_219

// @f4 0x1409aeb80
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_220 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409aeb80_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aeb80_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aeb80_Vec3 pos;
};

struct _1409aeb80_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409aeb80_Vec3 pos;
};

struct _1409aeb80_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aeb80_InnerA inner;
};

struct _1409aeb80_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409aeb80_InnerB inner;
};

struct _1409aeb80_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aeb80_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_202(_1409aeb80_Query* q, const _1409aeb80_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_197(const _1409aeb80_ShapeA* a, const _1409aeb80_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aeb80_ShapeA* a, const _1409aeb80_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aeb80_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aeb80_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_202(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_197(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_220

// @f4 0x1409aec70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_221 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409aec70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aec70_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aec70_Vec3 pos;
};

struct _1409aec70_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409aec70_Vec3 pos;
};

struct _1409aec70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aec70_InnerA inner;
};

struct _1409aec70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aec70_InnerB inner;
};

struct _1409aec70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aec70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_203(_1409aec70_Query* q, const _1409aec70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_198(const _1409aec70_ShapeA* a, const _1409aec70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aec70_ShapeA* a, const _1409aec70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aec70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aec70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_203(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_198(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_221

// @f4 0x1409aed60
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_222 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409aed60_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aed60_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aed60_Vec3 pos;
};

struct _1409aed60_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409aed60_Vec3 pos;
};

struct _1409aed60_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aed60_InnerA inner;
};

struct _1409aed60_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aed60_InnerB inner;
};

struct _1409aed60_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aed60_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_205(_1409aed60_Query* q, const _1409aed60_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_199(const _1409aed60_ShapeA* a, const _1409aed60_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aed60_ShapeA* a, const _1409aed60_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aed60_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aed60_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_205(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_199(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_222

// @f4 0x1409aee50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_223 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409aee50_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aee50_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aee50_Vec3 pos;
};

struct _1409aee50_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409aee50_Vec3 pos;
};

struct _1409aee50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aee50_InnerA inner;
};

struct _1409aee50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aee50_InnerB inner;
};

struct _1409aee50_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aee50_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_206(_1409aee50_Query* q, const _1409aee50_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_200(const _1409aee50_ShapeA* a, const _1409aee50_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aee50_ShapeA* a, const _1409aee50_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aee50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aee50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_206(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_200(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_223

// @f4 0x1409aef40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_224 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_2;

struct _1409aef40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aef40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aef40_Vec3 pos;
};

struct _1409aef40_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409aef40_Vec3 pos;
};

struct _1409aef40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aef40_InnerA inner;
};

struct _1409aef40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aef40_InnerB inner;
};

struct _1409aef40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    _1409aef40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_11(_1409aef40_Query* q, const _1409aef40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_10(const _1409aef40_ShapeA* a, const _1409aef40_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aef40_ShapeA* a, const _1409aef40_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409aef40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aef40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_2;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.f24 = a->inner.f24;
        q.f28 = a->inner.f28;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_11(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_10(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_224

// @f4 0x1409af030
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_225 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_201();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_225(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_201();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_225

// @f4 0x1409af040
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_226 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_202();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_226(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_202();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_226

// @f4 0x1409af050
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_227 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_203();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_227(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_203();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_227

// @f4 0x1409af060
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_228 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_204();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_228(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_204();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_228

// @f4 0x1409af070
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_229 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_205();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_229(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_205();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_229

// @f4 0x1409af080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_230 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_206();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_230(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_206();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_230

// @f4 0x1409af090
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_231 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_11();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_231(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_11();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_231

// @f4 0x1409af0a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_232 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af0a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af0a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af0a0_Vec3 pos;
};

struct _1409af0a0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409af0a0_Vec3 pos;
};

struct _1409af0a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af0a0_InnerA inner;
};

struct _1409af0a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af0a0_InnerB inner;
};

struct _1409af0a0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af0a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_224(_1409af0a0_Query* q, const _1409af0a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_207(const _1409af0a0_ShapeA* a, const _1409af0a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af0a0_ShapeA* a, const _1409af0a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af0a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af0a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_224(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_207(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_232

// @f4 0x1409af180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_233 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af180_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af180_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af180_Vec3 pos;
};

struct _1409af180_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409af180_Vec3 pos;
};

struct _1409af180_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af180_InnerA inner;
};

struct _1409af180_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af180_InnerB inner;
};

struct _1409af180_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af180_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_240(_1409af180_Query* q, const _1409af180_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_208(const _1409af180_ShapeA* a, const _1409af180_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af180_ShapeA* a, const _1409af180_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af180_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af180_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_240(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_208(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_233

// @f4 0x1409af260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_234 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af260_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af260_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af260_Vec3 pos;
};

struct _1409af260_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409af260_Vec3 pos;
};

struct _1409af260_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af260_InnerA inner;
};

struct _1409af260_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409af260_InnerB inner;
};

struct _1409af260_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af260_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_241(_1409af260_Query* q, const _1409af260_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_209(const _1409af260_ShapeA* a, const _1409af260_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af260_ShapeA* a, const _1409af260_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af260_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af260_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_241(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_209(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_234

// @f4 0x1409af340
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_235 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af340_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af340_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af340_Vec3 pos;
};

struct _1409af340_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409af340_Vec3 pos;
};

struct _1409af340_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af340_InnerA inner;
};

struct _1409af340_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af340_InnerB inner;
};

struct _1409af340_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af340_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_242(_1409af340_Query* q, const _1409af340_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_210(const _1409af340_ShapeA* a, const _1409af340_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af340_ShapeA* a, const _1409af340_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af340_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af340_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_242(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_210(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_235

// @f4 0x1409af420
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_236 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af420_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af420_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af420_Vec3 pos;
};

struct _1409af420_InnerB {
    uint32_t u00;
    uint8_t pad04[52];
    _1409af420_Vec3 pos;
};

struct _1409af420_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af420_InnerA inner;
};

struct _1409af420_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af420_InnerB inner;
};

struct _1409af420_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af420_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_243(_1409af420_Query* q, const _1409af420_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_211(const _1409af420_ShapeA* a, const _1409af420_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af420_ShapeA* a, const _1409af420_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af420_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af420_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_243(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_211(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_236

// @f4 0x1409af500
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_237 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af500_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af500_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af500_Vec3 pos;
};

struct _1409af500_InnerB {
    uint32_t u00;
    uint8_t pad04[44];
    _1409af500_Vec3 pos;
};

struct _1409af500_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af500_InnerA inner;
};

struct _1409af500_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af500_InnerB inner;
};

struct _1409af500_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af500_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_232(_1409af500_Query* q, const _1409af500_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_212(const _1409af500_ShapeA* a, const _1409af500_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af500_ShapeA* a, const _1409af500_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af500_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af500_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_232(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_212(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_237

// @f4 0x1409af5e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_238 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af5e0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af5e0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af5e0_Vec3 pos;
};

struct _1409af5e0_InnerB {
    uint32_t u00;
    uint8_t pad04[28];
    _1409af5e0_Vec3 pos;
};

struct _1409af5e0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af5e0_InnerA inner;
};

struct _1409af5e0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af5e0_InnerB inner;
};

struct _1409af5e0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af5e0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_244(_1409af5e0_Query* q, const _1409af5e0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_213(const _1409af5e0_ShapeA* a, const _1409af5e0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af5e0_ShapeA* a, const _1409af5e0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af5e0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af5e0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_244(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_213(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_238

// @f4 0x1409af6c0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_239 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af6c0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af6c0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af6c0_Vec3 pos;
};

struct _1409af6c0_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409af6c0_Vec3 pos;
};

struct _1409af6c0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af6c0_InnerA inner;
};

struct _1409af6c0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af6c0_InnerB inner;
};

struct _1409af6c0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af6c0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_245(_1409af6c0_Query* q, const _1409af6c0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_214(const _1409af6c0_ShapeA* a, const _1409af6c0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af6c0_ShapeA* a, const _1409af6c0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af6c0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af6c0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_245(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_214(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_239

// @f4 0x1409af7a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_240 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af7a0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af7a0_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af7a0_Vec3 pos;
};

struct _1409af7a0_InnerB {
    uint32_t u00;
    uint8_t pad04[24];
    _1409af7a0_Vec3 pos;
};

struct _1409af7a0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af7a0_InnerA inner;
};

struct _1409af7a0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af7a0_InnerB inner;
};

struct _1409af7a0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af7a0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_220(_1409af7a0_Query* q, const _1409af7a0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_215(const _1409af7a0_ShapeA* a, const _1409af7a0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af7a0_ShapeA* a, const _1409af7a0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af7a0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af7a0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_220(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_215(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_240

// @f4 0x1409af880
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_241 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af880_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af880_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af880_Vec3 pos;
};

struct _1409af880_InnerB {
    uint32_t u00;
    uint8_t pad04[92];
    _1409af880_Vec3 pos;
};

struct _1409af880_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af880_InnerA inner;
};

struct _1409af880_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409af880_InnerB inner;
};

struct _1409af880_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af880_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_221(_1409af880_Query* q, const _1409af880_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_216(const _1409af880_ShapeA* a, const _1409af880_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af880_ShapeA* a, const _1409af880_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af880_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af880_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_221(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_216(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_241

// @f4 0x1409af960
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_242 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409af960_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409af960_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af960_Vec3 pos;
};

struct _1409af960_InnerB {
    uint32_t u00;
    uint8_t pad04[32];
    _1409af960_Vec3 pos;
};

struct _1409af960_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409af960_InnerA inner;
};

struct _1409af960_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409af960_InnerB inner;
};

struct _1409af960_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409af960_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_222(_1409af960_Query* q, const _1409af960_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_217(const _1409af960_ShapeA* a, const _1409af960_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409af960_ShapeA* a, const _1409af960_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409af960_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409af960_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_222(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_217(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_242

// @f4 0x1409afa40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_243 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409afa40_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afa40_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afa40_Vec3 pos;
};

struct _1409afa40_InnerB {
    uint32_t u00;
    uint8_t pad04[36];
    _1409afa40_Vec3 pos;
};

struct _1409afa40_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afa40_InnerA inner;
};

struct _1409afa40_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afa40_InnerB inner;
};

struct _1409afa40_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afa40_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_223(_1409afa40_Query* q, const _1409afa40_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_218(const _1409afa40_ShapeA* a, const _1409afa40_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409afa40_ShapeA* a, const _1409afa40_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409afa40_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afa40_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_223(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_218(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_243

// @f4 0x1409afb20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_244 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409afb20_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afb20_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afb20_Vec3 pos;
};

struct _1409afb20_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409afb20_Vec3 pos;
};

struct _1409afb20_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afb20_InnerA inner;
};

struct _1409afb20_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afb20_InnerB inner;
};

struct _1409afb20_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afb20_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_225(_1409afb20_Query* q, const _1409afb20_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_219(const _1409afb20_ShapeA* a, const _1409afb20_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409afb20_ShapeA* a, const _1409afb20_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409afb20_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afb20_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_225(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_219(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_244

// @f4 0x1409afc00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_245 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_8;

struct _1409afc00_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afc00_InnerA {
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afc00_Vec3 pos;
};

struct _1409afc00_InnerB {
    uint32_t u00;
    uint8_t pad04[16];
    _1409afc00_Vec3 pos;
};

struct _1409afc00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afc00_InnerA inner;
};

struct _1409afc00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afc00_InnerB inner;
};

struct _1409afc00_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    _1409afc00_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12(_1409afc00_Query* q, const _1409afc00_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_11(const _1409afc00_ShapeA* a, const _1409afc00_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409afc00_ShapeA* a, const _1409afc00_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        float f08 = a->inner.f08;
        float f0c = a->inner.f0c;
        _1409afc00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afc00_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_8;
        q.u04 = a->inner.u04;
        q.f08 = f08;
        q.f0c = f0c;
        q.f10 = a->inner.f10;
        q.f14 = a->inner.f14;
        q.f18 = a->inner.f18;
        q.f1c = a->inner.f1c;
        q.f20 = a->inner.f20;
        q.pos.x = diff.x;
        q.pos.y = diff.y;
        q.pos.z = diff.z;
        return CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersectionDispatcher3_CheckIntersection_CombatMathUtilities_11(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_245

// @f4 0x1409afce0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_246 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_220();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_246(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_220();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_246

// @f4 0x1409afcf0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_247 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_221();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_247(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_221();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_247

// @f4 0x1409afd00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_248 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_222();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_248(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_222();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_248

// @f4 0x1409afd10
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_249 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_223();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_249(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_223();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_249

// @f4 0x1409afd20
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_250 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_224();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_250(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_224();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_250

// @f4 0x1409afd30
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_251 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersection_CombatMathUtilities_225();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_251(void)
{
    CombatMathUtilities_CheckIntersection_CombatMathUtilities_225();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_251

// @f4 0x1409afd40
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_252 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_252(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_12();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_252

// @f4 0x1409afd50
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_253 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _1409afd50_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afd50_InnerA {
    uint32_t u04;
    _1409afd50_Vec3 v08;
    _1409afd50_Vec3 pos;
};

struct _1409afd50_InnerB;

struct _1409afd50_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afd50_InnerA inner;
};

struct _1409afd50_InnerB {
    uint32_t u00;
    uint8_t pad04[12];
    _1409afd50_Vec3 pos;
};

struct _1409afd50_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afd50_InnerB inner;
};

struct _1409afd50_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409afd50_Vec3 v08;
    _1409afd50_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_244(_1409afd50_Query* q, const _1409afd50_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_226(const _1409afd50_ShapeA* a, const _1409afd50_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409afd50_ShapeA* a, const _1409afd50_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409afd50_Vec3 v08 = a->inner.v08;
        _1409afd50_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afd50_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersection_CombatMathUtilities_244(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_226(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_253

// @f4 0x1409afe00
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_254 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _1409afe00_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afe00_InnerA {
    uint32_t u04;
    _1409afe00_Vec3 v08;
    _1409afe00_Vec3 pos;
};

struct _1409afe00_InnerB;

struct _1409afe00_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afe00_InnerA inner;
};

struct _1409afe00_InnerB {
    uint32_t u00;
    uint8_t pad04[40];
    _1409afe00_Vec3 pos;
};

struct _1409afe00_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409afe00_InnerB inner;
};

struct _1409afe00_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409afe00_Vec3 v08;
    _1409afe00_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_261(_1409afe00_Query* q, const _1409afe00_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_227(const _1409afe00_ShapeA* a, const _1409afe00_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409afe00_ShapeA* a, const _1409afe00_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409afe00_Vec3 v08 = a->inner.v08;
        _1409afe00_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afe00_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_261(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_227(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_254

// @f4 0x1409afeb0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_255 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _1409afeb0_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409afeb0_InnerA {
    uint32_t u04;
    _1409afeb0_Vec3 v08;
    _1409afeb0_Vec3 pos;
};

struct _1409afeb0_InnerB;

struct _1409afeb0_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409afeb0_InnerA inner;
};

struct _1409afeb0_InnerB {
    uint32_t u00;
    uint8_t pad04[124];
    _1409afeb0_Vec3 pos;
};

struct _1409afeb0_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    uint8_t pad04[12];
    _1409afeb0_InnerB inner;
};

struct _1409afeb0_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409afeb0_Vec3 v08;
    _1409afeb0_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_262(_1409afeb0_Query* q, const _1409afeb0_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_228(const _1409afeb0_ShapeA* a, const _1409afeb0_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409afeb0_ShapeA* a, const _1409afeb0_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409afeb0_Vec3 v08 = a->inner.v08;
        _1409afeb0_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409afeb0_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_262(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_228(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_255

// @f4 0x1409aff70
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_256 {
extern "C" uint8_t CombatMathUtilities_ShapeT_uiShapeType_6;

struct _1409aff70_Vec3 {
    float x;
    float y;
    float z;
};

struct _1409aff70_InnerA {
    uint32_t u04;
    _1409aff70_Vec3 v08;
    _1409aff70_Vec3 pos;
};

struct _1409aff70_InnerB;

struct _1409aff70_ShapeA {
    uint8_t pad00[3];
    int8_t flags;
    _1409aff70_InnerA inner;
};

struct _1409aff70_InnerB {
    uint32_t u00;
    uint8_t pad04[48];
    _1409aff70_Vec3 pos;
};

struct _1409aff70_ShapeB {
    uint8_t pad00[3];
    int8_t flags;
    _1409aff70_InnerB inner;
};

struct _1409aff70_Query {
    uint16_t u00;
    uint8_t u02;
    uint8_t u03;
    uint32_t u04;
    _1409aff70_Vec3 v08;
    _1409aff70_Vec3 pos;
};

extern "C" uint64_t CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_263(_1409aff70_Query* q, const _1409aff70_InnerB* bInner);
extern "C" uint64_t CombatMathUtilities_CheckIntersection_CombatMathUtilities_229(const _1409aff70_ShapeA* a, const _1409aff70_ShapeB* b);

inline bool IsPairFlagSet(int8_t f) {
    return ((uint32_t)(int32_t)f >> 1) & 1;
}

// Dispatches a relative-offset shape query when both operands carry the fast-path bit.
// src: reasoned name
uint64_t DispatchRelativeShapeQuery(const _1409aff70_ShapeA* a, const _1409aff70_ShapeB* b) {
    if (IsPairFlagSet(a->flags) && IsPairFlagSet(b->flags)) {
        _1409aff70_Vec3 v08 = a->inner.v08;
        _1409aff70_Vec3 diff;
        diff.x = a->inner.pos.x - b->inner.pos.x;
        diff.y = a->inner.pos.y - b->inner.pos.y;
        diff.z = a->inner.pos.z - b->inner.pos.z;
        _1409aff70_Query q;
        q.u03 = 0;
        q.u00 = 0;
        q.u02 = CombatMathUtilities_ShapeT_uiShapeType_6;
        q.u04 = a->inner.u04;
        q.v08 = v08;
        q.pos = diff;
        return CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_263(&q, &b->inner);
    }
    return CombatMathUtilities_CheckIntersection_CombatMathUtilities_229(a, b);
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_256

// @f4 0x1409b2030
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_420 {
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
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Point, Sphere>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Point& point = static_cast<const Point&>(shapeA);
    const Sphere& sphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_420

// @f4 0x1409b2080
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_421 {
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
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, Sphere>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Sphere& otherSphere = static_cast<const Sphere&>(shapeB);
    const float offsetX = sphere.center.x - otherSphere.center.x;
    const float offsetY = sphere.center.y - otherSphere.center.y;
    const float offsetZ = sphere.center.z - otherSphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius + otherSphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_421

// @f4 0x1409b20d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_422 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_15();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_422(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_15();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_422

// @f4 0x1409b20e0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_423 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_16();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_423(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_16();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_423

// @f4 0x1409b20f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_424 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_17();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_424(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_17();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_424

// @f4 0x1409b2100
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_425 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_18();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_425(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_18();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_425

// @f4 0x1409b2110
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_426 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_19();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_426(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_19();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_426

// @f4 0x1409b2120
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_427 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_20();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_427(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_20();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_427

// @f4 0x1409b2130
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_428 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_21();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_428(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_21();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_428

// @f4 0x1409b2140
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_429 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_22();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_429(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_22();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_429

// @f4 0x1409b2150
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_430 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_23();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_430(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_23();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_430

// @f4 0x1409b2160
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_431 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_24();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_431(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_24();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_431

// @f4 0x1409b2170
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_432 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_25();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_432(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_25();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_432

// @f4 0x1409b2180
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_433 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_26();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_433(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_26();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_433

// @f4 0x1409b2190
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_434 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_27();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_434(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_27();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_434

// @f4 0x1409b21a0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_435 {
// Same code as 0x14019c020 (matched). Original name unknown.
void CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_28();

void CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_435(void)
{
    CombatMathUtilities_CheckIntersectionDispatcher2_CheckIntersection_CombatMathUtilities_28();
    return;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_435

// @f4 0x1409b21b0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_436 {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_436(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_436

// @f4 0x1409b21f0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_437 {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_437(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_437

// @f4 0x1409b2220
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_438 {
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

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_438(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_438

// @f4 0x1409b2260
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_439 {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_439(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_439

// @f4 0x1409b22d0
namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_441 {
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
class CheckIntersectionDispatcher
{
public:
    static bool CheckIntersection(const Shape& shapeA, const Shape& shapeB);
};

// src: reasoned name (named versions of CheckIntersectionDispatcher<ShapeA, ShapeB>::CheckIntersection fill the same table; the pair follows from the entry)
template <>
bool CheckIntersectionDispatcher<Sphere, Point>::CheckIntersection(const Shape& shapeA, const Shape& shapeB)
{
    const Sphere& sphere = static_cast<const Sphere&>(shapeA);
    const Point& point = static_cast<const Point&>(shapeB);
    const float offsetX = point.position.x - sphere.center.x;
    const float offsetY = point.position.y - sphere.center.y;
    const float offsetZ = point.position.z - sphere.center.z;
    const float distanceSquared = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    const float radius = sphere.radius;
    return distanceSquared <= radius * radius;
}

}
}   // namespace ns_CombatMathUtilities_CheckIntersectionDispatcher_CheckIntersection_CombatMathUtilities_441

// @f4 0x1409b23a0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule {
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

// src: reasoned name (one instance of a shape-test template). True when the point lies inside the capsule.
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule(PointShape* other, CapsuleShape* capsule)
{
    float radius = capsule->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, other->point) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Point_CombatMathUtilities_Capsule

// @f4 0x1409b2470
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB {
// src: reasoned name. A sphere: its centre starts at +4, the radius is at +0x10.
struct SphereShape {
    uint32_t unk00;   // 00
    float center[3];  // 04
    float radius;     // 10
};

float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(const void* shape, const float* point);  // squared distance from the point to the shape

// src: reasoned name (one instance of a shape-test template). True when the two shapes overlap (squared distance at most the radius squared).
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB(SphereShape* sphere, const void* shape)
{
    float radius = sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_AABB_NiPoint3(shape, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_AABB

// @f4 0x1409b24b0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Box_NiPoint3(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Box

// @f4 0x1409b24e0
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule {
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

// src: reasoned name (one instance of a shape-test template). True when the sphere and the capsule overlap.
bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule(SphereShape* sphere, CapsuleShape* capsule)
{
    float radius = capsule->radius + sphere->radius;
    return CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_LineSegment_NiPoint3(capsule->segment, sphere->center) <= radius * radius;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Capsule

// @f4 0x1409b2520
namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone {
extern "C" {
    float CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_0[16];
    float unk_10;
};

bool CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone(TargetObject* self, void* param2) {
    float result_val = CombatMathUtilities_CalculateDistanceSquared_CombatMathUtilities_Cone_NiPoint3(param2, (uint8_t*)self + 4);
    float self_val = self->unk_10;
    return (self_val * self_val) >= result_val;
}
}   // namespace ns_CombatMathUtilities_CheckIntersection_CombatMathUtilities_Sphere_CombatMathUtilities_Cone

// @f4 0x1409b25c0
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Clear {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Clear(SmallArray30* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Clear

// @f4 0x1409b2600
namespace ns_CombatMathUtilities_ShapeCollection_Clear {
// src: reasoned name. A small array of items kept inline when the top bit of its capacity word is set, with its count
// at +0x148.
struct ClearedInlineArray148 {
    uint32_t capacityAndFlag;  // 000
    uint32_t pad004;           // 004
    union {
        void* heapItems;         // 008
        char inlineItems[0x140]; // 008
    };
    uint32_t count;            // 148
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(ClearedInlineArray148* array);  // frees the items

// src: reasoned name (one instance of a clear template). Frees the items, when there are any, and empties the array.
void CombatMathUtilities_ShapeCollection_Clear(ClearedInlineArray148* array)
{
    void* items = (array->capacityAndFlag & 0x80000000) ? array->inlineItems : array->heapItems;
    if (items) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_CombatMathUtilities_ShapeCollection_Clear

// @f4 0x1409b2a20
namespace ns_ActorState_IsAttackingFromCover {
struct Object;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
};

unsigned char ActorState_IsAttackingFromCover(Object* apThis)
{
	unsigned int v0 = apThis->uc;
	unsigned int v1 = ((v0 >> 0xb) & 7) - 2;
	if ((v1) <= 3)
	{
	if (!((((v0 >> 0xe) & 0xf) - 6) & 0xfffffffd))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_ActorState_IsAttackingFromCover

// @f4 0x1409b2a50
namespace ns_ActorState_IsInEdgeCover {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0xc];
    uint32_t bits;  // c
};

// src: reasoned name. Whether the 3-bit field at bits 11-13 is 4 or 5.
bool ActorState_IsInEdgeCover(const Record* record)
{
    return ((record->bits >> 11) & 7) - 4 <= 1;
}
}   // namespace ns_ActorState_IsInEdgeCover

// @f4 0x1409b2a70
namespace ns_BSTArray_MoveItems_CombatMathUtilities {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x140 bytes inline (count after the inline space).
struct SmallArray140 : public BSTSmallArrayHeapAllocator<0x140>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0xa0-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_MoveItems_CombatMathUtilities(SmallArray140* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0xa0);
}
}   // namespace ns_BSTArray_MoveItems_CombatMathUtilities

// @f4 0x1409b2ab0
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_MoveItems {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0xc-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_MoveItems(SmallArray30* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0xc);
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_MoveItems

// @f4 0x1409b32d0
namespace ns_BSTArray_Remove_CombatMathUtilities {
// An element of 0xA0 bytes, opaque here.
struct SmallArrayItemA0
{
    char bytes[0xA0];
};

// A BSTSmallArray of 0xA0-byte items with a 0x140-byte inline buffer (the capacity's high bit marks inline storage).
// src: reasoned name (BSTSmallArrayHeapAllocator<0x140> is in the RTTI)
struct BSTSmallArray320ItemA0
{
    SmallArrayItemA0* GetData() { return (capacity & 0x80000000) ? inlineItems : heapData; }
    void RemoveItems(uint32_t index, uint32_t count);

    uint32_t capacity;                         // 000
    union {
        SmallArrayItemA0* heapData;            // 008
        SmallArrayItemA0 inlineItems[2];       // 008
    };
    BSTArrayBase base;                         // 148
};

// src: reasoned name (BSTArray::RemoveItems shape); removes count items starting at index
void BSTSmallArray320ItemA0::RemoveItems(uint32_t index, uint32_t count)
{
    if (count == base.size) {
        if (GetData())
            base.size = 0;
    } else {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(SmallArrayItemA0));
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_CombatMathUtilities

// @f4 0x1409b3350
namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSizeC(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x38);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0xc);
    entries->size -= count;
}
}   // namespace ns_BSTArray_NiPoint3_BSTSmallArrayHeapAllocator_48_Remove

// @f4 0x1409b38e0
namespace ns_CombatMathUtilities_Box_TransformPoint {
// Reference: saved FNV nicollisiontraversals.cpp InverseRotate; target additionally subtracts padded transform translation.
struct Vector {float x,y,z;Vector(){}Vector(float a,float b,float c):x(a),y(b),z(c){}Vector& operator=(const Vector& b){x=b.x;y=b.y;z=b.z;return *this;}};
struct Transform {void* field0;void* field8;float m00,m10,m20,field1c,m01,m11,m21,field2c,m02,m12,m22,field3c;Vector translation;Vector CombatMathUtilities_Box_TransformPoint(const Vector&)const;};
Vector Transform::CombatMathUtilities_Box_TransformPoint(const Vector& input)const{float x=input.x-translation.x;float y=input.y-translation.y;float z=input.z-translation.z;Vector result;result.x=y*m10+m00*x+m20*z;result.y=x*m01+y*m11+m21*z;result.z=m02*x+m12*y+z*m22;return result;}
}   // namespace ns_CombatMathUtilities_Box_TransformPoint

// @f4 0x1409b3980
namespace ns_CombatMathUtilities_Box_TransformVector {
struct Vec3
{
    float x;
    float y;
    float z;

    Vec3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Mat3
{
    float m[3][4];

    Vec3 operator*(const Vec3& v) const
    {
        return Vec3(*(m + 0)[0] * v.x + m[0][1] * v.y + m[0][0x2] * v.z,
                             *(1 + m)[0] * v.x + m[1][1u] * v.y + m[1][2u] * v.z,
                             m[2][0] * v.x + m[2][1] * v.y + m[0x2][2] * v.z);
    }
};

struct Box
{
    uint8_t pad0[0x10]; // +0x0
    Mat3 Rotation; // +0x10

    Vec3 CombatMathUtilities_Box_TransformVector(const Vec3& arVector) const;
};

Vec3 Box::CombatMathUtilities_Box_TransformVector(const Vec3& arVector) const
{
    return Rotation * arVector;
}
}   // namespace ns_CombatMathUtilities_Box_TransformVector

// @f4 0x142a72ab0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities

// @f4 0x142a72ae0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMathUtilities {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMathUtilities()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatMathUtilities

// @f4 0x142a72af0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities;

void init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities

// @f4 0x142a72b00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2;

void init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2

// @f4 0x142a72b10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3 {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3;

void init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3

// @f4 0x142a72b20
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_13;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_13 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities

// @f4 0x142a72b40
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_2 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_3;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_2()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_3 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_2

// @f4 0x142a72b60
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_3 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_11;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_3()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_11 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_3

// @f4 0x142a72b80
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_4 {
// init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_4: hand out the next sequential slot, remembering the previous one.
// The counter is copied to the "last issued" slot, then advanced and returned.
extern int32_t uiShapeTypeCounter_CombatMathUtilities;
extern int32_t CombatMathUtilities_ShapeT_uiShapeType_12;

int32_t init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_4()
{
    CombatMathUtilities_ShapeT_uiShapeType_12 = uiShapeTypeCounter_CombatMathUtilities;
    return ++uiShapeTypeCounter_CombatMathUtilities;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_4

// @f4 0x142a72ba0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_5 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_14;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_5()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_14 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_5

// @f4 0x142a72bc0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_6 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_9;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_6()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_9 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_6

// @f4 0x142a72be0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_7 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_10;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_7()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_10 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_7

// @f4 0x142a72c00
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_8 {
// The next free id.
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
// The id taken here.
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_7;

// Start-up step: takes the next free id for this global.
void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_8()
{
    CombatMathUtilities_ShapeT_uiShapeType_7 = uiShapeTypeCounter_CombatMathUtilities++;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_8

// @f4 0x142a72c20
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_9 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_4;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_9()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_4 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_9

// @f4 0x142a72c40
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_10 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_5;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_10()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_5 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_10

// @f4 0x142a72c60
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_11 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_2;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_11()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_2 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_11

// @f4 0x142a72c80
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_12 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_8;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_12()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_8 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_12

// @f4 0x142a72ca0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_13 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType_6;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_13()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType_6 = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_13

// @f4 0x142a72cc0
namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_14 {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_uiShapeType;

void init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_14()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_uiShapeType_CombatMathUtilities_14

// @f4 0x142a72ce0
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_AABB_uiShapeType

// @f4 0x142a72d00
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Box_uiShapeType

// @f4 0x142a72d20
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Capsule_uiShapeType

// @f4 0x142a72d40
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Cone_uiShapeType

// @f4 0x142a72d60
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType

// @f4 0x142a72d80
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Point_uiShapeType

// @f4 0x142a72da0
namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType {
extern uint32_t uiShapeTypeCounter_CombatMathUtilities;
extern uint32_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

void init_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType()
{
    uint32_t value = uiShapeTypeCounter_CombatMathUtilities;
    CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType = value;
    uiShapeTypeCounter_CombatMathUtilities = value + 1;
}
}   // namespace ns_init_CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType

// @f4 0x142a72dc0
namespace ns_init_DEG_15_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float real_41700000;
extern float DEG_15_CombatMathUtilities;

void init_DEG_15_CombatMathUtilities()
{
	DEG_15_CombatMathUtilities = real_41700000 * DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_DEG_15_CombatMathUtilities

// @f4 0x142a72de0
namespace ns_init_DEG_1_CombatMathUtilities {
extern float DEG_TO_RAD_CombatMathUtilities;
extern float DEG_1_CombatMathUtilities;

void init_DEG_1_CombatMathUtilities()
{
    DEG_1_CombatMathUtilities = DEG_TO_RAD_CombatMathUtilities;
}
}   // namespace ns_init_DEG_1_CombatMathUtilities

// @f4 0x142a72e00
namespace ns_init_DEG_360_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float real_43b40000;
extern float DEG_360_CombatMathUtilities;

void init_DEG_360_CombatMathUtilities()
{
	DEG_360_CombatMathUtilities = real_43b40000 * DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_DEG_360_CombatMathUtilities

// @f4 0x142a72e20
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatMathUtilities {
extern unsigned char EmptyIdentifierSC_CombatMathUtilities[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatMathUtilities()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatMathUtilities, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatMathUtilities

// @f4 0x142a72e30
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMathUtilities {
extern float fHk2BSScaleSC_CombatMathUtilities;
extern float fBS2HkScaleSC_CombatMathUtilities;

float init_bhkConvert_fBS2HkScaleSC_CombatMathUtilities()
{
    fBS2HkScaleSC_CombatMathUtilities = 1.0f / fHk2BSScaleSC_CombatMathUtilities;
    return 1.0f / fHk2BSScaleSC_CombatMathUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatMathUtilities

// @f4 0x142a72e50
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMathUtilities {
extern float DEG_15_CombatMathUtilities;
extern float fMaxAngleToConsiderForwardC_CombatMathUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMathUtilities()
{
    fMaxAngleToConsiderForwardC_CombatMathUtilities = DEG_15_CombatMathUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatMathUtilities

// @f4 0x142a72e70
namespace ns_init_Movement_Constants_fSmallAngleS_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float fSmallAngleS_CombatMathUtilities;

void init_Movement_Constants_fSmallAngleS_CombatMathUtilities()
{
    fSmallAngleS_CombatMathUtilities = DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatMathUtilities

// @f4 0x142a72e90
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMathUtilities {
extern float DEG_1_CombatMathUtilities;
extern float fSmallAngleSpeedS_CombatMathUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_CombatMathUtilities()
{
    fSmallAngleSpeedS_CombatMathUtilities = DEG_1_CombatMathUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatMathUtilities

// @f4 0x142a72eb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMathUtilities {
extern float fBS2HkScaleSC_CombatMathUtilities;
extern float vBS2HkScaleSC_CombatMathUtilities;
extern float vBS2HkScaleSC_m128_f32_1_CombatMathUtilities;
extern float vBS2HkScaleSC_m128_f32_2_CombatMathUtilities;

void init_bhkConvert_vBS2HkScaleSC_CombatMathUtilities()
{
	vBS2HkScaleSC_CombatMathUtilities = fBS2HkScaleSC_CombatMathUtilities;
	vBS2HkScaleSC_m128_f32_1_CombatMathUtilities = fBS2HkScaleSC_CombatMathUtilities;
	vBS2HkScaleSC_m128_f32_2_CombatMathUtilities = fBS2HkScaleSC_CombatMathUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatMathUtilities

// @f4 0x142a72ee0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMathUtilities {
extern float fHk2BSScaleSC_CombatMathUtilities;
extern float vHk2BSScaleSC_CombatMathUtilities;
extern float vHk2BSScaleSC_m128_f32_1_CombatMathUtilities;
extern float vHk2BSScaleSC_m128_f32_2_CombatMathUtilities;

void init_bhkConvert_vHk2BSScaleSC_CombatMathUtilities()
{
	vHk2BSScaleSC_CombatMathUtilities = fHk2BSScaleSC_CombatMathUtilities;
	vHk2BSScaleSC_m128_f32_1_CombatMathUtilities = fHk2BSScaleSC_CombatMathUtilities;
	vHk2BSScaleSC_m128_f32_2_CombatMathUtilities = fHk2BSScaleSC_CombatMathUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatMathUtilities

// @f4 0x142bc5c10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class HandleObject
{
public:
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    HandleObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        HandleObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatMathUtilities

// @f4 0x142bc5c70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities

// @f4 0x142bc5c80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_2

// @f4 0x142bc5c90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatMathUtilities_3
